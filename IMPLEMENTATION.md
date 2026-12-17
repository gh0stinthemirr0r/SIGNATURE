# Implementation ledger — 2026-12-17

This ledger describes source and executable evidence added after the documentation-only baseline. **The entire documented solution is not complete.** No P00–P09 exit gate is declared passed in full. P10 remains the explicitly deferred scope from the design.

## December workspace update

- The desktop editor checks the draft after a 300 ms pause. The native `plan` command compiles without replacing either score. The UI presents section lengths, normalized duration, opening meter groups and exact requested parts. The draft graphic is decorative.
- The optional `studio.section_progressions` map uses positional identifiers such as `section.2`. An override can change all pitched roles in its section. Following sections retain the voice leading they would have received from the global cycle. The editor shows mode-aware triad names and up to eight bars of the selected section.
- `studio.swing` accepts integer percentages from 50 to 75. The engine maps note starts and ends with exact rational arithmetic within complete quarters, keeping bar boundaries and incomplete quarters fixed. The generator labels scores using either new feature `signature.local.4`. Legacy defaults remain straight. Short-meter percussion fixes prevent overlapping optional hits and shorten grouped kick gates when necessary.
- The processor prepares a shared tempo map once and uses binary search to convert between position and elapsed time. Preview supports part selection, bounded ranges, loops and status without transferring a score on each poll. Section entry reattacks held and sustained notes. Loops reset voices and effects and taper over the final 4 ms. They do not continue an echo across the seam. The UI reads position about ten times per second during playback. It does not drive the audio clock.
- A/B review uses separate accepted and proposed plans. A note comparison matches IDs per part and checks onset, duration, pitch and velocity. A replacement generation can reuse IDs, so these counts are event comparisons, not musical similarity scores. Approval covers notes, plan, prompts, locks, import status and retained source. Revision is blocked while a candidate is pending. Export selection always uses accepted IDs.
- The consent check compares displayed part names in order against native state before opening the provider channel. Host recall invalidates outstanding proposals. Consent resets when the request or scope changes. Cancellation checks run during connection and message transfer.
- The development packager requires a successful verification record. The verifier checks hashes before and after the suite, including both distributed companion copies, and checks the runtime test companion against them. An interrupted verification leaves the record incomplete.

The current native UI smoke test is recorded in [workspace-ui.json](tests/evidence/workspace-ui.json). Earlier UI evidence below refers to older builds. Additional automated coverage includes scoped playback and fractional loop drift, mixed-meter swing with independent MIDI reconstruction, section isolation, identical-note proposals with different sounds, exact revision input, and a 164-change tempo map. No live provider request, external installation or FL Studio run was performed.

## Implemented components

- `engine/`: checked reduced rational time; semantic score validation; canonical prompt subset; explicit roster resolution; deterministic section/part seed streams; additive-group kick/bass anchors, sectional participation, triadic voicing and recurring scale-degree motifs; transactional candidates, digest-bound acceptance and stale-state rejection; scoped local edits and whole-part locks; bounded undo/redo; checksum-protected project persistence; strict Type 0 import; individual MIDI export and native playback preparation.
- `plugin/`: JUCE standalone and VST3 instrument; worker command dispatcher; locally bundled Svelte WebView2 editor; native file/credential dialogs; native harmonic/percussion renderer and stereo effects, streaming 24-bit WAV export; per-instance private named-pipe provider channel; host project-state serialization and recovery error reporting.
- `ui/`: Structure/Style/Include/Key/Exclude, six Creative Studio modules with independent randomization and shared recipes; descriptive genre/mood Style is retained but not interpreted by the local generator; interpreted form and exact roster; candidate acceptance/discard; part/range selection and locks; local and optional provider-assisted revision; project load/save/import; independent part export; interactive Three.js time/pitch/part scene, initial-meter grouping ring, piano roll and selection inspector; Studio/Immersive/Focus modes; disabled-readiness catalog browser.
- `services/workshop/`: bounded one-shot async Rust provider companion. This name reflects the planned repository layout; **it does not implement the research/authoring Workshop**. The companion verifies the pipe server PID and nonce, reads the key from Credential Manager, calls only the fixed OpenAI Responses endpoint, and validates one allowed edit proposal.
- `tests/`: C++ kernel tests, headless native-processor rendering and IPC tests, Python Fraction arithmetic oracle and independently implemented SMF decoding. No acceptance oracle depends on the MIDI writer's code.

## Feature coverage

| Feature | Current behavior and remaining work |
|---|---|
| F01 prompts | Local canonical subset with visible diagnostics; broad prose planning, complete grammar, source-linked plan editing and AI composition remain incomplete. |
| F02 time | Exact rational native positions, conventional additive meters, finite mixed-meter sequences, scoped step tempo and beat-unit normalization. Arbitrary reference units, lane cycles and ramps are not implemented. |
| F03 harmony | Four diatonic/modal pitch collections, shared and section-specific progressions, triads/sevenths/ninths and inversion-based voice movement. Constrained harmonic search, fixed voices and deeper reharmonization remain. |
| F04 rhythm | Additive-group accents, shared bass/kick anchors, exact eighth-note swing and scoped section density. Hit/rest masks, tuplet editing and acoustic playability remain. |
| F05 ensemble | Exact supported electronic profile roster, including explicitly named layers. Arbitrary natural-language instrument resolution, physical instrument constraints and replacement/split workflows remain. |
| F06 arrangement | Finite sections, intro/bridge/outro reduction, repeated motifs and chorus development. Reference-song thematic guarantees and listening review remain. |
| F07 motifs | Deterministic recurring scale-degree patterns. Named motif objects, occurrence locks, authorized transforms and counterpoint/canon workflows remain. |
| F08 revision | Selected part/range transforms, candidates, stale-state checks, digest-bound acceptance and whole-part locks. Dimension/event-level locks, A/B merge, richer generated note patches and conversational multi-step editing remain. |
| F09 randomization | Explicit seed, deterministic generation, thinning and velocity variation. Full Random/Chaos envelopes and Evolve capture remain. |
| F10 style library | Searchable research backlog with generation disabled. Sourced executable style profiles and dimension blending remain. |
| F11 theory | Small implemented operator vocabulary; catalog entries are not executable. Sourced theory retrieval, broader algorithms and independent musical review remain. |
| F12 artist influence | Not implemented; no profile is advertised as researched or authentic. |
| F13 Workshop | Not implemented; no research, package authoring, approval, installation or rollback path is claimed. |
| F14 engine evolution | Not implemented; the application exposes no shell, native-code hot-load or self-install path. A sandboxed reviewed build/update workflow remains. |
| F15 MIDI import | Strict single-track/single-channel Type 0 import, preserved notes and source bytes, default whole-part lock. Multi-track mapping and richer expression/timing schemas remain. |
| F16 MIDI export | One Type 0 file per selected sound part; common maps/origin/end; exact PPQ, explicit tempo rounding, safe names, completed-bundle publish without replacement. Section exports, approximation policies and fault-injected disk-full validation remain. |
| F17 playback | Native stereo audition, section loops, mute/solo, sustain chase, progress and WAV export. Host-follow, arbitrary seeking, live MIDI routing and DAW timing mismatch handling remain. No live host MIDI is emitted. |
| F18 workspace | Bundled Svelte editor, native plan checks, A/B review and accepted-only export. A limited WebView2 interaction check was performed. DPI, full keyboard coverage and editor lifecycle testing remain. |
| F19 visuals | Orbitable note constellation, zoomable piano roll, playhead, part/section filtering, pitch activity and revision-scope transfer with resource disposal and context recovery handlers. Direct note editing and measured GPU-loss recovery remain. |
| F20 provider | Native key entry/storage, authenticated one-shot IPC, data consent, fixed endpoint, structured edit validation, no retries, timeouts/cancellation and local session call cap. No live API call or model benchmark was run; full token/cost reservation and durable jobs remain. |
| F21 persistence | Atomic project replacement with prior-file backup; accepted notes, prompts, plan, source and locks; host state; checksum; in-memory undo/redo. Durable journals, version migrations, on-disk history and power-loss fault injection remain. |
| F22 expression | Neutral channel-1 notes and controllers, including internal sustain handling. Vendor mappings, tuning, MPE, keyswitches and acoustic models remain. |
| F23 accessibility | Semantic controls, labels, visible keyboard focus, on-demand rendering without continuous animation and responsive CSS. Actual screen-reader, high-DPI and multi-instance measurements remain. |
| F24 diagnostics | Stable error codes, export conversion manifests, checked state restoration and test evidence. Support bundles, full telemetry policy and host compatibility matrix remain. |

## Original measured environment (October 2026)

- Windows 11 Pro 10.0.26200, x64; Intel Core i9-14900HX, 24 cores / 32 logical processors.
- MSVC 19.44.35229, toolset 14.44.35207; Windows SDK 10.0.26100.0; CMake 4.2.1.
- JUCE 8.0.12 at `29396c22c93392d6738e021b83196283d6e4d850`.
- WebView2 SDK 1.0.3485.44; installed Evergreen runtime 154.0.4258.48.
- Node 24.21.0; Svelte 5.57.1; TypeScript 5.9.3; Vite 8.3.2; Three.js 0.186.1.
- Rust/rustc 1.98.1; dependency resolutions are recorded in Cargo.lock and package-lock.json.
- FL Studio 2026 executable version **26.1.5.5618 detected only**. Plugin loading, imports, routing and transport were not tested in it.

## Evidence boundaries

The December rebuild used CMake 4.2.1, MSBuild 17.14.60, Node 24.22.2, Vite 8.3.2 and rustc 1.98.1. The original environment inventory above is historical.

`tests/evidence/acceptance.json` records independent arithmetic/SMF tests and technical generation/export timings. `tests/evidence/verification.txt` records final build/test results. Native runtime tests compare 96,000 rendered samples across different block sizes, test stop/recall/corrupt-state behavior, and exercise the real C++/Rust pipe with a **networkless, credential-free probe**. Provider tests use synthetic response fixtures; they do not establish service access or musical usefulness.

`tests/evidence/pluginval.txt` records **pluginval 1.0.4 strictness level 5: SUCCESS**, with GUI tests skipped, sample rates 44.1/48/96 kHz and block sizes 64/128/256/512/1024. The separate Steinberg validator was not supplied and was explicitly skipped. This is a generic VST3 API/lifecycle check on the initial empty plugin state, not a populated-song FL test or editor certification. The downloaded validator archive SHA256 is `c08e61ce3b96db41636f8ec7e76f4c7e2c13ebdac7fa1b5a1f52b4f32ec715ab`.

Windows application inspection was attempted but interrupted by local user input/minimization. An isolated in-app-browser preview also failed with browser-control timeouts. Neither attempt is recorded as a passed UI test. No screenshots of unrelated windows are retained as product evidence.

## Explicit implementation choices and limits

1. The local plan format is `signature.local-plan.1`; it is **not** advertised as a complete implementation of the broader design composition-plan schema. Generated scores do conform to the baseline score schema, checked independently in Python.
2. Exact reduced rational numerator/denominator magnitudes are bounded to 10^9. JSON input is limited to 64 MiB and 64 nesting levels. Local prompts are limited to 64K characters; native bridge commands to 1 MiB. Local generation stops at 50,000 notes. These are rejection boundaries, not advertised scaling promises.
3. Score storage validates up to 128 parts and two million events within the input-size limits. Technical 12/32/64-part fixtures do not establish dense real-time or musical quality support.
4. Native audition has 128 voices and a maximum of 4096 event dispatches per callback. Harmonic and percussion synthesis has warm/bright/soft/seeded patches and stereo echo/saturation/lo-fi effects. WAV export uses the same renderer at 48 kHz, 24-bit, with a ten-minute limit. This is not a sampled instrument library or commercial-synth emulation. Dense-polyphony voice behavior and performance require more testing before release claims.
5. Full-song exports use strict exact tick conversion and a hard ending. There is no implicit quantization, notation substitution, program change, tail extension or overwrite mode.
6. Imported source channel is retained as provenance; neutral re-export uses channel 1. Unsupported expressive content is rejected. The starter finite-decimal BPM contract prevents exact import of some ordinary SMF tempo values; this is explicitly diagnosed.
7. The provider runs per request/per instance, with a current-owner pipe ACL, remote-client rejection, PID checks, random nonce, bounded frames and protocol/sequence checks. A shared per-user long-lived service is deferred. No key is placed in command-line arguments, IPC payloads, frontend state or project data.
8. The provider can propose only four scoped local operators. No-op/unsupported proposals are rejected. It has no research or tool permissions. Ten-call session and output-token ceilings are not dollar budgets or account-wide caps.
9. The [public source repository](https://github.com/gh0stinthemirr0r/SIGNATURE) and [development prereleases](https://github.com/gh0stinthemirr0r/SIGNATURE/releases) contain the Windows workspace and test evidence. Builds are unsigned. The archive includes dependency notices. No project license, installer or global VST installation is included.

## Production release blockers

Complete the missing feature work above, then run the documented Windows/FL and accessibility matrices, model evaluation and musical listening review. Select a distribution licence and signing/update custody, audit dependencies and trust boundaries, and implement/test installation, rollback and crash recovery. These are material outstanding requirements, not optional polish. The original 566 candidate catalog entries remain unresearched.


## Integrated studio direction (2026-10-07, historical)

The product direction is one connected composition, sound-design and effects workspace, with equal development priority across six areas. Unison's suite is a product-category reference, not code, data, presets or claimed algorithmic equivalence. The original exact-timing, individual-MIDI, candidate/acceptance, locks, persistence, key and structure workflows remain part of this direction.

| Area | Working in this iteration | Depth still required |
|---|---|---|
| Harmony | Shared progression selection and custom 1–16-degree cycles; triad/seventh/ninth voicings; mode-aware pitches and voice movement | Editable chord timeline, borrowing/substitution, tension controls, per-section reharmonization |
| Melody | Independent density and contour controls, recurring motifs, chord-tone anchors and arpeggio direction | Phrase editor, motif locks, call/response and richer counterpoint |
| Bass/808 | Sustained, pulse, meter-group and syncopated patterns and octave register; pitched synth bass | Glide/articulation editing, dedicated 808 envelopes and isolated one-shot export |
| Drums | Four grooves, subtle/busy section fills, section accents, synthesized kick/snare/hats/toms | Step sequencer, swing, editable per-lane fills, drum sound controls and audio/MIDI lane drag-and-drop |
| Synth | Four character choices, per-part seeded patch variation, harmonic oscillators and role envelopes, brightness and decay controls | Full patch editor, modulation/routing, broader synthesis families, preset library and patch locks |
| Effects | Stereo echo, saturation, filter/bit reduction with wet/dry mix; realtime audition and matching WAV output | Editable multi-effect chains, reverb/chorus, per-part sends, automation and loudness tools |

Studio settings live in the local plan and prompts and are applied with candidate generation/acceptance. They do not require cloud calls. Free-form Style prose remains descriptive, not executable. Aligned selected-part WAV stems now share song start/length and carry a hash manifest. Their independent effects/saturation do not sum identically to the stereo mix. Live MIDI/DAW following, Workshop and trained composition models remain incomplete. No equivalence to Unison or musical-quality certification is claimed.

Added tests cover individual control effects, preserved unrelated harmony and roster, 48 sound/effect/sample-rate combinations, finite bounded audio, callback-size independence, persisted Studio settings, and a decoded WAV comparison against audition samples. These checks do not replace listening review or DAW/UI certification. The new Studio panel was visually inspected at startup; `studio-ui.json` records this narrow smoke check and the interrupted recipe-click test. `standalone-ui.json` refers to an older build. The latest headless pluginval run passes at strictness 5; it does not certify populated-song audio, Studio interactions or a DAW.

The next studio increment adds custom degree cycles, melody contour, bass register, section fills, synth colour/decay and effect amount, plus selected-part audio stems. Automated checks cover a three-chord cycle repeating across eight bars, octave shifts, fill overlap rejection through 1/16 meter, invalid control values, zero-wet equivalence to dry audio, and decoded stem samples against isolated-part rendering with common duration and manifest hashes. Native UI interaction and listening review of these additions remain unverified.

## Cerebral interface increment (October 2026, historical)

Added a generated RGBA application icon, graphite/teal visual system, orbit/zoom/reset controls for the note constellation, duration-aware piano roll, part/section inspection, pitch-class activity and revision-scope transfer. Browser checks used both the real empty application and a separate 12-bar/6-part fixture harness. Part/section filtering, revision callback values and zoom/pan controls were observed in the browser; this is not native WebView2 interaction certification. These views expose composition data and do not infer musical intent, identify chords or follow native playback transport.
