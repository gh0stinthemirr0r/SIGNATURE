# Structure / Style / Exclude compiler

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F01 · **First delivery gate:** P02 · **Requirements:** R002, R003, R004, R024


## Purpose and user contract

Make three prompts sufficient to describe a composition, while keeping all exact instructions inspectable. Structure contains form and timing, not lyrics. Style contains musical character and the requested ensemble. Exclude identifies unwanted elements. Users are not required to duplicate requirements across fields or supply JSON.

The authoritative prompt language is SIGNATURE's versioned grammar. Familiar brackets are an interaction convention, not a claim that Suno has a formal compatible grammar. There are no inherited Suno character limits. Set explicit application limits for payload size and complexity and explain them in the editor.

## Parsing stages

Normalize Unicode punctuation without altering musical accidentals; retain the original text. Recognize exact directives locally with source spans. Resolve section references, counts, tempo beat units, chord symbols and named parts. The optional AI adapter translates unsupported prose into the same typed intermediate representation. A semantic pass expands repeats, resolves references and flags conflicting hard constraints. Only then does a plan become eligible for generation.

Supported canonical examples include `[Section: Verse 1; bars=8]`, `[Tempo: 112 BPM; beat=quarter]`, `[Meter: 7/8; groups=2+2+3]`, `[Meter sequence: 7/8, 11/16; repeat=4]` and `[Lock: Hook A; pitch,rhythm]`. Friendly equivalents are accepted only when the parser/model can produce a unique interpretation. Exact values extracted from the text must not be replaced by the model.

Offline, the canonical grammar and structured controls remain available. Unlimited natural-language understanding is not advertised without a compatible model. A parse error retains the text and points to the unresolved phrase; it does not silently strip the instruction.

## Constraint policy

Promote explicit numerical counts, selected roster and clear negative instrument instructions to hard requirements. Keep mood, emotional temperature and stylistic intensity soft unless translated to a visible measurable constraint. A genre suggestion cannot override the user's meter. Existing locks require explicit unlock approval. Scoped exact declarations refine ordinary defaults; contradictory declarations at the same effective scope yield an error.

If Style requests a piano but Exclude says no piano, show both source spans and resolve before generating. Do not use a hidden fixed hierarchy to erase one. If a strict total duration contradicts fixed bars, meters and tempo, report the computed mismatch and possible parameters to relax. Suggestions remain proposals.

## Interpreted Plan

Show expanded section/bar counts, timing events, tonal assumptions, exact roster, protected objects, excluded objects, unsupported requests, export warnings and inferred defaults. Each item links back to text. Editing the plan must either update a clearly designated canonical representation or create a visible override; avoid two silently divergent sources of truth.

Store the parser version, source spans and interpretation digest. Existing projects retain the reviewed plan rather than reparsing old prompts under a new grammar during load.

## API and state

`parse_request` returns `valid`, `needs_resolution` or `unsupported`, together with diagnostics and a draft plan. `confirm_plan` stores an immutable interpreted revision. The schema is in `contracts/song-request.schema.json`; plan/score semantics are in the domain model. Model tool schemas are generated as a compatible subset rather than sent as arbitrary JSON Schema.

## Acceptance tests

Parse the 52-bar reference prompt into exactly eight sections and nine parts. Detect contradictory tempo declarations. Preserve the Dorian tonal label. Reject a repeat that expands beyond the maximum size. Keep unknown directives visible. Verify exact values are identical in offline canonical parsing and AI-assisted parsing of equivalent wording. Add no vocal part because Structure contains a `[Chorus]` label.

## Dependencies and failure behavior

Needs F02 timing, F05 roster and F21 versioned state. F20 expands prose coverage later. Resource limits prevent deeply nested or enormous expansions. A failed parse cannot mutate the accepted score, leak the prompt to cloud without consent or cause the application to infer missing instruments silently.
