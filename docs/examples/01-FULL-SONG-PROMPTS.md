# Reference full-song prompt

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Purpose

This is an original illustrative SIGNATURE prompt, not an existing generated song or Suno command. It uses friendly natural language beyond the canonical offline grammar subset; AI-assisted interpretation or equivalent structured editing is required until those phrases are implemented. `allow_cloud:false` in the JSON is a consent default, not a claim that every phrase can be parsed offline.

## Structure

```text
[Global]
[Tempo: 112 BPM; beat=quarter]
[Tonal center: D Dorian]

[Intro — 4 bars — 7/8 grouped 2+2+3]
[Melodic synth bass and pad only]
[Introduce a bass motif that returns throughout the song]

[Verse 1 — 8 bars]
[Alternate 7/8 grouped 2+2+3 and 11/16 grouped 3+3+3+2]
[Repeat that two-bar sequence four times]
[Kick, snare, closed hats, percussion, sub-bass and arpeggiator enter]
[Keep melodic bass active beneath sustained harmony]

[Chorus 1 — 8 bars — 4/4]
[Lead synth introduces Hook A]
[Open voicings; make Hook A the foreground]

[Verse 2 — 8 bars]
[Use the same meter sequence as Verse 1]
[Develop accompaniment without replacing the bass motif]

[Chorus 2 — 8 bars — 4/4]
[Repeat Hook A with identical pitches and local rhythmic placement]
[Vary the percussion around it]

[Bridge — 4 bars — 5/4 grouped 3+2]
[Tempo: 96 BPM; beat=quarter]
[Lead synth rests; bass and arpeggiator move forward]

[Final Chorus — 8 bars — 4/4]
[Tempo: 112 BPM; beat=quarter]
[Preserve Hook A; develop only existing accompaniment]

[Outro — 4 bars — 7/8 grouped 2+2+3]
[Return to melodic synth bass and pad only]
[End all notes at the final bar boundary]
```

## Style

```text
Dark electronic pop with connected extended harmony, interlocking rhythm,
active sustained melodic bass and an immediately recognizable recurring hook.
Create exactly these separate parts: kick, snare, closed hi-hat, percussion,
sub-bass, melodic synth bass, synth pad, arpeggiator and lead synth.
Keep sub-bass and melodic bass complementary. The pad sustains harmonic support;
the arpeggiator answers rather than competes with the lead. Develop percussion
between sections. Actual synth tones will be assigned after MIDI export.
```

## Exclude

```text
Guitar, orchestral instruments, vocal parts, unrequested parts, additional sections, unrequested tempo changes, replacement of specified meters, changes to protected melodies.
```

## Expected interpreted result

Eight sections, 52 bars, nine exact sound parts, 194 quarter-note units. The bridge occupies 20 quarter units at 96 BPM; the remaining 174 are at 112. Ideal duration is 740/7 seconds (approximately 105.714 seconds). These are deterministic arithmetic expectations, not a claim that a musical generator has been implemented.

The accompanying `full-song/plan.json` is manually constructed from these requirements and validated as a design fixture. MIDI note performances for this full song are deliberately not fabricated.
