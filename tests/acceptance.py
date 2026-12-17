"""Independent Python/Fraction and SMF decoder oracle for the native CLI.

No JUCE code, generated expected MIDI, network, or DAW automation is used here.
"""
import copy
import hashlib
import json
import pathlib
import random
import struct
import subprocess
import tempfile
import time
from fractions import Fraction

ROOT = pathlib.Path(__file__).resolve().parents[1]
CLI = ROOT / 'build/signature_cli_artefacts/Release/signature_cli.exe'
RESULTS = []

def run(*args, error=None):
    result = subprocess.run([str(CLI), *map(str, args)], text=True, capture_output=True, timeout=40)
    if error:
        assert result.returncode != 0, result.stdout
        assert json.loads(result.stderr)['code'] == error, result.stderr
        return
    assert result.returncode == 0, result.stderr
    return result.stdout

def q(value):
    return Fraction(int(value['n']), int(value['d']))

def rat(n, d=1):
    value = Fraction(n, d)
    return {'n': str(value.numerator), 'd': str(value.denominator)}

def decode(path):
    data = path.read_bytes()
    assert data[:4] == b'MThd'
    length, kind, tracks, ppq = struct.unpack('>IHHH', data[4:14])
    assert (length, kind, tracks) == (6, 0, 1)
    assert 0 < ppq < 32768 and data[14:18] == b'MTrk'
    track_length = struct.unpack('>I', data[18:22])[0]
    assert track_length == len(data) - 22
    cursor, tick = 22, 0
    notes, controllers, maps, order, active = [], [], [], [], {}
    def vlq():
        nonlocal cursor
        value = 0
        for _ in range(4):
            b = data[cursor]; cursor += 1
            value = (value << 7) | (b & 127)
            if not b & 128:
                return value
        raise AssertionError('Invalid variable length quantity')
    while cursor < len(data):
        tick += vlq()
        status = data[cursor]; cursor += 1
        if status == 255:
            meta = data[cursor]; cursor += 1
            size = vlq(); payload = data[cursor:cursor+size]; cursor += size
            if meta == 47:
                assert size == 0 and cursor == len(data)
                assert not active
                return ppq, tick, sorted(notes), controllers, maps, order
            assert meta in (81, 88)
            maps.append((tick, meta, payload.hex()))
        else:
            assert status in (0x80, 0x90, 0xb0), f'Forbidden status {status:x}'
            a, b = data[cursor:cursor+2]; cursor += 2
            assert a < 128 and b < 128
            order.append((tick, status, a))
            if status == 0x90:
                assert a not in active and b > 0
                active[a] = (tick, b)
            elif status == 0x80:
                begin, velocity = active.pop(a)
                notes.append((Fraction(begin, ppq), Fraction(tick-begin, ppq), a, velocity))
            else:
                controllers.append((Fraction(tick, ppq), a, b))
    raise AssertionError('No end of track')

def verify(score, folder):
    manifest = json.loads((folder/'manifest.json').read_text())
    assert manifest['mode'] == 'individual_parts_only'
    files = list(folder.glob('*.mid'))
    assert len(files) == len(score['parts']) == len(manifest['files'])
    shift = q(manifest['origin_shift_q'])
    shared_maps = None
    for part, entry in zip(score['parts'], manifest['files']):
        f = folder/entry['file']
        assert f.parent == folder
        assert hashlib.sha256(f.read_bytes()).hexdigest() == entry['sha256']
        ppq, end, notes, controllers, maps, order = decode(f)
        assert Fraction(end, ppq) == q(score['duration_q']) + shift
        expected = sorted((q(n['at_q'])+shift, q(n['duration_q']), n['midi_note'], n['velocity']) for n in part['notes'])
        assert notes == expected, part['id']
        assert controllers == sorted((q(c['at_q'])+shift,c['controller'],c['value']) for c in part['controllers'])
        if shared_maps is None:
            shared_maps = maps
        assert maps == shared_maps
        assert ppq == manifest['ppq']
        for tick, status, pitch in order:
            if status == 0x90 and (tick, 0x80, pitch) in order:
                assert order.index((tick, 0x80, pitch)) < order.index((tick, status, pitch))
    return manifest

def main():
    random.seed(809)
    for _ in range(160):
        a, b = Fraction(random.randint(-5000,5000),random.randint(1,100)), Fraction(random.randint(1,5000),random.randint(1,100))
        op = random.choice(['+','-','*','/'])
        expected = {'+':lambda:a+b,'-':lambda:a-b,'*':lambda:a*b,'/':lambda:a/b}[op]()
        value = json.loads(run('rational',a.numerator,a.denominator,op,b.numerator,b.denominator))
        assert q(value) == expected
    RESULTS.append({'test':'Python Fraction arithmetic oracle','cases':160,'status':'passed'})
    with tempfile.TemporaryDirectory(prefix='signature-acceptance-') as tmp:
        tmp = pathlib.Path(tmp)
        source = ROOT/'docs/examples/export-fixture/score.json'
        score = json.loads(source.read_text())
        run('validate', source)
        run('export',source,tmp/'fixture',error='E_TEMPO_APPROVAL')
        assert not (tmp/'fixture').exists()
        run('export',source,tmp/'fixture','--approve-tempo-rounding')
        verify(score,tmp/'fixture')
        run('export',source,tmp/'repeat','--approve-tempo-rounding')
        assert [(f.name, f.read_bytes()) for f in sorted((tmp/'fixture').iterdir())] == [(f.name, f.read_bytes()) for f in sorted((tmp/'repeat').iterdir())]
        RESULTS.append({'test':'Authored fixture: independent round trip, isolation, alignment, deterministic re-export','parts':3,'status':'passed'})

        custom=copy.deepcopy(score)
        custom['parts'][0]['name']='../../CON:unsafe'
        custom['parts'][0]['notes'][0]['at_q']=rat(-1,2)
        custom['parts'][1]['notes']=[]
        custom['parts'][2]['notes']=[dict(copy.deepcopy(score['parts'][2]['notes'][0]),id='repeat.a',at_q=rat(0),duration_q=rat(1)),dict(copy.deepcopy(score['parts'][2]['notes'][0]),id='repeat.b',at_q=rat(1),duration_q=rat(1))]
        custom['parts'][2]['controllers']=[{'id':'pedal.down','at_q':rat(0),'controller':64,'value':127},{'id':'pedal.up','at_q':rat(2),'controller':64,'value':0}]
        source=tmp/'edge.json';source.write_text(json.dumps(custom))
        run('export',source,tmp/'edge','--approve-tempo-rounding');manifest=verify(custom,tmp/'edge')
        assert q(manifest['origin_shift_q']) == Fraction(1,2)
        assert any('silent' in w for w in manifest['warnings'])
        run('export',source,tmp/'edge','--approve-tempo-rounding',error='E_EXISTS')
        RESULTS.append({'test':'Pickups, silent parts, rearticulation ordering, CC64, hostile display name, overwrite rejection','status':'passed'})
        custom['parts'][0]['notes'][0]['at_q']=rat(1,32771)
        source.write_text(json.dumps(custom));run('export',source,tmp/'invalid','--approve-tempo-rounding',error='E_EXACT_EXPORT');assert not (tmp/'invalid').exists()
        custom['parts'][0]['notes'][0]['at_q']=rat(0)
        custom['parts'][0]['notes'][0]['velocity']=128
        source.write_text(json.dumps(custom));run('validate',source,error='E_MIDI_RANGE')
        RESULTS.append({'test':'Unrepresentable PPQ and invalid MIDI values rejected','status':'passed'})

        output=tmp/'composition.json'
        run('compose',ROOT/'tests/prompts.json',output)
        generated=json.loads(output.read_text())
        assert len(generated['parts'])==8
        assert len(generated['meter_events'])==40
        assert q(generated['duration_q'])==137
        import jsonschema
        jsonschema.Draft202012Validator(json.loads((ROOT/'docs/contracts/score.schema.json').read_text())).validate(generated)
        run('export',output,tmp/'composition','--approve-tempo-rounding');verify(generated,tmp/'composition')
        replay=tmp/'replay.json';run('compose',ROOT/'tests/prompts.json',replay);assert replay.read_bytes()==output.read_bytes()
        RESULTS.append({'test':'40-bar mixed-meter eight-part generation, baseline schema, independent MIDI reconstruction','notes':sum(len(p['notes']) for p in generated['parts']),'status':'passed'})
        for size in (12,32,64):
            profiles=['pad','bass','lead','arp','hats','kick','snare','piano']
            names=[f'Layer {i+1} ({profiles[i%len(profiles)]})' for i in range(size)]
            brief={'structure':'[Tempo: 120 BPM; beat=quarter][Section: Verse; bars=8][Meter: 7/8; groups=2+2+3][Section: Chorus; bars=8]','style':'Instruments: '+', '.join(names)+'; Key: E minor','exclude':'','seed':'42'}
            request=tmp/f'scale-{size}.json';request.write_text(json.dumps(brief))
            output=tmp/f'score-{size}.json';start=time.perf_counter();run('compose',request,output);generation_seconds=time.perf_counter()-start
            value=json.loads(output.read_text());assert len(value['parts'])==size
            folder=tmp/f'parts-{size}';start=time.perf_counter();run('export',output,folder);export_seconds=time.perf_counter()-start;verify(value,folder)
            RESULTS.append({'test':f'{size}-part technical capacity (not listening/host certification)','status':'passed','notes':sum(len(p['notes']) for p in value['parts']),'generation_seconds':round(generation_seconds,3),'export_seconds':round(export_seconds,3)})
    report={'scope':'Native CLI tests only; not FL Studio or musical listening validation','results':RESULTS}
    evidence=ROOT/'tests/evidence';evidence.mkdir(exist_ok=True)
    (evidence/'acceptance.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))

if __name__=='__main__':
    main()
