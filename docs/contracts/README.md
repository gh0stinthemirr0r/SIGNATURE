# Data contracts and interface guide

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Status

These are versioned **design schemas**, not production APIs. They deliberately cover a reviewable baseline rather than pretend to encode every future musical object. The domain model defines cross-field semantics that JSON Schema cannot enforce. Promote reviewed versions into the application repository with generated C++/Rust/TypeScript bindings.

The supplied examples validate against these local schemas. `$id` values are identifiers, not network endpoints. Each schema has local definitions so a validator need not fetch remote references. Provider-facing schemas require a separate adapter to the selected model's supported subset; do not assume the full draft-2020-12 contract can be used unchanged.

## Contracts

| File | Purpose |
|---|---|
| `song-request.schema.json` | Three prompts, cloud permission, exact/proposed roster policy, seed and immutable individual-export mode. |
| `composition-plan.schema.json` | Expanded sections/measures, roster, timing and locks. |
| `score.schema.json` | Baseline pitched/percussion note events and controller data in rational time. |
| `revision-patch.schema.json` | Scoped replace-note transactions with base revision; more operations require versioned extensions. |
| `capability-manifest.schema.json` | Package dependencies, files, readiness and allowed runtime class. |
| `export-manifest.schema.json` | One-file-per-part output map, hashes, PPQ and timing report. |
| `instrument-profile.schema.json` | Starter instrument/performance and tone-neutral mapping fields. |
| `evidence-record.schema.json` | Documented/measured/inferred claims with provenance and limitations. |

## Semantic checks outside JSON Schema

Reduced rational form and bounded arithmetic; BPM greater than zero and consistent normalization; group counts summing to numerator; contiguous expected measure expansion; unique part/event IDs; note durations and scopes; no stale revision; no lock violation; no unrequested part; file roster equality; legal archive paths; readiness justified by actual results; operator existence and dependency acyclicity.

`allowed_part_ids` in a model patch is a declaration to compare with an independently granted envelope, not a permission the model can grant itself. Similarly, package readiness fields are claims to verify, not installation approval.

## Extension discipline

Unknown required operations fail clearly. Forward-compatible optional fields require explicit policy; `additionalProperties:false` in these starter schemas intentionally catches drift. Support advanced pitch, free time, curves and multi-channel expression through reviewed schema versions, not arbitrary blobs. Existing accepted scores must survive migrations without regeneration.
