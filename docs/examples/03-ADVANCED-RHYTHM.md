# Advanced-rhythm request

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Structure

```text
[Global: 120 BPM; beat=quarter]
[Section A: 8 bars alternating 13/16 grouped 3+3+2+3+2 and 5/4 grouped 2+3]
[Section B: 4 bars of 7/8 grouped 2+2+3]
[Keep a three-quarter-note percussion cycle continuous across bar boundaries]
```

## Style

```text
Create exactly four parts: kick, metallic percussion, synth bass and plucked synth. Preserve the independent percussion cycle; make the pluck answer the bass. Treat the cycle as a lane cycle, not a request to change the global measure map.
```

## Exclude

```text
Extra drum parts, reset of every pattern on each bar, silent quantization of tuplets.
```

## Expected behavior

Global meter and independent lane cycle coexist. Nonrepresentable timing must be reported at export rather than silently changed.

These are design examples. They are not proof that the corresponding parser, musical operation or Workshop job already exists.
