#include "Processor.h"
#include "Provider.h"
#include <future>
#include <iostream>
using namespace signature;
static var request(SignatureProcessor &p, const char *action, var payload, juce::File grant = {})
{
    auto promise = std::make_shared<std::promise<var>>();
    auto future = promise->get_future();
    p.dispatch(object({{"protocol", 1},
                       {"request_id", "test." + juce::Uuid().toString()},
                       {"action", action},
                       {"payload", payload}}),
               [promise](var r) { promise->set_value(r); }, grant);
    require(future.wait_for(std::chrono::seconds(10)) == std::future_status::ready, "E_TEST",
            "Worker timed out");
    return future.get();
}
static var call(SignatureProcessor &p, const char *action, var payload = object({}), juce::File grant = {})
{
    auto result = request(p, action, payload, grant);
    require(bool(result["ok"]), "E_TEST", result["message"].toString());
    return result["data"];
}
static void expectError(SignatureProcessor &p, const char *action, const var &payload, const char *code)
{
    const auto response = request(p, action, payload);
    require(!bool(response["ok"]) && response["code"].toString() == code, "E_TEST",
            String("Expected ") + code + " for " + action + ", got " + response["code"].toString());
}
static std::vector<float> advanceAudio(SignatureProcessor &p, int blockSize, int frames)
{
    std::vector<float> out;
    out.reserve(size_t(frames));
    while (int(out.size()) < frames)
    {
        int n = std::min(blockSize, frames - int(out.size()));
        juce::AudioBuffer<float> audio(2, n);
        juce::MidiBuffer midi;
        p.processBlock(audio, midi);
        require(midi.isEmpty(), "E_TEST", "Internal preview must not send independently clocked host MIDI");
        out.insert(out.end(), audio.getReadPointer(0), audio.getReadPointer(0) + n);
    }
    return out;
}
static std::vector<float> render(SignatureProcessor &p, int blockSize)
{
    p.prepareToPlay(48000, blockSize);
    call(p, "play", object({{"candidate", false}}));
    auto out = advanceAudio(p, blockSize, 96000);
    call(p, "stop");
    juce::AudioBuffer<float> silent(2, 512);
    juce::MidiBuffer midi;
    p.processBlock(silent, midi);
    require(silent.getMagnitude(0, 512) == 0, "E_TEST", "Stop must clear active notes");
    return out;
}

static void checkTransport(const juce::MemoryBlock &state, const var &prompts)
{
    auto project = parseJson(String::fromUTF8(static_cast<const char *>(state.getData()), int(state.getSize())))["project"];
    auto score = project["score"];
    auto tempos = score["tempo_events"].clone();
    tempos.append(object({{"at_q", Q(2).write()}, {"bpm", "120"}, {"beat_unit_q", Q(1, 2).write()},
                          {"quarter_bpm", Q(60).write()}, {"shape", "step"}}));
    score.getDynamicObject()->setProperty("tempo_events", tempos);
    auto meters = array();
    auto opening = object({{"numerator", 2}, {"denominator", 4}, {"groups", var(juce::Array<var>{1, 1})},
                           {"unit_semantics", "whole_note_fraction"}});
    meters.append(object({{"at_q", Q().write()}, {"meter", opening}}));
    auto meter = object({{"numerator", 3}, {"denominator", 8}, {"groups", var(juce::Array<var>{3})},
                         {"unit_semantics", "whole_note_fraction"}});
    meters.append(object({{"at_q", Q(2).write()}, {"meter", meter}}));
    score.getDynamicObject()->setProperty("meter_events", meters);
    auto note = [](const char *id, Q at, Q length)
    {
        return object({{"id", id}, {"at_q", at.write()}, {"duration_q", length.write()}, {"midi_note", 48},
                       {"velocity", 110}, {"spelling", "C3"}, {"origin", "authored_fixture"}});
    };
    auto pedal = [](const char *id, Q at, int value)
    {
        return object({{"id", id}, {"at_q", at.write()}, {"controller", 64}, {"value", value}});
    };
    const auto &parts = items(score["parts"]);
    parts[0].getDynamicObject()->setProperty("notes", var(juce::Array<var>{note("held", 0, 4)}));
    parts[1].getDynamicObject()->setProperty("notes", var(juce::Array<var>{note("bass", 0, Q(1, 2))}));
    parts[1].getDynamicObject()->setProperty("controllers", var(juce::Array<var>{
        pedal("down", Q(1, 4), 127), pedal("up", Q(5, 4), 0)}));
    parts[2].getDynamicObject()->setProperty("notes", var(juce::Array<var>{
        note("before", Q(-1, 2), Q(3, 2)), note("after", 3, 1)}));
    project["plan"]["studio"].getDynamicObject()->setProperty("effects", "dry");
    const auto envelope = json(object({{"format", "SIGNATURE"}, {"sha256", digest(project)}, {"project", project}}));
    SignatureProcessor p;
    p.setStateInformation(envelope.toRawUTF8(), int(envelope.getNumBytesAsUTF8()));
    p.prepareToPlay(48000, 257);
    const auto restored = call(p, "snapshot");
    require(!restored["snapshot"]["accepted"].isVoid(), "E_TEST", restored["message"].toString());
    const auto original = json(restored["snapshot"]);
    auto first = call(p, "play");
    require(bool(first["playing"]) && double(first["position_q"]) == -.5 && !first.hasProperty("snapshot") &&
                Q::read(first["start_q"]) == Q(-1, 2) && first["part_ids"].size() == 3,
            "E_TEST", "Full-song play lost the pickup or returned an unnecessary score");

    auto range = [](const char *part, bool loop = true)
    {
        return object({{"part_ids", var(juce::Array<var>{part})}, {"start_q", Q(1).write()},
                       {"end_q", Q(3).write()}, {"loop", loop}});
    };
    auto begin = call(p, "play", range("part.bass"));
    require(bool(begin["looping"]) && !bool(begin["candidate"]) && double(begin["duration_seconds"]) == 1.5 &&
                double(begin["position_q"]) == 1 && double(begin["seconds"]) == 0,
            "E_TEST", "Incorrect loop start, source or tempo duration");
    auto half = advanceAudio(p, 257, 36000);
    auto middle = call(p, "status");
    require(middle["part_ids"].size() == 1 && middle["part_ids"][0].toString() == "part.bass" &&
                Q::read(middle["start_q"]) == Q(1) && Q::read(middle["end_q"]) == Q(3),
            "E_TEST", "Active preview scope did not survive status polling");
    require(double(middle["position_q"]) == 2.25 && double(middle["seconds"]) == .75, "E_TEST",
            "Playhead did not follow the normalized step tempo");
    require(*std::max_element(half.begin(), half.begin() + 4800) > .01f &&
                std::all_of(half.end() - 4800, half.end(), [](float s) { return s == 0; }),
            "E_TEST", "Scoped solo failed to chase or release sustain, or audible parts leaked");
    auto rest = advanceAudio(p, 257, 108000);
    require(std::equal(half.begin(), half.end(), rest.begin() + 36000) &&
                std::equal(rest.begin(), rest.begin() + 36000, rest.begin() + 72000) &&
                double(call(p, "status")["position_q"]) == 1,
            "E_TEST", "Loop state differs between passes or missed the exact boundary");
    call(p, "play", range("part.lead", false));
    auto silent = advanceAudio(p, 257, 168001);
    require(std::all_of(silent.begin(), silent.end(), [](float s) { return s == 0; }) &&
                !bool(call(p, "status")["playing"]), "E_TEST",
            "Boundary notes leaked into the selection or one-shot transport did not stop");
    call(p, "play", range("part.piano", false));
    auto held = advanceAudio(p, 257, 144000);
    require(*std::max_element(held.begin(), held.begin() + 4800) > .01f &&
                std::all_of(held.end() - 4800, held.end(), [](float s) { return s == 0; }),
            "E_TEST", "Crossing note did not start or release at the selection edges");

    auto fractional = range("part.piano");
    fractional.getDynamicObject()->setProperty("end_q", Q(9, 7).write());
    call(p, "play", fractional);
    const auto a = advanceAudio(p, 257, 48137);
    require(std::abs(double(call(p, "status")["seconds"]) - 137. / 48000) < 1.e-10, "E_TEST",
            "Loop accumulated a rounded frame of drift");
    call(p, "play", fractional);
    require(advanceAudio(p, 64, 48137) == a, "E_TEST", "Loop audio depends on callback size");
    expectError(p, "play", range("part.missing"), "E_ROSTER");
    expectError(p, "play", object({{"part_ids", array()}}), "E_ROSTER");
    expectError(p, "play", object({{"part_ids", var(juce::Array<var>{"part.bass", "part.bass"})}}), "E_ROSTER");
    expectError(p, "play", object({{"start_q", Q(0).write()}}), "E_CONTRACT");
    expectError(p, "play", object({{"start_q", Q(2).write()}, {"end_q", Q(1).write()}}), "E_SCOPE");
    expectError(p, "play", object({{"start_q", Q().write()}, {"end_q", Q(1, 100).write()}, {"loop", true}}),
                "E_SCOPE");
    expectError(p, "play", object({{"loop", 1}}), "E_CONTRACT");
    auto plan = call(p, "plan", prompts);
    require(plan["plan"]["sections"].size() == 1 && !plan.hasProperty("snapshot") &&
                json(call(p, "snapshot")["snapshot"]) == original && bool(call(p, "status")["playing"]),
            "E_TEST", "Plan inspection or invalid requests changed music or playback");
    auto pending = call(p, "generate", prompts);
    require(!bool(pending["playing"]) && bool(call(p, "play", object({{"candidate", true}}))["candidate"]),
            "E_TEST", "Score change did not stop audition or candidate audition failed");
    require(!bool(call(p, "play")["candidate"]), "E_TEST", "Accepted audition unavailable during review");
    expectError(p, "ai_revise", object({{"consent", true}}), "E_STATE");
    require(call(p, "cancel")["snapshot"]["candidate_digest"] == pending["snapshot"]["candidate_digest"],
            "E_TEST", "Idle cancellation discarded a reviewable candidate");
    require(!bool(call(p, "reject")["playing"]), "E_TEST", "Rejection did not stop playback");
    // No model or instruction is supplied. Even a failed guard must not reach the provider.
    expectError(p, "ai_revise", object({{"consent", true}, {"base_revision", score["revision"]},
                                       {"part_ids", var(juce::Array<var>{"part.piano"})},
                                       {"selected_parts", var(juce::Array<var>{"Stale name"})},
                                       {"start_q", Q().write()}, {"end_q", Q(4).write()}}), "E_CONSENT");
}

int main()
{
    try
    {
        juce::ScopedJuceInitialiser_GUI init;
        SignatureProcessor p;
        auto prompts = object({{"structure", "[Tempo: 120 BPM; beat=quarter][Section: A; bars=4]"},
                               {"style", "Instruments: Piano, Bass, Lead; Key: C major"},
                               {"exclude", ""},
                               {"seed", "23"}});
        prompts.getDynamicObject()->setProperty("studio", object({{"sound", "bright"}, {"effects", "space"}}));
        auto proposed = call(p, "generate", prompts);
        call(p, "accept",
             object({{"base_revision", 0}, {"digest", proposed["snapshot"]["candidate_digest"]}}));
        auto a = render(p, 64), b = render(p, 257);
        float peak = 0;
        for (size_t i = 0; i < a.size(); ++i)
        {
            require(std::abs(a[i] - b[i]) < .00001f, "E_TEST", "Playback depends on callback buffer size");
            peak = std::max(peak, std::abs(a[i]));
        }
        require(peak > .01f && peak <= .9f, "E_TEST", "Preview must produce bounded audio");
        auto audioFolder = juce::File::getSpecialLocation(juce::File::tempDirectory)
            .getChildFile("signature-audio-test-" + juce::Uuid().toString());
        audioFolder.createDirectory();
        try {
            call(p, "export_audio", object({}), audioFolder);
            auto files = audioFolder.findChildFiles(juce::File::findFiles, false, "*.wav");
            require(files.size() == 1, "E_TEST", "Expected a stereo WAV export");
            juce::AudioFormatManager formats; formats.registerBasicFormats();
            std::unique_ptr<juce::AudioFormatReader> reader(formats.createReaderFor(files[0]));
            require(reader && reader->sampleRate == 48000 && reader->numChannels == 2 && reader->bitsPerSample == 24,
                "E_TEST", "WAV export format mismatch");
            juce::AudioBuffer<float> audio(2, int(a.size()));
            require(reader->read(&audio, 0, int(a.size()), 0, true, true), "E_TEST", "WAV read failed");
            for (size_t i = 0; i < a.size(); ++i)
                require(std::abs(audio.getSample(0, int(i)) - a[i]) < .00001f, "E_TEST", "WAV differs from audition");
            reader.reset();
            call(p, "export_stems", object({{"part_ids", var(juce::Array<var>{"part.piano", "part.bass"})}}), audioFolder);
            auto folders = audioFolder.findChildFiles(juce::File::findDirectories, false);
            require(folders.size() == 1, "E_TEST", "Expected one published stem folder");
            auto manifest = juce::JSON::parse(folders[0].getChildFile("manifest.json"));
            require(manifest["files"].size() == 2, "E_TEST", "Stem selection mismatch");
            auto score = call(p, "snapshot")["snapshot"]["accepted"];
            auto playback = preparePlayback(score, prompts["studio"]);
            for (int index = 0; index < 2; ++index) {
                auto entry = manifest["files"][index];
                auto file = folders[0].getChildFile(entry["file"].toString());
                require(juce::SHA256(file).toHexString() == entry["sha256"].toString(), "E_TEST", "Stem hash mismatch");
                reader.reset(formats.createReaderFor(file));
                require(reader && reader->lengthInSamples == int64_t(std::ceil((playback.durationSeconds + 2) * 48000))
                    && reader->numChannels == 2 && reader->bitsPerSample == 24, "E_TEST", "Stem alignment/format mismatch");
                require(reader->read(&audio, 0, int(a.size()), 0, true, true), "E_TEST", "Stem read failed");
                auto stem = playback;
                std::erase_if(stem.events, [index](const Event& e) { return e.part != index; });
                Renderer synth; synth.prepare(48000); size_t next = 0;
                for (int frame = 0; frame < int(a.size()); ++frame) {
                    while (next < stem.events.size() && stem.events[next].seconds <= double(frame) / 48000)
                        synth.event(stem.events[next++], stem);
                    auto value = synth.sample(stem.effect, stem.effectMix);
                    require(std::abs(value[0] - audio.getSample(0, frame)) < .00001f, "E_TEST", "Stem contains wrong part or timing");
                }
                reader.reset();
            }
        } catch (...) { audioFolder.deleteRecursively(); throw; }
        audioFolder.deleteRecursively();
        juce::MemoryBlock state;
        p.getStateInformation(state);
        checkTransport(state, prompts);
        SignatureProcessor restored;
        restored.setStateInformation(state.getData(), int(state.getSize()));
        auto snapshot = call(restored, "snapshot");
        require(json(snapshot["snapshot"]["accepted"]) == json(call(p, "snapshot")["snapshot"]["accepted"]),
                "E_TEST", "Host recall changed accepted data");
        require(snapshot["snapshot"]["prompts"]["studio"]["effects"].toString() == "space",
                "E_TEST", "Studio settings lost on host recall");
        const auto acceptedScore = snapshot["snapshot"]["accepted"];
        for (double sampleRate : {44100., 48000., 96000.})
        {
            std::set<String> signatures;
            for (const auto *sound : {"soft", "warm", "bright", "random"})
                for (const auto *effect : {"dry", "space", "grit", "lofi"})
                {
                    auto playback = preparePlayback(acceptedScore, object({{"sound", sound}, {"effects", effect}}));
                    Renderer synth; synth.prepare(sampleRate);
                    std::vector<float> samples;
                    size_t next = 0;
                    for (int frame = 0; frame < int(sampleRate * .75); ++frame)
                    {
                        while (next < playback.events.size() && playback.events[next].seconds <= frame / sampleRate)
                            synth.event(playback.events[next++], playback);
                        auto value = synth.sample(playback.effect);
                        require(std::isfinite(value[0]) && std::isfinite(value[1]) && std::abs(value[0]) <= .9f
                                && std::abs(value[1]) <= .9f, "E_TEST", "Nonfinite or unbounded synthesis output");
                        samples.push_back(value[0]);
                    }
                    signatures.insert(juce::SHA256(samples.data(), samples.size() * sizeof(float)).toHexString());
                }
            require(signatures.size() == 16, "E_TEST", "Sound and effect combinations should sound different");
        }
        {
            auto playback = preparePlayback(acceptedScore);
            Renderer dry, wet; dry.prepare(48000); wet.prepare(48000); size_t next = 0;
            for (int frame = 0; frame < 48000; ++frame) {
                while (next < playback.events.size() && playback.events[next].seconds <= double(frame) / 48000) {
                    dry.event(playback.events[next], playback); wet.event(playback.events[next++], playback);
                }
                require(dry.sample(0) == wet.sample(1, 0), "E_TEST", "Zero effect mix must equal dry audio");
            }
            auto bright = preparePlayback(acceptedScore, object({{"brightness", 100}, {"decay", 200}}));
            require(bright.patches[0].colour == playback.patches[0].colour * 2
                && bright.patches[0].decay == playback.patches[0].decay * 2, "E_TEST", "Synth controls not applied");
        }
        auto before = json(snapshot["snapshot"]["accepted"]);
        restored.setStateInformation("broken", 6);
        require(json(call(restored, "snapshot")["snapshot"]["accepted"]) == before, "E_TEST",
                "Corrupt host state replaced accepted score");
        call(p, "play", object({{"candidate", false}}));
        auto cleared = call(p, "new_project");
        require(!bool(cleared["playing"]) && cleared["snapshot"]["accepted"].isVoid()
                    && cleared["snapshot"]["candidate"].isVoid()
                    && !bool(cleared["snapshot"]["can_undo"])
                    && !bool(cleared["snapshot"]["can_redo"]), "E_TEST", "New project did not clear workspace");
        call(p, "generate", prompts);
        require(!call(p, "snapshot")["snapshot"]["candidate"].isVoid(), "E_TEST", "New project cannot generate");
        const auto probeInput = object({{"kind", "probe"},
                                        {"model", "probe"},
                                        {"instruction", "probe"},
                                        {"selected_parts", var(juce::Array<var>{"test"})},
                                        {"max_output_tokens", 128}});
        std::atomic<uint64_t> cancel{1};
        bool rejected = false;
        try
        {
            requestProviderEdit(probeInput, cancel, 0);
        }
        catch (const Error &e)
        {
            rejected = e.code == "E_CANCELLED";
        }
        require(rejected, "E_TEST", "Provider accepted a stale cancellation ticket");
        auto probe = requestProviderEdit(probeInput, cancel, 1);
        require(!bool(probe["network_used"]) && !bool(probe["credential_accessed"]), "E_TEST",
                "IPC probe crossed provider boundary");
        std::cout << "Native runtime passed. Verified 96,000 samples at 64/257 frames, scoped loops, tempo "
                     "and pedal chase, part isolation, preview plans, consent guards, stop, bounds, no host "
                     "MIDI, offline state recall and corrupt-state preservation.\n";
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
