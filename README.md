# SIGNATURE

**Compose an arrangement, audition alternatives, and export each instrument on its own timeline-aligned track.** SIGNATURE runs on Windows as a standalone app or a VST3 instrument. The same local engine powers a command-line tool for generating and checking MIDI.

[**Download for Windows x64**](https://github.com/gh0stinthemirr0r/SIGNATURE/releases/download/v0.1.0-dev.12/SIGNATURE-0.1.0-dev.12-windows-x64.zip) · [Release notes and SHA-256](https://github.com/gh0stinthemirr0r/SIGNATURE/releases/tag/v0.1.0-dev.12) · [Build from source](#build-from-source) · [Design documents](docs/README.md)

![The SIGNATURE arrangement editor showing the eight-part D dorian example with its note constellation and pitch activity](assets/screenshots/arrangement.jpg)

Give SIGNATURE a form, a key and a list of instruments. The generator writes parts against a shared harmonic cycle and meter map. A **candidate** stays separate from the **accepted** song so you can compare two versions without overwriting the one you want to keep. Composition, playback, project files and export work offline. Optional OpenAI assistance is limited to proposing edits.

## Install the Windows preview

This is an **unsigned development prerelease** for Windows x64. It includes the standalone app, a VST3 bundle, the command-line tool, the optional provider companion and offline documentation.

1. Download the Windows ZIP from [Releases](https://github.com/gh0stinthemirr0r/SIGNATURE/releases). Choose the asset ending in `windows-x64.zip`. GitHub's source archives contain the code only.
2. Extract the entire archive. The editor uses Microsoft Edge WebView2 Evergreen. The native binaries require the Microsoft Visual C++ 2022 x64 runtime.
3. Open `Standalone/SIGNATURE.exe`. Keep `signature-workshop.exe` beside it if you want provider assistance. No account or API key is required to compose.
4. For plug-in testing, copy the **entire** `SIGNATURE.vst3` directory to a VST3 location scanned by your host. Rescan the host and load SIGNATURE as an instrument. Leave the companion inside `Contents/x86_64-win`.

The internal preview uses its own clock. Host transport following, live MIDI routing and FL Studio compatibility are unverified. Start with the standalone app if you want to generate parts for a DAW.

<details>
<summary>Verify the downloaded archive in PowerShell</summary>

Download the adjacent `.sha256` file into the same directory. Run the following there.

```powershell
$zip = 'SIGNATURE-0.1.0-dev.12-windows-x64.zip'
$expected = ((Get-Content -LiteralPath "$zip.sha256" -Raw).Trim() -split '\s+')[0]
if ((Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash -ne $expected) {
    throw 'Archive checksum mismatch'
}
```

The checksum compares the archive with the published build. The binaries have no code signature.

</details>

## First session

The [example brief](examples/first-song.json) matches the initial editor settings. It uses **D dorian**, **112 BPM**, **36 bars** and eight parts. The bridge alternates 7/8 and 11/16 before the last chorus returns to 7/8.

1. **Plan** — Inspect the opening beat groups, song length and instrument list. Choose **Bridge** to see its contrasting meters. The native parser checks the draft after you pause typing.
2. **Creative Studio** — Keep the seed for a repeatable starting point, or try the House, Ambient, Broken beat or Lo-fi recipe. Recipes preserve the requested ensemble.
3. **Generate candidate** — Inspect the resulting arrangement. Choose a section, press **Loop** and **Audition**, then mute or solo parts in **Audition mix**. Changing a playback setting restarts the preview.
4. **Accept candidate** — This becomes the version used by **Save project** and export. Saving a `.signature` project retains notes, locks, the accepted brief and sound settings. Reopening it plays the stored events without regenerating them.
5. **Revise & export** — Select the accepted parts you want. Export separate MIDI files, aligned stereo stems, or a full stereo WAV. You can first make a scoped edit and compare it with the accepted version.

![Plan showing the five-section example, an opening meter grouped 2 + 2 + 3 and its requested instruments](assets/screenshots/plan.jpg)

## Write a composition brief

Paste this into **Structure** to reproduce the example form.

```text
[Global]
[Tempo: 112 BPM; beat=quarter]
[Meter: 7/8; groups=2+2+3]
[Section: Intro; bars=4]
[Section: Verse; bars=8]
[Section: Chorus; bars=8]
[Section: Bridge; bars=8]
[Meter sequence: 7/8, 11/16; repeat=4]
[Section: Final Chorus; bars=8]
```

| Field | How it affects the song |
| --- | --- |
| Structure | A section needs a name and bar count. A tempo, meter or repeating meter sequence after a section header affects that section only. With no global timing directives, the engine uses 120 quarter BPM and 4/4. |
| Style | Stores your creative direction with the project. Free-form prose does not currently change the generated notes. |
| Include | Names each requested part. Separate names with commas, semicolons or new lines. Use `Glass (pad), Cloud (pad)` for two independently exportable layers. |
| Key | Select the tonic and major, minor, dorian or mixolydian. Randomizing the key keeps the form and instruments. |
| Exclude | Blocks conflicting instrument roles. A conflict or unsupported role produces a diagnostic before generation. |
| Seed | Controls deterministic local choices. Reuse the same seed, settings and engine build for repeatable generation. |

**Randomize structure** changes the form, tempo and global meter. **Vary meter when randomizing** also introduces a contrasting section. **Undo randomize** restores the previous structure. These controls change the draft. Generate another candidate to apply them.

<details>
<summary>Supported instrument roles and aliases</summary>

| Family | Roles |
| --- | --- |
| Drums | Kick, Snare, Hats, Clap, Open Hat, Shaker, Rim, Toms, Percussion |
| Bass | Bass, Sub Bass, Reese Bass, Acid Bass |
| Harmony | Pad, Low Pad, High Pad, Piano, Synth Keys, Pluck, Chord Stab |
| Melody and texture | Arp, Lead, Drone, Texture |

Aliases include 808, Analog Pad, Ambient Pad, FM Keys, Electric Piano, Synth Pluck, Supersaw Lead, Mono Lead and Granular Texture. The local synth provides audition sounds. Assign your own instruments after importing MIDI. The searchable capability library also lists research candidates that have no executable generation profile.

</details>

## Creative Studio

![Creative Studio with editable Roman degrees, diatonic chord names and recipe controls](assets/screenshots/studio.jpg)

| Area | What you can change |
| --- | --- |
| Harmony | A shared progression or a separate cycle per section. Select triads, sevenths, ninths or voicings that develop by section. |
| Melody & arps | Phrase density, recurring motifs, rising or falling contours and arches. |
| Bass & 808 | Sustained roots, grouped accents, pulses or syncopated fifths, with octave shifts. |
| Drums | Grouped, four-on-the-floor, broken-beat or half-time grooves, plus optional fills and eighth-note swing. |
| Synth sounds | Warm, bright, soft or seeded patches, harmonic colour and envelope decay. |
| Effects | Dry sound, stereo echo, saturation or lo-fi filtering and bit reduction with a wet/dry control. |

**Try a different bridge.** Select the fourth section in **Chord cycle**, enter `I, IV, II, V` in **Roman degrees**, and inspect the first eight bars. A custom cycle accepts 1–16 degrees and advances once per bar. Overrides follow section numbers, so review them after reordering the form. **Use global** removes the override. Presets can hold each chord for two intro bars, start bridges on the third chord and resolve an outro on I.

**Try 60% swing.** The offbeat eighth starts three fifths of the way through each complete quarter. At 50% the rhythm is straight. The range ends at 75%. Each bar resets the pattern, leaving incomplete quarters straight. Swing affects percussion, bass, lead, arps, plucks and chord stabs. The Drums randomizer preserves this shared setting. **Randomize all** can change it.

## Compare and revise

Once you have accepted a song, generate an alternative or use **Preview revision**. Switch between **A · Accepted** and **B · Candidate**. The note comparison matches event IDs by part and counts added, removed and changed notes. A sound or effects change may leave the note counts identical.

- **Constellation** maps time, pitch and part to three axes. Drag to orbit or scroll to zoom. The ring shows the opening meter of the selected range. The view draws up to 32 parts and 1,000 notes per part.
- **Piano roll** shows durations, velocity and pitch labels. Inspect a part or zoom into a section to narrow the 2,000-note display limit. Pitch-class counts include percussion. **Focus** mode removes the 3D view.
- **Use selection for revision** copies the inspected part and section into the revision controls. Choose transpose, velocity adjustment, velocity variation or thinning. Enter boundaries in quarter notes as decimals or exact fractions such as `1/3`. A selection that cuts through a sustained note is rejected.
- **Lock** protects an entire part. Full generation requires unlocking all parts. Scoped revisions can still target the unlocked parts. Resolve a pending candidate before locking or starting another revision.

![Accepted parts and the scoped revision and export controls in SIGNATURE](assets/screenshots/revision.jpg)

Undo and redo restore accepted data in the running session. Save important versions to disk. **New project** clears the current session after confirmation. **Refresh** replaces draft inputs with the current native snapshot.

## Playback and export

A section preview retriggers notes held at the entry point, including sustained notes. A loop must be at least 50 ms. Each pass resets voices and effects and tapers the final 4 ms. A one-shot preview allows two seconds for releases and effects. Muting, soloing and choosing a loop range only affect audition.

**Exports use the full accepted song**, even when a different candidate is displayed. Choose a parent directory. SIGNATURE creates a fresh output path and preserves leading silence across parts.

| Output | What you get |
| --- | --- |
| MIDI | One Type 0 MIDI file per selected part, with a common tick resolution, pickup shift, timing maps and final tick. There is no combined MIDI file. |
| Audio stems | Aligned 48 kHz, 24-bit stereo WAV files for selected parts and a manifest with hashes. Each stem has its own effects and saturation, so adding them together can sound different from the mix. |
| Full stereo WAV | One 48 kHz, 24-bit render using the accepted synth and effects settings with a two-second tail. |

Tick positions must be exactly representable. When MIDI tempo values require rounding to whole microseconds, enable **Allow MIDI tempo rounding** to proceed. The manifest reports the elapsed-time error bound. For FL Studio import, turn off **Realign events** to retain leading silence. Check timing and channel routing in your host.

Audio rendering is limited to ten minutes per song and thirty minutes of aggregate stem audio per batch. Local generation stops at 50,000 notes or 128 parts. If the engine rejects a large request, shorten the form or reduce the ensemble.

### Import existing MIDI

**Import MIDI** reads a single Type 0 track on one channel with supported notes, timing events and controllers. You can inspect the import before accepting it. Acceptance locks the part and retains the original bytes and source digest. Re-export uses neutral channel 1.

Separate multi-track files into single-channel parts before import. SMPTE timing, SysEx, pitch bend, pressure, program events, nonzero release velocity and some timing metadata are unsupported. A tempo that cannot be expressed as an exact finite decimal BPM also blocks import. This can affect files from other DAWs.

## Command line

Run the following in PowerShell from the extracted release directory or the repository root after building. The example uses a fresh output directory on each run.

```powershell
$cli = if (Test-Path './signature_cli.exe') {
    './signature_cli.exe'
} else {
    './build/signature_cli_artefacts/Release/signature_cli.exe'
}
$out = New-Item -ItemType Directory -Path ("song-" + [guid]::NewGuid().ToString('N'))
& $cli compose examples/first-song.json "$out/score.json"
& $cli validate "$out/score.json"
& $cli export "$out/score.json" "$out/parts" --approve-tempo-rounding
```

The example produces **eight individual MIDI files** and `manifest.json`. The CLI writes a score JSON directly. The editor saves accepted songs as `.signature` projects. Keep those file formats distinct.

To try swing and a custom bridge from the CLI, add this `studio` property to a copy of [first-song.json](examples/first-song.json). The example below shows only the new property.

```json
{
  "studio": {
    "swing": 60,
    "section_progressions": { "section.4": "I, IV, II, V" }
  }
}
```

## Optional OpenAI assistance

Open **Revise & export → Optional OpenAI assistance** to request a proposed local edit. Enter your own API key through the native credential dialog and choose a compatible model. Windows Credential Manager holds the key. The editor and project files do not receive it.

The consent control covers the instruction and selected part names for one request. The companion sends those fields to the OpenAI Responses API with the selected model and a structured edit schema. It does not send the note arrays, MIDI source bytes or audio. Requests set `store: false`. Provider retention rules and charges may still apply.

The local engine checks the selection and locks before applying a proposal as a candidate. There are no automatic retries. Limits are 1,024 output tokens per request and ten requests per running instance. Cancellation may still incur a charge. Live API behavior has not been verified with credentials.

## Build from source

Use a Windows x64 machine and PowerShell 7. The initial bootstrap requires network access to retrieve dependencies.

| Tool | Requirement |
| --- | --- |
| Git and CMake | Git on PATH and CMake 3.24 or newer |
| Visual Studio | Visual Studio 2022 with Desktop development with C++ and a Windows SDK |
| Node.js and npm | Node 24 and the bundled npm |
| Python | Python 3.11 or newer with pip |
| Rust | rustup, toolchain 1.98.1 for MSVC, Clippy and rustfmt |
| Editor runtime | Microsoft Edge WebView2 Evergreen |

```powershell
git clone https://github.com/gh0stinthemirr0r/SIGNATURE.git
Set-Location SIGNATURE
python -m pip install -r docs/tools/requirements.txt
./tools/bootstrap.ps1
python tools/verify.py
```

Bootstrap verifies the JUCE 8.0.12 commit and WebView2 SDK archive, installs the locked editor dependencies, builds the native targets and Rust companion, stages the binaries and runs CTest. It does not install a VST3 globally or call OpenAI.

| Target | Release path under `build/` |
| --- | --- |
| Standalone | `Signature_artefacts/Release/Standalone/SIGNATURE.exe` |
| VST3 bundle | `Signature_artefacts/Release/VST3/SIGNATURE.vst3` |
| CLI | `signature_cli_artefacts/Release/signature_cli.exe` |

### Development and verification

After changing editor code, build the UI before rebuilding the native targets. JUCE embeds the compiled web assets.

```powershell
npm.cmd --prefix ui run build
cmake --build build --config Release --parallel 4
./tools/stage-companion.ps1
python tools/verify.py
./tools/validate-plugin.ps1
./tools/package-dev.ps1 -PackageName SIGNATURE-local-test
```

The packager requires a successful verification record and a new package name. It compares the standalone, VST3, CLI and both distributed companion copies with their verified hashes before packaging and again inside the ZIP. The separate plug-in validator downloads a pinned pluginval archive on first use.

For UI development, run `npm.cmd --prefix ui run dev`. The browser preview has no native engine. Visit `/test-explorer.html` on the local server for an isolated score fixture. For the actual embedded editor in a fresh test session, build the optional preview target.

```powershell
cmake --build build --config Release --target signature_editor_preview
& './build/signature_editor_preview_artefacts/Release/SIGNATURE Editor Preview.exe'
```

The screenshots above were captured from the native editor preview using the default example. It creates a fresh processor without opening an audio device or recalling your saved song. Use the standalone app for listening.

### Repository map

| Directory | Purpose |
| --- | --- |
| `engine/` | C++20 score model, rational timing, generation, revisions, import, MIDI export and playback preparation |
| `plugin/` | JUCE processor, WebView2 bridge, native dialogs, renderer and provider transport |
| `ui/` | Svelte, TypeScript, Three.js explorer and Creative Studio |
| `services/workshop/` | Optional Rust provider companion |
| `tests/` | Native tests, independent Python MIDI checks, frontend tests and [verification evidence](tests/evidence/verification.txt) |
| `tools/` | Build, validation, packaging and CLI entry points |
| `docs/` | [Original design baseline](docs/README.md), schemas and acceptance plans |

## Status and license

See [implementation coverage](IMPLEMENTATION.md), [build verification](tests/evidence/build-verification.json) and [pluginval output](tests/evidence/pluginval.txt). The automated suite covers generation and timing, MIDI reconstruction, playback and loops, WAV and stem rendering, offline project recall and a credential-free companion probe. Pluginval ran at strictness 5 with GUI tests skipped. Full DAW compatibility, listening quality, accessibility and production readiness remain unverified.

**No project license has been selected.** The [third-party notices](THIRD_PARTY_NOTICES.md) identify upstream terms for the native libraries, bundled editor and companion. They do not license SIGNATURE itself.
