#include <signature/Engine.h>
namespace signature
{
namespace
{
struct Reader
{
    const uint8_t *data;
    size_t size, pos = 0;
    uint8_t byte()
    {
        require(pos < size, "E_MIDI_IMPORT", "Truncated MIDI file");
        return data[pos++];
    }
    uint32_t big(int n)
    {
        uint32_t value = 0;
        while (n--)
            value = (value << 8) | byte();
        return value;
    }
    uint32_t variable()
    {
        uint32_t value = 0;
        for (int i = 0; i < 4; ++i)
        {
            auto b = byte();
            value = (value << 7) | (b & 127);
            if (!(b & 128))
                return value;
        }
        throw Error("E_MIDI_IMPORT", "MIDI delta exceeds four bytes");
    }
    void skip(size_t n)
    {
        require(n <= size - pos, "E_MIDI_IMPORT", "MIDI chunk exceeds file");
        pos += n;
    }
};
} // namespace
var importMidi(const juce::File &file)
{
    require(file.existsAsFile() && file.getSize() > 0 && file.getSize() <= 16 * 1024 * 1024, "E_MIDI_IMPORT",
            "MIDI source must be at most 16 MiB");
    juce::MemoryBlock bytes;
    require(file.loadFileAsData(bytes), "E_IO", "Cannot read source MIDI");
    Reader r{static_cast<const uint8_t *>(bytes.getData()), bytes.getSize()};
    require(r.big(4) == 0x4d546864 && r.big(4) == 6, "E_MIDI_IMPORT", "Invalid MIDI header");
    auto format = r.big(2), tracks = r.big(2), ppq = r.big(2);
    require(format == 0 && tracks == 1, "E_IMPORT_MAPPING",
            "This importer requires Type 0, one independently assignable sound part; multi-track mapping is "
            "not yet available");
    require(ppq > 0 && ppq < 32768, "E_UNSUPPORTED", "SMPTE timing is not supported");
    require(r.big(4) == 0x4d54726b, "E_MIDI_IMPORT", "Missing track");
    auto trackSize = r.big(4);
    require(trackSize == r.size - r.pos, "E_MIDI_IMPORT", "Track length mismatch");
    int channel = -1, serial = 0;
    uint8_t running = 0;
    int64_t ticks = 0;
    bool ended = false;
    var notes = array(), controllers = array(), tempos = array(), meters = array();
    struct Active
    {
        int64_t start;
        int velocity;
    };
    std::map<int, Active> active;
    while (r.pos < r.size)
    {
        ticks += r.variable();
        require(ticks <= 1000000000, "E_LIMIT", "Imported tick position exceeds safety bound");
        Q pos(ticks, ppq);
        auto status = r.byte();
        uint8_t first = 0;
        bool hasFirst = false;
        if (status < 0x80)
        {
            require(running >= 0x80 && running < 0xf0, "E_MIDI_IMPORT", "Invalid running status");
            first = status;
            hasFirst = true;
            status = running;
        }
        if (status == 0xff)
        {
            running = 0;
            auto type = r.byte();
            auto length = r.variable();
            if (type == 0x2f)
            {
                require(length == 0 && r.pos == r.size, "E_MIDI_IMPORT", "Malformed end of track");
                ended = true;
                break;
            }
            if (type == 0x51)
            {
                require(length == 3, "E_MIDI_IMPORT", "Malformed tempo");
                auto us = r.big(3);
                require(us > 0, "E_TEMPO", "Zero MIDI tempo");
                // Store a finite decimal BPM only if it exactly reconstructs the source tempo.
                // This avoids silently rounding an imported timing map into the starter schema.
                Q bpm = Q(60000000) / Q(us);
                int64_t d = bpm.d;
                while (d % 2 == 0)
                    d /= 2;
                while (d % 5 == 0)
                    d /= 5;
                require(d == 1, "E_IMPORT_TEMPO",
                        "Source tempo requires a repeating-decimal BPM not representable by score schema "
                        "0.1.0; no timing was changed");
                auto bpmString = String(bpm.value(), 6).trimCharactersAtEnd("0").trimCharactersAtEnd(".");
                require(Q::decimal(bpmString) == bpm, "E_IMPORT_TEMPO",
                        "Tempo needs more than six decimal places");
                tempos.append(object({{"at_q", pos.write()},
                                      {"bpm", bpmString},
                                      {"beat_unit_q", Q(1).write()},
                                      {"quarter_bpm", bpm.write()},
                                      {"shape", "step"}}));
            }
            else if (type == 0x58)
            {
                require(length == 4, "E_MIDI_IMPORT", "Malformed time signature");
                int n = r.byte(), power = r.byte();
                auto clocks = r.byte(), thirtyseconds = r.byte();
                require(clocks == 24 && thirtyseconds == 8, "E_IMPORT_EXPRESSION",
                        "Nonstandard metronome metadata needs an explicit mapping");
                require(n > 0 && power <= 16, "E_METER", "Unsupported meter exponent");
                meters.append(object({{"at_q", pos.write()},
                                      {"meter", object({{"numerator", n},
                                                        {"denominator", 1 << power},
                                                        {"groups", var(juce::Array<var>{n})},
                                                        {"unit_semantics", "whole_note_fraction"}})}}));
            }
            else
            {
                require(type == 1 || type == 2 || type == 3 || type == 4 || type == 5 || type == 6 ||
                            type == 7,
                        "E_IMPORT_EXPRESSION", "Unsupported MIDI metadata; original remains untouched");
                require(length <= 65536, "E_LIMIT", "Oversized MIDI text");
                r.skip(length);
            }
            continue;
        }
        require(status < 0xf0, "E_IMPORT_EXPRESSION",
                "SysEx and system messages are not imported or transmitted");
        running = status;
        int c = status & 15;
        if (channel < 0)
            channel = c;
        require(channel == c, "E_IMPORT_MAPPING", "Multiple channels require explicit sound-part mapping");
        auto kind = status & 0xf0;
        require(kind == 0x80 || kind == 0x90 || kind == 0xb0, "E_IMPORT_EXPRESSION",
                "Program, bend and pressure events require a supported expression mapping");
        auto a = hasFirst ? first : r.byte(), b = r.byte();
        require(a < 128 && b < 128, "E_MIDI_IMPORT", "Invalid MIDI data byte");
        if (kind == 0x90 && b > 0)
        {
            require(!active.contains(a), "E_OVERLAP", "Overlapping same-note attacks in imported MIDI");
            active[a] = {ticks, b};
        }
        else if (kind == 0x80 || kind == 0x90)
        {
            require(b == 0, "E_IMPORT_EXPRESSION", "Nonzero release velocity needs an expression mapping");
            auto it = active.find(a);
            require(it != active.end(), "E_MIDI_IMPORT", "Orphan note-off");
            require(ticks > it->second.start, "E_DURATION", "Zero-length imported note");
            notes.append(object({{"id", "import.n" + String(serial++)},
                                 {"at_q", Q(it->second.start, ppq).write()},
                                 {"duration_q", Q(ticks - it->second.start, ppq).write()},
                                 {"midi_note", int(a)},
                                 {"spelling", String(int(a))},
                                 {"velocity", it->second.velocity},
                                 {"origin", "user_import"}}));
            active.erase(it);
        }
        else
            controllers.append(object({{"id", "import.c" + String(serial++)},
                                       {"at_q", pos.write()},
                                       {"controller", int(a)},
                                       {"value", int(b)}}));
        require(serial <= 2000000, "E_LIMIT", "Too many MIDI events");
    }
    require(ended && active.empty() && ticks > 0, "E_MIDI_IMPORT",
            "Missing end of track, missing note-offs or empty duration");
    if (tempos.size() == 0 || Q::read(tempos[0]["at_q"]) != Q())
        tempos.getArray()->insert(0, object({{"at_q", Q().write()},
                                             {"bpm", "120"},
                                             {"beat_unit_q", Q(1).write()},
                                             {"quarter_bpm", Q(120).write()},
                                             {"shape", "step"}}));
    if (meters.size() == 0 || Q::read(meters[0]["at_q"]) != Q())
        meters.getArray()->insert(0,
                                  object({{"at_q", Q().write()},
                                          {"meter", object({{"numerator", 4},
                                                            {"denominator", 4},
                                                            {"groups", var(juce::Array<var>{4})},
                                                            {"unit_semantics", "whole_note_fraction"}})}}));
    auto score =
        object({{"schema_version", "0.1.0"},
                {"project_id", "project.import." + juce::Uuid().toString()},
                {"revision", 0},
                {"status", "candidate"},
                {"seed", "import"},
                {"engine_version", "signature.import.1"},
                {"duration_q", Q(ticks, ppq).write()},
                {"tempo_events", tempos},
                {"meter_events", meters},
                {"parts",
                 var(juce::Array<var>{object({{"id", "part.import"},
                                              {"name", file.getFileNameWithoutExtension().substring(0, 160)},
                                              {"instrument_profile", "import.neutral"},
                                              {"notes", notes},
                                              {"controllers", controllers}})})}});
    validateScore(score);
    return object({{"score", score},
                   {"source", object({{"name", file.getFileName()},
                                      {"sha256", juce::SHA256(bytes).toHexString()},
                                      {"bytes_base64", bytes.toBase64Encoding()},
                                      {"channel", channel + 1}})}});
}
} // namespace signature
