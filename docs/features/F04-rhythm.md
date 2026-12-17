# Rhythm, groove and percussion engine

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F04 · **First delivery gate:** P03 · **Requirements:** R020


## Purpose

Generate rhythmic performances that understand meter, phrase shape and other instrument roles. The system is not four independent random step sequencers sharing a BPM.

## Pattern representation

Store events on rational time plus intent masks: locked hit, locked rest, editable slot, probability, accent class and allowed displacement. A user may draw a pattern, import MIDI or describe one in language. Masks are scoped to a defined span and subdivision; a text mask cannot be interpreted without its duration context. Continuous patterns may cross measure boundaries.

Distinguish straight subdivision, swing, tuplets and expressive offsets. An eighth-note swing rule must state which subdivision it affects and where it resets. Random humanization cannot shift a hard-locked onset or push a note outside an authorized region. Capture the performed result before exporting evolving behavior.

## Coordinated generation

Generate phrase-level anchor events first, then supporting attacks and ornaments. Kick/bass alignment uses a tunable relationship: shared anchors, independent movement elsewhere. Snare can retain a recognizable phrase identity across meter changes without mechanically creating a 4/4 backbeat. Hats and percussion may supply subdivision and motion; density budgets are instrument/section-specific.

Fills lead toward named boundaries and can be explicitly prohibited near a protected pickup. Density, accent strength and note count are different controls. "More intense without busier" can change accents or phrase relationships without adding events. Intentional unison attacks are valid; accidental crowding is evaluated against the arrangement brief, not a universal ban.

## Intended drum sounds

The ensemble determines file boundaries. If kick, snare and hats are requested separately, each is a separate part and file. A single drum-kit instrument is allowed only when that independently assignable kit was requested; it is not an implicit group export. Pitch mapping for percussion is a separate profile, selectable between note-to-pad and compatible General MIDI conventions. Never force channel 10 or a program change just because a part is percussion.

## Variation and performance

Provide repeatable composed patterns, bounded variations per repetition and captured Evolve mode. Deterministic per-part seeds keep a hat regeneration from changing the kick. Ghost notes, flams and rolls require note separation and velocity bounds; an acoustic-playability mode constrains limb/physical plausibility, while electronic mode may intentionally exceed it.

## Acceptance tests

A 7/8 grouping change affects eligible accents but not measure duration. Locked rests remain silent under every random mode. Bass/kick anchor edits do not unexpectedly regenerate the lead. A fill fits before a transition and leaves a protected pickup intact. Separate percussion exports contain only their authorized notes and preserve common origin. Reject overlapping same-note retriggers when the target mapping cannot safely express them.

## Limits

Groove authenticity is a reviewed stylistic interpretation. A Euclidean spacing operator alone is not proof of a genre. Microtiming that a target PPQ cannot reproduce appears in the conversion report. Sound design such as distortion or reverb is not represented by a percussion MIDI pattern unless a specific mapped controller integration exists.
