# Security, privacy and rights plan

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Trust model

The privileged native application, credential broker, creative tools, web researcher, package writer and code builder have different authority. A natural-language request does not implicitly grant all permissions. Web pages, MIDI text, package metadata and model outputs are untrusted data.

| Surface | Principal risk | Required control |
|---|---|---|
| Privileged webview | Injection or remote content calling native operations | Local assets, navigation restriction, CSP, sanitization, typed allowlist, native file/credential dialogs. |
| Local IPC | Other processes impersonating a plugin or project | Current-user ACL, instance authentication, version negotiation, size limits, project-scoped authorization. |
| OpenAI broker | Secret leakage and unintended content/cost | Native credential storage, redaction, scoped data consent, budgets, no unapproved fallback. |
| Research | Prompt injection, unsafe downloads and false evidence | Separate grants, evidence classification, source limits, inert content, no inherited write/code authority. |
| Package install | Traversal, dependency confusion, deceptive readiness | Canonical path checks, no symlink escape, pinned dependencies, digest approval, review/signing, transactional registry. |
| Engine build | Malicious generated code and dependency scripts | Isolated workspace, no secrets, separately staged dependencies, offline restricted build, independent tests, reviewed release. |
| Project/MIDI import | Parser abuse and hidden instructions | Size/complexity limits, fuzzing, inert metadata, no automatic SysEx or prompt execution. |
| Updates/support | Supply-chain compromise and private-content exposure | Signed artifacts, rollback, SBOM, support-bundle preview, opt-in sensitive content. |

## Permission grants

Represent permissions as short-lived, explicit grants: selected project snapshot read; selected candidate scope write; specified research domain/data access; staging-path write; source-worktree write; approved build execution; exact-digest install. A tool checks the grant each time. Model text asserting approval is not approval. Expired or revoked jobs cannot reuse grants after restart.

Prefer native-selected handles/IDs to model-controlled paths. Canonicalize before access, reject parent traversal and Windows reserved/alternate-stream names, and detect case-insensitive collisions. Limit archive total size, entry count and expansion ratio. Signatures prove the signer and integrity, not musical quality or absence of malicious behavior.

## OpenAI privacy boundary

API data controls have endpoint/account-specific retention conditions. API training opt-in and retention are separate concepts; `store:false` does not mean nothing is retained [S12](10-SOURCES-AND-EVIDENCE.md). The app should explain outgoing categories without claiming a universal zero-retention policy. Do not upload audio, source files or entire private libraries by default.

Local style personalization and saved notes remain local unless the user explicitly authorizes another destination. Provide deletion for cached research/candidates and distinguish local deletion from a provider-side deletion claim. Do not suggest ChatGPT subscriptions include API usage [S16](10-SOURCES-AND-EVIDENCE.md).

## Source and music rights

Track source URL, title, retrieval date, author/owner where available, permitted use, consent/licence evidence, excerpt bounds and whether the source can be redistributed. Unknown rights block redistribution, training-data inclusion and bundled protected examples until resolved. Use original demonstration events in packs whenever possible.

Genre and theory descriptions must be appropriately scoped. Artist profiles are influence analyses, not endorsements or exact-recording replicas. No voice cloning or automatic scraping of protected catalogs is part of this design. Similarity checks do not prove legal clearance or worldwide originality. Obtain qualified review before release or distributing source-derived materials.

## Software licensing

Review pinned JUCE terms, VST3 SDK notices, WebView2 redistribution, graphics/frontend/runtime dependencies and any preview assets [S19, S22–S23](10-SOURCES-AND-EVIDENCE.md). Record the chosen commercial/open-source distribution model and obligations. Do not assume that one permissive dependency makes the entire product permissively licensed. The project name and branding also require independent clearance before public marketing.

## Incident and recovery requirements

Revoke provider grants without stopping local playback. Quarantine a suspect pack for future generation while keeping accepted notes. Roll back registry/application updates. Offer a redacted diagnostic bundle with explicit contents. Retain a safe native path to recover/export a project if optional graphics/companion components fail. Log enough to identify affected revisions without retaining private content by default.

## Release gate

Threat-model review, injection fixtures, parser fuzzing, secret scans, least-privilege tests, signed-update verification and recoverability are required. The source register is technical evidence, not a security certification or legal opinion.
