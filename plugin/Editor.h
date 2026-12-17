#pragma once
#include "Processor.h"
class SignatureEditor final : public juce::AudioProcessorEditor
{
  public:
    explicit SignatureEditor(SignatureProcessor &);
    void resized() override;

  private:
    SignatureProcessor &processor;
    class Browser final : public juce::WebBrowserComponent
    {
      public:
        explicit Browser(const Options &options) : WebBrowserComponent(options) {}
        bool pageAboutToLoad(const juce::String &url) override
        {
            return url == "about:blank" || url.startsWith(getResourceProviderRoot());
        }
        void newWindowAttemptingToLoad(const juce::String &) override {}
    };
    std::unique_ptr<Browser> browser;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::Label fallback;
    juce::TextButton rescue{"Save accepted project"};
    void invoke(const juce::Array<juce::var> &, juce::WebBrowserComponent::NativeFunctionCompletion);
    bool credentialDialogOpen = false;
};
