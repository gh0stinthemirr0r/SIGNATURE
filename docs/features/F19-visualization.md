# Three.js cerebral musical visualization

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F19 · **First delivery gate:** P07 · **Requirements:** R043


## Purpose

Make the composition visually explorable through meaningful animated geometry. The desired feel is trippy, cerebral and refined, but control readability and musical trust take precedence. Three.js is a rendering layer, not the musical intelligence or clock.

## Scene vocabulary

Meter rings show division, additive grouping and cycle phase. Instrument ribbons show each part's activity, sustained notes, gaps and role changes. Harmonic connections show concrete voice motion and retained notes. An arrangement landscape shows section boundaries and participation. Revision overlays compare proposed and accepted events while protected material stays visibly anchored.

Every visual encoding needs a legend and an accessible nonvisual equivalent. Color alone cannot identify parts. Do not map an uncertain harmonic analysis into a visually authoritative fact without confidence labeling. A decorative texture may be allowed, but it is not described as analysis.

## Interaction

Select a ribbon to scope a part. Select a time region to scope a creative instruction. Inspect notes and source relationships. A camera orbit or layout drag changes the view only. Musical edits use explicit commands, preview and undo. Multi-selection must match the native authorization envelope exactly.

Start with meter rings and ribbons; add more complex harmonic landscapes after validating usefulness. Do not make the first release depend on full GPU-heavy postprocessing or spatial navigation for ordinary editing.

## Rendering architecture

Use Three.js WebGL2 with capability detection and an immediate 2D fallback [S17](../10-SOURCES-AND-EVIDENCE.md). Evaluate Threlte for Svelte integration; controlled render modes can reduce idle redraw [S18](../10-SOURCES-AND-EVIDENCE.md). The selected release pins compatible versions. WebGPU is a later evaluation, not a requirement.

Receive bounded playback/score updates; interpolate display position locally without controlling event emission. Batch geometry, limit transparent layers and shader complexity, use level of detail, dispose resources and cap device-pixel ratio. Stop rendering when hidden. Rebuild GPU resources after context recovery from canonical state, not by re-generating music.

## Performance and truthfulness

Offer economical, balanced and expressive settings with measured budgets. Target 30 fps in ordinary Studio animation and optional 60 fps on suitable hardware, not guarantees. A single static frame is acceptable when motion is disabled. Enforce per-instance budgets so multiple plugin windows do not each assume the whole GPU.

The initial scene reflects score and event data, not the final synth's actual audio. Audio-reactive spectra require an explicit future audio-analysis input. Generation activity indicators show real pipeline stages, never purported hidden AI thoughts.

## Acceptance tests

Display exact 2+2+3 versus 3+2+2 grouping; verify section boundary changes agree with native positions. Simulate GPU loss and preserve export/editing. Measure hidden-window rendering, multiple instances and context recreation. Test reduced motion, contrast, keyboard selection and text alternatives. Prove pointer manipulation cannot modify musical events without an explicit action.
