# Controlled engine-code evolution

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F14 · **First delivery gate:** P08 · **Requirements:** R033, R034, R050


## Purpose

Allow a missing algorithm to begin as a natural-language request and result in reviewed backend code, tests and a release candidate. Do not remove this capability from the vision, but do not confuse it with unrestricted self-modification in a running VST.

## Intake and planning

Workshop identifies the missing operator, required input/output semantics, affected schemas and compatibility impact. It inspects the approved source workspace using scoped read tools. The engineer/model proposes an implementation plan, expected test oracle, changed files, dependency needs and migration strategy. Approval for an engine-development job is separate from permission to author data packs.

## Controlled implementation

Work in an isolated branch/worktree or exported sandbox copy with a bounded file allowlist. Exclude credentials, private prompts, active projects, build-signing keys and unrelated repositories. Dependency acquisition is a separately approved stage with pinned hashes and licence review. The actual build/test phase runs without unrestricted network access.

The model can write a source patch, unit tests, integration tests and documentation. Tests designed by the same model are insufficient on their own; maintain independent fixtures and adversarial cases. C++ memory safety, callback behavior, deterministic selection and schema compatibility receive explicit review.

## Candidate build pipeline

Static analysis → format/lint → unit and property tests → fuzz and sanitizer runs where compatible → reproducible build attempt → plugin validator → headless MIDI regression → FL smoke test → security/licensing review → artifact signing/release approval. A failed gate preserves the patch but prevents installation. Compiler success is not proof that a theory technique is correctly implemented.

A local developer flow may produce unsigned experimental binaries clearly labeled as such. Public/user release requires a reviewed trust path. No model is given the signing key directly. An approval is bound to source and artifact digests.

## Installation and compatibility

Native engine changes install between sessions through a controlled update. Never overwrite an actively loaded DLL or hot-load arbitrary native code into the audio process. Retain the last known-good application and project backups. If the new operator changes existing semantics, version it or migrate explicitly; old projects must still replay accepted notes.

Future sandboxed executable modules are an option, not a baseline shortcut. Before adoption, define ABI, permitted syscalls, deterministic behavior, execution fuel, memory limits, host-call permissions and failure recovery. A WebAssembly label alone does not establish safety or real-time suitability.

## User-facing behavior

Report "research complete; engine extension required" when applicable. Show changed capabilities, evidence, tests and remaining limitations. The user can keep the knowledge result without installing code. A request such as "make the chorus warmer" stays in creative revision unless it truly needs a new capability.

## Acceptance tests

Implement a deliberately simple missing operator in a sandbox and verify independent golden cases. Block unexpected dependency downloads, writes outside the workspace and secret access. Reject a build that changes unrelated event hashes. Demonstrate failed-update rollback and old-project replay. Confirm no pack can request runtime shell evaluation or install itself merely by setting `approved=true` in its manifest.
