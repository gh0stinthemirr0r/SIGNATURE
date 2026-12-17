# Prompt-driven composition workspace

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F18 · **First delivery gate:** P02 · **Requirements:** R001, R042


## Primary workspace

Structure, Style and Exclude are the dominant entry points. Under them, show a compact interpreted plan: section count, bar count, tempo map, meter sequence, exact roster, locks and unresolved instructions. Generate, Audition, Revise and Export Parts are visible actions, not hidden behind 3D gestures.

A roster panel shows each intended sound part with mute/solo for preview, role, profile readiness, lock status and individual export. A section timeline makes entrances, rests and repeated motifs legible. Advanced controls are inspectable without forcing every user to manipulate them.

## UI states

Empty project; editing prompts; parsing; needs resolution; ready to generate; generating candidate; candidate ready; comparing; accepted; exporting; recovering; offline/limited mode. Do not collapse all states into a spinning icon. Every long job has a factual stage label, cancellation and a stable accepted baseline. A provider error does not replace the composition workspace with a fatal screen.

The user can compare candidate A/B, inspect a part-level diff, accept a subset through a revalidated merged candidate, or reject. Surface base-revision conflicts and edits to dependencies. Clearly distinguish an excluded part from a muted preview part.

## Frontend architecture

Svelte/TypeScript provides forms, timeline components and state views. Ship static compiled assets through the native resource path, not a development web server [S01–S02, S20](../10-SOURCES-AND-EVIDENCE.md). Browser state is a projection of the native project, not the sole copy. Use a typed message adapter with request IDs and bounded responses. The editor reconstructs itself from a native snapshot after reload.

Rich research text is sanitized. Privileged bridge operations are allowlisted. Credential entry happens through a native secure flow. External documentation links open outside the privileged webview. Keyboard shortcuts must not steal typing input from prompt editors or prevent host transport commands unexpectedly; behavior is explicitly tested in FL.

## Visual direction

A quiet dark neutral workspace supports luminous musical geometry. Use clear typography, generous prompt spacing and strong hierarchy. Studio mode keeps visual motion contained; Immersive expands the scene; Focus removes it. Avoid imitation of Suno branding, logos or proprietary assets. The three-field mental model is familiar but SIGNATURE has its own visual identity.

## Export interaction

Each part has a file action; Export Parts stages the selected independent files. There is no Combined button or combined fallback. Drag-out uses native temporary-file lifetime management; reliability must be proven on Windows/FL. A standard Save dialog is the supported fallback if drag-out fails. Explain required host import options next to the export result.

## Acceptance tests

Complete the full workflow by keyboard with 3D disabled. Type bracketed text without host shortcut interference. Resize at common display scales and reopen with identical state. Resolve an ambiguous part name, inspect a revision and export selected independent files. Recover from webview reload without losing accepted notes. Compare actual visual designs with users before declaring usability proven.
