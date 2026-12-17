#include "Processor.h"

// A fresh instance of the production WebView2 editor and processor, with no
// automatic state recall or persistence. For manual UI tests and screenshots.
class EditorPreview final : public juce::JUCEApplication
{
    class Window final : public juce::DocumentWindow
    {
      public:
        explicit Window(SignatureProcessor &processor)
            : DocumentWindow("SIGNATURE", juce::Colour(0xff101c27), DocumentWindow::closeButton)
        {
            setResizable(true, true);
            setContentOwned(processor.createEditor(), true);
            centreWithSize(1380, 960);
            setVisible(true);
        }
        void closeButtonPressed() override { juce::JUCEApplication::quit(); }
    };

  public:
    const juce::String getApplicationName() override { return "SIGNATURE Editor Preview"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }
    void initialise(const juce::String &) override { window = std::make_unique<Window>(processor); }
    void shutdown() override { window.reset(); }

  private:
    SignatureProcessor processor;
    std::unique_ptr<Window> window;
};

START_JUCE_APPLICATION(EditorPreview)
