# Canonical musical model and semantics

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Model objectives

Represent musical intent without prematurely forcing it into a MIDI grid. Preserve identity for revision, generation provenance, imported spelling where available, timing semantics and rich native details that a target may not carry. The public schemas in `contracts/` are intentionally versioned starter contracts; the prose here is normative for cross-field semantics.

## Objects

| Object | Essential fields and rules |
|---|---|
| Project | Stable ID, schema version, current revision, accepted score, prompts, capability lockfile, optional candidate history. |
| Composition plan | Explicit ensemble, form, meter events, tempo events, tonal plan, constraints and explanation of inferred defaults. |
| Section | Stable ID, name, measure list or free-time span, entry/exit policies, thematic references. |
| Meter | Written numerator/denominator, unit definition, additive groups, symbolic duration and optional lane scope. Do not reduce away notational identity. |
| Tempo event | Rational location, BPM, declared beat duration, normalized quarter BPM, step/ramp semantics. |
| Part | Stable identity, sound-role, instrument profile, register, polyphony policy, articulation mapping, participation, locks. |
| Note | Stable ID, part ID, rational start/duration, spelled pitch or pitch reference, performance velocity/articulation, origin and optional expression. |
| Motif | Identity, canonical event pattern, occurrences and explicitly allowed transforms. |
| Constraint | Scope, hard/soft classification, origin, priority, operator, value and source spans. |
| Revision patch | Base revision, authorized parts/ranges, operations, expected hashes and candidate digest. |
| Capability | ID/version/type, exact operator dependencies, evidence, rights status, readiness and tests. |
| Export manifest | Project revision, part-to-file map, origin, PPQ, tempo conversion, warnings, hashes and conversion tolerances. |

## Rational musical time

The base unit is one quarter note. A rational is serialized as `{ "n": "7", "d": "2" }`: canonical base-10 strings, reduced fraction, positive denominator, zero as 0/1. Strings avoid JavaScript integer precision loss. Native checked arithmetic must reject overflow or excessive complexity; an arbitrary-precision representation may be used off the real-time path within explicit bounds. Prepared playback positions are converted into bounded native values before the callback.

For conventional notation, a measure n/d lasts `4*n/d` quarter notes. A 7/8 bar is 7/2 quarter units; 11/16 is 11/4. Their two-bar cycle is 25/4. Eight alternating measures therefore last 25 quarter units. Grouping arrays contain positive integer counts summing to the numerator. The written 6/8 remains distinct from 3/4 even when durations match.

For a non-power-of-two denominator, retain the written identity plus an explicit unit definition and reference pulse. The proposed literal interpretation is 1/d of a whole note only when confirmed in the plan; do not assume every user's unconventional notation carries that meaning. Unsupported interpretation is an error, not a 4/4 fallback. Free time and independent lane cycles are separate object types, not invented signatures.

## BPM normalization

Let `u` be the declared beat duration in quarter-note units and `b` its BPM. Quarter BPM is `b*u`. Therefore 80 dotted-quarter BPM normalizes to 120 quarter BPM. Duration in seconds for a constant segment of `q` quarter units is `60*q/(b*u)`.

Step tempo changes are the baseline. Later ramps must specify whether BPM changes linearly over musical position or over elapsed seconds; these are not equivalent curves. Curve integration and event-time inversion require tested numerical tolerances. SMF tempo events approximate the curve with a reported maximum time deviation. The native continuous curve remains preserved.

## Pitch and harmonic identity

A native pitch supports a MIDI semitone baseline plus spelling and optional tuning displacement. Pitch class, spelling, register and frequency are not conflated. A chord can contain explicit pitch content plus a functional label, root hypothesis and voicing choices. The label is not the only stored representation.

D Dorian is not encoded as a fake D-minor MIDI key signature. The exporter may retain a textual/modal manifest and use a conventional signature only if it is an explicitly approved approximation. Microtonal note intent remains native even when the selected playback mapping cannot realize it; conversion is gated and reported.

## Section boundaries, pickups and tails

Song coordinates may include negative pickup positions in native state. A full-song export translates all parts by the same nonnegative offset, records that shift and preserves relative positions. Do not move each part to its own first note. A user-defined hard ending prohibits musical note tails past the boundary. Otherwise a policy records note, sustain and release behavior, distinguishing MIDI note-off timing from a synth's audio release tail.

Silence is meaningful. Empty bars and inactive parts remain represented. An exported entirely silent requested part can contain metadata and a final end-of-track event; the interface explains that some hosts may display an empty import. No fake audible notes are added to force duration.

## Locks and scoped change

Lock dimensions include pitch, rhythm, velocity, articulation, harmony identity, voice-leading contour, participation and complete events. Locks reference stable IDs or explicit temporal/structural scopes. A full lock includes provenance-preserving equality where specified; a contour lock allows only its declared transforms. A named hook can be locked at exact pitches and local rhythm while occurrences have separate global locations.

When inserting measures, choose a lock coordinate policy: keep structural measure identity or keep absolute musical position. A request that would move an absolute-time lock needs explicit resolution. Retime, reharmonize and regenerate are different operations. Import never authorizes all three by default.

## Event ordering and derived output

Stable event ordering uses musical position, semantic priority and stable IDs. A same-pitch rearticulation requires note-off before the new note-on at the same tick. Controller and sustain ordering follows an explicit mapping. Distinct source events must not be merged merely because their quantized times match; collision handling is diagnosed.

All per-part exports share one project-wide conversion policy and PPQ. The canonical score is not quantized as a side effect. Schema validation checks shape; semantic validation checks referential integrity, durations, overlaps, roster, constraints and musical operator preconditions.
