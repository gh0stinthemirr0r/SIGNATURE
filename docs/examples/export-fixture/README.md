# Individual MIDI export test fixture

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## What these files are

Three original, minimal **diagnostic** MIDI files, authored for this documentation package. They are not a generated full song and do not demonstrate a finished SIGNATURE plugin. Each file is Type 0 with one track and one intended sound part. There is no combined file.

The eight measures alternate 7/8 and 11/16, totaling 25 quarter-note units at a requested 112 quarter BPM. Kick plays at measure starts. Synth Bass intentionally begins after 25/4 quarter units. Pad sustains a simple chord. These deliberately sparse events make timing and part isolation easy to verify.

## Expected results

All files use 960 PPQ, identical meter/tempo metadata, a shared origin and end-of-track at tick 24000. Bass leading silence must remain. No Program Change, bank selection or SysEx is present. Assign an appropriate tone to each file independently; the kick note is a neutral test mapping rather than a mandated sampler convention.

MIDI stores the tempo as 535714 microseconds per quarter. That rounds the ideal 112 BPM slightly; the full-span elapsed-time deviation is about 7.143 microseconds. Musical-grid positions are exact for these events. The manifest reports these two precision dimensions separately.

## FL import caution

Disable Realign events when preserving synchronized leading silence. Import controller/time-signature data through the appropriate tested workflow; these fixtures contain no CC automation. A file import is not proof that FL's Playlist tempo map was updated. See the official import reference [S04](../../10-SOURCES-AND-EVIDENCE.md) and the host compatibility plan.

## Validate

Run `python tools/validate_docs.py` from the docs root. The checker reads these files and compares absolute note events to `score.json`, verifies independent parts and hashes, and checks common metadata/end positions. Host import still requires an actual FL Studio test and remains marked not run.
