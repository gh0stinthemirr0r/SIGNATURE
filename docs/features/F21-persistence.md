# Project persistence, history and recovery

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F21 · **First delivery gate:** P01 · **Requirements:** R045


## Purpose

A saved song is the accepted composition, not an instruction to regenerate it. Project recall must work offline and survive provider/model changes, style updates and editor restarts.

## Native project

The proposed `.signature` package contains schema/version metadata, accepted canonical score, compiled plan, original prompts, roster, constraints, capability lockfile, safe user settings and optional revision history. Preserve exact accepted notes and deterministic seed/version data. Include capability snapshots where licensing allows; otherwise retain references and enough accepted event data for replay/export without the generator.

Host project state embeds a compact self-contained accepted score and essential configuration. Large optional history or research assets may use external content-addressed storage with explicit missing-resource behavior. Do not make core replay depend on a mutable absolute file path. Secrets and machine-local authorization tokens are never serialized.

## Save and recovery

Use atomic write/replace, versioned backups and checksums. A bounded journal records accepted mutations, not every animation frame. Recover after power loss into the last verified revision. Partial candidates remain distinguishable from accepted music. Error recovery never reparses old prompts and overwrites the score.

Project migrations create a backup, run a deterministic migration, validate, and retain a rollback path. Unknown future schemas open read-only with export/recovery where safe rather than being silently truncated. Corrupt manifests or oversized content are rejected before extraction. No archive path escapes or symlink following.

## History and collaboration readiness

Use monotonically increasing revisions, stable event IDs, candidate provenance and content digests. Undo/redo restores actual data. A stale model response cannot apply without conflict resolution. Capability updates and score changes are separate history events. Local personal profiles do not become global shared defaults automatically.

Multi-user collaboration is out of the initial scope. Still, explicit revision IDs and scoped patches avoid an architecture that assumes there can never be concurrent operations or multiple plugin views.

## Reproducibility boundary

Accepted event replay is the strongest guarantee. Re-running a local generator requires exact algorithm and dependency versions; cross-platform numerical determinism is tested separately. Re-running a cloud prompt is not guaranteed to produce the same result. Export reuses accepted events even when the original model or pack is unavailable.

## Acceptance tests

Save/load offline with no provider credentials and missing optional research sources. Verify accepted score and per-part exports remain semantically identical. Interrupt save, migrate an older schema, reject malicious archive entries and recover from a bad checksum. Reopen with a different current style default without changing any notes. Close the editor while playing and restore its view independently of musical state.
