# P01 — Exact kernel, project snapshots and individual export

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** P00 · **Feature coverage:** F02, F16, F21, F09

## Outcome

Establish the canonical representation and reliable output independently of a model.

## Entry criteria

All dependency gates are passed with evidence; unresolved blockers are visible in the risk register.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P01-001 | Native | Implement checked rational time, step tempo normalization, meter expansion and stable event IDs. | Independent arithmetic oracle matches all ordinary/mixed-meter fixtures; malformed and overflow cases fail safely. |
| SIG-P01-002 | Native | Implement accepted score snapshots and typed edit transactions with base-revision checks. | Undo/redo and save/load preserve canonical event identity offline. |
| SIG-P01-003 | Native/QA | Implement Type 0 one-part export, shared origin/PPQ/maps, ordering, atomic writes and conversion reports. | N selected parts produce N files only; independent reader reconstructs notes within the approved tolerance. |
| SIG-P01-004 | Native | Build deterministic seed derivation and simple diagnostic preview scheduling. | No UI/network/disk operations enter the processing callback; repeated fixtures match. |
| SIG-P01-005 | QA | Automate negative tests for malformed data, disk-full, unsafe filenames and same-pitch event ordering. | A failed operation cannot replace the accepted project or publish incomplete exports. |

## Exit gates

- Pass shared-origin, delayed-entry, silent-part and tempo-rounding tests.
- Reopen a saved fixture with no network and no companion process.
- Reject unsupported exact exports without mutating native musical time.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

This phase is a kernel/tooling milestone, not a music-quality claim. Roll back schema changes using versioned fixtures and migration tests.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
