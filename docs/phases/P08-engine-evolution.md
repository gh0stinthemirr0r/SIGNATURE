# P08 — Controlled natural-language engine development

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Depends on:** P06 · **Feature coverage:** F14, F24

## Outcome

Enable genuine missing-algorithm work without giving a model unrestricted system authority.

## Entry criteria

All dependency gates are passed with evidence; unresolved blockers are visible in the risk register.

## Work packages

| Task | Suggested owner role | Deliverable | Verification |
|---|---|---|---|
| SIG-P08-001 | Rust/Security | Create isolated source workspaces, explicit development grants and offline build workers. | No API/signing keys or unrelated projects accessible in the build environment. |
| SIG-P08-002 | AI/Native | Implement change-plan, source-patch, tests and documentation generation tools. | A new operator is accompanied by independent golden cases and an explicit compatibility contract. |
| SIG-P08-003 | Build/QA | Run static analysis, unit/property/fuzz tests, plugin validation and FL smoke gates. | Compilation alone cannot mark the capability complete. |
| SIG-P08-004 | Security/Release | Bind approval to source/artifact digests and implement between-session update/rollback. | No running DLL overwrite, arbitrary native hot-load or model access to signing keys. |
| SIG-P08-005 | Frontend | Show build results, remaining gaps and separate knowledge-only installation options. | Users see whether research, configuration or executable support actually changed. |

## Exit gates

- A simple test operator goes from natural-language request to reviewed installable candidate.
- Attack fixtures cannot escape workspace or modify active plugin state.
- Old accepted projects still replay/export after upgrade and rollback.

## Evidence to retain

Commit/build IDs, dependency versions, test logs, fixture revisions, measured limitations and reviewed screenshots or audition notes. A failed gate remains failed even when the proposed implementation looks plausible.

## Scope control and rollback

A development workflow may require human engineering review. Fully autonomous production code shipping is not a release claim.

## Handoff

Update requirement traceability and capability readiness only after proof. Record architecture deviations before subsequent phases rely on them. Preserve the last verified project/export fixtures as regression inputs.
