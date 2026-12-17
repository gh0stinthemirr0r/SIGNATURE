# Validation and test evidence

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Two evidence classes

`acceptance-cases.json` describes future product tests and intentionally marks every one not run. `documentation-validation.json` records checks actually executed on this documentation package, schemas and authored MIDI fixtures. They must never be conflated.

The offline documentation page is also checked for loading/navigation without a server. That is a documentation-portal check, not a SIGNATURE interface or FL Studio test. The host compatibility ledger remains not run until a real plugin exists.

## Automated package checks

JSON readability and schema consistency; local example-schema validation; exact reference timing; roster uniqueness; separate Type 0 fixture reconstruction; no patch-changing MIDI commands; matching tempo/meter maps and end position; file digests; local Markdown links; requirement/feature/phase references; catalog readiness; ZIP root/path structure.

## Manual future checks

Plugin UI behavior in FL, real-time audio safety, third-party instrument routing, controller import, GPU behavior inside WebView2, musical quality and security isolation all require implemented software and dedicated tests. A successful fixture is not sufficient evidence.
