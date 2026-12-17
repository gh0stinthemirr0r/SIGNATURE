# Harmony and voice-leading engine

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F03 · **First delivery gate:** P03 · **Requirements:** R017


## Purpose

Create useful harmonic motion while keeping progression, voicing and performance separately editable. The engine should complete partial sequences, generate from boundaries and develop an existing progression without assuming permission to reharmonize it.

## Inputs and controls

Accept tonal center or multiple centers, mode/pitch collection, chord vocabulary, explicit chords, start/end conditions, phrase length, harmonic rhythm, register, voice count, bass contour and protected melodic events. A chord symbol is parsed into content and spelling hypotheses; ambiguous symbols are resolved visibly. Imported non-chord tones are not automatically deleted as errors.

Controls include common-tone retention, preferred voice movement, maximum leap, spacing, register overlap, extension density, dissonance handling, inversion constraints, pedal tones and harmonic rate. These are scoped to parts and sections. A functional-harmony preference is optional; modal, drone, chromatic and nonfunctional writing are separate strategies.

## Generation design

Generate a constrained harmonic skeleton, score candidate chord paths for declared goals, assign concrete voices, then apply note performance. A dynamic-programming or bounded-search voicing stage can minimize declared movement costs while satisfying locked top/bass voices. Objective weights are user-adjustable and recorded. Do not claim the mathematically lowest movement cost is necessarily the best music.

Preserve the identities of voices across chords so common tones, contrary motion and suspensions are measurable. If a note must sustain through a change, the engine handles that as a temporal constraint rather than forcing simultaneous block chords. Separate chord-change locations from measure boundaries; harmonic rhythm may be sparse, displaced or mixed.

## Cross-part coordination

A bass role can supply roots, inversions or independent lines; it is not universally constrained to root notes. The pad need not duplicate every piano pitch. Register allocation is a preference, not a ban on intentional doubling. Motif and melody constraints feed harmonic search, including permitted non-chord tones and resolutions.

A requested strict scale and an explicit outside chord can conflict. Report the conflict, offer a permitted exception or revise the requested constraint. Never relabel the chord as in-scale to pass validation. Polychords and ambiguous functions need explicit representations, not fabricated single-root certainty.

## Revision behavior

Support `preserve_progression_change_voicing`, `preserve_top_voice_revoice`, `fill_chord_slots`, `reharmonize_with_melody_lock` and `change_harmonic_rhythm`. Every operation declares what it may touch. Reharmonization produces an impact preview for dependent parts. Unapproved accompaniment repairs are not applied automatically.

## Acceptance tests

Verify common-tone locks, a fixed soprano line, held suspensions across changes, non-root bass motion, explicit end chord, varying harmonic rhythm and a partial progression with holes. Reject impossible voice-range/polyphony combinations. Demonstrate at least three musically reviewed alternatives to a fixture rather than renaming the same voicing. An imported progression in Preserve mode retains pitches and rhythmic identity unless a specific transformation is authorized.

## Scope and evidence

The initial executable vocabulary is modest and tested; the theory catalog lists expansion candidates. Style-specific musical claims require a sourced pack and review under F11/F13. No rule-set is presented as the single correct theory for all musical traditions. See the theory and evaluation catalogs for readiness states.
