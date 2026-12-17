# Theory knowledge and executable capabilities

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F11 · **First delivery gate:** P05; basic operators P03 · **Requirements:** R029


## Purpose

Build substantial musical intelligence that can explain, recognize, generate and transform—not just recite terminology. These are separate capability claims. A correct written definition does not establish that a generator implements a technique.

## Knowledge record

Each concept has a stable ID, definitions, prerequisites, notation conventions, examples, counterexamples, sources and scope. Link it to operator IDs and specific tests when executable behavior exists. Distinguish a music-theory interpretation from a mathematical fact or a measurable note relationship. Multiple valid analyses may coexist with confidence and assumptions.

The catalog covers harmony, voice-leading, melody, rhythm, form, orchestration, pitch systems and analysis. Non-Western practice modules require careful domain-specific modeling; a scale name alone does not represent a tradition. Do not import copyrighted textbooks wholesale into the library.

## Executable operators

An operator declares typed inputs, preconditions, outputs, constraints preserved, dimensions it may change, deterministic behavior and resource bounds. Examples include retain common tones, create a delayed imitation, revoice within a register, construct an additive pulse, or fit a permitted non-chord tone. Each needs independent tests and failure cases.

The model can request an operator only if its capability is available for that operation. A plan referencing an unknown operator remains unsupported until Workshop resolves it. Arbitrary text in a theory file is never executed as code.

## Retrieval and explanation

Use a local indexed, versioned knowledge store for relevant concepts and examples. Retrieval snippets carry source identity and exact context; cited statements should be traceable. The AI explains observed score relationships rather than inventing post-hoc justifications. An "analyze" action need not modify any score.

Start with retrieval plus explicit operators and evaluation. Fine-tuning is not a prerequisite. Later fine-tuning requires a demonstrated task gap, licensed dataset, held-out tests, leakage review and measurable benefit over the baseline. It cannot replace arithmetic or validation.

## Evolution

A new theory request may create a knowledge pack, behavior pack or engine extension. The registry must expose which one was delivered. "We added a definition" is not reported as "generation now supported". Concept updates create new versions; references and tests remain auditable.

## Acceptance tests

A common-tone preservation explanation names notes that actually persist. A canon operator produces the exact requested delay. A modal plan retains its declared pitch behavior without being relabeled as major/minor merely for convenience. Unknown terminology is researched or diagnosed rather than hallucinated. A technically correct operator is evaluated separately from whether its result sounds desirable.
