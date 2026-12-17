# Command, event and error contracts

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Common command envelope

Commands carry protocol version, request ID, project ID, base revision, action and a typed payload. Native authorization grants are stored outside model-controlled input. Responses are `ok`, `needs_resolution`, `unsupported`, `conflict`, `cancelled` or `failed`, with structured diagnostics. A response may name a candidate without committing it.

| Command | Executor | Permission and result |
|---|---|---|
| `parse_request` | Native/parser or approved provider adapter | Read prompts; return a draft plan and diagnostics. |
| `generate_candidate` | Native workers plus scoped AI tools | Read snapshot; create isolated candidate; no automatic accept. |
| `revise_candidate` | Native transaction service | Enforce independently granted part/range/dimension scope. |
| `accept_candidate` | Native revision manager | Digest/base-revision match; atomic commit; idempotent request ID. |
| `export_part` / `export_parts` | Native export worker | Selected parts and approved directory only; individual files only. |
| `cancel_job` | Job owner | Revoke future commit authority, not a guarantee of zero remote cost. |
| `create_workshop_job` | Rust service | New scoped research/authoring grant; separate from composition. |
| `approve_package` | Native user approval flow | Exact digest and verified dependencies; not callable as self-approval by the model. |
| `request_engine_build` | Development coordinator | Explicit workspace/build grant; no secrets or live DLL writes. |
| `get_snapshot` | Native state service | Paged/redacted project state suitable for the requesting UI/job. |

## Native-to-UI events

`project_snapshot`, `plan_diagnostics`, `job_stage`, `candidate_ready`, `revision_accepted`, `export_completed`, `capability_state`, `provider_state`, `playback_position`, `recoverable_error`. Coalesce display events and bound payload size. Playback position updates are observations, not timing commands. UI reconnect requests authoritative state instead of trusting stale local caches.

## Revision example

The supplied patch fixture targets one part and a finite range. Validate its declared scope against the actual authorization envelope; verify removed IDs exist; confirm all inserted/removed event effects are inside scope; recheck locks; validate the candidate; then await acceptance. A lock on a sustained note crossing the selection is still a lock.

## Error handling

Use stable error codes with human-readable context and source spans. Avoid leaking sensitive source snippets in ordinary logs. Unknown directives are recoverable editing errors; invalid file structure is an import error; unsupported exact conversion is an export limitation; provider refusal is a distinct provider outcome. None is permission to corrupt the accepted baseline.

## API compatibility

Protocol versions negotiate at connection. An old UI cannot request new privileged commands implicitly. Jobs and approvals bind to schema/operator versions. Build-tool commands have a separate allowlist and process boundary from ordinary musical tools. This is an application-defined protocol, not a requirement to expose a generic MCP server or raw shell.
