# System architecture and trust boundaries

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Selected baseline

Use C++20 and JUCE for the plugin, native musical kernel and real-time scheduling. Use Svelte/TypeScript for a locally bundled frontend; Three.js is a separate presentation module. Use a Rust asynchronous companion for AI/provider orchestration, research and capability authoring. Do not split the same timing algorithm between C++, Rust and JavaScript. Tauri is optional for a standalone shell only.

These are design choices. JUCE's native/web bridge and VST context capabilities are grounded in [S01–S03](10-SOURCES-AND-EVIDENCE.md); exact versions and host behavior must be pinned and proved in P00.

```mermaid
flowchart TB
  H[FL Studio host] --> P[C++ / JUCE processor]
  U[Svelte: Structure / Style / Exclude] --> B[Allowlisted native bridge]
  V[Three.js score visualization] --> B
  B --> C[Command dispatcher and revision manager]
  C --> K[Native worker: timing / theory / arranger / validator]
  K --> A[Immutable accepted composition]
  A --> X[Per-part MIDI export worker]
  A --> Q[Prepared playback snapshot]
  Q --> P
  C --> I[Authenticated local IPC]
  I --> R[Rust companion]
  R --> O[Optional OpenAI provider]
  R --> W[Workshop staging and registry]
  W --> G[Approved versioned capabilities]
  G --> K
```

## Thread and process ownership

| Boundary | Allowed work | Prohibited work |
|---|---|---|
| Host processing callback | Read prepared events, calculate bounded offsets, emit note events, render bounded preview voices. | Network, disk, compilation, browser calls, unbounded allocation, waits, user interaction. |
| Native UI/message thread | Window lifecycle, safe commands, lightweight state publication. | Long generation, blocking IPC or expensive serialization. |
| Native musical workers | Parsing, candidate generation, validation, score diff, export, project snapshots. | Direct UI mutation or unbounded external tool execution. |
| Rust companion | Async requests, budget management, research, staged pack creation, job journal. | Owning the live musical clock or rewriting active playback data. |
| Restricted build worker | Approved source patch builds with dependencies already staged. | API keys, live projects, full filesystem or unrestricted network. |
| Webview | Forms, visuals, previews of changes, bounded native requests. | Provider keys, raw shell, arbitrary paths or remote privileged content. |

Use a small fixed-capacity transport/event queue or proven bounded mechanism between workers and processor. Immutable snapshot adoption needs a memory-reclamation design that does not destroy large objects on the audio thread. A reference-count decrement that invokes a destructor in the callback is not automatically safe. Prefer explicit retirement to a worker or an audited epoch/ownership scheme.

## Commands and transactions

Every mutating command carries `project_id`, `base_revision`, `request_id`, permitted part IDs, permitted ranges and intent. The dispatcher rejects stale state or returns a conflict report; it does not silently apply a patch to a newer score. Candidate generation happens against a snapshot. A validated candidate has a content digest and precise change set. Acceptance is atomic and increments the revision. Playback swaps to the new compiled snapshot only at the agreed safe boundary.

A cancelled request cannot later commit through a delayed response. A retried acceptance command is idempotent. UI reconnect requests a fresh snapshot and job state, not replay of unchecked mutations. Capability installation is separate from score acceptance.

## Local IPC

Windows baseline: per-user named pipe with current-user ACL, instance-scoped session authentication, protocol version, sequence IDs, payload limits and explicit capability negotiation. Do not expose a privileged unauthenticated localhost HTTP service. A desktop companion and multiple plugin instances may share a service, but each project and job has an isolated authorization context. Tokens never appear in log files.

The companion can restart without stopping accepted playback. Unfinished composition candidates remain unaccepted; export remains native. Provider access requires the granted project data scope. Pack builds use a separate identity/workspace from the credential broker.

## Native/web bridge

Expose typed operations such as `get_project_summary`, `parse_request`, `generate_candidate`, `accept_candidate`, `export_part`, `cancel_job`, `inspect_capability` and `create_workshop_job`. Translate UI-selected file handles into native scoped grants; never accept an arbitrary path from a model. Restrict navigation to bundled resources, apply a content-security policy, avoid remote scripts and escape research text. Rich content is rendered as untrusted data.

A settings action launches a native credential dialog; it does not send the secret through JavaScript. Progress events contain operational stage names and bounded summaries, not hidden reasoning. Large scores are paged or delta-encoded for the UI; the full score is not serialized on every animation frame.

## Generation pipeline

Parse prompt → resolve constraints/roster → expand form/timing → establish harmonic/motif plan → assign instrument roles → generate coordinated events → apply permitted performance expression → validate invariants → rank candidates on declared soft objectives → preview → accept.

Candidate generation is bounded by event, memory, time and search budgets. Return a diagnosed failure or partial candidate needing approval rather than violating a hard constraint to find an answer. Stable per-part/section seed streams prevent unrelated changes. AI adds proposals at named stages; it does not bypass validators.

## State hierarchy

Original prompt text and source spans remain immutable input history. A compiled plan is a reviewed interpretation. A candidate score is disposable until accepted. An accepted score is authoritative project content. A playback snapshot is a derived runtime cache. MIDI files and visual geometry are further derived artifacts. Neither export nor geometry is a source of musical truth.

## Capability execution

Knowledge packs are inert sourced content. Behavior packs invoke an allowlisted, versioned operator vocabulary; they do not execute arbitrary scripting. Native algorithms enter through signed reviewed builds. Optional future sandboxed modules require an explicit ABI, deterministic/resource rules and a separate threat model. There is no "eval profile text" path.

## Host and rendering isolation

Host-follow mode uses available timing context. Composition preview mode uses the internal tempo plan through the plugin's own preview path and is not advertised as host-sync when it differs. An export workflow can carry intended maps, but importing them into each target is verified separately. The frontend follows native position notifications; requestAnimationFrame is never the scheduler.

Three.js loss, WebView2 restart, cloud timeout, companion crash and a corrupt optional pack each have independent recovery paths. No such failure may erase an accepted score. Error classes and test cases appear in the interface contracts and QA plans.
