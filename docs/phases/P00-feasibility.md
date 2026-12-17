# P00 — Feasibility, decisions and host proof

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** None · **Feature coverage:** F17, F18, F20, F24

## Outcome

Prove the highest-risk integration assumptions before building a large musical system.

## Entry criteria

Confirm the target workstation/FL build and repository ownership. This package is the starting design baseline, not evidence of implemented host support.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P00-001 | Native | Create a minimal Windows x64 JUCE VST3 and identify the tested FL Studio build, plugin classification and discovery path. | Plugin opens, survives save/reopen and reports transport without invalid context assumptions. |
| SIG-P00-002 | Frontend | Embed bundled Svelte assets through WebView2; exercise typing, DPI, resize, navigation restriction and editor lifecycle. | No remote asset dependency; focus and keyboard behavior are recorded at four display scales. |
| SIG-P00-003 | Native/QA | Send a known finite note fixture through the intended MIDI output route and test three separately exported Type 0 files. | Notes reach the intended target or live routing is explicitly gated; each file import retains origin when configured correctly. |
| SIG-P00-004 | Security | Choose credential flow, local IPC boundary, research/build isolation and update-trust approach. | Threat boundaries and minimal tool grants are reviewed; no frontend secret storage. |
| SIG-P00-005 | Lead | Review JUCE/SDK/runtime licences and pin a version matrix; select Evergreen or Fixed Version deployment. | A reproducible dependency bill and licence decision exist without claiming legal clearance from this document. |

## Exit gates

- Document exact FL import behavior for notes, leading silence, tempo, meter and controllers.
- Record any unsupported workflow as a limitation rather than substituting combined MIDI.
- Approve architecture decisions and the error taxonomy.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

Do not build genre breadth, full AI orchestration or elaborate 3D scenes yet. Retain the native fixture and host test record as regression assets.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
