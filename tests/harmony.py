"""Verify harmonic polyphony survives SMF export across modes, meters and seeds."""
import json
import tempfile
from pathlib import Path
from collections import Counter
from acceptance import run, q, verify

with tempfile.TemporaryDirectory(prefix='signature-harmony-') as tmp:
    root = Path(tmp)
    for i in range(16):
        mode = ['major', 'minor', 'dorian', 'mixolydian'][i % 4]
        meter = ['4/4; groups=2+2', '5/4; groups=2+3', '7/8; groups=2+2+3', '11/16; groups=3+3+3+2'][i // 4]
        prompts = {'structure': f'[Tempo: 120 BPM; beat=quarter][Meter: {meter}][Section: Intro; bars=2][Section: Verse; bars=4][Section: Chorus; bars=4][Section: Bridge; bars=2]', 'style':'', 'include':f'Instruments: Pad, Piano, FM Keys, Chord Stab, Pluck, Bass, Lead, Arp; Key: D {mode}', 'exclude':'', 'seed':str(i)}
        source, output = root/f'{i}.json', root/f'{i}-score.json'
        source.write_text(json.dumps(prompts))
        run('compose', source, output)
        score = json.loads(output.read_text())
        for part in score['parts'][:5]:
            density = Counter(q(n['at_q']) for n in part['notes'])
            assert max(density.values()) == 5, (part['name'], density)
            assert 3 in density.values() and 4 in density.values(), part['name']
            assert len({n['velocity'] for n in part['notes']}) > 3
        assert max(Counter(q(n['at_q']) for n in score['parts'][5]['notes']).values()) == 1
        duplicate = root/f'{i}-repeat.json'
        run('compose', source, duplicate)
        assert json.loads(duplicate.read_text()) == score
        folder = root/f'export-{i}'
        run('export', output, folder)
        verify(score, folder)
print('16 harmonic cases passed: 3/4/5-note chords, velocity variation, monophonic bass, repeatability, exact MIDI round trips.')
