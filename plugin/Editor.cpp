#include "Editor.h"
#include "Provider.h"
#include <BinaryData.h>
using namespace signature;
SignatureEditor::SignatureEditor(SignatureProcessor &p) : AudioProcessorEditor(p), processor(p)
{
    setResizable(true, true);
    setResizeLimits(820, 640, 2400, 1800);
    auto options =
        juce::WebBrowserComponent::Options{}
            .withBackend(juce::WebBrowserComponent::Options::Backend::webview2)
            .withWinWebView2Options(juce::WebBrowserComponent::Options::WinWebView2{}
                                        .withUserDataFolder(juce::File::getSpecialLocation(
                                                                juce::File::userApplicationDataDirectory)
                                                                .getChildFile("SIGNATURE/WebView2"))
                                        .withStatusBarDisabled())
            .withNativeIntegrationEnabled()
            .withNativeFunction("command", [this](const auto &args, auto complete)
                                { invoke(args, std::move(complete)); })
            .withResourceProvider(
                [](const String &path) -> std::optional<juce::WebBrowserComponent::Resource>
                {
                    const char *data = nullptr;
                    int size = 0;
                    String mime;
                    if (path == "/" || path == "/index.html")
                    {
                        data = BinaryData::index_html;
                        size = BinaryData::index_htmlSize;
                        mime = "text/html";
                    }
                    else if (path == "/app.js")
                    {
                        data = BinaryData::app_js;
                        size = BinaryData::app_jsSize;
                        mime = "text/javascript";
                    }
                    else if (path == "/app.css")
                    {
                        data = BinaryData::app_css;
                        size = BinaryData::app_cssSize;
                        mime = "text/css";
                    }
                    else
                        return std::nullopt;
                    auto begin = reinterpret_cast<const std::byte *>(data);
                    return juce::WebBrowserComponent::Resource{{begin, begin + size}, mime};
                });
    if (juce::WebBrowserComponent::areOptionsSupported(options))
    {
        browser = std::make_unique<Browser>(options);
        addAndMakeVisible(*browser);
        browser->goToURL(juce::WebBrowserComponent::getResourceProviderRoot());
    }
    else
    {
        fallback.setText("SIGNATURE requires the Microsoft Edge WebView2 Evergreen runtime. Your accepted "
                         "score remains in native state. Install the runtime and reopen this editor. You can "
                         "save the accepted project below.",
                         juce::dontSendNotification);
        fallback.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(fallback);
        addAndMakeVisible(rescue);
        rescue.onClick = [this]
        {
            juce::Array<var> args{object({{"protocol", 1},
                                          {"request_id", "rescue." + juce::Uuid().toString()},
                                          {"action", "save"},
                                          {"payload", object({})}})};
            invoke(args,
                   [safe = juce::Component::SafePointer<SignatureEditor>(this)](var reply)
                   {
                       juce::MessageManager::callAsync(
                           [safe, reply]
                           {
                               if (safe)
                                   safe->fallback.setText(bool(reply["ok"]) ? "Project saved."
                                                                            : reply["message"].toString(),
                                                          juce::dontSendNotification);
                           });
                   });
        };
    }
    // Size after children exist so the initial resize lays out the webview.
    setSize(1280, 900);
}
void SignatureEditor::resized()
{
    if (browser)
        browser->setBounds(getLocalBounds());
    fallback.setBounds(getLocalBounds().reduced(30).withTrimmedBottom(100));
    rescue.setBounds(30, getHeight() - 80, 240, 40);
}
void SignatureEditor::invoke(const juce::Array<var> &args,
                             juce::WebBrowserComponent::NativeFunctionCompletion complete)
{
    if (args.size() != 1 || !args[0].isObject())
    {
        complete(
            object({{"ok", false}, {"code", "E_CONTRACT"}, {"message", "Expected one command envelope"}}));
        return;
    }
    auto envelope = args[0];
    auto action = envelope["action"].toString();
    if (action == "set_credential")
    {
        if (credentialDialogOpen)
        {
            complete(
                object({{"ok", false}, {"code", "E_BUSY"}, {"message", "Credential dialog already open"}}));
            return;
        }
        credentialDialogOpen = true;
        auto *dialog = new juce::AlertWindow(
            "OpenAI API credential",
            "Stored only in Windows Credential Manager. This does not make a provider request. API billing "
            "is separate from ChatGPT. The key never enters the webview.",
            juce::MessageBoxIconType::NoIcon);
        dialog->addTextEditor("key", {}, "API key", true);
        dialog->addButton("Save locally", 1);
        dialog->addButton("Cancel", 0);
        dialog->enterModalState(
            true,
            juce::ModalCallbackFunction::create(
                [safe = juce::Component::SafePointer<SignatureEditor>(this), dialog,
                 complete = std::move(complete)](int result) mutable
                {
                    if (safe)
                        safe->credentialDialogOpen = false;
                    try
                    {
                        if (result != 1)
                            throw Error("E_CANCELLED", "Credential entry cancelled");
                        storeProviderCredential(dialog->getTextEditorContents("key"));
                        dialog->getTextEditor("key")->clear();
                        complete(
                            object({{"ok", true},
                                    {"data", object({{"message", "Credential stored in Windows Credential "
                                                                 "Manager. No API call was made."}})}}));
                    }
                    catch (const Error &e)
                    {
                        complete(object({{"ok", false}, {"code", e.code}, {"message", String(e.what())}}));
                    }
                }),
            true);
        return;
    }
    if (action == "remove_credential")
    {
        try
        {
            removeProviderCredential();
            complete(
                object({{"ok", true}, {"data", object({{"message", "Local OpenAI credential removed."}})}}));
        }
        catch (const Error &e)
        {
            complete(object({{"ok", false}, {"code", e.code}, {"message", String(e.what())}}));
        }
        return;
    }
    if (action != "save" && action != "load" && action != "export" && action != "export_audio" && action != "export_stems" && action != "import")
    {
        processor.dispatch(envelope, std::move(complete));
        return;
    }
    if (chooser)
    {
        complete(
            object({{"ok", false}, {"code", "E_BUSY"}, {"message", "A native file dialog is already open"}}));
        return;
    }
    chooser = std::make_unique<juce::FileChooser>(action == "export_stems" ? "Choose parent folder for individual audio stems" : action == "export_audio" ? "Choose parent folder for stereo WAV" : action == "export"
                                                      ? "Choose parent folder for individual MIDI files"
                                                  : action == "save"   ? "Save SIGNATURE project"
                                                  : action == "import" ? "Import one sound part (Type 0 MIDI)"
                                                                       : "Open SIGNATURE project",
                                                  juce::File(),
                                                  (action == "export" || action == "export_audio" || action == "export_stems") ? "*"
                                                  : action == "import" ? "*.mid;*.midi"
                                                                       : "*.signature");
    int flags = (action == "export" || action == "export_audio" || action == "export_stems")
                    ? juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories
                : action == "save"
                    ? juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles |
                          juce::FileBrowserComponent::warnAboutOverwriting
                    : juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
    chooser->launchAsync(
        flags,
        [safe = juce::Component::SafePointer<SignatureEditor>(this), envelope,
         complete = std::move(complete)](const auto &dialog) mutable
        {
            if (!safe)
                return;
            auto file = dialog.getResult();
            if (file == juce::File())
                complete(object(
                    {{"ok", false}, {"code", "E_CANCELLED"}, {"message", "File selection cancelled"}}));
            else
            {
                if (envelope["action"].toString() == "save")
                    file = file.withFileExtension(".signature");
                safe->processor.dispatch(envelope, std::move(complete), file);
            }
            juce::MessageManager::callAsync(
                [safe]
                {
                    if (safe)
                        safe->chooser.reset();
                });
        });
}
