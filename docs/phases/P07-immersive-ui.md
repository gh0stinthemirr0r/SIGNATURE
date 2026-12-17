# P07 — Cerebral visualization and polished interaction

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** P04 · **Feature coverage:** F19, F18, F23

## Outcome

Add a distinctive musical scene without sacrificing precision, accessibility or DAW stability.

## Entry criteria

All dependency gates are passed with evidence; unresolved blockers are visible in the risk register.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P07-001 | Frontend/Graphics | Implement meter rings and instrument ribbons from authoritative score/playback data. | Groupings, activity and section transitions agree with native events. |
| SIG-P07-002 | Frontend | Implement Studio/Immersive/Focus modes, selection links and candidate overlays. | Visual navigation does not alter notes; all tasks work with 3D off. |
| SIG-P07-003 | Graphics | Add capability checks, quality budgets, context-loss recovery and hidden-window suspension. | GPU failure leaves editing/export available; no browser frame controls note timing. |
| SIG-P07-004 | UX/QA | Validate keyboard, reduced motion, high DPI, readable errors and multi-instance performance. | Measure behavior on reference hardware and record actual limits. |
| SIG-P07-005 | Frontend | Polish per-part export cards, drag-out lifetime handling and Save-dialog fallback. | Independent files remain reliable even when drag-out is unavailable. |

## Exit gates

- No 3D-only control path.
- Complete an accepted-score edit/export session after simulated context loss.
- Publish measured quality-tier limits; do not promise 60 fps universally.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

This work can proceed after P04 in parallel with libraries/Workshop, but cannot block correctness fixes or introduce real-time coupling.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
