# Sources, evidence and external boundaries

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Evidence policy

The following official project/vendor documentation was retrieved on 2026-10-02. These entries support narrow external facts. Most of this package is proposed SIGNATURE behavior, not a claim made by a vendor. Library versions, licence terms, model availability and host behavior must be rechecked at implementation/release. No source grants access to the user's accounts or proves a product feature works.

Links are provided for precise verification; no third-party documents or libraries are redistributed.

## S01 — JUCE WebBrowserComponent options

Source: [JUCE WebBrowserComponent options](https://docs.juce.com/master/classjuce_1_1WebBrowserComponent_1_1Options.html) · retrieved 2026-10-02.

**Verified boundary:** Bundled-resource delivery, WebView2 selection, and native integration are documented. Use only trusted local UI content with privileged integration.

**Limit for this project:** UI boundary; not a tested SIGNATURE implementation.

## S02 — JUCE WebView user-interface overview

Source: [JUCE WebView user-interface overview](https://juce.com/blog/juce-8-feature-overview-webview-uis/) · retrieved 2026-10-02.

**Verified boundary:** JUCE describes web interfaces and communication with native plugin code.

**Limit for this project:** Version pinning and host validation remain Phase 00 work.

## S03 — VST3 ProcessContext

Source: [VST3 ProcessContext](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/structSteinberg_1_1Vst_1_1ProcessContext.html) · retrieved 2026-10-02.

**Verified boundary:** Host musical position, tempo, and time-signature fields are conditional context information.

**Limit for this project:** Reading these values does not provide control of the host tempo or Playlist.

## S04 — FL Studio MIDI import

Source: [FL Studio MIDI import](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/automation_midiimport.htm) · retrieved 2026-10-02.

**Verified boundary:** FL imports .mid files; Realign events removes leading space. Time-signature import and separate controller-event import options are documented.

**Limit for this project:** Actual Piano Roll, Channel Rack and File-menu workflows must be tested independently.

## S05 — FL Studio Piano Roll

Source: [FL Studio Piano Roll](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/pianoroll.htm) · retrieved 2026-10-02.

**Verified boundary:** FL exposes note editing, timing grids and native note behaviors; native slide behavior is not a universal VST/MIDI articulation.

**Limit for this project:** SIGNATURE must not promise exact transfer of FL-specific note flags.

## S06 — FL Studio plugin wrapper

Source: [FL Studio plugin wrapper](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/plugins/wrapper.htm) · retrieved 2026-10-02.

**Verified boundary:** The wrapper documents MIDI-port routing controls.

**Limit for this project:** No assumption of unrestricted creation or control of other instrument plugins.

## S07 — Mido Standard MIDI Files documentation

Source: [Mido Standard MIDI Files documentation](https://mido.readthedocs.io/en/stable/files/midi.html) · retrieved 2026-10-02.

**Verified boundary:** Type 0 is a single-track file; events use delta ticks and ticks per beat.

**Limit for this project:** Mido is an independent test reader, not the production C++ engine.

## S08 — Mido meta-message definitions

Source: [Mido meta-message definitions](https://mido.readthedocs.io/en/stable/meta_message_types.html) · retrieved 2026-10-02.

**Verified boundary:** Tempo is encoded in integer microseconds per quarter note. Meter and key metadata have finite encodings.

**Limit for this project:** Native modal, microtonal and nonstandard-meter semantics can exceed those metadata fields.

## S09 — OpenAI Structured Outputs

Source: [OpenAI Structured Outputs](https://developers.openai.com/api/docs/guides/structured-outputs) · retrieved 2026-10-02.

**Verified boundary:** Structured Outputs constrain supported output schemas, but semantic mistakes remain possible.

**Limit for this project:** Use provider-specific schema adapters plus independent musical validation.

## S10 — OpenAI function calling

Source: [OpenAI function calling](https://developers.openai.com/api/docs/guides/function-calling) · retrieved 2026-10-02.

**Verified boundary:** Models request application-defined tools; the application decides whether and how they execute.

**Limit for this project:** No raw shell or arbitrary filesystem authority in composition tools.

## S11 — OpenAI web search

Source: [OpenAI web search](https://developers.openai.com/api/docs/guides/tools-web-search) · retrieved 2026-10-02.

**Verified boundary:** Web search can return sources and citation information.

**Limit for this project:** Research availability and data handling depend on the selected model/tool combination.

## S12 — OpenAI data controls

Source: [OpenAI data controls](https://developers.openai.com/api/docs/guides/your-data) · retrieved 2026-10-02.

**Verified boundary:** API content is not used for training by default absent opt-in; retention and feature-specific exceptions still apply.

**Limit for this project:** store:false is not a zero-retention guarantee. Recheck current account and endpoint conditions.

## S13 — OpenAI agent safety

Source: [OpenAI agent safety](https://developers.openai.com/api/docs/guides/agent-builder-safety) · retrieved 2026-10-02.

**Verified boundary:** Untrusted content, prompt injection and privileged tools require explicit safety boundaries.

**Limit for this project:** A structured format alone is not a security boundary.

## S14 — OpenAI evaluation guidance

Source: [OpenAI evaluation guidance](https://developers.openai.com/api/docs/guides/evaluation-best-practices) · retrieved 2026-10-02.

**Verified boundary:** Task-specific evaluation should include human judgment and representative cases.

**Limit for this project:** Do not treat an automated musical score as proof of emotional success.

## S15 — OpenAI API-key safety

Source: [OpenAI API-key safety](https://help.openai.com/en/articles/5112595-best-practices-for-api-key-safety) · retrieved 2026-10-02.

**Verified boundary:** Developer secrets should not be exposed in client code or repositories.

**Limit for this project:** A user-supplied desktop key also needs native credential handling; local malware remains a risk.

## S16 — ChatGPT and API billing

Source: [ChatGPT and API billing](https://help.openai.com/en/articles/9039756-managing-billing-for-chatgpt-and-the-api-platform) · retrieved 2026-10-02.

**Verified boundary:** ChatGPT and API billing are separate systems.

**Limit for this project:** No current model price or subscription allowance is assumed in the plan.

## S17 — Three.js WebGLRenderer

Source: [Three.js WebGLRenderer](https://threejs.org/docs/pages/WebGLRenderer.html) · retrieved 2026-10-02.

**Verified boundary:** The current WebGLRenderer requires WebGL2.

**Limit for this project:** Capability detection and a non-3D fallback are mandatory.

## S18 — Threlte render modes

Source: [Threlte render modes](https://threlte.xyz/docs/learn/basics/render-modes/) · retrieved 2026-10-02.

**Verified boundary:** Threlte provides continuously running and controlled rendering modes.

**Limit for this project:** Evaluate compatibility with pinned Svelte and Three.js versions before adoption.

## S19 — Microsoft WebView2 distribution

Source: [Microsoft WebView2 distribution](https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution) · retrieved 2026-10-02.

**Verified boundary:** Microsoft documents Evergreen and Fixed Version runtime distribution approaches.

**Limit for this project:** Installer/runtime patch strategy must be selected and tested.

## S20 — Svelte overview

Source: [Svelte overview](https://svelte.dev/docs/svelte/overview) · retrieved 2026-10-02.

**Verified boundary:** Svelte provides a compiled component interface model.

**Limit for this project:** Static bundled assets, not a remotely hosted development server, are the production target.

## S21 — Tauri architecture

Source: [Tauri architecture](https://v2.tauri.app/concept/architecture/) · retrieved 2026-10-02.

**Verified boundary:** Tauri combines a Rust core and webview for standalone applications.

**Limit for this project:** Tauri is optional for a companion desktop app, not the VST3 wrapper.

## S22 — JUCE licence agreement

Source: [JUCE licence agreement](https://juce.com/legal/juce-8-licence/) · retrieved 2026-10-02.

**Verified boundary:** JUCE publishes licence terms that must be reviewed for the chosen distribution model.

**Limit for this project:** No legal clearance or licence entitlement is asserted by this package.

## S23 — VST3 SDK repository licence

Source: [VST3 SDK repository licence](https://raw.githubusercontent.com/steinbergmedia/vst3sdk/master/LICENSE.txt) · retrieved 2026-10-02.

**Verified boundary:** The retrieved SDK licence text is MIT.

**Limit for this project:** Review the pinned SDK, dependencies, notices and branding requirements before release.

## S24 — Suno Exclude guidance

Source: [Suno Exclude guidance](https://help.suno.com/en/articles/3161921) · retrieved 2026-10-02.

**Verified boundary:** Suno documents an Exclude field for unwanted elements.

**Limit for this project:** SIGNATURE borrows a familiar interaction pattern; it does not use or depend on Suno APIs or claim syntax compatibility.

## S25 — Reduced-motion preference

Source: [Reduced-motion preference](https://developer.mozilla.org/en-US/docs/Web/CSS/Reference/At-rules/@media/prefers-reduced-motion) · retrieved 2026-10-02.

**Verified boundary:** The web platform exposes an operating-system reduced-motion preference.

**Limit for this project:** SIGNATURE must also offer its own persistent motion controls.

## Research and technical verification gaps

Exact installed FL Studio version, audio driver, usable VST3 MIDI-output configuration, WebView2 fleet behavior, target plugin articulation maps, developer licence selection, provider model IDs and pricing remain unverified. No PDF analysis or inaccessible repository was used to make an implementation claim. Artist/genre candidate catalogs are planning data, not researched evidence packs. A future pack must maintain its own per-claim sources and rights record.
