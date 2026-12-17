# Individual synchronized MIDI export

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F16 · **First delivery gate:** P01 · **Requirements:** R008, R011, R012, R013, R014


## Non-negotiable export contract

Export **one `.mid` file per independently assignable selected part**. Never produce a combined arrangement MIDI, grouped multi-instrument file or conductor-only MIDI. A non-MIDI JSON manifest may describe the shared song. The native project can contain the ensemble internally. No setting, AI tool or convenience preset may bypass this rule.

Default format is **SMF Type 0, one track**, containing that part's note/controller events and shared timing metadata. Polyphonic voices for one intended piano are valid within its file. Separate pad layers, bass layers or percussion pieces have separate files when that is the requested roster. Type 0's single-track structure is documented by the independent MIDI tooling reference [S07](../10-SOURCES-AND-EVIDENCE.md).

## Synchronization

Use one project-wide PPQ and one origin translation for every file in a bundle. Preserve leading rests; never trim each part to its first note. Include the same representable tempo/meter map in every full-song part. End-of-track is placed at the common intended song end, extended only under the explicit shared-tail policy. An entirely silent requested part still gets a metadata-only file with a clear warning about host display.

No dummy audible events are added to force alignment. A pickup shift applies uniformly. Section exports can preserve global position or rebase to a shared section origin, selected explicitly; notes crossing the boundary follow a disclosed trim/include policy.

## Conversion and loss reporting

Native timing remains rational. Choose a legal PPQ that represents the requested event positions exactly where possible, within the 15-bit metrical division range. Default preference may be 960, but an alternative legal resolution can be selected if it improves exactness. Compute required denominators and search within limits rather than unconditionally taking a huge LCM. Set an explicit maximum acceptable onset/duration error when quantization is authorized.

Map absolute positions to ticks before computing delta times; do not accumulate rounding drift. Detect same-tick collisions, zero-duration notes introduced by quantization, and unsafe same-note overlaps. Reject or request an explicit repair. Tempo uses integer microseconds per quarter, so BPM conversion may introduce a small separate error [S08](../10-SOURCES-AND-EVIDENCE.md). Report musical-grid error and elapsed-time error independently, including tempo-ramp approximation.

Nonstandard meter metadata and modal/microtonal intent may not be representable. Retain exact semantics in the native project and JSON manifest. Offer a notes-only metadata omission with warning or a specifically approved notation approximation; never silently label the piece 4/4 or major/minor. A strict lossless-export request blocks when impossible.

## Tone-neutral defaults

Use channel 1 for ordinary neutral parts unless a mapping requires another choice. Do not emit Program Change, bank selection, forced pan/volume or SysEx by default. Preserve authorized expressive events such as sustain according to the chosen mapping, with compatibility warnings. General MIDI drum mapping is opt-in; an individual kick file is not automatically forced to channel 10.

## Atomic output

Create staging files, validate them using an independent reader, compute hashes and atomically move the completed bundle. Cancellation or disk-full cannot leave a half-written file presented as complete. Safe filenames retain display-name association in the manifest, avoid Windows reserved names, collisions and path traversal, and require an explicit overwrite policy. Export never calls a model or changes the accepted score.

## FL integration

Import workflows are tested separately. FL documents that Realign events removes leading silence, so alignment instructions require it off. Controller data may need an additional import path [S04](../10-SOURCES-AND-EVIDENCE.md). The exporter cannot guarantee that a Piano Roll import also applies the song tempo to the Playlist. Provide a non-MIDI timing manifest and verified setup guidance; do not solve that gap by adding a combined file.

## Acceptance tests

Exactly N files for N selected parts; zero combined files; one MTrk each; no notes from other parts; common origin/end/map; no forbidden patch commands; deterministic re-export from the same revision. Independently reconstruct event streams and compare within approved conversion tolerance. Include silence, pickups, large gaps, odd meters, tuplets, tempo changes, CC64, exotic metadata and filesystem failures. The supplied MIDI fixtures test the documentation contract only, not a finished exporter.
