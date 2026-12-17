# SIGNATURE
## Generative Composition & Musical Intelligence

**Documentation-first project · Design baseline 0.1.0-design · 2026-10-02**

> Structure + Style + Exclude → coordinated original musical performances → **one synchronized MIDI file per requested sound part**.

Open **[the offline documentation portal](index.html)** for the browsable version, or read the Markdown files directly. The portal runs from this extracted folder without a server or internet connection.

## Start here

| Read order | Document | Purpose |
|---|---|---|
| 1 | [Project overview](00-PROJECT-OVERVIEW.md) | Complete product vision, scope, decisions and workflow. |
| 2 | [Product requirements](01-PRODUCT-REQUIREMENTS.md) | 50 traceable requirements and immutable constraints. |
| 3 | [System architecture](02-SYSTEM-ARCHITECTURE.md) | C++/JUCE, Svelte/Three.js and Rust responsibilities. |
| 4 | [Canonical domain model](03-DOMAIN-MODEL.md) | Exact time, events, instrument roles, locks and revisions. |
| 5 | [Phased implementation](04-PHASED-IMPLEMENTATION-PLAN.md) | 11 phase plans, dependencies and release gates. |
| 6 | [Developer handoff](09-DEVELOPER-HANDOFF.md) | Initial implementation assignment and coding-agent instructions. |

## What is included

**24 feature specifications · 11 implementation phases · 50 requirements · 54 backlog tasks · 8 architecture decisions · 8 JSON Schemas.**

Also included: original three-field prompt examples, a manually constructed 52-bar plan, scoped revision/package fixtures, three independently decoded diagnostic MIDI files, 24 future acceptance suites, a host compatibility ledger, security/privacy/rights planning, source references and runnable documentation checks.

The catalog inventories contain **306 style/genre/tradition candidates**, **132 instrument/sound-role candidates** and **128 theory/technique candidates**. Every catalog entry is explicitly unresearched and generation-disabled. These are a research backlog—not working presets or a claim of authenticity.

## Project status

This is a comprehensive implementation blueprint and documentation project. **It is not a compiled VST3 or a finished application source repository.** Product behavior is planned. The included validation results apply only to documentation contracts and authored fixtures; no FL Studio product tests have been run.

The three MIDI files are intentionally simple export diagnostics, not a generated full song. They prove their own file structure/alignment against an authored score, not the quality or completeness of an unbuilt composition engine.

## Directory guide

```text
SIGNATURE/
└── docs/
    ├── README.md / index.html
    ├── 00-PROJECT-OVERVIEW.md ... 11-GLOSSARY.md
    ├── AGENTS.md / CHANGELOG.md
    ├── features/       24 individual feature specifications
    ├── phases/         11 phased delivery plans
    ├── decisions/      8 architecture decision records
    ├── contracts/      schemas, grammar, commands and errors
    ├── catalogs/       genre, instrument and theory backlogs
    ├── examples/       prompt, plan, revision, package and MIDI fixtures
    ├── planning/       backlog, traceability and compatibility ledgers
    ├── qa/             future acceptance suites and actual doc-check reports
    ├── reference/      verified source register
    ├── tools/          documentation validator and its requirements
    └── PACKAGE-MANIFEST.json
```

## Feature documentation

| ID | Feature |
|---|---|
| F01 | [Structure / Style / Exclude compiler](features/F01-prompt-language.md) |
| F02 | [Exact meter, tempo and musical timeline](features/F02-meter-tempo.md) |
| F03 | [Harmony and voice-leading engine](features/F03-harmony.md) |
| F04 | [Rhythm, groove and percussion engine](features/F04-rhythm.md) |
| F05 | [Natural-language instrument roster and ensemble](features/F05-ensemble.md) |
| F06 | [Whole-song form and orchestration](features/F06-song-arrangement.md) |
| F07 | [Melody, hooks, motifs and counterpoint](features/F07-motifs.md) |
| F08 | [Creative AI revision and selective regeneration](features/F08-creative-revision.md) |
| F09 | [Controlled randomization and variation](features/F09-randomization.md) |
| F10 | [Genre/style catalog and blending](features/F10-genre-library.md) |
| F11 | [Theory knowledge and executable capabilities](features/F11-theory-library.md) |
| F12 | [Artist-inspired influence profiles](features/F12-artist-influence.md) |
| F13 | [Workshop research and capability authoring](features/F13-workshop-authoring.md) |
| F14 | [Controlled engine-code evolution](features/F14-workshop-engine.md) |
| F15 | [MIDI import and source preservation](features/F15-midi-import.md) |
| F16 | [Individual synchronized MIDI export](features/F16-midi-export.md) |
| F17 | [Playback, preview and FL host integration](features/F17-playback.md) |
| F18 | [Prompt-driven composition workspace](features/F18-workspace.md) |
| F19 | [Three.js cerebral musical visualization](features/F19-visualization.md) |
| F20 | [OpenAI and provider management](features/F20-ai-provider.md) |
| F21 | [Project persistence, history and recovery](features/F21-persistence.md) |
| F22 | [Instrument mappings and expressive performance](features/F22-expression.md) |
| F23 | [Accessibility and performance modes](features/F23-accessibility-performance.md) |
| F24 | [Diagnostics, observability and support](features/F24-diagnostics.md) |

## Verification

Run from `SIGNATURE/docs/`:

```text
python -m pip install -r tools/requirements.txt
python tools/validate_docs.py
```

Dependency installation requires network access only if the package is not already installed. The validator itself performs no network calls, invokes no provider and launches no FL Studio process. Without `jsonschema`, the complete schema check fails visibly instead of claiming a full pass.

## Important design boundaries

No combined/grouped/conductor-only MIDI exports. No unrequested instruments. No silent meter/tempo/lock changes. No cloud dependency for accepted replay/export. No secrets in the webview. No arbitrary self-modifying code in the running plugin. No mandatory graphics. No source-use, artist endorsement or model-quality guarantees implied by a catalog label.

## Evidence and changes

See [sources and limitations](10-SOURCES-AND-EVIDENCE.md), [quality gates](07-QUALITY-AND-ACCEPTANCE.md), [risk register](08-RISKS-AND-OPEN-DECISIONS.md), [architecture decisions](decisions/ADR-001.md) and [change history](CHANGELOG.md). Maintain the latest explicit user decisions as authoritative; technical choices can be revised only with a recorded rationale and tests.
