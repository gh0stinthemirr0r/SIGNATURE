# Developer and coding-agent handoff

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Read first

Read `00-PROJECT-OVERVIEW.md`, `01-PRODUCT-REQUIREMENTS.md`, `02-SYSTEM-ARCHITECTURE.md`, `03-DOMAIN-MODEL.md`, `04-PHASED-IMPLEMENTATION-PLAN.md`, `phases/P00-feasibility.md` and `AGENTS.md`. Then inspect the relevant feature and contract. Run the documentation validator before changing the baseline.

## First implementation assignment

Deliver the P00 host/webview/MIDI fixture, not a fake full product. Establish exact target versions and minimal repository modules. Prove individual Type 0 exports and FL import with leading silence preserved. Record live routing limitations. Implement real-time-safe state ownership before adding AI calls or visual effects.

The next vertical slice is exact timing → accepted score → individual export → round-trip test. Add the three prompts and roster only after this path is reliable. Creative AI arrives as a scoped client of that engine, not as its replacement.

## Engineering rules

One authoritative musical core. Checked rational arithmetic. Stable IDs. Scoped transactions with revision preconditions. No unbounded work in the callback. No arbitrary path or shell from model input. No API secrets in the frontend. No silent fallback from odd meter, mode, locked notes or unsupported expression. No combined MIDI export under any name.

Prefer complete small implementations with tests over broad placeholder scaffolding. A method that returns a canned progression is a test stub and must be labeled as such. A data schema does not establish a runtime. A catalog label does not establish a researched style.

## Definition of a useful change report

State the files and behavior changed, tests actually run, observed outputs, known limitations and next dependency. Distinguish blocked, implemented, validated and musically reviewed. Do not claim external service integration merely because a client compiles. Do not write tests that only confirm your own hardcoded expected values without an independent oracle.

## Prompt for an implementation agent

```text
Implement SIGNATURE phase P00 using the documentation baseline as the source of truth.
Do not implement later phases as empty stubs. Preserve all immutable product constraints,
especially one synchronized MIDI file per intended sound part and no combined output.
Read the architecture, domain model, feature contracts and P00 plan first. Prove the
Windows FL Studio host path and bundled Svelte/WebView2 interface. Keep all musical timing
and event scheduling native and independent of network/UI. Report actual tests separately
from planned tests, record unresolved host behavior, and update traceability only with evidence.
```

## Verification commands for this package

From `SIGNATURE/docs/`, run `python tools/validate_docs.py`. Optional JSON Schema and MIDI checks use the packages listed in `tools/requirements.txt`. This validates documentation and fixtures only. Application build commands are intentionally not fabricated because application source is not included.
