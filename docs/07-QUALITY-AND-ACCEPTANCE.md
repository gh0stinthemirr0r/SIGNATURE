# Quality strategy and release gates

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Separate four kinds of evidence

**Contract correctness:** schemas, references, arithmetic and serialization. **Software correctness:** implementation tests, memory/lifecycle behavior, authorization and recovery. **Host compatibility:** observed behavior in specified FL/Windows versions. **Musical usefulness:** structured listening and task completion. Passing one does not establish the others.

The included `tools/validate_docs.py` checks documentation contracts and supplied fixtures only. It cannot prove that an unbuilt VST meets performance, musical quality or host integration requirements.

## Test layers

| Layer | Required evidence |
|---|---|
| Unit/property | Rational arithmetic, meter expansion, tempo normalization, pitch parsing, masks, locks, event ordering and seed isolation. |
| Semantic contracts | Exact roster, valid references, scope authorization, stale-revision rejection, capability dependencies and export invariants. |
| Fuzz/adversarial | Malformed MIDI, oversized prompts, nested repeats, pathological fractions, unsafe paths, injection text and corrupt archives. |
| Golden musical fixtures | Original authored examples with expected durations, preserved notes, harmonic constraints and source provenance. |
| Independent MIDI reconstruction | Parse exported files using a different code path and compare per-part absolute events, maps and origin. |
| Host transport/import | FL version-specific plugin loading, MIDI output, note/CC import, grid metadata, seeks, loops and offline rendering. |
| UI/accessibility | Keyboard workflows, focus, text readability, high DPI, screen-reader behavior, reduced motion and GPU-loss fallback. |
| Resilience | Network failure, companion restart, disk-full, corrupted state, cancelled jobs, interrupted install and rollback. |
| Listening evaluation | Coherence, instrumental suitability, novelty/identity balance, requested creative effect and clarity of preserved motifs. |

## Hard release gates

Every exported file belongs to one selected part. No combined/group/conductor-only MIDI path exists. Exact hard constraints and locks pass before acceptance. No silent timing or meter fallback. No cloud or graphics dependency for accepted replay/export. No secret in browser/project/pack/log/export artifacts. No unreviewed executable installation. Registry readiness matches evidence. A failed gate disables the affected feature or blocks release.

## Reference tests

The eight-bar alternating 7/8–11/16 fixture totals 25 quarter units. At 112 quarter BPM, its ideal duration is 375/28 seconds; MIDI tempo rounding introduces a separately reported small error. The complete 52-bar prompt totals 194 quarter units; with its 20-quarter bridge at 96 and the remaining 174 at 112, duration is 740/7 seconds. These are arithmetic oracles, not evidence of musical quality.

A 12-part acceptance song includes repeated motifs, late entrances, silence, meter/tempo changes and expressive notes. A 32/64-part load uses dense events/controllers, not merely empty tracks. Files must reconstruct the same accepted score within approved export tolerance.

## Benchmarks

Record hardware, OS, FL build, driver, sample rate, buffer size, plugin/runtime versions, project size and test seed. Measure processing callback duration, jitter, generation resource use, UI responsiveness, GPU memory, hidden-window load, project save/reopen and export throughput. Initial numbers in specifications are targets only. Record median/tail latency where appropriate and observed worst cases; do not hide dropouts behind averages.

## AI evaluations

Use held-out exact-constraint prompts, ambiguous/conflicting prompts, stylistic revision tasks and adversarial scope violations. Record model/configuration and actual candidates. Evaluate hard adherence separately from human preference. A refusal, timeout or incomplete output is an explicit outcome. Compare against a local deterministic baseline, not only other models. Update a model default only after regression evaluation [S14](10-SOURCES-AND-EVIDENCE.md).

## Host matrix and evidence policy

Populate `planning/compatibility-matrix.csv` with actual results before release. This baseline intentionally marks product tests `not_run`. Manual tests need steps and observed outcomes; automated tests need executable evidence. A successful documentation script is never relabeled as a successful FL integration test.
