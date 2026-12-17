#include <cmath>
#include <limits>
#include <regex>
#include <signature/Engine.h>
#include <sstream>
#if JUCE_WINDOWS
#define NOMINMAX
#include <windows.h>
#endif

namespace signature
{
void require(bool v, const String &code, const String &message)
{
    if (!v)
        throw Error(code, message);
}
var object(std::initializer_list<std::pair<const char *, var>> fields)
{
    auto *o = new juce::DynamicObject;
    for (auto &[key, value] : fields)
        o->setProperty(key, value);
    return var(o);
}
var array()
{
    return var(juce::Array<var>{});
}
String json(const var &v)
{
    return juce::JSON::toString(v, true);
}
var parseJson(const String &s)
{
    require(s.getNumBytesAsUTF8() <= 64 * 1024 * 1024, "E_LIMIT", "JSON exceeds 64 MiB");
    int depth = 0;
    bool quoted = false, escaped = false;
    for (auto c : s)
    {
        if (quoted)
        {
            if (escaped)
                escaped = false;
            else if (c == '\\')
                escaped = true;
            else if (c == '"')
                quoted = false;
        }
        else if (c == '"')
            quoted = true;
        else if (c == '{' || c == '[')
        {
            require(++depth <= 64, "E_LIMIT", "JSON nesting exceeds 64 levels");
        }
        else if (c == '}' || c == ']')
            --depth;
    }
    var result;
    auto status = juce::JSON::parse(s, result);
    require(status.wasOk(), "E_JSON", status.getErrorMessage());
    return result;
}
String digest(const var &v)
{
    auto s = json(v);
    return juce::SHA256(s.toRawUTF8(), s.getNumBytesAsUTF8()).toHexString();
}
var field(const var &v, const char *k)
{
    require(v.isObject() && v.hasProperty(k), "E_CONTRACT", String("Missing field: ") + k);
    return v[k];
}
String text(const var &v, const char *k)
{
    auto x = field(v, k);
    require(x.isString(), "E_CONTRACT", String(k) + " must be text");
    return x.toString();
}
int integer(const var &v, const char *k)
{
    auto x = field(v, k);
    require(x.isInt() || x.isInt64(), "E_CONTRACT", String(k) + " must be an integer");
    auto n = static_cast<juce::int64>(x);
    require(n >= INT_MIN && n <= INT_MAX, "E_LIMIT", "Integer outside supported range");
    return int(n);
}
const juce::Array<var> &items(const var &v)
{
    require(v.isArray(), "E_CONTRACT", "Expected array");
    return *v.getArray();
}
static void keys(const var &v, std::initializer_list<const char *> allowed)
{
    require(v.isObject(), "E_CONTRACT", "Expected object");
    for (auto &p : v.getDynamicObject()->getProperties())
    {
        bool found = false;
        for (auto k : allowed)
            found |= p.name.toString() == k;
        require(found, "E_CONTRACT", "Unsupported field: " + p.name.toString());
    }
}
Q::Q(int64_t a, int64_t b)
{
    require(b > 0 && a != INT64_MIN, "E_RATIONAL", "Invalid rational");
    auto g = std::gcd(a, b);
    n = a / g;
    d = b / g;
    require(n >= -1000000000LL && n <= 1000000000LL && d <= 1000000000LL, "E_LIMIT",
            "Rational complexity exceeds 10^9 safety bound");
}
Q Q::read(const var &v)
{
    keys(v, {"n", "d"});
    auto ns = text(v, "n"), ds = text(v, "d");
    // Validation and playback preparation can visit millions of rational fields.
    static const std::regex numerator("-?(0|[1-9][0-9]{0,9})"), denominator("[1-9][0-9]{0,9}");
    require(std::regex_match(ns.toStdString(), numerator) && std::regex_match(ds.toStdString(), denominator),
            "E_RATIONAL", "Noncanonical rational encoding");
    Q q(ns.getLargeIntValue(), ds.getLargeIntValue());
    require(String(q.n) == ns && String(q.d) == ds, "E_RATIONAL",
            "Rational must be reduced, with zero encoded as 0/1");
    return q;
}
Q Q::decimal(const String &s)
{
    static const std::regex decimalPattern("[0-9]{1,6}(\\.[0-9]{1,6})?");
    require(std::regex_match(s.toStdString(), decimalPattern), "E_TEMPO",
            "Expected bounded positive decimal");
    auto i = s.indexOfChar('.');
    return i < 0 ? Q(s.getLargeIntValue())
                 : Q(s.removeCharacters(".").getLargeIntValue(), int64_t(std::pow(10, s.length() - i - 1)));
}
var Q::write() const
{
    return object({{"n", String(n)}, {"d", String(d)}});
}
Q Q::operator+(Q b) const
{
    auto g = std::gcd(d, b.d);
    return Q(n * (b.d / g) + b.n * (d / g), d * (b.d / g));
}
Q Q::operator-(Q b) const
{
    return *this + Q(-b.n, b.d);
}
Q Q::operator*(Q b) const
{
    auto g1 = std::gcd(n, b.d), g2 = std::gcd(b.n, d);
    return Q((n / g1) * (b.n / g2), (d / g2) * (b.d / g1));
}
Q Q::operator/(Q b) const
{
    require(b.n != 0, "E_RATIONAL", "Division by zero");
    return *this * Q(b.n < 0 ? -b.d : b.d, std::abs(b.n));
}
static bool idValid(const String &id)
{
    static const std::regex identifier("[A-Za-z][A-Za-z0-9_.-]{0,127}");
    return std::regex_match(id.toStdString(), identifier);
}
static Q at(const var &v)
{
    return Q::read(field(v, "at_q"));
}
static Q dur(const var &v)
{
    return Q::read(field(v, "duration_q"));
}
static void byteRange(int n, int low = 0)
{
    require(n >= low && n <= 127, "E_MIDI_RANGE", "MIDI value outside range");
}
void validateScore(const var &s)
{
    keys(s, {"schema_version", "project_id", "revision", "status", "seed", "engine_version", "duration_q",
             "tempo_events", "meter_events", "parts"});
    require(text(s, "schema_version") == "0.1.0", "E_VERSION", "Unsupported score version");
    require(idValid(text(s, "project_id")), "E_ID", "Invalid project ID");
    require(integer(s, "revision") >= 0, "E_REVISION", "Negative revision");
    auto state = text(s, "status");
    require(state == "accepted" || state == "candidate" || state == "authored_fixture", "E_CONTRACT",
            "Invalid score status");
    text(s, "seed");
    text(s, "engine_version");
    auto end = dur(s);
    require(Q() < end, "E_DURATION", "Song end must be positive");
    auto &tempos = items(field(s, "tempo_events"));
    auto &meters = items(field(s, "meter_events"));
    require(!tempos.isEmpty() && !meters.isEmpty() && tempos.size() <= 10000 && meters.size() <= 10000,
            "E_MAP", "Missing or oversized timing map");
    Q last(-1000000000);
    for (auto &t : tempos)
    {
        keys(t, {"at_q", "bpm", "beat_unit_q", "quarter_bpm", "shape"});
        auto p = at(t), b = Q::decimal(text(t, "bpm")), u = Q::read(field(t, "beat_unit_q"));
        require(last < p && p < end && Q() <= p, "E_MAP",
                "Tempo positions must be unique, ordered and inside song");
        require(Q() < b && Q() < u && b * u == Q::read(field(t, "quarter_bpm")), "E_TEMPO",
                "Inconsistent beat-unit normalization");
        require(text(t, "shape") == "step", "E_UNSUPPORTED", "Only step tempos implemented");
        last = p;
    }
    require(at(tempos[0]) == Q(), "E_MAP", "Tempo map must start at zero");
    last = Q(-1);
    for (auto &t : meters)
    {
        keys(t, {"at_q", "meter"});
        auto p = at(t);
        require(last < p && p < end && Q() <= p, "E_MAP", "Invalid meter position");
        last = p;
        auto m = field(t, "meter");
        keys(m, {"numerator", "denominator", "groups", "unit_semantics"});
        int n = integer(m, "numerator"), d = integer(m, "denominator");
        require(n > 0 && n <= 100000 && d > 0 && d <= 100000, "E_METER", "Invalid meter");
        int64_t sum = 0;
        auto &groups = items(field(m, "groups"));
        require(!groups.isEmpty() && groups.size() <= 100000, "E_METER", "Invalid grouping");
        for (auto g : groups)
        {
            require(g.isInt() && int(g) > 0, "E_METER", "Invalid group");
            sum += int(g);
        }
        require(sum == n, "E_METER", "Groups do not sum to numerator");
        require(text(m, "unit_semantics") == "whole_note_fraction", "E_UNSUPPORTED",
                "Explicit reference meters need an implemented reference definition");
    }
    require(at(meters[0]) == Q(), "E_MAP", "Meter map must start at zero");
    auto &parts = items(field(s, "parts"));
    require(parts.size() > 0 && parts.size() <= 128, "E_ROSTER", "Expected 1 to 128 independent parts");
    std::set<String> ids;
    size_t count = 0;
    for (auto &p : parts)
    {
        keys(p, {"id", "name", "instrument_profile", "notes", "controllers"});
        auto pid = text(p, "id");
        require(idValid(pid) && ids.insert(pid).second, "E_ID", "Invalid or duplicate part ID");
        require(text(p, "name").isNotEmpty() && text(p, "name").length() <= 160, "E_ROSTER",
                "Invalid part name");
        text(p, "instrument_profile");
        std::array<std::vector<std::pair<Q, Q>>, 128> pitches;
        for (auto &note : items(field(p, "notes")))
        {
            keys(note, {"id", "at_q", "duration_q", "midi_note", "spelling", "velocity", "origin"});
            auto nid = text(note, "id");
            require(idValid(nid) && ids.insert(nid).second, "E_ID", "Invalid or duplicate event ID");
            auto start = at(note), length = dur(note);
            require(Q() < length && start + length <= end, "E_DURATION",
                    "Invalid note length or tail beyond hard ending");
            auto pitch = integer(note, "midi_note");
            byteRange(pitch);
            byteRange(integer(note, "velocity"), 1);
            text(note, "spelling");
            auto origin = text(note, "origin");
            require(origin == "user_import" || origin == "local_generator" || origin == "ai_candidate" ||
                        origin == "authored_fixture",
                    "E_CONTRACT", "Invalid event origin");
            pitches[size_t(pitch)].push_back({start, start + length});
            count++;
        }
        for (auto &intervals : pitches)
        {
            std::sort(intervals.begin(), intervals.end(), [](auto &a, auto &b) { return a.first < b.first; });
            for (size_t i = 1; i < intervals.size(); ++i)
                require(intervals[i - 1].second <= intervals[i].first, "E_OVERLAP",
                        "Unsafe same-pitch overlap in " + pid);
        }
        for (auto &c : items(field(p, "controllers")))
        {
            keys(c, {"id", "at_q", "controller", "value"});
            auto cid = text(c, "id");
            require(idValid(cid) && ids.insert(cid).second, "E_ID", "Invalid or duplicate controller ID");
            require(at(c) <= end, "E_DURATION", "Controller past song end");
            byteRange(integer(c, "controller"));
            byteRange(integer(c, "value"));
            count++;
        }
        require(count <= 2000000, "E_LIMIT", "Score exceeds two million events");
    }
}

static var meter(int n, int d, var groups)
{
    return object({{"numerator", n},
                   {"denominator", d},
                   {"groups", groups},
                   {"unit_semantics", "whole_note_fraction"}});
}
static var tempo(Q pos, Q bpm, Q unit)
{
    return object({{"at_q", pos.write()},
                   {"bpm", String(bpm.value(), 6).trimCharactersAtEnd("0").trimCharactersAtEnd(".")},
                   {"beat_unit_q", unit.write()},
                   {"quarter_bpm", (bpm * unit).write()},
                   {"shape", "step"}});
}
static juce::StringArray split(const String &s, const String &separators)
{
    auto v = juce::StringArray::fromTokens(s, separators, "");
    v.trim();
    v.removeEmptyStrings();
    return v;
}
static int directiveInteger(const String &s)
{
    require(std::regex_match(s.toStdString(), std::regex("[0-9]{1,6}")), "E_LIMIT",
            "Directive integer exceeds six digits");
    return int(s.getLargeIntValue());
}
static var profile(const String &name)
{
    auto n = name.trim().toLowerCase();
    String role;
    // An explicit '(profile)' suffix permits distinct layers without inventing
    // an acoustic instrument model from its name.
    if (n.endsWithChar(')') && n.contains(" ("))
        n = n.fromLastOccurrenceOf(" (", false, false).dropLastCharacters(1).trim();
    if (n == "sub bass" || n == "sub" || n == "808" || n == "808 bass") role = "sub";
    else if (n == "reese bass" || n == "reese") role = "reese";
    else if (n == "acid bass" || n == "acid") role = "acid";
    else if (n == "pluck" || n == "synth pluck" || n == "plucked synth") role = "pluck";
    else if (n == "synth keys" || n == "keys" || n == "electric piano" || n == "fm keys") role = "keys";
    else if (n == "chord stab" || n == "stabs" || n == "synth stabs") role = "stab";
    else if (n == "drone" || n == "synth drone") role = "drone";
    else if (n == "texture" || n == "atmosphere" || n == "granular texture") role = "texture";
    else if (n == "clap" || n == "handclap") role = "clap";
    else if (n == "open hat" || n == "open hi-hat") role = "openhat";
    else if (n == "shaker") role = "shaker";
    else if (n == "rim" || n == "rimshot") role = "rim";
    else if (n == "tom" || n == "toms" || n == "electronic toms") role = "tom";
    else if (n == "percussion" || n == "electronic percussion") role = "perc";
    else if (n == "kick" || n == "drum machine kick")
        role = "kick";
    else if (n == "snare")
        role = "snare";
    else if (n == "hi-hat" || n == "hats" || n == "closed hat")
        role = "hats";
    else if (n == "synth bass" || n == "bass")
        role = "bass";
    else if (n == "pad" || n == "low pad" || n == "high pad" || n == "synth pad" || n == "analog pad" || n == "ambient pad" || n == "string synth")
        role = "pad";
    else if (n == "piano")
        role = "piano";
    else if (n == "arpeggiator" || n == "arp")
        role = "arp";
    else if (n == "lead" || n == "synth lead" || n == "supersaw lead" || n == "mono lead")
        role = "lead";
    require(role.isNotEmpty(), "E_INSTRUMENT",
            "Unsupported local profile: " + name +
                ". Use an electronic role: Kick, Snare, Hats, Clap, Open Hat, Shaker, Rim, Toms, Percussion, Bass, Sub Bass, Reese Bass, Acid Bass, Pad, Piano, Synth Keys, Pluck, Chord Stab, Arp, Lead, Drone, Texture. Custom names can use Name (role).");
    return object({{"name", name}, {"role", role}, {"instrument_profile", "local." + role + "@1"}});
}
static std::vector<int> chordDegrees(const String &cycle, const String &label)
{
    require(cycle.length() <= 256, "E_STUDIO", label + " exceeds 256 characters");
    const auto tokens = split(cycle, ", ");
    require(tokens.size() > 0 && tokens.size() <= 16, "E_STUDIO",
            label + " needs 1-16 degrees, for example I, VI, IV, V");
    static const auto roman = split("I II III IV V VI VII", " ");
    std::vector<int> degrees;
    for (const auto &token : tokens)
    {
        auto degree = roman.indexOf(token.toUpperCase());
        require(degree >= 0, "E_STUDIO", label + " contains an unsupported degree: " + token +
                                         ". Use I through VII. Chord quality follows the key and mode.");
        degrees.push_back(degree);
    }
    return degrees;
}

static var readStudioSettings(const var &input, int sectionCount)
{
    auto source = input.isVoid() ? object({}) : input;
    keys(source, {"progression", "chords", "melody", "bass", "drums", "sound", "effects", "custom_progression",
                  "contour", "register", "fills", "brightness", "decay", "mix", "swing", "section_progressions"});
    var result = object({});
    auto choice = [&](const char *name, const char *fallback, const String &allowed)
    {
        auto value = source.hasProperty(name) ? text(source, name) : String(fallback);
        require(split(allowed, "|").contains(value), "E_STUDIO", "Unsupported " + String(name) + ": " + value);
        result.getDynamicObject()->setProperty(name, value);
    };
    choice("progression", "auto", "auto|rise|resolve|wistful|modal|custom");
    choice("chords", "develop", "develop|triads|sevenths|ninths");
    choice("melody", "balanced", "sparse|balanced|busy");
    choice("bass", "grouped", "grouped|sustained|pulse|syncopated");
    choice("drums", "grouped", "grouped|house|breakbeat|halftime");
    choice("sound", "warm", "warm|bright|soft|random");
    choice("effects", "dry", "dry|space|grit|lofi");
    choice("contour", "motif", "motif|ascending|descending|arch");
    choice("register", "normal", "low|normal|high");
    choice("fills", "off", "off|subtle|busy");
    auto range = [&](const char *name, int fallback, int minimum, int maximum)
    {
        int value = source.hasProperty(name) ? integer(source, name) : fallback;
        require(value >= minimum && value <= maximum, "E_STUDIO", String(name) + " is outside its supported range");
        result.getDynamicObject()->setProperty(name, value);
    };
    range("brightness", 50, 0, 100); range("decay", 100, 25, 200); range("mix", 100, 0, 100);
    range("swing", 50, 50, 75);
    auto custom = source.hasProperty("custom_progression") ? text(source, "custom_progression") : String("I, VI, IV, V");
    require(custom.length() <= 256, "E_STUDIO", "Custom progression exceeds 256 characters");
    result.getDynamicObject()->setProperty("custom_progression", custom);
    if (text(result, "progression") == "custom")
        chordDegrees(custom, "Custom progression");

    auto overrides = source.getProperty("section_progressions", object({}));
    require(overrides.getDynamicObject() != nullptr, "E_STUDIO", "Section progressions must be keyed by section ID");
    for (const auto &entry : overrides.getDynamicObject()->getProperties())
    {
        const auto id = entry.name.toString();
        // The compiler assigns positional IDs even when two sections have the same name.
        const int index = id.length() <= 11 ? id.substring(8).getIntValue() : 0;
        require(index > 0 && index <= sectionCount && id == "section." + String(index), "E_STUDIO",
                "Unknown section progression: " + id + ". Remove the override or update Structure.");
        require(entry.value.isString(), "E_STUDIO", "Enter a chord progression for " + id);
        chordDegrees(entry.value.toString(), "Progression for " + id);
    }
    result.getDynamicObject()->setProperty("section_progressions", overrides.clone());
    return result;
}

var studioSettings(const var &input)
{
    return readStudioSettings(input, 128);
}
var compile(const var &prompts)
{
    keys(prompts, {"structure", "style", "include", "key", "exclude", "seed", "studio"});
    auto structure = text(prompts, "structure"), style = text(prompts, "style"),
         exclude = text(prompts, "exclude");
    // Preserve the original three-field project format when Include is absent.
    auto include = prompts.hasProperty("include") ? text(prompts, "include") : style;
    auto direction = prompts.hasProperty("include") ? style : String();
    require(structure.length() + direction.length() + include.length() + exclude.length() <= 65536, "E_LIMIT",
            "Prompt exceeds 64K characters");
    var sections = array(), tempos = array(), meters = array(), roster = array();
    Q position;
    var currentMeter = meter(4, 4, var(juce::Array<var>{4})), globalMeterDefinition = currentMeter;
    Q bpm(120), unit(1), globalBpm(120), globalUnit(1);
    bool tempoSet = false, meterSet = false;
    bool globalTempo = false, globalMeter = false, hasSection = false;
    int pendingBars = 0;
    String pendingName;
    std::vector<var> sequence;
    int sequenceRepeat = 0;
    auto flush = [&]
    {
        if (pendingBars == 0)
            return;
        require(sections.size() < 128, "E_LIMIT", "Maximum 128 sections");
        if (!sequence.empty())
            require(int(sequence.size()) * sequenceRepeat == pendingBars, "E_METER",
                    "Meter sequence count must equal section bar count");
        auto begin = position;
        var bars = array();
        for (int i = 0; i < pendingBars; ++i)
        {
            auto m = sequence.empty() ? currentMeter : sequence[size_t(i) % sequence.size()];
            meters.append(object({{"at_q", position.write()}, {"meter", m}}));
            auto length = Q(4) * Q(integer(m, "numerator"), integer(m, "denominator"));
            bars.append(object({{"at_q", position.write()}, {"duration_q", length.write()}, {"meter", m}}));
            position = position + length;
        }
        sections.append(object({{"id", "section." + String(sections.size() + 1)},
                                {"name", pendingName},
                                {"at_q", begin.write()},
                                {"duration_q", (position - begin).write()},
                                {"bars", bars}}));
        require(meters.size() <= 10000, "E_LIMIT", "Maximum 10000 measures");
        pendingBars = 0;
        sequence.clear();
    };
    // Parse all non-whitespace text: unrecognized prose is an error, never silently discarded.
    auto input = structure.toStdString();
    std::regex directive(R"(\[([^\]]+)\])");
    size_t consumed = 0;
    for (std::sregex_iterator it(input.begin(), input.end(), directive), end; it != end; ++it)
    {
        auto match = *it;
        require(String(input.substr(consumed, size_t(match.position()) - consumed)).trim().isEmpty(),
                "E_PROMPT", "Unsupported Structure prose before character " + String(int(match.position())));
        consumed = size_t(match.position() + match.length());
        auto value = String(match[1].str()).trim();
        auto raw = value.toStdString();
        std::smatch m;
        if (value == "Global")
        {
            require(!hasSection, "E_PROMPT", "Global must precede sections");
        }
        else if (std::regex_match(raw, m, std::regex(R"(Section\s*:\s*([^;]+);\s*bars\s*=\s*([0-9]+))")))
        {
            flush();
            pendingName = String(m[1].str()).trim();
            pendingBars = directiveInteger(String(m[2].str()));
            require(pendingBars > 0 && pendingBars <= 10000, "E_LIMIT", "Section needs 1 to 10000 bars");
            hasSection = true;
            tempoSet = false;
            meterSet = false;
            currentMeter = globalMeterDefinition;
            bpm = globalBpm;
            unit = globalUnit;
            if (tempos.size() == 0 || Q::read(tempos[tempos.size() - 1]["quarter_bpm"]) != bpm * unit)
                tempos.append(tempo(position, bpm, unit));
        }
        else if (
            std::regex_match(
                raw, m,
                std::regex(
                    R"(Tempo\s*:\s*([0-9.]+)\s*BPM\s*;\s*beat\s*=\s*(quarter|eighth|half|dotted-quarter))")))
        {
            require(!(hasSection ? tempoSet : globalTempo), "E_CONFLICT",
                    "Repeated tempo declaration in same scope");
            bpm = Q::decimal(String(m[1].str()));
            auto beat = m[2].str();
            unit = beat == "eighth"           ? Q(1, 2)
                   : beat == "half"           ? Q(2)
                   : beat == "dotted-quarter" ? Q(3, 2)
                                              : Q(1);
            require(Q() < bpm && bpm * unit <= Q(1000), "E_TEMPO",
                    "Quarter BPM must be greater than zero and at most 1000");
            if (tempos.size() > 0 && at(tempos[tempos.size() - 1]) == position)
                tempos.getArray()->removeLast();
            tempos.append(tempo(position, bpm, unit));
            if (hasSection)
                tempoSet = true;
            else
            {
                globalTempo = true;
                globalBpm = bpm;
                globalUnit = unit;
            }
        }
        else if (std::regex_match(
                     raw, m, std::regex(R"(Meter\s*:\s*([0-9]+)/([0-9]+)\s*;\s*groups\s*=\s*([0-9+ ]+))")))
        {
            require(!(hasSection ? meterSet : globalMeter), "E_CONFLICT",
                    "Repeated meter declaration in same scope");
            int n = directiveInteger(String(m[1].str())), d = directiveInteger(String(m[2].str())), sum = 0;
            var groups = array();
            for (auto g : split(String(m[3].str()), "+"))
            {
                int k = directiveInteger(g);
                require(k > 0, "E_METER", "Groups must be positive");
                sum += k;
                groups.append(k);
            }
            require(n > 0 && n <= 255 && d > 0 && d <= 128 && (d & (d - 1)) == 0 && sum == n, "E_METER",
                    "Local grammar requires representable meter and groups summing to numerator");
            currentMeter = meter(n, d, groups);
            if (hasSection)
                meterSet = true;
            else
            {
                globalMeter = true;
                globalMeterDefinition = currentMeter;
            }
        }
        else if (std::regex_match(raw, m,
                                  std::regex(R"(Meter sequence\s*:\s*([0-9/, ]+);\s*repeat\s*=\s*([0-9]+))")))
        {
            require(hasSection && !meterSet, "E_CONFLICT",
                    "Meter sequence needs a section with no other meter declaration");
            sequenceRepeat = directiveInteger(String(m[2].str()));
            require(sequenceRepeat > 0 && sequenceRepeat <= 10000, "E_LIMIT", "Invalid repeat");
            for (auto sig : split(String(m[1].str()), ","))
            {
                auto pair = split(sig, "/");
                require(pair.size() == 2, "E_METER", "Invalid signature");
                int n = directiveInteger(pair[0]), d = directiveInteger(pair[1]);
                require(n > 0 && n <= 255 && d > 0 && d <= 128 && (d & (d - 1)) == 0, "E_METER",
                        "Unsupported signature");
                sequence.push_back(meter(n, d, var(juce::Array<var>{n})));
            }
            meterSet = true;
        }
        else
            throw Error("E_PROMPT", "Unsupported directive at character " + String(int(match.position())) +
                                        ": [" + value + "]");
    }
    require(String(input.substr(consumed)).trim().isEmpty(), "E_PROMPT",
            "Unsupported Structure text or unmatched bracket");
    flush();
    require(sections.size() > 0, "E_PROMPT", "Add [Section: Name; bars=8]");
    if (tempos.size() == 0 || !(at(tempos[0]) == Q()))
        tempos.getArray()->insert(0, tempo(Q(), Q(120), Q(1)));
    // Include has a strict local grammar; Style remains descriptive project metadata.
    auto clauses = split(include, ";\n");
    String names;
    String key = prompts.hasProperty("key") ? text(prompts, "key").trim() : String("C major");
    require(key.length() <= 64, "E_KEY", "Key declaration is too long");
    bool gotKey = prompts.hasProperty("key");
    for (auto line : clauses)
    {
        if (line.startsWithIgnoreCase("Instruments:"))
        {
            require(names.isEmpty(), "E_CONFLICT", "Duplicate instrument roster");
            names = line.fromFirstOccurrenceOf(":", false, false).trim();
        }
        else if (line.startsWithIgnoreCase("Key:"))
        {
            require(!gotKey, "E_CONFLICT", "Key declared twice; use the Key control and remove Key: from Include");
            key = line.fromFirstOccurrenceOf(":", false, false).trim();
            gotKey = true;
        }
        else if (line.containsChar(':'))
            throw Error("E_PROMPT", "Unsupported Include clause: " + line +
                        ". Enter instrument names, such as Piano, Pad, Bass. Set key in the Key field.");
        else
            names += (names.isEmpty() ? String() : String(",")) + line;
    }
    require(names.isNotEmpty(), "E_ROSTER", "Enter instruments in Include, for example Piano, Pad, Bass");
    std::set<String> seen;
    auto excluded = split(exclude.replace("No ", "").replace("no ", ""), ",;\n");
    for (auto x : excluded)
        profile(x); // Unknown exclusions must be diagnosed too.
    for (auto name : split(names, ","))
    {
        require(seen.insert(name.toLowerCase()).second, "E_ROSTER",
                "Duplicate part name; use supported distinct profiles");
        auto p = profile(name);
        for (auto x : excluded)
            require(text(profile(x), "role") != text(p, "role"), "E_CONFLICT",
                    "Requested and excluded instrument: " + name);
        auto safeId = name.toLowerCase()
                          .retainCharacters("abcdefghijklmnopqrstuvwxyz0123456789 ._-")
                          .replaceCharacter(' ', '.')
                          .replaceCharacter('-', '.');
        require(safeId.length() <= 120, "E_ID", "Part name too long for stable identity");
        p.getDynamicObject()->setProperty("id", "part." + safeId);
        roster.append(p);
    }
    require(roster.size() > 0 && roster.size() <= 128, "E_ROSTER", "Invalid roster size");
    std::smatch km;
    auto ks = key.toStdString();
    require(std::regex_match(
                ks, km, std::regex(R"(([A-G])([#b]?)\s+(major|minor|dorian|mixolydian))", std::regex::icase)),
            "E_KEY", "Supported modes: major, minor, dorian, mixolydian");
    String root = String(km[1].str()).toUpperCase();
    int pitch = String("C D EF G A B").indexOf(root);
    auto acc = km[2].str();
    pitch = (pitch + (acc == "#" ? 1 : acc == "b" ? -1 : 0) + 12) % 12;
    return object({{"schema_version", "signature.local-plan.1"},
                   {"duration_q", position.write()},
                   {"sections", sections},
                   {"tempo_events", tempos},
                   {"meter_events", meters},
                   {"parts", roster},
                   {"root", pitch},
                   {"mode", String(km[3].str()).toLowerCase()},
                   {"key", key},
                   {"studio", readStudioSettings(prompts.getProperty("studio", var()), sections.size())},
                   {"style_direction", direction},
                   {"style_applied", false},
                   {"defaults", "Omitted tempo: 120 quarter BPM; omitted meter: 4/4; omitted key: C major. "
                                "Generic electronic profiles, no acoustic authenticity claim. "
                                "Style is saved as creative direction; genre prose is not interpreted."},
                   {"prompts", prompts}});
}

// Specified FNV-1a / xorshift32 streams, independent of library RNG implementations.
struct Rng
{
    uint32_t state;
    explicit Rng(String key) : state(2166136261u)
    {
        for (auto c : key.toStdString())
        {
            state ^= uint8_t(c);
            state *= 16777619u;
        }
        if (!state)
            state = 1;
    }
    uint32_t next()
    {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return state;
    }
    int pick(int n)
    {
        return int(next() % uint32_t(n));
    }
};

// Stretch the first eighth and compress the second within each complete quarter.
// The same monotone transform on both endpoints keeps repeated pitches disjoint.
// Position is bar-relative so an odd meter never shifts the following downbeat.
static Q swungPosition(Q position, Q barLength, Q strength)
{
    const Q quarter(position.n / position.d);
    if (barLength < quarter + Q(1))
        return position;
    const Q phase = position - quarter;
    return position + strength * std::min(phase, Q(1) - phase);
}

var generate(const var &plan, const String &seed)
{
    var parts = array();
    const auto &sections = items(field(plan, "sections"));
    const auto studio = readStudioSettings(plan.getProperty("studio", var()), sections.size());
    const Q swing(integer(studio, "swing") - 50, 50);
    // Resolve the shared harmony once, independently of part order and rhythmic streams.
    const std::array<std::array<int, 4>, 4> progressions{{
        {{0, 5, 3, 4}}, {{0, 3, 5, 4}}, {{0, 4, 5, 3}}, {{0, 6, 3, 4}}}};
    const auto progressionName = text(studio, "progression");
    const bool custom = progressionName == "custom";
    const int progressionIndex = progressionName == "rise" ? 0 : progressionName == "resolve" ? 1
        : progressionName == "wistful" ? 2 : progressionName == "modal" ? 3 : Rng(seed + "/harmony/v2").pick(4);
    const auto &preset = progressions[size_t(progressionIndex)];
    const auto progression = custom ? chordDegrees(text(studio, "custom_progression"), "Custom progression")
                                    : std::vector<int>(preset.begin(), preset.end());
    std::map<String, std::vector<int>> sectionCycles;
    for (const auto &entry : studio["section_progressions"].getDynamicObject()->getProperties())
        sectionCycles.emplace(entry.name.toString(), chordDegrees(entry.value.toString(), entry.name.toString()));
    auto mode = text(plan, "mode");
    std::array<int, 7> scale = mode == "minor"        ? std::array<int, 7>{0, 2, 3, 5, 7, 8, 10}
                               : mode == "dorian"     ? std::array<int, 7>{0, 2, 3, 5, 7, 9, 10}
                               : mode == "mixolydian" ? std::array<int, 7>{0, 2, 4, 5, 7, 9, 10}
                                                      : std::array<int, 7>{0, 2, 4, 5, 7, 9, 11};
    int root = integer(plan, "root"), totalNotes = 0;
    auto degreePitch = [&](int degree, int octave)
    { return octave * 12 + root + scale[size_t(degree % 7)] + 12 * (degree / 7); };
    auto voiceChord = [&](int degree, int voices, const std::vector<int> &previous)
    {
        std::vector<int> chord;
        int bestCost = 100000;
        for (int inversion = 0; inversion < voices; ++inversion)
        {
            std::vector<int> candidate;
            for (int v = 0; v < voices; ++v)
                candidate.push_back(degreePitch(degree + v * 2, 4) + (v < inversion ? 12 : 0));
            std::sort(candidate.begin(), candidate.end());
            for (int shift : {-12, 0})
            {
                auto trial = candidate;
                int cost = 0;
                for (size_t v = 0; v < trial.size(); ++v)
                {
                    trial[v] += shift;
                    const int target = previous.empty() ? 52 + int(v) * 4 : previous[std::min(v, previous.size() - 1)];
                    cost += std::abs(trial[v] - target);
                }
                if (trial.front() >= 45 && trial.back() <= 88 && cost < bestCost)
                {
                    chord = trial;
                    bestCost = cost;
                }
            }
        }
        return chord;
    };
    for (auto &p : items(field(plan, "parts")))
    {
        var notes = array();
        auto pid = text(p, "id"), role = text(p, "role");
        const bool applySwing = swing.n != 0 && role != "pad" && role != "drone" && role != "texture" &&
                                role != "piano" && role != "keys";
        int index = 0;
        std::vector<int> previous;
        for (auto &section : sections)
        {
            auto name = text(section, "name").toLowerCase();
            bool chorus = name.contains("chorus"), bridge = name.contains("bridge"),
                 intro = name.contains("intro"), outro = name.contains("outro");
            const auto sectionId = text(section, "id");
            Rng rng(seed + "/" + pid + "/" + sectionId);
            const auto cycle = sectionCycles.find(sectionId);
            const bool overridden = cycle != sectionCycles.end();
            auto sectionPrevious = previous;
            Rng motif(seed + "/motif/" + pid);
            std::array<int, 8> motifDegrees{};
            for (auto &d : motifDegrees)
                d = motif.pick(7);
            int barIndex = 0;
            auto &bars = items(field(section, "bars"));
            for (auto &bar : bars)
            {
                auto start = at(bar), length = dur(bar);
                const int cycleStep = custom ? barIndex : barIndex / (intro ? 2 : 1) + (bridge ? 2 : 0);
                const int globalDegree = !custom && outro && barIndex == bars.size() - 1
                    ? 0 : progression[size_t(cycleStep) % progression.size()];
                const int degree = overridden ? cycle->second[size_t(barIndex) % cycle->second.size()] : globalDegree;
                auto fill = text(studio, "fills");
                bool fillBar = fill != "off" && !intro && (barIndex % 4 == 3 || barIndex == bars.size() - 1)
                    && (role == "snare" || role == "clap" || role == "hats" || role == "tom");
                bool writingFill = false;
                auto add = [&](Q offset, Q duration, int pitch, int velocity)
                {
                    if (offset < Q() || offset >= length || (fillBar && !writingFill && offset >= length * Q(3, 4)))
                        return;
                    if (role == "bass" || role == "sub" || role == "reese" || role == "acid")
                        pitch += text(studio, "register") == "low" ? -12 : text(studio, "register") == "high" ? 12 : 0;
                    require(
                        ++totalNotes <= 50000, "E_LIMIT",
                        "This preview build limits generation to 50,000 notes; reduce bars or ensemble size");
                    duration = std::min(duration, length - offset);
                    if (fillBar && !writingFill) duration = std::min(duration, length * Q(3, 4) - offset);
                    if (applySwing)
                    {
                        const Q end = swungPosition(offset + duration, length, swing);
                        offset = swungPosition(offset, length, swing);
                        duration = end - offset;
                    }
                    pitch = std::clamp(pitch, 0, 127);
                    notes.append(object({{"id", pid + ".n" + String(index++)},
                                         {"at_q", (start + offset).write()},
                                         {"duration_q", duration.write()},
                                         {"midi_note", pitch},
                                         {"spelling", String(pitch)},
                                         {"velocity", std::clamp(velocity, 1, 127)},
                                         {"origin", "local_generator"}}));
                };
                // A short bar can place the optional ghost on top of the main
                // backbeat. Preserve the backbeat and omit only the conflicting hit.
                auto ghostHit = [&](Q lastBeat, int pitch, int velocity)
                {
                    const Q ghost = length - Q(1, 4), gate(1, 8);
                    if (lastBeat + gate <= ghost || ghost + gate <= lastBeat)
                        add(ghost, gate, pitch, velocity);
                };
                auto bassPattern = text(studio, "bass"), drumPattern = text(studio, "drums");
                const bool bassRole = role == "bass" || role == "sub" || role == "reese" || role == "acid";
                if (bassRole && bassPattern != "grouped")
                {
                    int octave = role == "reese" ? 3 : 2;
                    if (bassPattern == "sustained") add(Q(), length, degreePitch(degree, octave), 82);
                    else
                    {
                        Q step = bassPattern == "pulse" ? Q(1, 2) : Q(1, 4);
                        int k = 0;
                        for (Q o; o < length; o = o + step, ++k)
                        {
                            if (bassPattern == "syncopated" && k % 8 != 0 && k % 8 != 3 && k % 8 != 6) continue;
                            int d = degree + (k % 8 == 6 ? 4 : 0);
                            add(o, step * Q(3, 4), degreePitch(d, octave), k % 4 == 0 ? 92 : 74);
                        }
                    }
                }
                else if ((role == "kick" || role == "snare" || role == "clap" || role == "hats") && drumPattern != "grouped")
                {
                    if (role == "kick")
                    {
                        Q step = drumPattern == "house" ? Q(1) : Q(1, 2);
                        int k = 0;
                        for (Q o; o < length; o = o + step, ++k)
                            if (drumPattern == "house" || (drumPattern == "halftime" ? k % 8 == 0 || k % 8 == 7 : k % 8 == 0 || k % 8 == 3 || k % 8 == 5))
                                add(o, Q(1, 8), 36, k == 0 ? 105 : 88);
                    }
                    else if (role == "hats")
                    {
                        Q step = chorus && drumPattern == "halftime" ? Q(1, 4) : Q(1, 2);
                        int k = 0;
                        for (Q o; o < length; o = o + step, ++k)
                            if (!bridge || k % 2 == 0) add(o, Q(1, 8), 42, (k % 2 ? 52 : 68) + rng.pick(10));
                    }
                    else if (!intro)
                    {
                        Q first = drumPattern == "halftime" ? length * Q(1, 2) : Q(1);
                        Q step = drumPattern == "halftime" ? length : Q(2);
                        const int pitch = role == "clap" ? 39 : 38;
                        Q lastBeat;
                        for (Q o = first; o < length; o = o + step)
                        {
                            add(o, Q(1, 8), pitch, chorus ? 100 : 82);
                            lastBeat = o;
                        }
                        if (chorus && barIndex % 4 == 3 && Q(1) < length)
                            ghostHit(lastBeat, pitch, 56);
                    }
                }
                else if (role == "sub" || role == "reese" || role == "drone")
                {
                    // Sustained low foundations and a stable tonic drone.
                    add(Q(), length, degreePitch(role == "drone" ? 0 : degree,
                        role == "sub" ? 2 : 3), role == "drone" ? 48 : 78);
                    if (role == "drone") add(Q(), length, degreePitch(4, 3), 40);
                }
                else if (role == "texture")
                {
                    // Sparse high notes describe a MIDI texture; the DAW supplies its timbre.
                    add(length * Q(1, 4), length * Q(3, 4), degreePitch(degree, 6), 38);
                    if (chorus) add(length * Q(1, 2), length * Q(1, 2), degreePitch(degree + 4, 6), 45);
                }
                else if (role == "pad" || role == "piano" || role == "keys" || role == "stab" || role == "pluck")
                {
                    // Diatonic sevenths, with ninths in full sections; invert to reduce voice movement.
                    auto complexity = text(studio, "chords");
                    const int voices = complexity == "triads" ? 3 : complexity == "sevenths" ? 4
                        : complexity == "ninths" ? 5 : intro || outro ? 3 : chorus ? 5 : 4;
                    // Continue the global voice-leading path independently. A local override
                    // must never change the next section's first inversion or any later notes.
                    previous = voiceChord(globalDegree, voices, previous);
                    if (overridden)
                        sectionPrevious = voiceChord(degree, voices, sectionPrevious);
                    const auto &chord = overridden ? sectionPrevious : previous;
                    int registerShift = text(p, "name").startsWithIgnoreCase("High") ? 12
                        : text(p, "name").startsWithIgnoreCase("Low") ? -12 : 0;
                    auto hit = [&](Q offset, Q gate, bool broken)
                    {
                        for (size_t v = 0; v < chord.size(); ++v)
                            add(offset + (broken ? Q(int(v), 32) : Q()), gate,
                                chord[v] + registerShift,
                                (bridge ? 52 : chorus ? 82 : 65) + rng.pick(12) - int(v) * 2);
                    };
                    if (role == "pad") hit(Q(), length, false);
                    else
                    {
                        Q step = role == "pluck" || role == "stab" ? Q(1, 2) : Q(1);
                        int k = 0;
                        for (Q offset; offset < length; offset = offset + step, ++k)
                        {
                            // Stable offbeat patterns alternate by bar, with space in quieter sections.
                            if ((intro || bridge) && k % 3 != 0) continue;
                            if (!intro && !bridge && k % 4 == (barIndex % 2 ? 0 : 2)) continue;
                            hit(offset, step * (role == "pluck" || role == "stab" ? Q(1, 3) : Q(1, 2)),
                                role == "piano" && k % 2 == 1);
                        }
                    }
                }
                else if (role == "acid")
                {
                    int k = 0;
                    for (Q o; o < length; o = o + Q(1, 4), ++k)
                        if (k % 4 != 3 || chorus)
                            add(o, Q(1, 8), degreePitch(degree + (k % 3) * 2, 2),
                                (k % 4 == 0 ? 88 : 60) + rng.pick(10));
                }
                else if (role == "clap" || role == "rim")
                {
                    if (!intro) add(length * Q(1, 2), Q(1, 8), role == "clap" ? 39 : 37, chorus ? 90 : 68);
                }
                else if (role == "openhat" || role == "shaker" || role == "perc")
                {
                    Q step = role == "shaker" ? Q(1, 4) : role == "openhat" ? Q(1) : Q(3, 4);
                    for (Q o = role == "shaker" ? Q() : Q(1, 2); o < length; o = o + step)
                        add(o, Q(1, 8), role == "openhat" ? 46 : role == "shaker" ? 70 : 75, 45 + rng.pick(25));
                }
                else if (role == "tom")
                {
                    if (barIndex == bars.size() - 1)
                        for (int k = 0; k < 3; ++k)
                            add(length * Q(k + 1, 4), Q(1, 8), 50 - 3 * k, 82 - 5 * k);
                }
                else if (role == "kick" || role == "bass")
                {
                    Q offset;
                    auto groups = items(field(field(bar, "meter"), "groups"));
                    int denominator = integer(field(bar, "meter"), "denominator");
                    for (int g = 0; g < groups.size(); ++g)
                    {
                        const Q groupLength(int(groups[g]) * 4, denominator);
                        if (g == 0 || !bridge)
                            add(offset,
                                role == "kick" ? (bridge ? Q(1, 8) : std::min(Q(1, 8), groupLength))
                                               : std::min(Q(3, 4), groupLength),
                                role == "kick" ? 36 : degreePitch(degree, 2), g == 0 ? 92 : 76);
                        offset = offset + groupLength;
                    }
                }
                else if (role == "snare")
                {
                    if (!intro && !bridge)
                    {
                        add(length * Q(1, 2), Q(1, 8), 38, chorus ? 100 : 80);
                        if (chorus && barIndex == bars.size() - 1)
                            ghostHit(length * Q(1, 2), 38, 70);
                    }
                }
                else if (role == "hats")
                {
                    if (!bridge)
                        for (Q o; o < length; o = o + Q(1, 2))
                            add(o, Q(1, 8), 42, 50 + rng.pick(22));
                }
                else if (role == "lead" || role == "arp")
                {
                    if (!(intro && role == "lead"))
                    {
                        auto melodyDensity = text(studio, "melody");
                        Q step = melodyDensity == "sparse" ? Q(2) : melodyDensity == "busy" ? Q(1, 4)
                            : role == "arp" ? Q(1, 2) : bridge ? Q(2) : Q(1);
                        int k = 0;
                        for (Q o; o < length; o = o + step, ++k)
                        {
                            if (outro && length * Q(1, 2) < o)
                                break;
                            if (role == "lead" && k % 4 == 3 && !chorus) continue;
                            int d = role == "arp" ? degree + ((barIndex % 2 ? 3 - k % 4 : k % 4) * 2)
                                : k % 2 == 0 ? degree + (k % 3) * 2
                                : degree + motifDegrees[size_t((k + barIndex % 2 * 4) % 8)];
                            auto contour = text(studio, "contour");
                            if (contour != "motif")
                            {
                                int position = k % 8;
                                d = degree + (contour == "ascending" ? position : contour == "descending" ? 7 - position
                                    : position <= 3 ? position * 2 : (7 - position) * 2);
                            }
                            add(o, step * Q(3, 4), degreePitch(d, role == "lead" ? 5 : 4),
                                65 + rng.pick(16) + (chorus ? 8 : 0));
                        }
                    }
                }
                if (fillBar)
                {
                    writingFill = true;
                    int hits = fill == "busy" ? 4 : 2;
                    Q step = length * Q(1, 4 * hits);
                    for (int k = 0; k < hits; ++k)
                        add(length * Q(3, 4) + step * Q(k), std::min(Q(1, 8), step * Q(1, 2)),
                            role == "hats" ? 42 : role == "clap" ? 39 : role == "tom" ? 50 - (k % 3) * 3 : 38,
                            62 + k * 8);
                }
                ++barIndex;
            }
        }
        parts.append(object({{"id", pid},
                             {"name", field(p, "name")},
                             {"instrument_profile", field(p, "instrument_profile")},
                             {"notes", notes},
                             {"controllers", array()}}));
    }
    auto score = object({{"schema_version", "0.1.0"},
                         {"project_id", "project.local"},
                         {"revision", 0},
                         {"status", "candidate"},
                         {"seed", seed},
                         {"engine_version", swing.n || !sectionCycles.empty() ? "signature.local.4" : "signature.local.3"},
                         {"duration_q", field(plan, "duration_q")},
                         {"tempo_events", field(plan, "tempo_events")},
                         {"meter_events", field(plan, "meter_events")},
                         {"parts", parts}});
    validateScore(score);
    return score;
}

var revise(const var &score, const var &request, const var &locks)
{
    validateScore(score);
    keys(request, {"part_ids", "start_q", "end_q", "operation", "amount", "base_revision"});
    auto selected = items(field(request, "part_ids"));
    require(!selected.isEmpty(), "E_SCOPE", "Select at least one part");
    Q start = Q::read(field(request, "start_q")), end = Q::read(field(request, "end_q"));
    require(start < end && Q() <= start && end <= dur(score), "E_SCOPE", "Invalid revision range");
    auto op = text(request, "operation");
    require(op == "transpose" || op == "velocity" || op == "thin" || op == "humanize", "E_UNSUPPORTED",
            "Unknown local revision operator");
    int amount = integer(request, "amount");
    require(std::abs(int64_t(amount)) <= 24, "E_LIMIT", "Revision amount must be between -24 and 24");
    var result = score.clone();
    std::set<String> found;
    for (auto &p : *result["parts"].getArray())
    {
        auto pid = text(p, "id");
        if (!selected.contains(pid))
            continue;
        found.insert(pid);
        require(!items(locks).contains(pid), "E_LOCK", "Part is locked: " + text(p, "name"));
        var notes = array();
        Rng rng(text(score, "seed") + pid + op + String(integer(score, "revision")));
        for (auto n : items(field(p, "notes")))
        {
            auto a = at(n), b = a + dur(n);
            if (a < end && start < b)
            {
                require(start <= a && b <= end, "E_SCOPE",
                        "Selection cuts a sustained note; expand the range");
                auto *o = n.getDynamicObject();
                if (op == "transpose")
                {
                    int pitch = integer(n, "midi_note") + amount;
                    byteRange(pitch);
                    o->setProperty("midi_note", pitch);
                    o->setProperty("spelling", String(pitch));
                }
                if (op == "velocity")
                {
                    int velocity = integer(n, "velocity") + amount;
                    byteRange(velocity, 1);
                    o->setProperty("velocity", velocity);
                }
                if (op == "thin" && rng.pick(100) < std::abs(amount) * 3)
                    continue;
                if (op == "humanize")
                    o->setProperty("velocity",
                                   std::clamp(integer(n, "velocity") + rng.pick(std::abs(amount) * 2 + 1) -
                                                  std::abs(amount),
                                              1, 127));
            }
            notes.append(n);
        }
        p.getDynamicObject()->setProperty("notes", notes);
    }
    require(int(found.size()) == selected.size(), "E_SCOPE", "Unknown or repeated part ID");
    result.getDynamicObject()->setProperty("status", "candidate");
    validateScore(result);
    return result;
}

struct MidiEvent
{
    int64_t tick;
    int priority;
    String id;
    std::vector<uint8_t> bytes;
};
static void be(std::vector<uint8_t> &out, uint32_t v, int bytes)
{
    for (int i = bytes - 1; i >= 0; --i)
        out.push_back(uint8_t(v >> (8 * i)));
}
static void vlq(std::vector<uint8_t> &out, int64_t value)
{
    require(value >= 0 && value <= 0x0fffffff, "E_MIDI_LIMIT", "MIDI delta exceeds 28 bits");
    uint8_t b[4];
    int n = 0;
    b[n++] = uint8_t(value & 127);
    while ((value >>= 7) > 0)
        b[n++] = uint8_t((value & 127) | 128);
    while (n > 0)
        out.push_back(b[--n]);
}
static int ppqFor(const var &s, Q shift)
{
    int64_t divisor = 1;
    auto add = [&](Q q)
    {
        divisor = std::lcm(divisor, q.d);
        require(divisor <= 32767, "E_EXACT_EXPORT", "No legal PPQ can represent all event positions exactly");
    };
    add(dur(s) + shift);
    add(shift);
    for (auto &t : items(s["tempo_events"]))
        add(at(t) + shift);
    for (auto &t : items(s["meter_events"]))
        add(at(t) + shift);
    for (auto &p : items(s["parts"]))
    {
        for (auto &n : items(p["notes"]))
        {
            add(at(n) + shift);
            add(at(n) + dur(n) + shift);
        }
        for (auto &c : items(p["controllers"]))
            add(at(c) + shift);
    }
    return int(divisor <= 960 ? ((960 + divisor - 1) / divisor) * divisor : divisor);
}
static Q originShift(const var &s)
{
    Q minimum;
    for (auto &p : items(s["parts"]))
    {
        for (auto &n : items(p["notes"]))
            minimum = std::min(minimum, at(n));
        for (auto &c : items(p["controllers"]))
            minimum = std::min(minimum, at(c));
    }
    return Q() - minimum;
}
var exportParts(const var &score, const juce::File &destination, const var &selected,
                bool approveTempoRounding)
{
    validateScore(score);
    require(!destination.exists(), "E_EXISTS",
            "Export destination already exists; choose a new bundle folder");
    auto parent = destination.getParentDirectory();
    require(parent.isDirectory(), "E_PATH", "Export parent does not exist");
    auto choices = items(selected);
    require(!choices.isEmpty(), "E_ROSTER", "Select parts to export");
    std::set<String> ids;
    for (auto id : choices)
        require(id.isString() && ids.insert(id.toString()).second, "E_ROSTER",
                "Duplicate/invalid selected part");
    for (auto id : ids)
    {
        bool found = false;
        for (auto &p : items(score["parts"]))
            found |= text(p, "id") == id;
        require(found, "E_ROSTER", "Unknown selected part");
    }
    Q shift = originShift(score);
    int ppq = ppqFor(score, shift);
    auto tick = [&](Q q)
    {
        auto v = q * Q(ppq);
        require(v.d == 1 && v.n >= 0, "E_EXACT_EXPORT", "Unrepresentable tick");
        return v.n;
    };
    std::vector<MidiEvent> metadata;
    var warnings = array();
    double totalError = 0;
    auto &tempoMap = items(score["tempo_events"]);
    for (int i = 0; i < tempoMap.size(); ++i)
    {
        auto t = tempoMap[i];
        auto exact = Q(60000000) / Q::read(t["quarter_bpm"]);
        int64_t us = int64_t(std::llround(exact.value()));
        require(us > 0 && us <= 0xffffff, "E_TEMPO", "Tempo outside SMF range");
        if (exact.d != 1)
            require(approveTempoRounding, "E_TEMPO_APPROVAL",
                    "SMF tempo needs microsecond rounding; approve the separately reported conversion");
        auto length = (i + 1 < tempoMap.size() ? at(tempoMap[i + 1]) : dur(score)) - at(t);
        if (i == 0)
            length = length + shift;
        totalError += std::abs(double(us) - exact.value()) * length.value() / 1000000.;
        std::vector<uint8_t> bytes{0xff, 0x51, 3};
        be(bytes, uint32_t(us), 3);
        metadata.push_back({i == 0 ? 0 : tick(at(t) + shift), 0, "tempo", bytes});
    }
    if (totalError > 0)
        warnings.append("Tempo rounded to integer microseconds per quarter; maximum accumulated elapsed-time "
                        "error is reported.");
    auto &meterMap = items(score["meter_events"]);
    for (int i = 0; i < meterMap.size(); ++i)
    {
        auto t = meterMap[i];
        auto m = t["meter"];
        int n = integer(m, "numerator"), d = integer(m, "denominator");
        require(n <= 255 && (d & (d - 1)) == 0, "E_METER_EXPORT",
                "SMF cannot represent this meter exactly; native score preserved");
        int exponent = 0;
        while (d > 1)
        {
            ++exponent;
            d /= 2;
        }
        metadata.push_back({i == 0 ? 0 : tick(at(t) + shift),
                            1,
                            "meter",
                            {0xff, 0x58, 4, uint8_t(n), uint8_t(exponent), 24, 8}});
    }
    var files = array();
    auto staging = parent.getChildFile(".signature-staging-" + juce::Uuid().toString());
    require(staging.createDirectory().wasOk(), "E_IO", "Cannot create export staging directory");
    try
    {
        int index = 0;
        for (auto &part : items(score["parts"]))
        {
            if (!ids.contains(text(part, "id")))
                continue;
            auto events = metadata;
            for (auto &n : items(part["notes"]))
            {
                auto id = text(n, "id");
                auto pitch = uint8_t(integer(n, "midi_note"));
                events.push_back(
                    {tick(at(n) + shift), 4, id, {0x90, pitch, uint8_t(integer(n, "velocity"))}});
                events.push_back({tick(at(n) + dur(n) + shift), 2, id, {0x80, pitch, 0}});
            }
            for (auto &c : items(part["controllers"]))
                events.push_back({tick(at(c) + shift),
                                  3,
                                  text(c, "id"),
                                  {0xb0, uint8_t(integer(c, "controller")), uint8_t(integer(c, "value"))}});
            events.push_back({tick(dur(score) + shift), 9, "end", {0xff, 0x2f, 0}});
            std::sort(events.begin(), events.end(), [](const auto &a, const auto &b)
                      { return std::tie(a.tick, a.priority, a.id) < std::tie(b.tick, b.priority, b.id); });
            std::vector<uint8_t> track;
            int64_t previous = 0;
            for (auto &e : events)
            {
                vlq(track, e.tick - previous);
                track.insert(track.end(), e.bytes.begin(), e.bytes.end());
                previous = e.tick;
            }
            std::vector<uint8_t> bytes{'M', 'T', 'h', 'd'};
            be(bytes, 6, 4);
            be(bytes, 0, 2);
            be(bytes, 1, 2);
            be(bytes, uint32_t(ppq), 2);
            bytes.insert(bytes.end(), {'M', 'T', 'r', 'k'});
            be(bytes, uint32_t(track.size()), 4);
            bytes.insert(bytes.end(), track.begin(), track.end());
            auto safe = juce::File::createLegalFileName(text(part, "name"))
                            .replaceCharacter('.', '_')
                            .substring(0, 80);
            if (safe.isEmpty())
                safe = "Part";
            auto filename = String(++index).paddedLeft('0', 3) + " - " + safe + ".mid";
            auto f = staging.getChildFile(filename);
            require(f.replaceWithData(bytes.data(), bytes.size()), "E_IO", "Cannot write MIDI");
            files.append(object({{"part_id", field(part, "id")},
                                 {"name", field(part, "name")},
                                 {"file", filename},
                                 {"sha256", juce::SHA256(bytes.data(), bytes.size()).toHexString()},
                                 {"note_count", part["notes"].size()}}));
            if (part["notes"].size() == 0)
                warnings.append(text(part, "name") + " is silent; some hosts display an empty import.");
        }
        auto manifest = object({{"schema_version", "signature.export.1"},
                                {"project_id", field(score, "project_id")},
                                {"revision", field(score, "revision")},
                                {"score_sha256", digest(score)},
                                {"mode", "individual_parts_only"},
                                {"ppq", ppq},
                                {"origin_shift_q", shift.write()},
                                {"end_tick", var(juce::int64(tick(dur(score) + shift)))},
                                {"grid_error_q", Q().write()},
                                {"elapsed_error_bound_seconds", totalError},
                                {"files", files},
                                {"warnings", warnings},
                                {"tempo_events", field(score, "tempo_events")},
                                {"meter_events", field(score, "meter_events")}});
        require(staging.getChildFile("manifest.json").replaceWithText(json(manifest)), "E_IO",
                "Cannot write manifest");
// JUCE File::moveFileTo deletes an existing target before moving. Use a
// non-replacing Windows rename so a racing export cannot erase a bundle.
#if JUCE_WINDOWS
        require(MoveFileExW(staging.getFullPathName().toWideCharPointer(),
                            destination.getFullPathName().toWideCharPointer(), MOVEFILE_WRITE_THROUGH) != 0,
                "E_IO", "Cannot publish completed bundle without replacing an existing destination");
#else
        require(!destination.exists() && staging.moveFileTo(destination), "E_IO",
                "Cannot publish completed bundle");
#endif
        return manifest;
    }
    catch (...)
    {
        staging.deleteRecursively();
        throw;
    }
}

// The same MIDI can audition with different patches or effects. Bind approval to
// all data that would be accepted, including the retained source for an import.
static String proposalDigest(const Session &session, const var &source, bool imported)
{
    return digest(object({{"score", session.candidate}, {"plan", session.plan}, {"prompts", session.prompts},
                          {"locks", session.locks}, {"source", source}, {"imported", imported}}));
}

var Session::snapshot() const
{
    return object({{"revision", revision},
                   {"accepted", accepted},
                   {"accepted_plan", acceptedPlan},
                   {"candidate", candidate},
                   {"candidate_digest", candidateDigest},
                   {"plan", plan},
                   {"prompts", prompts},
                   {"locks", locks},
                   {"can_undo", !past.empty()},
                   {"can_redo", !future.empty()}});
}
var Session::propose(const var &input)
{
    require(items(locks).isEmpty(), "E_LOCK",
            "Full generation is blocked while parts are locked; use a scoped revision");
    auto newPlan = compile(input);
    auto newScore = generate(newPlan, input.hasProperty("seed") ? text(input, "seed") : "1");
    newScore.getDynamicObject()->setProperty("revision", revision);
    if (!accepted.isVoid())
        newScore.getDynamicObject()->setProperty("project_id", field(accepted, "project_id"));
    candidate = newScore;
    plan = newPlan;
    prompts = input.clone();
    candidateBase = revision;
    importedCandidate = false;
    candidateSource = source;
    candidateDigest = proposalDigest(*this, candidateSource, importedCandidate);
    return snapshot();
}
var Session::proposeRevision(const var &input)
{
    require(!accepted.isVoid(), "E_STATE", "Accept a composition first");
    require(candidate.isVoid(), "E_STATE", "Accept or discard the current candidate before revising");
    require(integer(input, "base_revision") == revision, "E_STALE", "Stale revision");
    candidate = revise(accepted, input, locks);
    candidateBase = revision;
    importedCandidate = false;
    candidateSource = source;
    candidateDigest = proposalDigest(*this, candidateSource, importedCandidate);
    return snapshot();
}
var Session::proposeImport(const juce::File &file)
{
    require(items(locks).isEmpty(), "E_LOCK",
            "Unlock existing parts before replacing the roster with an import");
    auto imported = importMidi(file);
    candidate = imported["score"];
    candidate.getDynamicObject()->setProperty("revision", revision);
    candidateSource = imported["source"];
    prompts = object({{"structure", ""}, {"style", ""}, {"include", ""}, {"exclude", ""}, {"seed", "import"}});
    plan =
        object({{"key", "Imported"},
                {"sections", array()},
                {"defaults", "Imported Type 0 source. Original bytes preserved. All imported notes are "
                             "locked on acceptance; no quantization, pitch or tempo repair was applied."}});
    importedCandidate = true;
    candidateBase = revision;
    candidateDigest = proposalDigest(*this, candidateSource, importedCandidate);
    return snapshot();
}
var Session::accept(int base, const String &hash, const String &requestId)
{
    require(idValid(requestId), "E_ID", "Invalid request ID");
    if (auto it = committed.find(requestId); it != committed.end())
    {
        require(it->second.first == hash, "E_REPLAY", "Request ID reused with different digest");
        return snapshot();
    }
    require(base == revision && candidateBase == revision, "E_STALE",
            "Candidate was made against an older revision");
    require(!candidate.isVoid() && hash == candidateDigest &&
                proposalDigest(*this, candidateSource, importedCandidate) == hash, "E_DIGEST",
            "Candidate digest mismatch");
    validateScore(candidate);
    if (!accepted.isVoid())
        past.push_back(project());
    if (past.size() > 32)
        past.erase(past.begin());
    future.clear();
    accepted = candidate.clone();
    acceptedPlan = plan.clone();
    acceptedPrompts = prompts.clone();
    source = candidateSource.clone();
    if (importedCandidate)
        locks = var(juce::Array<var>{"part.import"});
    ++revision;
    accepted.getDynamicObject()->setProperty("revision", revision);
    accepted.getDynamicObject()->setProperty("status", "accepted");
    committed[requestId] = {hash, revision};
    if (committed.size() > 256)
        committed.erase(committed.begin());
    reject();
    return snapshot();
}
void Session::reject()
{
    candidate = var();
    candidateDigest = {};
    candidateBase = -1;
    plan = acceptedPlan.clone();
    prompts = acceptedPrompts.clone();
    candidateSource = var();
    importedCandidate = false;
}
var Session::project() const
{
    require(!accepted.isVoid(), "E_STATE", "No accepted score to save");
    return object({{"schema_version", "signature.project.1"},
                   {"score", accepted},
                   {"prompts", acceptedPrompts},
                   {"plan", acceptedPlan},
                   {"locks", locks},
                   {"source", source}});
}
void Session::restore(const var &p)
{
    keys(p, {"schema_version", "score", "prompts", "plan", "locks", "source"});
    require(text(p, "schema_version") == "signature.project.1", "E_VERSION", "Unsupported project version");
    auto s = field(p, "score");
    validateScore(s);
    require(text(s, "status") == "accepted", "E_STATE", "Project must contain accepted score");
    auto l = field(p, "locks");
    for (auto id : items(l))
    {
        bool found = false;
        for (auto &part : items(s["parts"]))
            found |= part["id"] == id;
        require(found, "E_LOCK", "Unknown locked part");
    }
    auto nextPrompts = field(p, "prompts").clone(), nextPlan = field(p, "plan").clone();
    source = p["source"].clone();
    accepted = s.clone();
    acceptedPrompts = nextPrompts;
    acceptedPlan = nextPlan;
    locks = l.clone();
    revision = integer(s, "revision");
    reject();
    past.clear();
    future.clear();
    committed.clear();
}
void Session::undo()
{
    require(!past.empty(), "E_HISTORY", "Nothing to undo");
    auto target = past.back();
    past.pop_back();
    future.push_back(project());
    accepted = target["score"].clone();
    locks = target["locks"].clone();
    source = target["source"].clone();
    acceptedPrompts = target["prompts"].clone();
    acceptedPlan = target["plan"].clone();
    accepted.getDynamicObject()->setProperty("revision", ++revision);
    reject();
}
void Session::redo()
{
    require(!future.empty(), "E_HISTORY", "Nothing to redo");
    auto target = future.back();
    future.pop_back();
    past.push_back(project());
    accepted = target["score"].clone();
    locks = target["locks"].clone();
    source = target["source"].clone();
    acceptedPrompts = target["prompts"].clone();
    acceptedPlan = target["plan"].clone();
    accepted.getDynamicObject()->setProperty("revision", ++revision);
    reject();
}
void Session::lockPart(const String &id, bool enabled)
{
    require(!accepted.isVoid(), "E_STATE", "Accept a score first");
    bool found = false;
    for (auto &p : items(accepted["parts"]))
        found |= p["id"].toString() == id;
    require(found, "E_ROSTER", "Unknown part");
    if (enabled && !items(locks).contains(id))
        locks.append(id);
    if (!enabled)
        locks.getArray()->removeFirstMatchingValue(id);
    reject();
}
void saveProject(const var &project, const juce::File &destination)
{
    Session validation;
    validation.restore(project);
    auto envelope = object({{"format", "SIGNATURE"}, {"sha256", digest(project)}, {"project", project}});
    juce::TemporaryFile temp(destination);
    require(temp.getFile().replaceWithText(json(envelope)), "E_IO", "Cannot stage project");
    if (destination.existsAsFile())
        require(destination.copyFileTo(destination.getSiblingFile(destination.getFileName() + ".bak")),
                "E_IO", "Cannot retain project backup");
    require(temp.overwriteTargetFileWithTemporary(), "E_IO", "Cannot atomically replace project");
}
var loadProject(const juce::File &f)
{
    require(f.existsAsFile() && f.getSize() <= 64 * 1024 * 1024, "E_IO", "Missing or oversized project");
    auto e = parseJson(f.loadFileAsString());
    keys(e, {"format", "sha256", "project"});
    require(text(e, "format") == "SIGNATURE" && digest(field(e, "project")) == text(e, "sha256"),
            "E_CHECKSUM", "Project checksum failed");
    Session s;
    s.restore(e["project"]);
    return e["project"];
}
double Playback::secondsAt(Q position) const
{
    if (tempo.empty())
        throw Error("E_MAP", "Playback has no tempo map");
    auto next = std::upper_bound(tempo.begin(), tempo.end(), position,
                                 [](Q q, const Tempo &mark) { return q < mark.at; });
    if (next == tempo.begin())
        return (position - origin).value() * 60 / tempo.front().quarterBpm;
    const auto &mark = *std::prev(next);
    return mark.seconds + (position - mark.at).value() * 60 / mark.quarterBpm;
}

double Playback::quarterAt(double seconds) const
{
    if (tempo.empty())
        throw Error("E_MAP", "Playback has no tempo map");
    auto next = std::upper_bound(tempo.begin(), tempo.end(), seconds,
                                 [](double t, const Tempo &mark) { return t < mark.seconds; });
    if (next == tempo.begin())
        return origin.value() + seconds * tempo.front().quarterBpm / 60;
    const auto &mark = *std::prev(next);
    return mark.at.value() + (seconds - mark.seconds) * mark.quarterBpm / 60;
}

Playback preparePlayback(const var &score, const var &settings)
{
    validateScore(score);
    Playback result;
    auto studio = studioSettings(settings);
    auto effect = text(studio, "effects");
    result.effect = effect == "space" ? 1 : effect == "grit" ? 2 : effect == "lofi" ? 3 : 0;
    result.effectMix = integer(studio, "mix") / 100.f;
    const auto shift = originShift(score);
    result.origin = Q() - shift;
    // Integrate each tempo interval once. Binary search uses the rational time for
    // scheduling and the same cumulative clock for section playback and progress.
    const auto &tempos = items(score["tempo_events"]);
    result.tempo.reserve(size_t(tempos.size()));
    for (const auto &t : tempos)
    {
        const Q position = at(t);
        const double bpm = Q::read(t["quarter_bpm"]).value();
        double elapsed = shift.value() * 60 / bpm;
        if (!result.tempo.empty())
        {
            const auto &previous = result.tempo.back();
            elapsed = previous.seconds + (position - previous.at).value() * 60 / previous.quarterBpm;
        }
        result.tempo.push_back({position, elapsed, bpm});
    }
    int partIndex = 0;
    for (auto &p : items(score["parts"]))
    {
        auto role = text(p, "instrument_profile").fromFirstOccurrenceOf("local.", false, false).upToFirstOccurrenceOf("@", false, false);
        auto &patch = result.patches[size_t(partIndex)];
        patch.role = role == "kick" ? 1 : role == "snare" || role == "clap" || role == "rim" ? 2
            : role == "hats" || role == "openhat" || role == "shaker" || role == "perc" ? 3
            : role == "bass" || role == "sub" || role == "reese" || role == "acid" ? 4
            : role == "pad" || role == "drone" || role == "texture" ? 5
            : role == "piano" || role == "keys" || role == "pluck" || role == "stab" ? 6 : role == "tom" ? 7 : 0;
        Rng sound(text(score, "seed") + "/sound/" + text(p, "id"));
        auto character = text(studio, "sound");
        patch.wave = character == "soft" ? 0 : character == "bright" ? 2 : character == "random" ? sound.pick(3) : 1;
        patch.colour = character == "random" ? .25f + sound.pick(70) / 100.f : character == "bright" ? .9f : .45f;
        patch.decay = patch.role == 5 ? 1.8f : patch.role == 6 ? .6f : patch.role == 1 ? .24f : .12f;
        patch.colour *= integer(studio, "brightness") / 50.f;
        patch.decay *= integer(studio, "decay") / 100.f;
        patch.pan = patch.role == 1 || patch.role == 4 ? 0.f : (sound.pick(101) - 50) / 100.f;
        for (auto &n : items(p["notes"]))
        {
            auto a = at(n), b = a + dur(n);
            uint8_t pitch = uint8_t(integer(n, "midi_note"));
            result.events.push_back(
                {result.secondsAt(a), (a + shift).value(), 0x90, pitch, uint8_t(integer(n, "velocity")), partIndex});
            result.events.push_back({result.secondsAt(b), (b + shift).value(), 0x80, pitch, 0, partIndex});
        }
        for (auto &c : items(p["controllers"]))
        {
            const auto position = at(c);
            result.events.push_back({result.secondsAt(position), (position + shift).value(), 0xb0,
                                     uint8_t(integer(c, "controller")), uint8_t(integer(c, "value")),
                                     partIndex});
        }
        ++partIndex;
    }
    std::sort(
        result.events.begin(), result.events.end(), [](auto &a, auto &b)
        { return std::tie(a.seconds, a.status, a.part, a.a) < std::tie(b.seconds, b.status, b.part, b.a); });
    result.durationSeconds = result.secondsAt(dur(score));
    result.durationQuarter = (dur(score) + shift).value();
    return result;
}
} // namespace signature
