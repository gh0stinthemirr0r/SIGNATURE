#include "Processor.h"
#include "Editor.h"
#include "Provider.h"
#include <cmath>
#include <optional>
using namespace signature;

namespace
{
std::set<String> selectedParts(const var &score, const var &selection)
{
    const auto &ids = items(selection);
    const auto &parts = items(score["parts"]);
    require(!ids.isEmpty() && ids.size() <= parts.size(), "E_ROSTER", "Select one or more distinct parts");
    std::set<String> selected;
    for (const auto &id : ids)
    {
        require(id.isString() && selected.insert(id.toString()).second, "E_ROSTER",
                "Duplicate or invalid selected part");
        require(std::any_of(parts.begin(), parts.end(), [&](const var &p) { return p["id"] == id; }),
                "E_ROSTER", "Unknown selected part");
    }
    return selected;
}

// Chase key and pedal state on the worker. A note still sounding at the in-point gets
// a fresh attack, including a released key held by CC64. Effects start with empty buffers.
struct Keys
{
    struct Key
    {
        uint8_t velocity = 0;
        bool down = false;
    };
    std::array<Key, 128> notes{};
    bool pedal = false;
    void apply(const Event &e)
    {
        auto &key = notes[e.a];
        if (e.status == 0x90)
            key = {e.b, true};
        else if (e.status == 0x80)
        {
            key.down = false;
            if (!pedal)
                key.velocity = 0;
        }
        else if (e.status == 0xb0 && e.a == 64)
        {
            pedal = e.b >= 64;
            if (!pedal)
                for (auto &note : notes)
                    if (!note.down)
                        note.velocity = 0;
        }
        else if (e.status == 0xb0 && (e.a == 120 || e.a == 123))
            *this = {};
    }
};

void trimPreview(Playback &audio, double begin, double end, double startQuarter, double length)
{
    std::array<Keys, 128> keys{};
    std::vector<Event> events;
    auto it = audio.events.begin();
    if (begin > 0)
    {
        // Include the in-point in the chase so a key released exactly there does not retrigger.
        for (; it != audio.events.end() && it->seconds <= begin; ++it)
            keys[size_t(it->part)].apply(*it);
        for (int part = 0; part < int(keys.size()); ++part)
        {
            const auto &state = keys[size_t(part)];
            if (state.pedal)
                events.push_back({0, 0, 0xb0, 64, 127, part});
            for (uint8_t pitch = 0; pitch < 128; ++pitch)
                if (const auto &note = state.notes[pitch]; note.velocity != 0)
                {
                    events.push_back({0, 0, 0x90, pitch, note.velocity, part});
                    if (!note.down)
                        events.push_back({0, 0, 0x80, pitch, 0, part});
                }
        }
    }
    for (; it != audio.events.end() && it->seconds < end; ++it)
    {
        keys[size_t(it->part)].apply(*it);
        auto event = *it;
        event.seconds -= begin;
        event.quarter -= startQuarter;
        events.push_back(event);
    }
    audio.durationSeconds = end - begin;
    audio.durationQuarter = length;
    // End is exclusive. Send releases for the one-shot tail, never notes from the next section.
    for (int part = 0; part < int(keys.size()); ++part)
    {
        const auto &state = keys[size_t(part)];
        for (uint8_t pitch = 0; pitch < 128; ++pitch)
            if (state.notes[pitch].down)
                events.push_back({audio.durationSeconds, length, 0x80, pitch, 0, part});
        if (state.pedal)
            events.push_back({audio.durationSeconds, length, 0xb0, 64, 0, part});
    }
    audio.events = std::move(events);
}
} // namespace

static void renderWav(const Playback& snapshot, const juce::File& staging,
                      const std::atomic<uint64_t>& cancellation, uint64_t ticket)
{
            std::unique_ptr<juce::OutputStream> stream = staging.createOutputStream();
            require(stream != nullptr, "E_IO", "Cannot open WAV staging file");
            juce::WavAudioFormat format;
            auto writer = format.createWriterFor(stream, juce::AudioFormatWriterOptions{}
                .withSampleRate(48000).withNumChannels(2).withBitsPerSample(24));
            require(writer != nullptr, "E_IO", "Cannot create WAV writer");
            Renderer offline;
            offline.prepare(48000);
            juce::AudioBuffer<float> audio(2, 512);
            size_t nextEvent = 0;
            const int64_t count = int64_t(std::ceil((snapshot.durationSeconds + 2) * 48000));
            for (int64_t frame = 0; frame < count;)
            {
                require(ticket == cancellation.load(), "E_CANCELLED", "Audio rendering cancelled");
                int block = int(std::min<int64_t>(512, count - frame));
                for (int sample = 0; sample < block; ++sample, ++frame)
                {
                    double now = double(frame) / 48000;
                    while (nextEvent < snapshot.events.size() && snapshot.events[nextEvent].seconds <= now)
                        offline.event(snapshot.events[nextEvent++], snapshot);
                    auto value = offline.sample(snapshot.effect, snapshot.effectMix);
                    audio.setSample(0, sample, value[0]); audio.setSample(1, sample, value[1]);
                }
                require(writer->writeFromAudioSampleBuffer(audio, 0, block), "E_IO", "WAV write failed");
            }
            require(writer->flush(), "E_IO", "WAV flush failed");
            writer.reset();
 }
SignatureProcessor::SignatureProcessor()
    : AudioProcessor(BusesProperties().withOutput("Preview", juce::AudioChannelSet::stereo(), true))
{
}
SignatureProcessor::~SignatureProcessor()
{
    published = 0;
    worker.removeAllJobs(true, -1);
}
bool SignatureProcessor::isBusesLayoutSupported(const BusesLayout &b) const
{
    return b.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}
void SignatureProcessor::prepareToPlay(double sampleRate, int)
{
    rate = sampleRate;
    audioGeneration = 0;
    samplePosition = 0;
    eventIndex = 0;
    renderer.prepare(rate);
    rendererRunning = false;
}
void SignatureProcessor::releaseResources()
{
    published = 0;
    renderer.reset();
    rendererRunning = false;
}
void SignatureProcessor::play(const var &payload)
{
    Audition preview;
    require(payload.getProperty("loop", false).isBool() && payload.getProperty("candidate", false).isBool(),
            "E_CONTRACT", "Play options must be booleans");
    preview.looping = bool(payload.getProperty("loop", false));
    preview.candidate = bool(payload.getProperty("candidate", false));
    const auto &score = preview.candidate ? session.candidate : session.accepted;
    require(!score.isVoid(), "E_STATE", "No score to audition");
    const Q duration = Q::read(score["duration_q"]);
    const bool scoped = payload.hasProperty("start_q") || payload.hasProperty("end_q");
    const Q start = scoped ? Q::read(field(payload, "start_q")) : Q();
    const Q end = scoped ? Q::read(field(payload, "end_q")) : duration;
    require(Q() <= start && start < end && end <= duration, "E_SCOPE",
            "Audition range must be nonempty and inside the composition");
    std::array<bool, 128> include{};
    const bool filtered = payload.hasProperty("part_ids");
    const auto selected = filtered ? selectedParts(score, payload["part_ids"]) : std::set<String>{};
    preview.partIds = array();
    int index = 0;
    for (const auto &part : items(score["parts"]))
    {
        const bool audible = !filtered || selected.contains(part["id"].toString());
        include[size_t(index++)] = audible;
        if (audible)
            preview.partIds.append(part["id"]);
    }
    const auto plan = preview.candidate ? session.plan : session.project()["plan"];
    auto &audio = preview.audio;
    audio = preparePlayback(score, plan.getProperty("studio", var()));
    preview.start = (scoped ? start : audio.origin).write();
    preview.end = end.write();
    if (filtered)
        std::erase_if(audio.events, [&](const Event &e) { return !include[size_t(e.part)]; });

    if (scoped && (start != audio.origin || end != duration))
    {
        preview.startSeconds = audio.secondsAt(start);
        trimPreview(audio, preview.startSeconds, audio.secondsAt(end), (start - audio.origin).value(),
                    (end - start).value());
    }
    require(audio.durationSeconds > 0, "E_SCOPE", "Audition interval is too short to render");
    require(!preview.looping || audio.durationSeconds >= .05, "E_SCOPE",
            "Select at least 50 milliseconds for a loop");
    publish(std::move(preview));
}

var SignatureProcessor::status() const
{
    const auto token = published.load();
    double elapsed = 0, duration = 0, quarter = 0;
    bool looping = false, candidate = false;
    var partIds, start, end;
    if (token != 0)
    {
        const auto index = size_t(token & 3) - 1;
        const auto &preview = slots[index];
        duration = preview.audio.durationSeconds;
        elapsed = std::min(progress[index].load(), duration);
        quarter = preview.audio.quarterAt(preview.startSeconds + elapsed);
        looping = preview.looping;
        candidate = preview.candidate;
        partIds = preview.partIds;
        start = preview.start;
        end = preview.end;
    }
    else
    {
        partIds = array();
        start = end = Q().write();
    }
    return object({{"playing", token != 0}, {"seconds", elapsed}, {"duration_seconds", duration},
                   {"position_q", quarter}, {"looping", looping}, {"candidate", candidate},
                   {"part_ids", partIds}, {"start_q", start}, {"end_q", end},
                   {"audio_overloads", var(juce::int64(overloads.load()))}});
}

void SignatureProcessor::publish(Audition snapshot)
{
    auto token = published.load();
    int active = int(token & 3) - 1, inUse = hazard.load();
    for (int i = 0; i < 3; ++i)
        if (i != active && i != inUse)
        {
            slots[size_t(i)] = std::move(snapshot);
            progress[size_t(i)] = 0;
            published.store((++nextGeneration << 2) | uint64_t(i + 1));
            return;
        }
    throw Error("E_BUSY", "Playback snapshot slots busy");
}
void SignatureProcessor::processBlock(juce::AudioBuffer<float> &buffer, juce::MidiBuffer &midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    midi.clear();
    // Internal preview only: no independently clocked MIDI is sent into host transport.
    if (published.load() == 0)
    {
        if (rendererRunning) renderer.reset();
        rendererRunning = false;
        return;
    }
    uint64_t token = 0;
    int index = -1;
    for (int attempt = 0; attempt < 2; ++attempt)
    {
        token = published.load();
        index = int(token & 3) - 1;
        hazard.store(index);
        if (token == published.load())
            break;
        index = -1;
    }
    if (index < 0)
    {
        hazard.store(-1);
        return;
    }
    const auto &preview = slots[size_t(index)];
    const auto &snapshot = preview.audio;
    auto restart = [&]
    {
        eventIndex = 0;
        renderer.reset();
        rendererRunning = true;
    };
    auto stop = [&]
    {
        // A late callback from the previous score must never stop its replacement.
        published.compare_exchange_strong(token, 0);
        renderer.reset();
        rendererRunning = false;
        hazard.store(-1);
    };
    if (token != audioGeneration)
    {
        audioGeneration = token;
        samplePosition = 0;
        restart();
    }
    const double period = snapshot.durationSeconds * rate;
    int dispatched = 0;
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const double now = samplePosition / rate;
        while (eventIndex < snapshot.events.size() && snapshot.events[eventIndex].seconds <= now)
        {
            if (++dispatched > 4096)
            {
                overloads.fetch_add(1);
                stop();
                buffer.clear();
                return;
            }
            renderer.event(snapshot.events[eventIndex++], snapshot);
        }
        const auto value = renderer.sample(snapshot.effect, snapshot.effectMix);
        const float gain = preview.looping
                               ? float(std::clamp((period - samplePosition - 1) / (.004 * rate), 0., 1.))
                               : 1.f;
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            buffer.setSample(channel, sample, value[size_t(channel % 2)] * gain);
        ++samplePosition;
        if (preview.looping && samplePosition >= period)
        {
            // Preserve fractional frames across passes so non-integral loop lengths don't drift.
            samplePosition -= period;
            restart();
        }
        else if (!preview.looping && samplePosition >= period + 2 * rate)
        {
            stop();
            return;
        }
    }
    progress[size_t(index)] = samplePosition / rate;
    hazard.store(-1);
}
juce::AudioProcessorEditor *SignatureProcessor::createEditor()
{
    return new SignatureEditor(*this);
}
void SignatureProcessor::getStateInformation(juce::MemoryBlock &output)
{
    std::lock_guard guard(sessionMutex);
    if (session.accepted.isVoid())
        return;
    auto p = session.project();
    auto serialized = json(object({{"format", "SIGNATURE"}, {"sha256", digest(p)}, {"project", p}}));
    output.replaceAll(serialized.toRawUTF8(), serialized.getNumBytesAsUTF8());
}
void SignatureProcessor::setStateInformation(const void *data, int size)
{
    if (size <= 0 || size > 64 * 1024 * 1024)
        return;
    try
    {
        auto e = parseJson(String::fromUTF8(static_cast<const char *>(data), size));
        require(text(e, "format") == "SIGNATURE" && digest(field(e, "project")) == text(e, "sha256"),
                "E_CHECKSUM", "Host project checksum failed");
        std::lock_guard guard(sessionMutex);
        session.restore(e["project"]);
        restoreError = {};
        published = 0;
        cancellation.fetch_add(1); // Invalidate in-flight provider work even on a same-revision host recall.
    }
    catch (const std::exception &e)
    {
        std::lock_guard guard(sessionMutex);
        restoreError = "Host state could not be restored: " + String(e.what());
    }
}
void SignatureProcessor::dispatch(var envelope, Completion completion, juce::File grant)
{
    auto action = envelope["action"].toString();
    if (action == "stop")
        published = 0;
    if (action == "cancel" || action == "cancel_render")
        cancellation.fetch_add(1);
    auto ticket = cancellation.load();
    if (worker.getNumJobs() > 8)
    {
        completion(object({{"ok", false}, {"code", "E_BUSY"}, {"message", "Command queue is full"}}));
        return;
    }
    worker.addJob(
        [this, envelope = std::move(envelope), completion = std::move(completion), grant, ticket]()
        {
            var response;
            try
            {
                std::unique_lock guard(sessionMutex);
                auto a = envelope["action"].toString();
                bool creates = a == "generate" || a == "revise" || a == "import" || a == "ai_revise";
                require(!creates || ticket == cancellation.load(), "E_CANCELLED",
                        "Request cancelled before execution");
                std::optional<Session> before;
                if (creates && !session.candidate.isVoid())
                    before = session;
                auto data = execute(envelope, grant, guard, ticket);
                if (creates && ticket != cancellation.load())
                {
                    if (before)
                        session = std::move(*before);
                    else
                        session.reject();
                    throw Error("E_CANCELLED", "Candidate creation cancelled; accepted score unchanged");
                }
                response = object({{"ok", true}, {"data", data}});
            }
            catch (const Error &e)
            {
                response = object({{"ok", false}, {"code", e.code}, {"message", String(e.what())}});
            }
            catch (const std::exception &)
            {
                response = object({{"ok", false},
                                   {"code", "E_INTERNAL"},
                                   {"message", "Native operation failed; accepted state preserved where "
                                               "validation did not complete"}});
            }
            completion(response);
        });
}
var SignatureProcessor::execute(const var &envelope, const juce::File &grant,
                                std::unique_lock<std::mutex> &guard, uint64_t ticket)
{
    require(json(envelope).getNumBytesAsUTF8() <= 1024 * 1024, "E_LIMIT", "Command exceeds 1 MiB");
    require(integer(envelope, "protocol") == 1, "E_VERSION", "Unsupported bridge protocol");
    auto action = text(envelope, "action");
    auto payload = field(envelope, "payload");
    String message;
    if (action == "snapshot")
    {
        message = restoreError;
    }
    else if (action == "new_project")
    {
        published = 0;
        session = Session{};
        restoreError.clear();
        message = "New project ready.";
    }
    else if (action == "cancel_render")
        message = "Audio render cancellation requested.";
    else if (action == "plan")
        return object({{"plan", compile(payload)}});
    else if (action == "status")
        return status();
    else if (action == "cancel")
        message = "Cancellation requested.";
    else if (action == "generate")
        session.propose(payload);
    else if (action == "revise")
        session.proposeRevision(payload);
    else if (action == "ai_revise")
    {
        require(payload["consent"].isBool() && bool(payload["consent"]), "E_CONSENT",
                "Confirm the displayed outbound data scope before using OpenAI");
        require(session.candidate.isVoid(), "E_STATE", "Accept or discard the current candidate before revising");
        require(providerRequests < 10, "E_BUDGET", "Per-instance session limit of 10 provider calls reached");
        require(!session.accepted.isVoid() && integer(payload, "base_revision") == session.revision,
                "E_STALE", "Accept a score and refresh the revision first");
        auto scope = object({{"base_revision", field(payload, "base_revision")},
                             {"part_ids", field(payload, "part_ids")},
                             {"start_q", field(payload, "start_q")},
                             {"end_q", field(payload, "end_q")},
                             {"operation", "velocity"},
                             {"amount", 0}});
        revise(session.accepted, scope,
               session.locks); // Validate independently granted scope before any upload.
        var names = array();
        for (auto id : items(payload["part_ids"]))
            for (auto &part : items(session.accepted["parts"]))
                if (part["id"] == id)
                    names.append(part["name"]);
        require(payload["selected_parts"].isArray() && json(payload["selected_parts"]) == json(names),
                "E_CONSENT", "Selected part names changed. Refresh the project and confirm the new selection.");
        auto model = text(payload, "model"), instruction = text(payload, "instruction");
        require(model.isNotEmpty() && model.length() <= 128 && instruction.isNotEmpty() &&
                    instruction.getNumBytesAsUTF8() <= 8192,
                "E_LIMIT", "Select a model and enter an instruction of at most 8192 bytes");
        require(ticket == cancellation.load(), "E_CANCELLED", "Request cancelled before provider dispatch");
        ++providerRequests;
        var result;
        guard.unlock();
        try
        {
            result = requestProviderEdit(object({{"kind", "edit"},
                                                 {"model", model},
                                                 {"instruction", instruction},
                                                 {"selected_parts", names},
                                                 {"max_output_tokens", 1024}}),
                                         cancellation, ticket);
        }
        catch (...)
        {
            guard.lock();
            throw;
        }
        guard.lock();
        require(ticket == cancellation.load(), "E_CANCELLED", "Provider result discarded after cancellation");
        auto edit = field(result, "edit");
        scope.getDynamicObject()->setProperty("operation", field(edit, "operation"));
        scope.getDynamicObject()->setProperty("amount", field(edit, "amount"));
        require(integer(edit, "amount") != 0, "E_UNSUPPORTED", text(edit, "explanation"));
        session.proposeRevision(scope);
        message = text(edit, "explanation") +
                  " Candidate only; review before accepting. Provider calls this session: " +
                  String(providerRequests) + "/10.";
    }
    else if (action == "accept")
        session.accept(integer(payload, "base_revision"), text(payload, "digest"),
                       text(envelope, "request_id"));
    else if (action == "reject")
        session.reject();
    else if (action == "undo")
        session.undo();
    else if (action == "redo")
        session.redo();
    else if (action == "lock")
        session.lockPart(text(payload, "part_id"), bool(field(payload, "enabled")));
    else if (action == "play")
    {
        play(payload);
        return status();
    }
    else if (action == "stop")
    {
        published = 0;
        return status();
    }
    else if (action == "save")
    {
        require(grant != juce::File(), "E_GRANT", "Native file selection required");
        saveProject(session.project(), grant);
        message = "Saved project to " + grant.getFullPathName();
    }
    else if (action == "load")
    {
        require(grant != juce::File(), "E_GRANT", "Native file selection required");
        auto p = loadProject(grant);
        session.restore(p);
        published = 0;
        message = "Opened accepted score offline.";
    }
    else if (action == "import")
    {
        require(grant != juce::File(), "E_GRANT", "Native MIDI selection required");
        session.proposeImport(grant);
        message =
            "MIDI imported as a candidate. Acceptance locks its notes and retains the original source bytes.";
    }
    else if (action == "export_audio")
    {
        require(grant.isDirectory(), "E_GRANT", "Choose a parent folder for the WAV export");
        require(!session.accepted.isVoid(), "E_STATE", "Accept a composition before exporting audio");
        auto snapshot = preparePlayback(session.accepted, session.project()["plan"].getProperty("studio", var()));
        require(snapshot.durationSeconds <= 600, "E_LIMIT", "Stereo WAV rendering is limited to ten minutes");
        auto id = juce::Uuid().toString();
        auto staging = grant.getChildFile(".signature-audio-" + id + ".tmp");
        auto destination = grant.getChildFile("SIGNATURE-r" + String(session.revision) + "-" + id + ".wav");
        try
        {
            renderWav(snapshot, staging, cancellation, ticket);
            require(ticket == cancellation.load(), "E_CANCELLED", "Audio rendering cancelled");
            require(!destination.exists() && staging.moveFileTo(destination), "E_IO", "Cannot publish WAV");
            message = "Stereo WAV exported: " + destination.getFullPathName() + " (48 kHz, 24-bit, including effects).";
        }
        catch (...) { staging.deleteFile(); throw; }
    }
    else if (action == "export_stems")
    {
        require(grant.isDirectory(), "E_GRANT", "Choose a parent folder for audio stems");
        require(!session.accepted.isVoid(), "E_STATE", "Accept a composition before exporting stems");
        const auto ids = selectedParts(session.accepted, field(payload, "part_ids"));
        auto &parts = items(session.accepted["parts"]);
        auto settings = session.project()["plan"].getProperty("studio", var());
        auto snapshot = preparePlayback(session.accepted, settings);
        require(snapshot.durationSeconds <= 600 && (snapshot.durationSeconds + 2) * ids.size() <= 1800,
                "E_LIMIT", "Stem export allows up to ten minutes per song and thirty minutes of total rendered audio; select fewer parts");
        auto id = juce::Uuid().toString();
        auto staging = grant.getChildFile(".signature-stems-" + id);
        auto destination = grant.getChildFile("SIGNATURE-stems-r" + String(session.revision) + "-" + id);
        require(staging.createDirectory().wasOk(), "E_IO", "Cannot create stem staging folder");
        try
        {
            var files = array();
            for (int index = 0; index < parts.size(); ++index)
            {
                auto part = parts[index];
                if (!ids.contains(part["id"].toString())) continue;
                Playback stem = snapshot;
                std::erase_if(stem.events, [index](const Event& e) { return e.part != index; });
                auto safeName = juce::File::createLegalFileName(part["name"].toString()).replaceCharacter('.', '_').substring(0, 70);
                auto filename = String(index + 1).paddedLeft('0', 3) + " - " + safeName + ".wav";
                auto file = staging.getChildFile(filename);
                renderWav(stem, file, cancellation, ticket);
                files.append(object({{"part_id", part["id"]}, {"name", part["name"]}, {"file", filename},
                                     {"sha256", juce::SHA256(file).toHexString()}}));
            }
            auto manifest = object({{"format", "signature.audio-stems.1"}, {"revision", session.revision},
                {"sample_rate", 48000}, {"bits", 24}, {"channels", 2}, {"tail_seconds", 2},
                {"duration_seconds", snapshot.durationSeconds + 2}, {"studio", studioSettings(settings)},
                {"files", files}, {"note", "Common start and length, preserving leading silence. Effects and output saturation are rendered independently per stem; summing stems is not sample-identical to the stereo mix."}});
            require(staging.getChildFile("manifest.json").replaceWithText(json(manifest)), "E_IO", "Cannot write stem manifest");
            require(ticket == cancellation.load(), "E_CANCELLED", "Stem rendering cancelled");
            require(!destination.exists() && staging.moveFileTo(destination), "E_IO", "Cannot publish stems");
            message = "Exported " + String(files.size()) + " aligned stereo stems to " + destination.getFullPathName();
        }
        catch (...) { staging.deleteRecursively(); throw; }
    }
    else if (action == "export")
    {
        require(grant.isDirectory(), "E_GRANT", "Native export directory selection required");
        require(!session.accepted.isVoid(), "E_STATE", "Accept a composition before exporting");
        auto destination = grant.getChildFile("SIGNATURE-r" + String(session.revision) + "-" +
                                              juce::Uuid().toString().substring(0, 8));
        auto manifest = exportParts(session.accepted, destination, field(payload, "part_ids"),
                                    bool(payload.getProperty("approve_tempo_rounding", false)));
        message = "Exported " + String(manifest["files"].size()) + " individual files to " +
                  destination.getFullPathName() +
                  ". Tempo error bound: " + String(double(manifest["elapsed_error_bound_seconds"]), 8) +
                  " seconds.";
    }
    else
        throw Error("E_COMMAND", "Unknown or unavailable command: " + action);
    if (action == "generate" || action == "revise" || action == "ai_revise" || action == "import" ||
        action == "reject" || action == "accept" || action == "lock" || action == "undo" || action == "redo")
        published = 0;
    return object({{"snapshot", session.snapshot()},
                   {"message", message},
                   {"playing", published.load() != 0},
                   {"audio_overloads", var(juce::int64(overloads.load()))}});
}
juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter()
{
    return new SignatureProcessor;
}
