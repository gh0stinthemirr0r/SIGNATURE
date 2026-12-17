# Diagnostics, observability and support

> SIGNATURE · Design baseline 0.1.0-design · 2026-10-02
> Status: specification / planned behavior unless explicitly marked as a documentation test result.

**Feature:** F24 · **First delivery gate:** P00 instrumentation; P09 release · **Requirements:** R048


## Purpose

Make failures diagnosable without exposing musical content or secrets by default. Distinguish observed runtime facts, proposed targets and subjective musical evaluation.

## Observability model

Assign request, project, candidate, export and Workshop job IDs. Emit bounded stage timings, error codes, resource counters and validation outcomes. Native audio metrics are collected through real-time-safe counters, then read outside the callback. Never log note-by-note streams or prompt text unless the user enables a narrowly scoped diagnostic capture.

Track parser diagnostics, generation bounds, lock violations, export quantization, file-write failures, IPC reconnects, provider request/usage status, visual context losses and package validation. A progress bar should indicate known work stages; do not invent a percentage for an opaque provider request.

## Support bundle

Provide an explicit preview of the bundle's contents: application versions, host/OS summary, selected settings, redacted logs and optional minimal reproduction. Exclude credentials, full research documents, source audio and private composition text by default. The user can include a sanitized project only with consent. Diagnostics export uses an allowed directory and safe filenames.

## Compatibility ledger

Each claim records plugin build, FL build, OS, audio driver, sample rate/buffer, CPU/GPU, WebView2 version, test case and outcome. "Works in FL Studio" is not inferred from a generic VST validator. Record separate results for File-menu import, Piano Roll drop, Channel Rack import, CC import, timing metadata and live MIDI routing.

## Musical evaluation

Maintain a benchmark set with exact constraints and subjective listening tasks. Report hard-constraint pass/fail independently of preference ratings. Capture reviewers' rubric and scope without claiming a universal quality score. Store generation seed/version/model and the actual candidate so comparisons can be repeated.

## Incident response

For a suspected bad pack: quarantine new generation use, retain accepted notes, offer registry rollback and identify affected projects. For a leaked key: stop using the credential, guide removal/revocation and avoid further logging. For corrupt state: recover the last verified snapshot. For an update regression: revert to the previous signed build and preserve compatibility evidence.

## Acceptance tests

Inject provider timeout, invalid score patch, disk-full, corrupted package, companion crash, missing runtime and GPU loss. Confirm actionable error messages and preserved accepted music. Scan every log/support artifact for secrets and private content. Verify documentation checks are reported as documentation checks—not as evidence that the VST itself has passed host tests.
