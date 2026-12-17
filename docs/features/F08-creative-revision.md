# Creative AI revision and selective regeneration

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F08 · **First delivery gate:** P04 · **Requirements:** R021, R022, R023


## Purpose

Turn creative conversation into actual, reversible score edits. Compose/Revise operates on music. Workshop modifies persistent capability support. "Make the bridge more unsettling" normally needs a score revision, not internet research or code generation.

## Context and permissions

The model receives a bounded snapshot of the selected region, neighboring context, roster, relevant motifs, locks and available operator descriptions. Send exact notes only when necessary and consented. The edit envelope identifies permitted parts, ranges, dimensions and base revision. Everything outside it is read-only regardless of the model's proposed tool calls.

Supported tool families propose harmonic paths, voicing changes, rhythmic transforms, motif fragments, arrangement edits and candidate combinations. The application validates every call, not only the final response. Tools cannot unlock material, add instruments or fetch websites unless that separate authority was granted.

## Creative interpretation

Subjective requests lead to one or more auditionable interpretations. For "bigger without new instruments", candidates may redistribute registers or develop existing accompaniment. For "unsettling without busier", candidates may change harmony or rhythmic placement without increasing the declared note-count bound. These are possible treatments, not fixed formulas.

The response explains the selected musical intervention briefly using observable notes, roles or timing relationships. Do not present hidden chain-of-thought as product telemetry. A user may request explanations without edits; Analyze and Revise are different commands.

## Transactional revision

Resolve intent → create edit envelope → generate candidate operations → apply to an isolated snapshot → validate hard constraints and locks → produce diff and preview → accept/reject. Each candidate has an ID, source revision, scope and digest. Atomic acceptance fails cleanly on stale state. The accepted arrangement does not change merely because a provider stream finishes.

A request such as "use A's pad and B's arpeggiator" creates a new combined candidate. Revalidate interactions and locks; do not splice arbitrary event arrays without checking shared harmony or timing. A dependent repair outside the permitted scope is shown as an optional follow-on proposal.

## Quality and fallback

Structured responses constrain format but not musical meaning [S09–S10](../10-SOURCES-AND-EVIDENCE.md). Invalid candidates get bounded repair attempts. After exhaustion, preserve the accepted song and report actionable diagnostics. An unsupported sound-production request becomes a labeled production note or a supported integration action, not a fabricated MIDI effect.

Cloud unavailable: existing projects remain playable/editable; deterministic operations and structured controls remain available. A user sees that broad natural-language revision is unavailable unless a local compatible provider is installed. No silent switch to an unapproved cloud.

## Acceptance tests

Modify only pad/arp/percussion in a four-bar bridge while preserving lead, bass, meter and BPM bit-for-bit in canonical state. Reject out-of-scope edits, stale base revisions and covert roster additions. Cancel a generation and prove a late result cannot commit. Compare candidate alternatives in listening sessions. Track hard-constraint pass rate separately from musical preference; see [S14](../10-SOURCES-AND-EVIDENCE.md) and the evaluation suite.
