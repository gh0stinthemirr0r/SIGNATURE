# Acoustic ensemble request

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Structure

```text
[Global: 92 BPM; beat=quarter; tonal center G]
[Intro: 4 bars of 6/8]
[Verse: 8 bars of 6/8]
[Chorus: 8 bars of 3/4]
[Verse 2: 8 bars of 6/8]
[Final Chorus: 8 bars of 3/4]
[Outro: 4 bars of 6/8]
[Preserve the quarter-note tempo reference at meter changes]
```

## Style

```text
Create exactly seven independent parts: acoustic guitar, upright bass, piano, brushed snare, shaker, lead melody guide and backing melody guide. Use intimate phrasing, intentional rests and connected melodic development. Keep piano left/right hands together as one part. Guides are MIDI notes, not rendered singing.
```

## Exclude

```text
Additional voices, strings, synths, unrequested tempo changes, automatic guitar strum audio.
```

## Expected behavior

Forty bars; distinct 6/8 and 3/4 identities despite equal measure duration. Seven separate output files. Instrument realism is conditional on reviewed profile support.

These are design examples. They are not proof that the corresponding parser, musical operation or Workshop job already exists.
