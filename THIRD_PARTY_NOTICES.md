# Third-party notices

These notices identify dependencies used to build SIGNATURE for Windows x64. The upstream terms apply to their respective components. This document grants no license to SIGNATURE itself.

## Native application, plug-in and CLI

[Native notices](third-party/native.txt) include the JUCE framework notice and module header, the Steinberg VST3 SDK license, selected embedded library licenses and change notices, and both Microsoft WebView2 SDK notice files.

| Component | Build input |
| --- | --- |
| JUCE 8.0.12 | [Pinned source](https://github.com/juce-framework/JUCE/tree/29396c22c93392d6738e021b83196283d6e4d850) |
| Steinberg VST3 SDK | [SDK license included in that JUCE revision](https://github.com/juce-framework/JUCE/blob/29396c22c93392d6738e021b83196283d6e4d850/modules/juce_audio_processors_headless/format_types/VST3_SDK/LICENSE.txt) |
| FLAC, Ogg Vorbis, zlib, HarfBuzz, JPEG, libpng and SheenBidi | Embedded sources in the JUCE revision above |
| Microsoft.Web.WebView2 1.0.3485.44 | SDK package SHA-256 `bc09150b179246ac90189649b13be8e6b11b3ac200e817e18df106e1f3cf489e` |

This software is based in part on the work of the Independent JPEG Group.

The [JUCE framework notice](https://github.com/juce-framework/JUCE/blob/29396c22c93392d6738e021b83196283d6e4d850/LICENSE.md) identifies [AGPLv3](https://www.gnu.org/licenses/agpl-3.0.en.html) and [JUCE commercial terms](https://juce.com/legal/juce-8-licence/). This repository does not document a choice between those routes or establish a commercial entitlement. The framework notice lists dependencies for several platforms and formats. Inclusion in that list alone does not establish that a given library ships in these Windows binaries.

## Embedded editor and provider companion

- [Editor notices](third-party/editor.txt) cover Svelte 5.57.1, Three.js 0.186.1, non-development entries in the npm lockfile, and the Vite 8.3.2 core notice. Some entries are compiler dependencies. The installed `is-reference` and `locate-character` packages identify Rich Harris and MIT in their metadata and have no separate license file.
- [Companion notices](third-party/companion.txt) cover 93 packages in the Windows x64 normal and build dependency graph of `signature-workshop`, including procedural macros and nested license notices. The Rust standard library has a separate copyright inventory at `share/doc/rust/COPYRIGHT-library.html` in the 1.98.1 toolchain.
- The Edge WebView2 Evergreen runtime, Microsoft Visual C++ runtime, system fonts and [pluginval](https://github.com/Tracktion/pluginval) test utility are installed separately. Audition uses synthesized audio and bundles no sample library.

## Reproducing the inventory

Run these commands in the source checkout after provisioning the pinned build dependencies. The collector uses the local JUCE and WebView2 files, installed npm packages and Cargo's offline cache. It groups identical notice texts and normalizes line endings and trailing whitespace.

```powershell
python tools/collect-notices.py --check
# After changing dependencies, regenerate the notices and review the changes.
python tools/collect-notices.py
```

The source pins are in `tools/bootstrap.ps1`, `ui/package-lock.json`, `services/workshop/Cargo.lock` and `services/workshop/rust-toolchain.toml`. Review license terms and corresponding source obligations before redistribution. The collector does not audit binary contents, file-level exceptions, toolchain components, licensing eligibility or code signing.
