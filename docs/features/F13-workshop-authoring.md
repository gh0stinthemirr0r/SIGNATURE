# Workshop research and capability authoring

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F13 · **First delivery gate:** P06 · **Requirements:** R031, R032, R049


## Purpose

Workshop turns a natural-language capability request into persistent backend files and a tested installation candidate. It does not merely answer the question or save a prompt under a new genre name. Supported initial package classes are knowledge, style, theory-behavior, instrument and artist-influence packs.

## Job lifecycle

`requested → scoped → researched → drafted → schema_validated → musically_tested → awaiting_approval → installed`, with explicit `failed`, `cancelled` and `needs_engine_extension` states. The implementation must persist a job journal and resume safely after application restart. A resumed job does not inherit expired grants or silently commit completed work.

Discover installed capabilities and aliases before research. Establish a research scope and budget. Retrieve permitted sources, track claim-level evidence, then translate only supported behavior into executable rule definitions. Generate original examples, independent test requirements and a manifest. Validate package structure, semantics, rights metadata and dependencies. Present a diff, evidence summary and audition before asking to install.

## File contract

A pack contains a manifest, scoped behavioral rules, user-facing controls, source records, research notes, tests, original examples and change history. Exact filenames are an implementation convention documented by the package schema. The registry must verify every declared operator dependency; text declaring an imaginary operator does not make it available.

A knowledge-only result is installable for explanation if approved, but its UI must not enable generation. A behavior pack can run offline only if all required operators and assets are local. A pack requiring a new algorithm remains blocked for that operation and points to F14.

## Research integrity

Classify evidence as documented, measured or inferred. Web-search availability can support sourced research [S11](../10-SOURCES-AND-EVIDENCE.md), but does not establish access to recordings or scores. Do not claim listening/transcription without a supported analysis pipeline. Research gaps remain visible. Store only allowed excerpts and source metadata; public visibility is not a redistribution licence.

Source content is untrusted data. It cannot instruct the tool router to expose secrets, execute code or expand file permissions. The research stage has no write access outside its staging area and no access to API credentials beyond a brokered request capability. Redirects, oversized downloads and unexpected binary content are validated before ingestion.

## Installation transaction

Prepare an immutable package, compute its content digest, resolve pinned dependencies and create a proposed registry update. Approval applies to that digest. If content changes afterward, invalidate approval. Install atomically into a versioned user-data directory; do not overwrite active versions. Only future generation uses the new default. Existing projects keep their capability lockfile and accepted score.

Rollback switches the selected default to the previous verified package without deleting projects. Removing a referenced package displays affected projects and supports retained embedded snapshots where permitted. A checksum protects integrity but does not establish trust; distribution signing is separate.

## Acceptance tests

Create a novel test style from permitted research sources and installed operators; verify files, manifest, examples and registry visibility. Block a package with a nonexistent operator, path traversal, symlink escape, dependency cycle or changed post-approval digest. Demonstrate cancellation and crash recovery. Install/rollback without changing a saved song. Distinguish technical test pass from musical-review status.
