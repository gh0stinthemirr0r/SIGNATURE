# P03 — Instrument-aware whole-song composition

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** P02 · **Feature coverage:** F03, F04, F05, F06, F07, F22

## Outcome

Prove coherent long-range arrangement and intentional performances across a complete ensemble.

## Entry criteria

All dependency gates are passed with evidence; unresolved blockers are visible in the risk register.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P03-001 | Music/Native | Implement harmonic skeleton, voicing search, bass/percussion relationships and motif occurrence tracking. | Harmonic, rhythmic and melodic locks hold across related sections. |
| SIG-P03-002 | Music/Native | Implement instrument performance profiles and section participation. | Ranges/polyphony and explicit rests are validated; unsupported realism is labeled. |
| SIG-P03-003 | Native | Implement hierarchical whole-song generation and continuity checks across chunks. | The 52-bar reference retains exact form, recurring Hook A and distinct authorized accompaniment. |
| SIG-P03-004 | Frontend | Add motif protection, part/range selection, participation inspection and score-diff views. | The user can see why an edit affects a dependent part before accepting it. |
| SIG-P03-005 | QA/Music | Evaluate a 12-part complete song using exact tests and structured listening review. | Exported individual parts reconstruct the accepted arrangement; subjective feedback is kept separate from correctness. |

## Exit gates

- A complete song is more than a repeated loop: intentional returns, transitions and rests are demonstrated.
- No added instruments when the roster is exact.
- Basic mappings produce no default program/bank changes.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

Do not claim comprehensive instrument authenticity or universal genre knowledge. Keep musical operator quality visible and extend through reviewed profiles.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
