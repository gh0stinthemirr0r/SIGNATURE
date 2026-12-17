# P02 — Three-field workspace and exact ensemble

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** P01 · **Feature coverage:** F01, F05, F17, F18, F23

## Outcome

Make the main interaction usable with a deterministic grammar and local musical baseline.

## Entry criteria

All dependency gates are passed with evidence; unresolved blockers are visible in the risk register.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P02-001 | Frontend/Native | Implement Structure/Style/Exclude editors, grammar diagnostics and an editable interpreted plan. | The canonical request expands to the expected bars, tempo events, meter sequence and exact roster. |
| SIG-P02-002 | Native | Implement part identities, requested sound boundaries and simple local harmony/rhythm generation operators. | No unrequested parts; three pad roles remain three parts; one piano can remain polyphonic. |
| SIG-P02-003 | Frontend | Add roster, section timeline, locks, candidate preview, native Save dialogs and individual export actions. | Complete the workflow by keyboard in the non-3D interface. |
| SIG-P02-004 | Native | Provide a small tone-neutral internal audition palette with no third-party plugin hosting. | A new user can hear the timing/harmony of generated notes without configuring external instruments. |
| SIG-P02-005 | QA | Test canonical grammar offline, unknown directives, contradictory requirements and safe editor recovery. | Unsupported prose remains visible; it is not silently treated as a valid exact plan. |

## Exit gates

- A three-field request yields inspectable musical output and individual files.
- There is no combined/group export action in UI or backend.
- Closing/reopening the editor does not alter playback or accepted notes.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

Broad natural-language coverage arrives in P04. The UI must explain the local parser boundary rather than pretending complete conversational understanding.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
