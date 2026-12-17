# Controlled randomization and variation

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F09 · **First delivery gate:** P05; seed foundations P01 · **Requirements:** R025, R026


## Purpose

Provide surprise with control. Randomization must be musically bounded, reproducible within defined conditions and subordinate to locks, exact structure, selected instruments and exclusions.

## Modes

Generate creates a new candidate within the current plan. Mutate makes limited changes to approved material. Explore proposes meaningfully different treatments of the same brief. Full Random selects unbound structure/style parameters from a user-approved envelope. Chaos relaxes designated soft preferences only; it never disables safety caps, exact roster, locked material or the individual-export contract.

An envelope can specify permitted meters, chord collections, section-count ranges, density limits, rhythmic vocabulary and instrument choices. The roster remains fixed unless the user explicitly authorizes choosing one, in which case the resolved roster is visible before musical commitment. No implied new instruments in a fixed-ensemble project.

## Reproducibility model

Persist a root seed, algorithm version, deterministic configuration, capability versions and derived seed identifiers keyed by stable part/section/operator IDs. Reordering unrelated UI items must not alter seeds. Do not use platform-specific default hash functions or unpinned PRNG algorithms as a reproducibility contract.

The same local inputs and pinned implementation should reproduce the same canonical score. Cross-platform floating-point behavior must be tested or avoided in deterministic selection. An OpenAI call is not guaranteed reproducible by a local seed; preserve the actual model response and accepted notes instead of promising regeneration from a prompt alone.

## Diversity and identity

Reject exact duplicates and use declared local similarity measures to reduce near-duplicate candidates. Compare rhythm, pitch/interval contours, harmonic paths and orchestration separately. A high novelty score is not inherently a quality score. Users can favor identity preservation over variation and can lock an entire motif while exploring accompaniment.

Do not claim a progression is historically unique. Available-reference comparison cannot establish worldwide originality. Keep reference data provenance and permitted-use boundaries under the library policy.

## Compose versus Evolve

Compose freezes a candidate that repeats identically. Evolve permits declared variations at repeat/section boundaries using a deterministic sequence of decisions. It needs a capture ledger of realized events and iteration counts. Exporting a live evolving passage requires choosing or capturing a finite performance; it does not export an unspecified future random behavior as if it were a fixed song.

## Acceptance tests

Hat regeneration preserves all other event hashes. Saving/reopening a fixed arrangement yields identical export event streams. Full Random obeys a nonstandard meter envelope and exclusion list. Chaos cannot unlock Hook A. Candidate diversity metrics reject duplicates. Reconstruct an Evolve capture from its ledger and compare exact note data; explain that uncaptured future iterations are not part of the export.
