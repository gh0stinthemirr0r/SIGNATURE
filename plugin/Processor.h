#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include <mutex>
#include <signature/Engine.h>
#include <signature/Renderer.h>

class SignatureProcessor final : public juce::AudioProcessor
{
  public:
    SignatureProcessor();
    ~SignatureProcessor() override;
    const juce::String getName() const override
    {
        return "SIGNATURE";
    }
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;
    bool isBusesLayoutSupported(const BusesLayout &) const override;
    bool acceptsMidi() const override
    {
        return false;
    }
    bool producesMidi() const override
    {
        return true;
    }
    double getTailLengthSeconds() const override
    {
        return 2.0;
    }
    bool hasEditor() const override
    {
        return true;
    }
    juce::AudioProcessorEditor *createEditor() override;
    int getNumPrograms() override
    {
        return 1;
    }
    int getCurrentProgram() override
    {
        return 0;
    }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override
    {
        return {};
    }
    void changeProgramName(int, const juce::String &) override {}
    void getStateInformation(juce::MemoryBlock &) override;
    void setStateInformation(const void *, int) override;
    using Completion = std::function<void(juce::var)>;
    void dispatch(juce::var envelope, Completion completion, juce::File grant = {});

  private:
    signature::Session session;
    std::mutex sessionMutex;
    juce::ThreadPool worker{1};
    struct Audition
    {
        signature::Playback audio;
        // Worker-only scope metadata for editor reopen. Never read var values on the audio thread.
        signature::var partIds, start, end;
        double startSeconds = 0;
        bool looping = false, candidate = false;
    };
    // Zero is stopped. Each new publication has a unique generation in the high bits.
    // The worker writes neither the published nor the hazard slot. Only it owns allocations.
    std::array<Audition, 3> slots;
    static_assert(std::atomic<double>::is_always_lock_free);
    std::array<std::atomic<double>, 3> progress{};
    std::atomic<uint64_t> published{0};
    uint64_t nextGeneration = 0;
    std::atomic<int> hazard{-1};
    std::atomic<uint64_t> overloads{0};
    std::atomic<uint64_t> cancellation{0};
    juce::String restoreError;
    int providerRequests = 0;
    double rate = 44100;
    double samplePosition = 0;
    uint64_t audioGeneration = 0;
    size_t eventIndex = 0;
    signature::Renderer renderer;
    bool rendererRunning = false;
    void play(const signature::var &);
    void publish(Audition);
    signature::var status() const;
    signature::var execute(const signature::var &, const juce::File &, std::unique_lock<std::mutex> &,
                           uint64_t);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SignatureProcessor)
};
