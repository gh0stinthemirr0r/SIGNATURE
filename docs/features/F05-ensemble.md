# Natural-language instrument roster and ensemble

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F05 · **First delivery gate:** P02; detailed orchestration P03 · **Requirements:** R009, R010, R018


## Purpose and invariant

Natural language defines the exact instrument roster. One independently assignable sound part becomes one stable Part object and one MIDI file at export. Part counts are not restricted by MIDI's channel count in the native composition model.

## Roster resolution

Resolve requests into a visible table: name, role, intended instrument, register, participation and output separation. "Three pads: low foundation, moving middle, high shimmer" creates three parts. "Piano with left and right hands together" creates one polyphonic part. "Lead and rhythm guitar separately" creates two. "No strings" blocks the relevant family, while a named synth-string patch may need clarification in the interpreted plan rather than a hidden semantic assumption.

When the user explicitly says "exactly these", generation cannot add a countermelody instrument, shaker or duplicate bass just because the style recommends it. Suggestions are displayed outside the active roster. A vague request may produce a proposed roster, but the resolved plan makes it visible before commitment.

## Instrument profile

Each profile separates musical role, performance model and target mapping. It contains playable range, comfortable range, transposition convention, pitch/polyphony behavior, articulation set, physical constraints, tuning and rhythmic capabilities. Profiles declare which checks are implemented, not just prose such as "realistic guitar".

Guitar may use strings, frets and tunings; piano may use hand-span constraints; winds may use phrase/breath constraints; electronic profiles can intentionally bypass human limits. These are planned models requiring fixture tests. Do not assign a playable-quality badge until tested with appropriate expertise.

## Ensemble coordination

Build a section-by-part participation matrix. Silence and late entry are first-class. Assign foreground/support roles, register preferences and inter-part relationships. Two parts may share a motif intentionally, but every layer should have a declared purpose. Bass layers need complementary rhythm/range policies when requested; no automatic high-pass filtering is implied because this is MIDI composition.

## Editing operations

Add, remove, replace, split, join voices within a single intended part, rename, mute, solo, constrain and selectively regenerate. Removing a part does not redistribute its function without approval. Replacing piano with marimba is a rewrite candidate respecting the new performance model, not only a track rename. Splitting a part creates explicit new IDs with source lineage; accepted original material remains recoverable in history.

## Acceptance tests

Resolve exact rosters of 3, 9, 12, 32 and 64 parts; label larger tests as capacity measurements until passed. Produce no extra parts in a genre conflict. Verify a silent-in-verse lead enters at the required section. Confirm three pad layers remain separately exportable. Retain all unaffected parts on replacement. Preserve original names while safely generating unique filenames.

## Failure handling

An unsupported instrument can be drafted as a generic pitched/percussion part only with a visible limitation and user approval; the application does not claim authentic performance. A request needing a new profile can open Workshop. Invalid target mappings do not prevent editing the native score, but block unsupported expressive export until resolved.
