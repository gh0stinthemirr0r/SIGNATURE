# P06 — Research-backed Workshop and persistent packs

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** P05 · **Feature coverage:** F12, F13, F11, F10

## Outcome

Let conversation expand the actual capability library with reviewed data/behavior packages.

## Entry criteria

All dependency gates are passed with evidence; unresolved blockers are visible in the risk register.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P06-001 | Rust/AI | Implement scoped research jobs, source provenance and documented/measured/inferred evidence classes. | A text-only research job cannot claim it analyzed audio. |
| SIG-P06-002 | Rust/Native | Implement package authoring tools with path allowlists, schemas and exact operator dependencies. | Unknown operators block executable readiness; package text never becomes code. |
| SIG-P06-003 | Music/QA | Generate original examples and independent musical tests for genre, theory, instrument and artist-era requests. | Technical and listening-review states remain distinct. |
| SIG-P06-004 | Security | Implement digest-bound approval, atomic versioned install, rollback and project dependency pinning. | Post-approval mutation invalidates approval; old songs remain unchanged. |
| SIG-P06-005 | Frontend | Add Workshop job/evidence/diff/preview views and personal profile variants. | The user can inspect, revise, approve or discard the actual proposed files. |

## Exit gates

- Demonstrate a real installed behavior pack built from a natural-language request.
- Demonstrate a knowledge-only result and a needs-engine-extension result without false completion.
- Reject prompt-injection, unsafe archive and dependency attack fixtures.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

No unrestricted shell or native self-modification. Executable extensions proceed only through P08; ordinary musical edits stay in Compose/Revise.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
