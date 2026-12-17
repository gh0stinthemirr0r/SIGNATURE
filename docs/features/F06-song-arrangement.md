# Whole-song form and orchestration

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F06 · **First delivery gate:** P03 · **Requirements:** R015, R016, R047


## Purpose

Generate a composition with development across time, not a collection of loops. Support familiar verse/chorus forms, custom forms, instrumental structures and through-composed pieces without forcing song labels onto all music.

## Hierarchical plan

Build form and section boundaries first. Establish a tonal/harmonic trajectory and a thematic inventory. Assign section energy/density targets, active instruments, foreground role and transition intent. Generate reusable motifs and their occurrences. Produce local performances in context, with access to neighboring sections and protected material. Validate both local constraints and long-range continuity.

A section has a structural ID distinct from its display name. Repeated choruses can reference one hook while having separate accompaniment and expressive choices. The final chorus can develop existing instruments without violating a no-new-instruments instruction. A bridge may change meter, key center or tempo only where authorized.

## Development operators

Supported expansion targets include exact recurrence, rhythmic variation, register transfer, accompaniment substitution, call/answer, phrase extension, reduction, controlled inversion/retrograde and transition construction. Availability is capability-specific. A motif's allowed transforms cannot contradict its lock. A locked literal hook excludes transposition even when a style would normally suggest it.

Intensity is not synonymous with more tracks, louder velocities or faster BPM. Candidate arrangers may propose contrast through register, activity distribution, harmonic spacing and temporal placement. These are interpretations evaluated through audition rather than objective emotional guarantees.

## Duration and transitions

Compute duration from the actual meter/tempo map. A requested time range is a soft target unless declared exact. If total seconds, fixed structure and tempo cannot all hold, report the conflict. Pickups, anticipations, held notes, empty measures and final endings are explicit. Do not clip cross-boundary notes simply because the next section has a different time signature.

## Long-song generation

Plan globally, generate in bounded sections, then run continuity checks at seams. Persist completed candidates but do not accept an incomplete song silently. A user may explicitly accept a partial arrangement. Late generation failure leaves the previous accepted version untouched. Chunking is an implementation detail, not permission to forget prior motifs or mutate completed locked sections.

## Acceptance song

Use the 52-bar, eight-section, nine-part reference example plus a separate 12-part acceptance composition. Verify recurring hook identity, distinct verse accompaniment, an intentional bridge reduction, specified meter and tempo changes, and exact roster. Export every part separately, reconstruct the ensemble in an independent reader and compare to the accepted score.

Scale tests cover 32/64 parts and dense polyphonic/controller data. Record memory, generation duration, playback CPU and UI behavior on named hardware; do not infer performance from simple sparse fixtures.

## Deliverables

Form planner, participation matrix, thematic plan, orchestration relationships, transition engine, full-song validation reports and listening-review rubric. F02 supplies exact time; F03/F04/F07 supply musical operators; F16 serializes parts without recomposition.
