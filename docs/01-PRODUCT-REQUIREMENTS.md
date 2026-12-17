# Product requirements and scope

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## How to read this baseline

MUST statements are acceptance obligations for the completed scope, not claims of implementation. Phase assignments identify the first gate expected to demonstrate the requirement; some deepen later. Product decisions from the conversation outrank optional implementation suggestions. A later decision record must explain any change.

## Immutable experience constraints

Individual files only; exact natural-language instrument roster; Structure/Style/Exclude; complete coordinated music; exact timing where representable; protected user material; optional AI; reversible capability evolution; readable controls even with visuals disabled.

No feature may reintroduce a combined arrangement export through an "advanced" setting, a conductor-only file or an implicit group export. Shared timing information belongs inside each part and/or in a non-MIDI manifest. One part may contain polyphonic voices belonging to that intended instrument.

## Traceable requirements

| ID | Area | Requirement | Feature | First gate |
|---|---|---|---|---|
| R001 | Product | Use SIGNATURE as the project name; keep unrelated products separate. | [F18](features/F18-workspace.md) | P00 |
| R002 | Prompts | Expose Structure, Style and Exclude as the primary composition inputs. | [F01](features/F01-prompt-language.md) | P02 |
| R003 | Prompts | Interpret bracketed sections and prose; display a typed interpreted plan. | [F01](features/F01-prompt-language.md) | P02 |
| R004 | Prompts | Diagnose contradictions and unknown instructions instead of silently ignoring them. | [F01](features/F01-prompt-language.md) | P02 |
| R005 | Timing | Represent user-defined finite meters and sequences with exact symbolic fractions. | [F02](features/F02-meter-tempo.md) | P01 |
| R006 | Timing | Separate meter identity, duration, grouping, accents and lane cycles. | [F02](features/F02-meter-tempo.md) | P05 |
| R007 | Timing | Honor explicit BPM with a defined beat unit and deterministic tempo map. | [F02](features/F02-meter-tempo.md) | P01 |
| R008 | Timing | Expose interchange or host limitations before conversion; no silent simplification. | [F16](features/F16-midi-export.md) | P01 |
| R009 | Ensemble | Resolve the exact requested instruments and independently assignable sound parts. | [F05](features/F05-ensemble.md) | P02 |
| R010 | Ensemble | Do not add unrequested instruments, even when a style suggests them. | [F05](features/F05-ensemble.md) | P02 |
| R011 | Export | Export one MIDI file per selected sound part, never a combined or grouped arrangement. | [F16](features/F16-midi-export.md) | P01 |
| R012 | Export | Preserve the shared origin, leading rests, timing maps and accepted event data. | [F16](features/F16-midi-export.md) | P01 |
| R013 | Export | Export and re-export without model calls or musical regeneration. | [F16](features/F16-midi-export.md) | P01 |
| R014 | Export | Allow per-part section exports with explicit origin and boundary handling. | [F16](features/F16-midi-export.md) | P05 |
| R015 | Composition | Generate coordinated whole songs, not unrelated loops pasted to length. | [F06](features/F06-song-arrangement.md) | P03 |
| R016 | Composition | Model entrances, rests, transitions, repeated themes and section development. | [F06](features/F06-song-arrangement.md) | P03 |
| R017 | Composition | Separate harmony, voicing and performance with preservation controls. | [F03](features/F03-harmony.md) | P03 |
| R018 | Composition | Create instrument-aware performances and inter-part relationships. | [F05](features/F05-ensemble.md) | P03 |
| R019 | Composition | Support hooks, motifs, countermelodies and scoped thematic development. | [F07](features/F07-motifs.md) | P03 |
| R020 | Composition | Support locked hit/rest masks and coordinated bass/percussion behavior. | [F04](features/F04-rhythm.md) | P03 |
| R021 | Creativity | Translate expressive requests into actual reversible musical edits. | [F08](features/F08-creative-revision.md) | P04 |
| R022 | Creativity | Validate edit scope and preserve locked and unaffected material. | [F08](features/F08-creative-revision.md) | P04 |
| R023 | Creativity | Offer alternatives and combine compatible candidate edits under user control. | [F08](features/F08-creative-revision.md) | P04 |
| R024 | Creativity | Distinguish hard constraints from soft creative objectives. | [F01](features/F01-prompt-language.md) | P02 |
| R025 | Randomization | Generate, Mutate, Explore, Full Random and bounded Chaos respect locks. | [F09](features/F09-randomization.md) | P05 |
| R026 | Randomization | Persist seed streams, algorithms, accepted results and evolution captures. | [F09](features/F09-randomization.md) | P05 |
| R027 | Library | Provide a large searchable genre/style catalog with honest readiness states. | [F10](features/F10-genre-library.md) | P05 |
| R028 | Library | Blend styles by musical dimension without claiming unsupported authenticity. | [F10](features/F10-genre-library.md) | P05 |
| R029 | Theory | Maintain deep sourced knowledge and independently tested executable theory. | [F11](features/F11-theory-library.md) | P05 |
| R030 | Influence | Support artist/era-specific researched traits with no voice-cloning implication. | [F12](features/F12-artist-influence.md) | P06 |
| R031 | Workshop | Use natural language to research and write persistent backend capability packages. | [F13](features/F13-workshop-authoring.md) | P06 |
| R032 | Workshop | Install only validated approved packs with versioning and rollback. | [F13](features/F13-workshop-authoring.md) | P06 |
| R033 | Workshop | Route missing algorithms into reviewed, sandboxed code-development jobs. | [F14](features/F14-workshop-engine.md) | P08 |
| R034 | Workshop | Separate research, configuration writes and executable code permissions. | [F14](features/F14-workshop-engine.md) | P08 |
| R035 | Import | Preserve imported MIDI material by default; transformation is explicit. | [F15](features/F15-midi-import.md) | P05 |
| R036 | AI | Make OpenAI BYOK opt-in and preserve local generation/playback/export. | [F20](features/F20-ai-provider.md) | P04 |
| R037 | AI | Never expose keys to frontend code, project files, packs, logs or exports. | [F20](features/F20-ai-provider.md) | P04 |
| R038 | AI | Enforce request budgets, bounded retries, cancellation and data transparency. | [F20](features/F20-ai-provider.md) | P04 |
| R039 | Runtime | Keep network, filesystem, generation and UI work off real-time processing. | [F17](features/F17-playback.md) | P00 |
| R040 | Runtime | Provide an audition path without requiring arbitrary third-party plugin hosting. | [F17](features/F17-playback.md) | P02 |
| R041 | Runtime | Do not claim host tempo/Playlist control from VST timing context. | [F17](features/F17-playback.md) | P00 |
| R042 | UI | Use a Svelte/TypeScript embedded interface in the C++/JUCE VST3. | [F18](features/F18-workspace.md) | P00 |
| R043 | UI | Add meaningful optional Three.js visuals linked to score and playback. | [F19](features/F19-visualization.md) | P07 |
| R044 | UI | Provide Studio, Immersive and Focus modes with full non-3D usability. | [F23](features/F23-accessibility-performance.md) | P07 |
| R045 | Persistence | Reopen accepted arrangements offline without regeneration or dependency drift. | [F21](features/F21-persistence.md) | P01 |
| R046 | Expression | Separate intended instrument performance from tone and vendor mapping. | [F22](features/F22-expression.md) | P03 |
| R047 | Quality | Verify 12-part songs and test 32/64-part scaling before advertising support. | [F06](features/F06-song-arrangement.md) | P09 |
| R048 | Quality | Record measured compatibility; distinguish design fixtures from product tests. | [F24](features/F24-diagnostics.md) | P09 |
| R049 | Safety | Isolate untrusted sources and imported content from privileged tool instructions. | [F13](features/F13-workshop-authoring.md) | P06 |
| R050 | Safety | Sign/review updates, block unsafe pack paths and keep executable builds isolated. | [F14](features/F14-workshop-engine.md) | P09 |

## Acceptance precedence

Safety/resource bounds and explicit export contract cannot be overridden by a style. Explicit locks cannot be overridden by broad creative direction. A scoped instruction can override an ordinary inherited default only when the plan displays that result. Conflicting explicit hard requirements yield diagnostics and block only the affected operation. User approvals amend requirements through a recorded revision; model guesses do not.

## What must remain configurable

Instrument roster, part separation, section form, meter/tempo map, tonal plan, voice-leading preferences, generation seed, mutation scope, density limits, provider consent, rendering quality and export mappings must not be hardcoded to the demonstration song. No single genre is the universal default.

## Product boundaries

MIDI-first does not mean a built-in audio production suite. Guide vocal notes do not synthesize singing. An artist profile does not confer endorsement or permission to redistribute source material. A pitch set is not a complete account of a musical tradition. A supported symbolic meter is not automatically supported by FL's display or SMF metadata. Performance targets are not claims of measured capability.

## Definition of done for a feature

Its contract, implementation, unit/property tests, applicable host tests, failure behavior, privacy behavior, migration implications and user help are complete. The registry advertises only tested operations. A feature that merely produces a plausible explanation or valid JSON is not done.
