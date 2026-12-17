"""Run independent verification and retain actual results, never planned passes."""
import hashlib
import json
import pathlib
import re
from datetime import datetime, timezone
import subprocess
import sys
import time

ROOT = pathlib.Path(__file__).resolve().parents[1]
EVIDENCE = ROOT / 'tests/evidence'
EVIDENCE.mkdir(exist_ok=True)
ARTIFACTS = [
    'build/Signature_artefacts/Release/Standalone/SIGNATURE.exe',
    'build/Signature_artefacts/Release/VST3/SIGNATURE.vst3/Contents/x86_64-win/SIGNATURE.vst3',
    'build/Signature_artefacts/Release/Standalone/signature-workshop.exe',
    'build/Signature_artefacts/Release/VST3/SIGNATURE.vst3/Contents/x86_64-win/signature-workshop.exe',
    'build/signature_cli_artefacts/Release/signature_cli.exe',
]


def artifact_hashes():
    paths = ARTIFACTS + ['build/signature_runtime_tests_artefacts/Release/signature-workshop.exe']
    hashes = {path: hashlib.sha256((ROOT/path).read_bytes()).hexdigest() for path in paths}
    if len({value for path, value in hashes.items() if path.endswith('signature-workshop.exe')}) != 1:
        raise SystemExit('Companion mismatch. Run tools/stage-companion.ps1 before verification.')
    return {path: hashes[path] for path in ARTIFACTS}


def write_report(report):
    out = EVIDENCE / 'build-verification.json'
    temp = out.with_suffix('.json.tmp')
    temp.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    temp.replace(out)


def portable_log(text):
    """Avoid embedding the developer's machine and account paths in release evidence."""
    for directory, label in ((ROOT, '<workspace>'), (pathlib.Path.home(), '<home>')):
        path = re.escape(directory.as_posix()).replace('/', r'[\\/]')
        text = re.sub(path, label, text, flags=re.IGNORECASE)
    return text


COMMANDS = [
    ['ctest', '--test-dir', 'build', '-C', 'Release', '--output-on-failure'],
    [sys.executable, 'tests/acceptance.py'],
    [sys.executable, 'tests/harmony.py'],
    [sys.executable, 'tests/studio.py'],
    ['node', 'tests/studio.mjs'],
    ['node', 'tests/exploration.mjs'],
    ['node', 'tests/workspace.mjs'],
    ['node', 'tests/structure.mjs'],
    ['node', 'tests/keys.mjs'],
    ['npm.cmd', '--prefix', 'ui', 'run', 'check'],
    ['cargo', 'test', '--locked'],
    ['cargo', 'clippy', '--locked', '--', '-D', 'warnings'],
    [sys.executable, 'tools/collect-notices.py', '--check'],
    [sys.executable, 'docs/tools/validate_docs.py'],
]
results = []
# An interrupted or failed verification must not leave a previous pass usable for packaging.
started = datetime.now(timezone.utc).isoformat()
write_report({'status': 'incomplete', 'started_utc': started})
hashes = artifact_hashes()
with (EVIDENCE / 'verification.txt').open('w', encoding='utf-8') as log:
    for command in COMMANDS:
        display = ['python' if value == sys.executable else value for value in command]
        print('Running:', ' '.join(display), flush=True)
        start = time.perf_counter()
        cwd = ROOT / 'services/workshop' if command[0] == 'cargo' else ROOT
        result = subprocess.run(command, cwd=cwd, capture_output=True, text=True, encoding='utf-8', errors='replace', timeout=240)
        duration = time.perf_counter() - start
        log.write(f"COMMAND: {' '.join(display)}\nEXIT: {result.returncode}\nSECONDS: {duration:.3f}\n")
        log.write(portable_log(result.stdout + result.stderr) + '\n')
        log.flush()
        results.append({'command':display, 'cwd':cwd.relative_to(ROOT).as_posix(), 'exit_code':result.returncode, 'seconds':round(duration,3)})
        print(result.stdout[-3000:], flush=True)
        if result.returncode:
            print(result.stderr, file=sys.stderr)
            raise SystemExit(result.returncode)
    if artifact_hashes() != hashes:
        raise SystemExit('A build artifact changed during verification. Re-run verification.')
    log.write('ALL LISTED CHECKS PASSED. No FL Studio, live provider, musical-listening or UI interaction pass is implied.\n')
write_report({
    'status': 'passed', 'started_utc': started, 'finished_utc': datetime.now(timezone.utc).isoformat(),
    'checks': results, 'artifacts_sha256': hashes,
    'not_verified': ['FL Studio compatibility', 'live API behavior', 'listening quality',
                     'UI interaction/accessibility', 'release security/licensing'],
})
