# Instrument mappings and expressive performance

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F22 · **First delivery gate:** P03; extended mappings P05 · **Requirements:** R046


## Purpose

Write for an intended instrument while allowing the user to choose the final tone afterward. Separate the composition's instrument model from a vendor-specific plugin/patch mapping.

## Mapping model

A target mapping declares channel policy, percussion note map, supported controllers, pitch-bend range, articulation keyswitches, transposition convention, note range and initialization events. It has a version and target description. A mapping is optional for neutral note export. Do not send patch-changing events by default.

Classify mappings as neutral, General MIDI-compatible or vendor-specific verified. A vendor/library name alone does not establish its current mapping. Import mapping definitions only from permitted sources and validate with that target. User maps are editable and can override proposed defaults explicitly.

## Performance versus tone

Composition can model legato/staccato note lengths, velocity patterns, sustain and phrase shape. Those choices do not guarantee a specific timbre, room sound, distortion or reverb. An instruction such as "granular shimmer" can remain a production note while musical spacing is composed appropriately; it becomes an effect command only when an actual supported integration exists.

Human-playability constraints are optional profile features. Electronic mode may intentionally permit impossible physical gestures. Profile claims such as guitar chord-shape validity require executable tests, not a label.

## Expressive interchange

Baseline export supports note on/off, velocity and authorized channel expression. Sustain/CC import in FL needs its documented workflow [S04](../10-SOURCES-AND-EVIDENCE.md). Unknown or unsupported controllers are reported. Do not transmit arbitrary SysEx. Native FL slide behavior is not assumed to transfer to VSTs [S05](../10-SOURCES-AND-EVIDENCE.md).

MPE or alternative tuning is later capability-specific support, not a guarantee of every MIDI target. For independently bending simultaneous notes, account for channel allocation and the target's pitch interpretation. Keep one file per intended sound even if that file uses several channels for expressive voices. That is not a combined multi-instrument export. Channel exhaustion requires an explicit limitation or user-approved simplification.

## Preset-free handoff

An export bundle may include an optional mapping manifest and human-readable tone suggestions. Those are not additional MIDI parts and do not force sound selection. The default path should be straightforward: import the part, assign a synth or sampler, and refine the tone. Save the mapping choice separately from the composition identity.

## Acceptance tests

Export without program/bank changes by default. Map a kick to a user-selected note without shifting its rhythm. Test sustain, bend range, keyswitch collisions and transposing instruments against known fixtures. Preserve native expressive intent when the target cannot represent it; block strict export or obtain explicit fallback approval. Replace a playback target without rewriting the composition unless a requested playability adaptation demands it.
