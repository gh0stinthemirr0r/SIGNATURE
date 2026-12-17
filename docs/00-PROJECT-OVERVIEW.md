# SIGNATURE — project overview

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Product in one sentence

SIGNATURE is a Windows-first FL Studio VST3 composition and arrangement environment that translates **Structure, Style and Exclude** prompts into a complete, coordinated musical composition, then exports **one synchronized MIDI file per independently assignable instrument or sound part**.

It combines exact local musical rules with optional AI interpretation and a research-backed Workshop that can add persistent genres, theory techniques, instrument profiles and artist-inspired behaviors. Its Svelte interface includes an optional Three.js musical scene: expressive, cerebral and immersive without becoming the clock or obscuring the controls.

## What this package is

This is a documentation-first project foundation: requirements, architecture, feature specifications, phased delivery, contracts, catalogs, original prompt examples, developer handoff and documentation validation. It is not a compiled VST3, a finished application, a collection of researched production genre packs, or a promise that a model already meets the musical quality bar. JSON fixtures are design contracts; validation scripts check this package, not unbuilt product features.

All delivered files are under `SIGNATURE/docs/`. Start with `README.md` or the offline `index.html`. The proposed future source repository is described separately; it is not impersonated by empty application files.

## The problem and the intended experience

A creator can express a musical idea readily in natural language but still needs control over measure lengths, odd-meter sequences, harmonic intent, instrumentation and the preservation of material they like. A complete audio generation is also not the same deliverable as editable parts that can be assigned to chosen synths, samplers and instruments in a DAW.

SIGNATURE addresses that workflow. The creator specifies the form and constraints, chooses the ensemble in ordinary language, auditions a composition, revises selected material, and exports individual performances. It is not intended to replace FL Studio's production environment. Sound selection, detailed mixing and final audio production remain with the creator unless a separately scoped integration is implemented.

The product should feel like a composition partner rather than a parameter spreadsheet. However, its underlying state must remain inspectable. The user sees what the prompt was understood to mean, what changed, what was protected, and what the export can accurately represent.

## Authoritative product decisions

| Decision | Baseline |
|---|---|
| Name | SIGNATURE. This is a separate music project, not CNTRL/AUTOMATA. |
| Main interface | Three fields: Structure, Style, Exclude. Structure is not lyrics. |
| Main output | Individual `.mid` files only. No combined arrangement, conductor-only, or grouped multitrack MIDI export. |
| File boundary | One independently assignable sound part. Separate pad layers or percussion pieces get separate files when requested. |
| Ensemble | Defined through natural language; exact roster is visible and editable. No unrequested instruments. |
| Scope | Phrases through complete songs; motifs, arrangement, transitions and coordinated performances. |
| Timing | User-defined finite meters, groupings, meter sequences and explicit BPM beat units, with resource and interchange limits reported. |
| Music knowledge | Executable theory plus sourced knowledge; not only named scales or textual descriptions. |
| AI | Optional OpenAI BYOK for creative interpretation and Workshop; local engine remains usable without it. |
| Evolution | Conversation can create versioned backend capability packs; new algorithms follow controlled engineering review. |
| UI | Svelte/TypeScript in JUCE WebView2, with optional Three.js/Threlte scenes and a full non-3D path. |
| Native layers | C++/JUCE plugin and timing kernel; Rust asynchronous companion for provider orchestration and Workshop. |

Earlier proposals for combined MIDI export are superseded. A native SIGNATURE project may store all parts together internally; that is project state, not a combined MIDI deliverable.

## The main user journey

### 1. Describe

Structure specifies sections, bar counts, meters, tempo events, key centers, chord constraints, entrances and protected motifs. Style specifies the exact instrument roster plus genre, influence, performance and arrangement preferences. Exclude specifies unwanted instruments and behaviors.

Users can type friendly bracketed instructions or ordinary prose. A deterministic grammar covers supported exact directives offline. The AI-assisted path translates broader language into the same typed plan. Local-only mode does not pretend to understand unlimited prose; unsupported wording is visibly diagnosed and can be edited through structured controls.

### 2. Inspect the interpreted plan

SIGNATURE presents the expanded meter map, section lengths, normalized tempo reference, exact roster and hard constraints. Contradictory explicit instructions block the affected generation. Suggested defaults are visibly separate from user requirements. A section-specific instruction may refine a global default; it cannot silently defeat a locked requirement.

### 3. Compose and audition

A local arranger creates the structural plan, harmonic development, motifs and coordinated part performances. It uses instrument-aware operators and bounded stochastic search. Optional AI can propose new harmonic, rhythmic and melodic ideas using typed tools; the native validator checks them. A lightweight internal preview instrument provides immediate audition without hosting every third-party synth. Live MIDI routing is an additional tested workflow.

### 4. Develop the result

The user can request an emotional or technical change: make the bridge less settled, open the chorus without adding instruments, keep the bass but change the harmony around it. Edits are transactional candidates with a visible affected scope. Accepted notes do not change until the candidate is approved. Locks, instrument exclusions and section boundaries remain authoritative.

### 5. Export the parts

Every selected full-song part preserves the shared song origin, leading silence and timing map. File naming, end-of-track policy, expression compatibility and overwrite behavior are explicit. Re-export uses the accepted score; it does not call a model or regenerate notes. The user assigns the resulting files to their chosen tones in FL Studio.

### 6. Extend only when a capability is missing

Workshop researches a requested genre, technique, instrument or artist-era influence, turns supported behavior into a package, creates tests and previews, and asks for installation approval. A missing executable operator cannot be declared solved by adding a JSON label. It enters a controlled code-development workflow with review, sandboxed builds, dependency checks and rollback.

## The three intelligence layers

**Local musical engine.** Owns exact symbolic timing, chord and pitch representations, candidate generation, part relationships, constraint validation, immutable accepted scores and MIDI serialization. Deterministic replay is defined against pinned algorithms, inputs and seed streams. Audio-event scheduling never waits for a network request or browser animation.

**Knowledge and capability library.** Stores versioned concepts, references, instrument models, genre profiles, style controls, operator dependencies and evaluation cases. Status is granular: researched, technically validated, musically reviewed, available for explanation, available for analysis, available for generation. A catalog entry alone is not a working capability.

**AI composition and research partner.** Interprets expressive language, proposes bounded edits, explains observable decisions and assembles research-backed additions. Structured messages and application tools connect it to the engine; semantic and authorization checks remain independent. Relevant platform boundaries are documented in the source register [S09–S16](10-SOURCES-AND-EVIDENCE.md).

## Core musical systems

The timing system separates measure duration from accent grouping and notational identity. It accommodates changing time signatures, independent lane cycles, tuplets and later nonstandard beat-unit notation without making a sixteenth-note grid the data model. Every stated BPM carries a beat unit; quarter-note tempo is the playback/export normalization.

The harmony system separates chord progression, voicing and performance. It can generate from a tonal plan, fill a partial progression or develop existing chords while preserving melody and voice-leading. Modal, chromatic and nonfunctional approaches are explicit alternatives rather than errors to be forced into functional harmony.

The rhythm and ensemble systems coordinate kick, bass, harmony, melody and percussion through adjustable relationships. Intentional doubling is allowed. Sparse entrances and rests are first-class arrangement events. Instrument profiles describe playable range, articulation, monophony/polyphony, physical constraints and an independent playback mapping.

Song development includes recurring hooks, theme transformations, answer phrases, contrasts and transitions. Catchiness, sadness or tension are creative objectives requiring audition; they are not mathematically guaranteed qualities. Exact note preservation, roster count and meter adherence are testable requirements.

## Interface and visual identity

The default Studio workspace keeps the three prompts, roster, timeline and revision actions legible. A focused mode works without 3D. An immersive mode reveals meter rings, instrument ribbons, voice-leading connections and section development. Visual selection can scope a musical request, but moving the camera cannot edit notes.

Visuals use accepted score data and playback events. They must not pretend to visualize hidden model thoughts or an audio spectrum when no audio analysis exists. A GPU failure must leave export and ordinary editing available. See [F18](features/F18-workspace.md), [F19](features/F19-visualization.md) and [F23](features/F23-accessibility-performance.md).

## Architecture in brief

The C++ processor holds immutable playback snapshots. A native worker performs generation and export. The Svelte interface sends versioned commands through an allowlisted JUCE bridge. A per-user Rust service handles asynchronous provider requests and Workshop jobs over authenticated local IPC. Browser content never receives an API secret or unrestricted file access. A Tauri shell may later expose the same Workshop independently; it is not the VST3 host adapter.

The production frontend ships as local compiled assets. WebView2 deployment, Three.js capability detection and FL-specific routing are feasibility gates, not assumptions. Verified external boundaries are separated from design choices in [the evidence register](10-SOURCES-AND-EVIDENCE.md).

## Delivery philosophy

Phase 00 proves the host, webview and individual-file import path. Phase 01 builds exact timing and round-trip export before decorative visuals. Phases 02–04 produce the first private musical vertical slice: the three-field interface, whole-song ensemble generation and creative AI revision. Phases 05–08 broaden theory, researched catalogs, Workshop and the immersive UI, with controlled engine authoring. Phase 09 hardens release. Phase 10 contains explicitly deferred platform and ecosystem expansion.

Each phase has concrete deliverables, tests and a stop condition. There are no calendar promises. The first public release must not advertise the total candidate catalog as supported or claim zero musical errors based on schema validity.

## Non-goals and boundaries

SIGNATURE does not ship a Suno clone, use an undocumented Suno API, promise exact reproduction of named recordings, guarantee global originality, render an artist's voice, or automatically control every synth in FL Studio. It does not replace the host tempo map merely by reading host transport. It does not install arbitrary model-generated native code in a running plugin. It does not require a cloud key for replaying, editing locally or exporting accepted music.

The initial product is Windows x64 and FL Studio first. Other DAWs and operating systems require their own compatibility gates. Alternate tunings, notation exports, full audio analysis and native sound-production integrations are capability-specific extensions, not implied by a broad genre label.

## Definition of success

A user can describe a complete mixed-meter song with an exact roster; generate coordinated parts; preserve a hook and bass; revise selected percussion through conversation; save/reopen offline; and export precisely one aligned file for every selected part. Timing limits, unsupported instructions and missing capabilities are visible. The UI remains usable with motion disabled, cloud unavailable and the editor reopened. Workshop additions can be inspected, tested, installed and rolled back without silently changing existing projects.

That is the foundation: the ease of an expressive prompt, the precision of an inspectable musical score, and complete freedom to choose the sounds afterward.
