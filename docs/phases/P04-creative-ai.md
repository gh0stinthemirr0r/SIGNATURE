# P04 — OpenAI-assisted composition and creative revision

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** P03 · **Feature coverage:** F08, F20, F01, F21

## Outcome

Deliver the first private creative vertical slice: expressive prompts become bounded musical edits.

## Entry criteria

All dependency gates are passed with evidence; unresolved blockers are visible in the risk register.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P04-001 | Rust/Security | Implement native BYOK connection, credential broker, authenticated IPC and opt-in data scope. | No key in webview/project/log/export; Local Engine makes no outbound requests. |
| SIG-P04-002 | AI/Native | Create provider-specific schemas and allowlisted planning/revision tools. | Invalid, out-of-scope or stale edits are rejected before acceptance. |
| SIG-P04-003 | AI/Music | Implement creative candidate generation, concise observable explanations and compatible candidate merging. | A bridge edit preserves exact lead/bass/meter while offering musically distinct authorized alternatives. |
| SIG-P04-004 | Rust | Implement budget reservation/reconciliation, bounded retry, cancellation and durable job state. | Timeouts/refusals/cancelled late responses cannot commit or stop playback. |
| SIG-P04-005 | QA | Benchmark model candidates on prompt interpretation, locks, exact roster, music usefulness and latency/cost. | A default model is selected from measured results, not its name alone. |

## Exit gates

- Private preview includes Structure/Style/Exclude, a full ensemble, creative revision and separate synchronized files.
- Cloud loss preserves local editing/replay/export.
- An AI explanation never substitutes for musical validity.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

Public release waits for later hardening. Research and code-writing authority remain unavailable to ordinary creative requests.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
