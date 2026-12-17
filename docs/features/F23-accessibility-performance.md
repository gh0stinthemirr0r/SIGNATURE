# Accessibility and performance modes

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F23 · **First delivery gate:** P02 foundation; P07 completion · **Requirements:** R044


## Purpose

Make an immersive interface sustainable for long composition sessions and usable without animation, a fast GPU or mouse-only navigation. Focus mode is a first-class editing environment, not a disabled demo.

## Modes

Studio contains restrained motion next to readable controls. Immersive expands musical geometry for listening/exploration. Focus removes optional motion and 3D. All three support prompts, exact roster, revision, locks and per-part export. Users can set motion intensity, camera movement, glow and render quality independently.

Honor the operating-system reduced-motion preference and persist an explicit user override [S25](../10-SOURCES-AND-EVIDENCE.md). Do not flash rapidly or encode important information only through animation. Provide text summaries and static diagrams for timing/voice relationships.

## Interaction and readability

Keyboard access, visible focus, semantic labels, logical tab order, screen-reader names, sufficient contrast and non-color identifiers are acceptance items. Test screen-reader behavior in the actual embedded webview. Prompt editors must support text selection and shortcuts without surprising host transport interaction. Error messages identify the instruction/part and the next actionable step.

Responsive layout must work at a declared minimum editor size and across 100%, 125%, 150% and 200% display scaling. Set minimum text/control sizes and allow zoom. A 3D camera gesture cannot be the only way to select a measure or part. Do not show rapidly moving text over the prompt fields.

## Performance budgets

Initial targets for benchmarking, not measured promises: Studio animation at 30 fps; optional 60 fps in Immersive; zero continuous scene redraw when hidden/static; ordinary UI actions responsive within 100 ms at the 95th percentile on reference hardware; bounded project load and score paging. Record real numbers in the benchmark artifact before publishing claims.

Tune workers so expensive search does not monopolize every core in a busy DAW. Use configurable concurrency and process priorities after measurement. Per-instance GPU and memory budgets prevent multiplicative overload. Preview DSP, UI and generation metrics are separate so a pretty frame rate does not conceal audio problems.

## Failures

WebGL2 unavailable → ordinary non-3D workspace. Webview unavailable → actionable native diagnostic with basic project rescue/export path where implemented, not a blank crashed plugin. AI offline → local controls and deterministic tools. Theme assets missing → safe system fallback. None of these conditions authorizes loss of accepted music.

## Acceptance tests

Complete a song-edit/export task by keyboard in Focus mode; test reduced motion and screen reader labels. Exercise 4 simultaneous editor instances under a representative FL load. Measure idle/hidden GPU usage and context-loss recovery. Check resize and high-DPI screenshots. Use novice and experienced musical users for usability review rather than relying only on developers.
