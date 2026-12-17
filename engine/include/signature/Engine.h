#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <juce_core/juce_core.h>
#include <juce_cryptography/juce_cryptography.h>
#include <map>
#include <numeric>
#include <set>
#include <stdexcept>
#include <vector>

namespace signature
{
using juce::String;
using juce::var;
struct Error : std::runtime_error
{
    String code;
    Error(String c, String message) : std::runtime_error(message.toStdString()), code(c) {}
};
void require(bool, const String &code, const String &message);
var object(std::initializer_list<std::pair<const char *, var>>);
var array();
var parseJson(const String &);
String json(const var &);
String digest(const var &);
var field(const var &, const char *);
String text(const var &, const char *);
int integer(const var &, const char *);
const juce::Array<var> &items(const var &);

// Explicit safety envelope: reduced numerator and denominator <= 10^9.
// Cross products fit signed 64-bit; excessive complexity is diagnosed.
struct Q
{
    int64_t n = 0, d = 1;
    Q(int64_t numerator = 0, int64_t denominator = 1);
    static Q read(const var &);
    static Q decimal(const String &);
    var write() const;
    double value() const
    {
        return double(n) / double(d);
    }
    Q operator+(Q b) const;
    Q operator-(Q b) const;
    Q operator*(Q b) const;
    Q operator/(Q b) const;
    bool operator==(const Q &) const = default;
    bool operator<(Q b) const
    {
        return n * b.d < b.n * d;
    }
    bool operator<=(Q b) const
    {
        return !(b < *this);
    }
    bool operator>=(Q b) const
    {
        return !(*this < b);
    }
};
void validateScore(const var &);
var studioSettings(const var &input = {});
var compile(const var &prompts);
var generate(const var &plan, const String &seed);
var revise(const var &score, const var &request, const var &locks);
var exportParts(const var &score, const juce::File &destination, const var &selected,
                bool approveTempoRounding = false);
var loadProject(const juce::File &);
void saveProject(const var &, const juce::File &);
// Import deliberately requires a single neutral channel/track. Ambiguous multi-part
// sources need an explicit mapping workflow and are rejected in this build.
var importMidi(const juce::File &);

class Session
{
  public:
    var accepted, candidate, plan, prompts, locks = array();
    String candidateDigest;
    int revision = 0;
    var snapshot() const;
    var propose(const var &input);
    var proposeRevision(const var &input);
    var proposeImport(const juce::File &);
    var accept(int base, const String &hash, const String &requestId);
    void reject();
    void undo();
    void redo();
    var project() const;
    void restore(const var &);
    void lockPart(const String &, bool);

  private:
    int candidateBase = -1;
    var acceptedPlan, acceptedPrompts;
    var source, candidateSource;
    bool importedCandidate = false;
    std::vector<var> past, future;
    std::map<String, std::pair<String, int>> committed;
};

struct Event
{
    double seconds;
    double quarter;
    uint8_t status, a, b;
    int part;
};
struct Playback
{
    struct Patch { int role = 0, wave = 0; float colour = .5f, decay = .3f, pan = 0; };
    struct Tempo
    {
        Q at;
        double seconds, quarterBpm;
    };
    // Map absolute score quarters to elapsed seconds from the original pickup.
    // This map stays song-relative even when audition events are trimmed to a region.
    Q origin;
    std::vector<Tempo> tempo;
    double secondsAt(Q position) const;
    double quarterAt(double seconds) const;
    std::array<Patch, 128> patches{};
    int effect = 0;
    float effectMix = 1;
    std::vector<Event> events;
    double durationSeconds = 0;
    double durationQuarter = 0;
};
Playback preparePlayback(const var &score, const var &studio = {});
} // namespace signature
