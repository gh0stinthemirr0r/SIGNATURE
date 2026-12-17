# OpenAI and provider management

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F20 · **First delivery gate:** P04 · **Requirements:** R036, R037, R038


## Modes and consent

Local Engine is the default: deterministic grammar, controls, local generation, accepted playback and individual export require no API key. OpenAI Assisted is opt-in for broader language, creative revision and research-backed Workshop. A separately tested local-model provider is later work; do not silently replace OpenAI with an unapproved service.

Select models by benchmarked task suitability rather than permanently hardcoding a marketing name. Store an explicit provider/model identifier, supported tool capabilities, schema adapter version and request policy. A provider adapter must handle refusals, incomplete responses and unsupported schema/tool combinations. Model availability and pricing are release-time checks.

## Request architecture

Use the supported Responses API path for selected models, with structured output and application tools where appropriate [S09–S11](../10-SOURCES-AND-EVIDENCE.md). The Rust companion executes asynchronous requests; the C++ engine remains authoritative for score mutations and timing. Ordinary creative edits do not automatically enable web search. Research is a separate explicit job class.

Do not send the entire song history on every note change. Package only relevant parts/sections, definitions, locks and nearby context. Use stable schema IDs and a bounded repair loop. Idempotent local job IDs prevent duplicate commits even if remote requests are retried.

## Key handling

A native credential flow stores the user's key in the operating-system credential facility. JavaScript receives only connection state and a masked identifier. Keys never enter project state, packs, exported files, source control, logs or model context. The credential broker authorizes outbound calls; code-build workers cannot read it. A distributed developer-paid service requires server-side key custody, not a shared embedded key [S15](../10-SOURCES-AND-EVIDENCE.md).

Local desktop storage cannot protect against a fully compromised user account; do not claim it does. Offer revoke/remove and connection test controls with minimal data transmission.

## Cost control

ChatGPT and API billing are separate [S16](../10-SOURCES-AND-EVIDENCE.md). Maintain per-request token/output limits, research-call caps, bounded retries, concurrency limits and project/session budgets. Reserve estimated cost before scheduling; reconcile reported usage afterward. Budget displays are local estimates and do not claim to be an account-wide provider hard cap. Requests already submitted may incur cost even when the UI cancels waiting.

Use current configured rate data with a timestamp and stale-rate warning; do not bake speculative prices into the product. Rate limits and transient failures get bounded backoff. Authentication or authorization failures do not trigger repeated costly retries.

## Privacy

Show what data categories will leave the machine. Default to no audio upload and no source-file upload. Use `store:false` where supported and appropriate, but explain that it is not a universal zero-retention guarantee. API training and retention behavior differ by feature/account policy [S12](../10-SOURCES-AND-EVIDENCE.md). Personal style adaptation should be stored locally unless deliberately enabled elsewhere.

## Acceptance tests

No outbound network in Local Engine. Inspect frontend/project/log/export artifacts for secrets. Test invalid keys, timeout, refusal, schema errors, budget exhaustion, cancellation and companion restart. Existing accepted music plays and exports throughout. A job cannot enable web research or broaden source access beyond its consent. Pin model evaluations before enabling a new default.
