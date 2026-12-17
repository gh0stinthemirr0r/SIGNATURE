# Documentation validation utility

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

## Purpose

`validate_docs.py` is the only delivered executable Python utility. It validates this documentation package, starter schemas and authored fixtures. It is not SIGNATURE's native musical engine, MIDI exporter or plugin source.

Run it from any directory using its path. It locates the docs root relative to the script. Full schema validation uses the pinned `jsonschema` dependency in `requirements.txt`. MIDI fixture reconstruction uses an independent bounded standard-library reader, not the Mido code used to author those fixtures.

## Commands

```text
python tools/validate_docs.py
python tools/validate_docs.py --report qa/local-validation.json
```

By default it prints results without modifying the package. The optional report path deliberately writes a new report. Re-running after editing the package may change counts and timestamps. Package integrity hashes describe the delivered version and should be regenerated only through a reviewed packaging process after changes.

## Scope limits

It checks documents, examples and structural invariants. It does not call OpenAI, launch FL Studio, build C++/Rust/Svelte code, assess musical quality or test GPU performance. Future product tests remain marked not run in the acceptance and host ledgers.
