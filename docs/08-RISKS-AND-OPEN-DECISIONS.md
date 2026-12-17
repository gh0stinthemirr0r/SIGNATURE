# Risk register and open decisions

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Highest-impact risks

| Risk | Consequence | Mitigation / decision gate |
|---|---|---|
| FL VST3 MIDI-output behavior differs from assumptions | Live preview routing fails | P00 proof; internal preview and individual export remain core. Never add combined output as a hidden fallback. |
| FL import does not apply every tempo/meter/controller detail automatically | Parts appear misaligned or lose expression | Separate workflow tests, explicit import guide and timing manifest. |
| Unlimited-meter language exceeds format/runtime limits | Misleading precision claim | Rational native state, resource caps, explicit conversion diagnostics and strict-export blocking. |
| AI produces plausible but incorrect theory | Wrong notes or violated locks | Independent semantic validators, verified operator vocabulary and listening evaluation. |
| Catalog breadth outpaces musical quality | Hundreds of labels masquerade as support | Backlog/readiness separation; release only reviewed executable packs. |
| Generated native code is unsafe | Host crash or system compromise | Isolated builds, independent tests, human review, signed between-session installation. |
| Webview/3D consumes DAW resources | Audio dropouts or unusable UI | Separate scheduling, bounded concurrency, quality tiers and full Focus mode. |
| Vendor mappings are undocumented or change | Wrong articulations or patch changes | Neutral default, versioned verified mappings and no automatic Program Change. |
| Project dependency drift | Reopening changes the song | Persist accepted notes and pin/embed permitted pack versions. |
| Source-use or licensing assumptions are wrong | Distribution and rights problems | Evidence/rights records, qualified review and no automatic redistribution. |
| Too many implementation languages increase maintenance | Slow integration and duplicate logic | One C++ musical core, narrow IPC contracts, Rust only for async services, shared Svelte components. |

## Open decisions to resolve in P00

Exact FL Studio build and audio driver; JUCE/SDK/compiler/frontend versions; plugin classification and output routing; WebView2 deployment mode; preview palette/asset licensing; native credential UI choice; final IPC transport details; chosen distribution licence; source repository/CI location; signature/update trust custody.

## Decisions to resolve with measured evidence

Provider model defaults and price tables; allowed generation concurrency; numerical/event-size caps; shipping part-count claim; pixel ratio and shader budgets; which launch catalog candidates become reviewed packs; advanced tuning/MPE targets; quality thresholds for creative candidate evaluation.

## Not open for accidental reinterpretation

Name SIGNATURE. Individual MIDI files only. Exact requested roster. Structure/Style/Exclude. Preserve user material and explicit timing. Optional cloud. Clear separation between musical revision and capability development. Full usability without 3D. No claim that this documentation ZIP is a compiled plugin.

## Decision-change process

Create a decision record with reason, affected requirements, migration/test impact and user approval when changing a product constraint. Do not overwrite historical rationale. Technical alternatives can be revised when evidence warrants; product invariants require explicit agreement. Record unsupported behavior honestly rather than suppressing diagnostics to pass a demo.
