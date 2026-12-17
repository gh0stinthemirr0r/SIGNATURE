# Exact meter, tempo and musical timeline

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F02 · **First delivery gate:** P01; extended cases P05 · **Requirements:** R005, R006, R007


## Purpose

Accept any supported, mathematically defined finite meter rather than a preset list. Preserve exact symbolic time independently of playback sample resolution, export ticks or the host's display grid. The promise is broad extensibility with honest limits—not literally infinite resources or perfect interchange for every notation.

## Musical representation

Use reduced rational quarter-note units with preserved meter identity. Store numerator, written denominator, explicit beat-unit interpretation, additive groups, accent map and scope. Positive group counts must sum to the meter numerator. A section can reference a finite ordered sequence with explicit repetition. Expand and validate before generating events.

A 7/8 bar grouped 2+2+3 and one grouped 3+2+2 share a duration but not an accent hierarchy. A bar boundary does not necessarily restart a bass pattern, terminate a sustained note or reset a motif. Those are separate policies. Fixed duration, fixed bar count and varying tempo cannot all be changed independently without consequence.

## Tempo semantics

Every BPM has a beat unit. Normalize to quarter BPM for runtime and export while displaying the original instruction. Support step changes first. Tempo ramps later specify linear-in-musical-time or linear-in-clock-time semantics and a documented integration tolerance. Metric modulation specifies which old duration equals which new duration; do not infer that every denominator change changes the pulse.

In host-follow playback, the host's available transport timing governs scheduling. In internal preview, the native timeline governs its own audition. A discrepancy is visible and never presented as exact host synchronization. This boundary follows conditional VST context availability [S03](../10-SOURCES-AND-EVIDENCE.md).

## Advanced temporal features

Independent lane meters/cycles retain a shared reference clock and explicit phase. Show alignment points only inside a bounded horizon; do not attempt an enormous least-common-multiple display. Polyrhythm specifies attack division over a shared span. Nested tuplets compose rational duration transformations. Free time uses explicit temporal spans and entry/exit rules, not a fake signature.

Non-power-of-two denominators require explicit unit semantics. Store them natively; serialize representable note times where possible. SMF signature metadata may be unavailable even if note times can be exported. Offer omit-with-text/manifest or explicitly approved notation adaptation; never substitute 4/4 silently. Tuning and meter are independent dimensions.

## Runtime conversion

Build event-to-sample schedules off the callback. Map absolute rational positions from the current tempo segment instead of accumulating rounded deltas. At a boundary, process the interval `[block_start, block_end)` so an event is emitted once. Handle seeks, loop wraps and host discontinuities using an explicit active-note policy. Note-off cleanup cannot rely solely on the editor staying open.

Use checked arithmetic and finite expansion budgets. A starting design envelope is 128 parts, 10,000 measures, 2,000,000 events and 16 tuplet nesting levels, subject to benchmarking. These are proposed safety caps, not shipping performance promises or numerical proof of support.

## Acceptance tests

Eight bars alternating 7/8 and 11/16 equal 25 quarter units. Eight 7/8 bars equal 28. At 80 dotted-quarter BPM, quarter BPM is 120. Generate nested septuplet/undecuplet cases with known fractions. Test denominator zero, negative durations, overflow, unbounded repeat, conflicting group sums, sustained notes across meter changes and seek exactly onto a tempo boundary. Compare absolute event times across all exported parts.

## Deliverables

Rational-time library, meter/tempo compiler, timeline diagnostics, independent test oracle, host adapter and export-conversion report. F16 owns target conversion; no export limitation may corrupt the native score.
