# Repository, build and deployment plan

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Delivered versus future tree

The delivered ZIP contains documentation under `SIGNATURE/docs/` only. The following is a **proposed future source layout**, not a claim that these application modules exist:

```text
SIGNATURE/
  docs/                         # this documentation package
  plugin/                       # C++/JUCE VST3 processor, editor, host adapter
  engine/                       # C++ timing, theory, arrangement, validation, MIDI
  apps/workshop/                 # optional later Tauri shell
  services/workshop/             # Rust async provider/research/build orchestration
  ui/                           # Svelte/TypeScript static frontend
  packages/contracts/            # promoted reviewed versions of docs/contracts
  capabilities/                 # shipped reviewed local packs (not mutable user data)
  tests/                        # native, frontend, IPC, musical and host suites
  tools/                        # build, validation and release tooling
  packaging/                    # installers, notices and SBOM configuration
```

## Version and dependency policy

Pin actual compiler, SDK, JUCE, Rust toolchain, frontend lockfile, WebView2 integration and graphics versions after P00. C++20 is the language baseline proposal; CMake/MSVC on Windows is the initial build path. The Rust service uses an async runtime with explicit cancellation and bounded concurrency. The frontend builds static assets with no production development server.

Do not fetch unpinned dependencies during a release build or execute remote install scripts as part of Workshop. Record checksums, dependency licences and transitive SBOM. Review relevant current vendor terms [S19, S22–S23](10-SOURCES-AND-EVIDENCE.md). This package grants no third-party licence entitlement.

## Build graph

Validate contracts → generate typed bindings → build frontend assets → build native engine/plugin with embedded UI resources → build Rust companion → run integration checks → assemble installer. Application builds use source contracts promoted from this design after review; model-facing schema subsets are generated explicitly. Development CI can use mock provider fixtures; real provider tests require opt-in secrets and controlled cost.

## Quality lanes

Native lane: formatting, warnings-as-errors policy, static analysis, unit/property tests, fuzz harnesses, platform-appropriate sanitizers, event-scheduler performance. Rust lane: formatting, lint, tests, dependency/advisory review, cancellation/IPC tests. Frontend lane: TypeScript checks, component tests, bridge-contract tests, accessibility and visual checks. Integrated lane: plugin validation, Windows/FL tests, MIDI round trips and installer recovery.

Use actual supported tools for sanitizer/plugin validation compatibility on Windows; do not assume every Linux-oriented check runs unchanged in a production VST process. Record skipped checks and alternatives.

## Installation design

Install the VST3 to an approved plugin location; mutable projects, caches and user packs belong in per-user data directories, not beside the plugin binary. Choose WebView2 deployment with explicit missing-runtime handling. The Rust companion runs per user without administrator privileges. Code signing and update signing use a controlled release service, never model-accessible credentials.

A fresh install requires no OpenAI key. Local functionality works offline after required runtime assets are present. Uninstall leaves user compositions intact unless the user explicitly selects deletion. Upgrade/downgrade tests include old projects, old packs, multiple plugin instances and a failed interrupted update.

## Developer startup sequence

Read overview, requirements, architecture, domain model, P00 and developer handoff. Establish a repository and CI only after reviewing the immutable decisions. Implement the smallest host fixture first. Promote documentation contracts with deliberate versioning; do not treat draft JSON examples as an exhaustive API implementation.

## What not to generate

Do not create a large fake scaffold full of no-op classes and claim features are complete. Do not embed API keys, copy commercial sound libraries, bundle fonts from the authoring environment or add a combined MIDI exporter "for compatibility". Any implementation assistant must prove each vertical slice with tests before expanding scope.
