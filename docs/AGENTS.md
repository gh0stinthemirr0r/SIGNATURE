# SIGNATURE implementation guardrails

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Scope

This directory is the documentation-first design baseline. All product behavior is planned unless backed by an implementation and recorded evidence. Preserve the separation between documentation validation and application validation.

## Non-negotiable rules

1. Export individual MIDI files only: no combined, grouped or conductor-only MIDI.
2. Resolve the exact natural-language instrument/sound roster; do not silently add parts.
3. Keep Structure, Style and Exclude as the primary composition interface.
4. Use exact native timing with explicit target limitations. Do not approximate silently.
5. Preserve locked/unaffected material and accepted event data across generation, export and reload.
6. Keep playback/export independent of cloud, graphics and the Workshop process.
7. Keep keys out of JavaScript, projects, logs, packages and exports.
8. Separate creative score edits, inert/behavior packs and executable code updates.
9. Treat sources and model output as untrusted; approval must be real and digest-bound.
10. Mark candidate catalogs and unfinished features honestly; do not inflate readiness.

## Working practice

Read the appropriate phase and feature before coding. Add independent acceptance tests. Use narrow, versioned contracts. Make migrations reversible. Record actual host/runtime versions. Never hide errors or add a new fallback that defeats an explicit requirement. Do not infer consent for uploads, dependency downloads, external services or destructive changes from a broad creative prompt.
