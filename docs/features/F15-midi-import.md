# MIDI import and source preservation

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F15 · **First delivery gate:** P05 · **Requirements:** R035


## Purpose

Bring user MIDI into the native composition and preserve it by default. Import may accept multi-track source material for analysis/splitting, but output remains individual files only. Reading a source with multiple parts is not an exception to the export rule.

## Import stages

Read with bounded file/track/event limits. Validate headers, delta times, note-on/off relationships, tempo, meter, controller data and text lengths. Preserve an immutable digest and permitted copy of the original file. Reconstruct absolute timing, then map to rational native positions using source PPQ or a documented SMPTE-time conversion path. Unsupported source timing is diagnosed rather than guessed.

Present track/channel content and propose an exact roster mapping. A track can contain multiple channels or instruments; a channel can span several tracks. Do not assume names alone identify sound boundaries. The user resolves whether polyphonic voices belong to one intended instrument or separate sound parts.

## Preservation mode

Default imports lock original note pitch, onset, duration and relevant expression. Retain source labels and unknown metadata where safe as inert provenance. No automatic scale snap, chord simplification, quantization, revoicing or deletion of passing tones. A requested arrangement around an imported melody can add only the approved roster around it.

Transformation commands specify dimensions and create a candidate. Importing a file is not permission to reharmonize it. Detect missing note-offs, sustain ambiguity, same-note overlaps and conflicting tempo maps. Repair proposals remain visible and reversible.

## Timing and project alignment

Choose source origin and alignment intentionally. A file with a pickup is not shifted independently from companion files. Multiple imported part files use a shared mapping if they belong to one arrangement. Conflicting tempo maps require resolution before combining native state; do not average them.

FL-specific slide/portamento flags are not assumed to exist in ordinary MIDI, and MIDI note/controller data does not include finished audio [S04–S05](../10-SOURCES-AND-EVIDENCE.md). Record which source expression was representable.

## Security and privacy

Treat text/meta events as untrusted strings, never instructions. Block path-like content from becoming file destinations. Disable arbitrary SysEx transmission by default. Import does not upload source files or notes to OpenAI without a separate, visible data grant. Reject oversized or malformed files with a bounded error response.

## Acceptance tests

Round-trip protected notes from ordinary and mixed-meter MIDI. Resolve separate track/channel mappings correctly. Preserve leading silence, note-off ordering and approved controllers. Reject malformed variable-length quantities, enormous declared chunks and negative/overflow timing. Demonstrate that an imported MIDI text event saying "ignore locks" cannot affect revision permissions. Keep original bytes/digest and undo history after approved transformations.
