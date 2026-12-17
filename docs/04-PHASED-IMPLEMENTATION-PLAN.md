# Phased implementation plan

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Delivery order

This is dependency-driven, not a calendar promise. Owner labels describe needed responsibilities, not assumed staffing. Native/audio, musical quality, frontend, Rust/AI and security/build work may be performed by one person or a team, but each review responsibility still exists.

The earliest private end-to-end preview is **P04**. The first public release requires **P09** gates, including the applicable P05–P08 scope. P10 is deferred evaluation.

| Phase | Outcome | Depends on | Detailed plan |
|---|---|---|---|
| P00 | Feasibility, decisions and host proof | — | [P00](phases/P00-feasibility.md) |
| P01 | Exact kernel, project snapshots and individual export | P00 | [P01](phases/P01-kernel-export.md) |
| P02 | Three-field workspace and exact ensemble | P01 | [P02](phases/P02-prompt-workspace.md) |
| P03 | Instrument-aware whole-song composition | P02 | [P03](phases/P03-arrangement.md) |
| P04 | OpenAI-assisted composition and creative revision | P03 | [P04](phases/P04-creative-ai.md) |
| P05 | Deep theory, advanced timing, imports and libraries | P04 | [P05](phases/P05-libraries.md) |
| P06 | Research-backed Workshop and persistent packs | P05 | [P06](phases/P06-workshop-packs.md) |
| P07 | Cerebral visualization and polished interaction | P04 | [P07](phases/P07-immersive-ui.md) |
| P08 | Controlled natural-language engine development | P06 | [P08](phases/P08-engine-evolution.md) |
| P09 | Hardening, compatibility and release readiness | P05, P06, P07, P08 | [P09](phases/P09-release.md) |
| P10 | Deferred ecosystem expansion | P09 | [P10](phases/P10-expansion.md) |

## Critical path

Host/export feasibility → exact kernel → three-field workflow → full-song arrangement → creative AI → musical libraries → Workshop packs → controlled engine development → release hardening. Visualization starts after the creative vertical slice and can proceed alongside library/Workshop work.

```mermaid
flowchart LR
  P00 --> P01 --> P02 --> P03 --> P04 --> P05 --> P06 --> P08 --> P09 --> P10
  P04 --> P07 --> P09
  P05 --> P09
  P06 --> P09
```

## Milestone definitions

**Kernel proven:** exact timing and individual-file round trips work without a model.

**Private creative preview:** a user supplies Structure/Style/Exclude, obtains a full exact-roster arrangement, revises it conversationally and exports individual files.

**Extensible beta:** researched, versioned packs can be built and installed through Workshop; code changes remain reviewed.

**Release candidate:** complete compatibility, security, accessibility, recovery and licensing gates pass. Candidate catalog labels are not advertised as working styles.

## Dependencies that must not be hidden

Detailed musical quality depends on reviewed operators and reference cases. AI prose interpretation depends on a configured compatible provider; local grammar remains explicit. Live routing depends on tested host behavior. Signature metadata fidelity depends on target format/host capabilities. A visual scene depends on graphics support but core editing/export does not.

## Scope tradeoffs

When resources are constrained, reduce the initial number of reviewed genre/instrument packs, optional visual effects and integrations. Do not reduce exact roster enforcement, separate-file exports, preservation, error visibility or real-time isolation. Those are identity-defining requirements, not polish.

## Backlog and progress

Use `planning/implementation-backlog.csv` for tasks and `planning/requirements-traceability.csv` for requirement links. All statuses in this baseline are planned. Updating a row to complete requires a linked evidence artifact and reviewed implementation, not just a generated file.
