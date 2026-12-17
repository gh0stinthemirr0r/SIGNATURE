#pragma once
#include "Engine.h"
#include <cmath>
namespace signature {
// Fixed voice pool. All delay storage is allocated in prepare(), outside the audio callback.
class Renderer {
public:
    void prepare(double rate) {
        sampleRate = rate;
        delayL.assign(size_t(rate), 0); delayR.assign(size_t(rate), 0);
        reset();
    }
    void reset() noexcept {
        for (auto& v : voices) v.active = false;
        for (auto& p : held) p.fill(false);
        sustain.fill(false);
        std::fill(delayL.begin(), delayL.end(), 0.f); std::fill(delayR.begin(), delayR.end(), 0.f);
        cursor = 0; sampleCount = 0; lowL = lowR = heldL = heldR = 0;
    }
    void event(const Event& e, const Playback& playback) noexcept {
        auto p = size_t(e.part), n = size_t(e.a);
        if (e.status == 0x90) {
            held[p][n] = true;
            Voice* voice = &voices[0];
            for (auto& v : voices) {
                if (!v.active) { voice = &v; break; }
                if (v.level < voice->level) voice = &v;
            }
            *voice = Voice{};
            voice->active = true; voice->part = e.part; voice->note = e.a;
            voice->patch = playback.patches[p];
            voice->frequency = 440 * std::pow(2., (int(e.a) - 69) / 12.);
            voice->gain = e.b / 127.f * .1f;
            voice->noise = uint32_t(1 + e.part * 131 + e.a * 8191);
            voice->decay = float(std::exp(-1. / (sampleRate * voice->patch.decay)));
            voice->release = float(std::exp(-1. / (sampleRate * (voice->patch.role == 5 ? .18 : .035))));
        } else if (e.status == 0x80) {
            held[p][n] = false;
            if (!sustain[p]) for (auto& v : voices) if (v.part == e.part && v.note == e.a) v.releasing = true;
        } else if (e.status == 0xb0 && e.a == 64) {
            sustain[p] = e.b >= 64;
            if (!sustain[p]) for (auto& v : voices) if (v.part == e.part && !held[p][size_t(v.note)]) v.releasing = true;
        } else if (e.status == 0xb0 && (e.a == 120 || e.a == 123)) {
            for (auto& v : voices) if (v.part == e.part) v.active = false;
            held[p].fill(false); sustain[p] = false;
        }
    }
    std::array<float, 2> sample(int effect, float mix = 1) noexcept {
        constexpr double pi = 3.14159265358979323846, tau = pi * 2;
        float left = 0, right = 0;
        for (auto& v : voices) if (v.active) {
            int role = v.patch.role;
            bool drum = role == 1 || role == 2 || role == 3 || role == 7;
            const double age = v.age / sampleRate;
            double frequency = v.frequency;
            if (role == 1) frequency = 45 + 110 * std::exp(-age * 35);
            if (role == 7) frequency = v.frequency * .5 + 80 * std::exp(-age * 20);
            v.phase += tau * frequency / sampleRate;
            if (v.phase >= tau) v.phase -= tau;
            v.noise ^= v.noise << 13; v.noise ^= v.noise >> 17; v.noise ^= v.noise << 5;
            float noise = float(double(v.noise) / 2147483648. - 1.);
            float signal = float(std::sin(v.phase));
            if (role == 2) signal = .75f * noise + .25f * float(std::sin(v.phase * 2));
            else if (role == 3) { signal = (noise - v.lastNoise) * .5f; v.lastNoise = noise; }
            else if (!drum) {
                const int harmonics = v.patch.wave == 0 ? 1 : v.patch.wave == 1 ? 3 : 8;
                for (int h = 2; h <= harmonics && frequency * h < sampleRate * .45; ++h)
                    signal += float(std::sin(v.phase * h)) * v.patch.colour / h;
                signal *= .65f;
            }
            if (drum || role == 6) v.level *= v.decay;
            if (v.releasing && !drum) v.level *= v.release;
            const float attack = float(std::min(1., age / (role == 5 ? .12 : .003)));
            signal *= v.gain * v.level * attack;
            left += signal * (1 - v.patch.pan) * .7f;
            right += signal * (1 + v.patch.pan) * .7f;
            ++v.age;
            if (v.level < .0001f) v.active = false;
        }
        const float dryL = left, dryR = right;
        if (effect == 1 && !delayL.empty()) {
            size_t tap = (cursor + delayL.size() - size_t(sampleRate * .27)) % delayL.size();
            float echoL = delayL[tap], echoR = delayR[tap];
            delayL[cursor] = left + echoR * .35f; delayR[cursor] = right + echoL * .35f;
            left += echoL * .38f; right += echoR * .38f;
            cursor = (cursor + 1) % delayL.size();
        } else if (effect == 2) {
            left = std::tanh(left * 3.f) * .6f; right = std::tanh(right * 3.f) * .6f;
        } else if (effect == 3) {
            lowL += .12f * (left - lowL); lowR += .12f * (right - lowR);
            if (sampleCount % 4 == 0) { heldL = std::round(lowL * 128) / 128; heldR = std::round(lowR * 128) / 128; }
            left = heldL; right = heldR;
        }
        left = dryL + mix * (left - dryL); right = dryR + mix * (right - dryR);
        ++sampleCount;
        return {.9f * std::tanh(left), .9f * std::tanh(right)};
    }
private:
    struct Voice {
        bool active = false, releasing = false;
        int part = 0, note = 0;
        uint64_t age = 0; uint32_t noise = 1;
        double phase = 0, frequency = 440;
        float gain = 0, level = 1, decay = 1, release = 1, lastNoise = 0;
        Playback::Patch patch;
    };
    std::array<Voice, 128> voices;
    std::array<std::array<bool,128>,128> held{};
    std::array<bool,128> sustain{};
    double sampleRate = 44100;
    std::vector<float> delayL, delayR;
    size_t cursor = 0; uint64_t sampleCount = 0;
    float lowL = 0, lowR = 0, heldL = 0, heldR = 0;
};
}
