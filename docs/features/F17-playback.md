# Playback, preview and FL host integration

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F17 · **First delivery gate:** P00; usable preview P02 · **Requirements:** R039, R040, R041


## Purpose

Audition accepted and candidate compositions while keeping playback independent of the browser, AI and Workshop. The primary host is Windows x64 FL Studio. Other hosts are unverified until explicitly tested.

## Host adapter

Use JUCE/VST3 to expose the processor/editor and prepared event output. In P00 prove plugin discovery, MIDI output, project save/load, transport start/stop, looping and editor reopening in the selected FL build. Determine whether the intended configuration is handled as an instrument/generator with MIDI output; do not assume a generic MIDI-effect declaration routes correctly in FL.

VST context fields may be absent or invalid [S03](../10-SOURCES-AND-EVIDENCE.md). Check validity flags and known discontinuities. The plugin cannot infer an entire future host tempo map from a single context block, nor claim that it can write host time-signature markers.

## Two explicit tempo modes

**Host Follow:** musical events follow valid host timing; display mismatch between planned and host tempo/meter. Exact plan-tempo playback is guaranteed only when the host arrangement agrees. A mismatch can allow audition with a warning or block a strict audition mode.

**Internal Preview:** the plugin's lightweight preview instrument follows the native composition map. It may run independently while the host is stopped, with clearly labeled state. It is not presented as synchronized to a differing host. Avoid routing independently clocked MIDI into a running arrangement without an explicit unsafe-sync warning and user action.

Export always uses the accepted composition's chosen timing contract, not whichever preview mode happened to be active.

## Audition sounds

Ship a small deterministic diagnostic preview palette: simple pitched tones, basic envelopes and generic percussion suitable for assessing timing/harmony. It is not a substitute for the user's final sound libraries. No unlicensed sample assets. Solo/mute/gain in preview do not rewrite MIDI unless specifically requested as performance edits.

Live routing through FL MIDI ports is an additional convenience [S06](../10-SOURCES-AND-EVIDENCE.md). Provide tested templates/guidance once available. Many-part composition does not imply more than sixteen independent MIDI channels on one legacy destination; use tested destinations or export. The initial plugin does not host arbitrary third-party instruments.

## Real-time safety

Prepared events use bounded callback work and preallocated queues/buffers. Generation, file output, AI, source indexing and graphics run elsewhere. Define active-note tracking, sustain state, panic, seek policy, loop-boundary note treatment and offline-render behavior. Large snapshot destruction occurs off the processing thread. A muted/closed editor never disables required note-offs.

## Acceptance tests

Vary buffer sizes and sample rates; inspect boundary events exactly once. Seek inside a held note, stop under sustain, loop over meter changes, close/reopen the editor and disconnect the companion. Test transport context loss, host discontinuities and candidate acceptance while playing. Measure jitter and callback duration with named hardware. Export must remain available when MIDI routing is unsupported or cloud is offline.
