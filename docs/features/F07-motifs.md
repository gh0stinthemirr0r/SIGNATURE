# Melody, hooks, motifs and counterpoint

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F07 · **First delivery gate:** P03 · **Requirements:** R019


## Purpose

Make melodic identity durable. A memorable hook is a creative aim; exact recurrence, contour preservation and allowed transformation are enforceable behaviors. Support lead lines, bass motifs, countermelodies, canons and guide-vocal arrangements without synthesizing a singer.

## Motif model

Store a canonical pattern with stable note identities, interval/contour descriptors, rational rhythm and phrase boundaries. Occurrences reference the motif plus authorized transforms and offsets. Literal locks preserve exact pitch and local onset/duration. Contour-only locks allow changes only within a declared constraint set. A transform that changes the locked dimension must be rejected.

Define foreground and supporting motifs separately. A drum motif can recur rhythmically without being treated as a pitched melody. The same motif may migrate between instruments only with explicit permission and performance-range checks. A bass identity can remain protected while inner harmony develops.

## Melody generation

Inputs include register, phrase span, pitch collection, chord context, rhythmic vocabulary, repetition/contrast target, note-density bounds and target cadence/arrival. Non-chord tones are intentional objects with appropriate style-specific behavior, not automatic scale errors. Melodic novelty is checked against available local references and prior candidates, not asserted globally.

Offer multiple candidates differing in contour, rhythm or phrase architecture. Do not produce ten nearly identical samples and call them diverse. Candidate summaries explain observable changes. The system may prefer clarity and recurrence under "catchy" but must not advertise a guaranteed hit or a universal catchiness score.

## Counterpoint and vocal guides

Counterline generation considers rhythmic overlap, register, imitation and movement relationships. Classical species rules may be selected as a scoped theory pack; they are not imposed on all genres. Canon delays are exact rational durations and may cross bar boundaries. Polyphonic voice IDs remain stable for review.

For vocal guides, expose range, phrase lengths, rests and independent harmony roles. Each requested guide voice exports separately. No lyrics field is introduced into the primary three-prompt workflow and no real singer's timbre is promised. Lyric alignment or actual singing is an explicitly separate future feature.

## User operations

Name/protect a hook; import a melody and arrange around it; create an answer phrase; develop a motif only in the final section; generate a countermelody in selected gaps; move accompaniment without altering foreground notes. User approval can relax a lock but broad creative requests cannot do so.

## Acceptance tests

Repeat Hook A with identical pitch/rhythm in three sections. Reject a reharmonization that alters locked guide notes. Create a canon with a rational delay and correct boundary handling. Confirm independent exported guide files remain aligned. Compare contour-only and literal-lock behavior. Evaluate foreground competition through both declared overlap rules and human audition, keeping those results distinct.
