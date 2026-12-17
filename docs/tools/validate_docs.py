#!/usr/bin/env python3
"""Validate the SIGNATURE documentation bundle, not an unbuilt application.

Python 3.10+. jsonschema is required for the full schema check; all MIDI fixture
checks use this independent standard-library reader, not the fixture writer.
No network, application build, FL Studio launch or filesystem mutation occurs
unless --report explicitly requests a report file.
"""
from __future__ import annotations
import argparse
import csv
import hashlib
import json
import re
import struct
import sys
from collections import Counter, defaultdict, deque
from datetime import datetime, timezone
from fractions import Fraction
from pathlib import Path
from urllib.parse import unquote, urlsplit

ROOT = Path(__file__).resolve().parents[1]
RESULTS: list[dict] = []

def require(condition: bool, message: str) -> None:
    if not condition:
        raise ValueError(message)

def load(rel: str):
    return json.loads((ROOT / rel).read_text(encoding='utf-8'))

def rational(value: dict) -> Fraction:
    require(set(value) == {'n', 'd'}, 'Rational fields must be n and d.')
    n, d = int(value['n']), int(value['d'])
    require(d > 0, 'Nonpositive rational denominator.')
    f = Fraction(n, d)
    require(str(f.numerator) == value['n'] and str(f.denominator) == value['d'],
            'Noncanonical rational encoding.')
    return f

def case(name, action):
    try:
        detail = action()
        RESULTS.append({'name': name, 'status': 'passed', 'detail': detail or ''})
    except Exception as exc:
        RESULTS.append({'name': name, 'status': 'failed', 'detail': f'{type(exc).__name__}: {exc}'})

def json_readability():
    files = list(ROOT.rglob('*.json'))
    for p in files:
        json.loads(p.read_text(encoding='utf-8'))
    return f'{len(files)} JSON files parsed.'

SCHEMA_PAIRS = [
    ('song-request', 'examples/full-song/request.json'),
    ('composition-plan', 'examples/full-song/plan.json'),
    ('score', 'examples/export-fixture/score.json'),
    ('revision-patch', 'examples/revision-patch.json'),
    ('capability-manifest', 'examples/capability-manifest.json'),
    ('capability-manifest', 'examples/capability-pack/manifest.json'),
    ('export-manifest', 'examples/export-fixture/export-manifest.json'),
    ('instrument-profile', 'examples/instrument-profile.json'),
    ('evidence-record', 'examples/evidence-record.json'),
]

def schemas():
    try:
        from jsonschema import Draft202012Validator
    except ImportError as exc:
        raise RuntimeError('Install tools/requirements.txt for full schema validation; no full pass can be claimed without it.') from exc
    schemafiles = list((ROOT/'contracts').glob('*.schema.json'))
    for p in schemafiles:
        Draft202012Validator.check_schema(json.loads(p.read_text(encoding='utf-8')))
    for schema, fixture in SCHEMA_PAIRS:
        Draft202012Validator(load(f'contracts/{schema}.schema.json')).validate(load(fixture))
    return f'{len(schemafiles)} schemas valid; {len(SCHEMA_PAIRS)} example/schema pairs passed.'

def negative_contracts():
    from jsonschema import Draft202012Validator
    request = load('examples/full-song/request.json')
    request['export']['mode'] = 'combined'
    v = Draft202012Validator(load('contracts/song-request.schema.json'))
    require(not v.is_valid(request), 'Combined export unexpectedly passes request schema.')
    plan = load('examples/full-song/plan.json')
    plan['export_mode'] = 'grouped'
    require(not Draft202012Validator(load('contracts/composition-plan.schema.json')).is_valid(plan),
            'Grouped export unexpectedly passes plan schema.')
    for bad in [{'n':'1','d':'0'}, {'n':'2','d':'4'}, {'n':'-0','d':'1'}]:
        try:
            rational(bad)
        except (ValueError, ZeroDivisionError):
            continue
        raise ValueError(f'Bad rational accepted: {bad}')
    return 'Combined/grouped export modes and three invalid rational encodings rejected.'

def plan_semantics():
    p = load('examples/full-song/plan.json')
    ids = [x['id'] for x in p['parts']]
    require(len(ids) == 9 and len(set(ids)) == 9, 'Expected nine unique parts.')
    require(len(p['sections']) == 8, 'Expected eight sections.')
    cursor = Fraction(0); index = 1
    for sec in p['sections']:
        require(rational(sec['start_q']) == cursor, 'Section origin mismatch.')
        for measure in sec['measures']:
            m = measure['meter']
            require(measure['index'] == index, 'Noncontiguous measure number.')
            require(rational(measure['start_q']) == cursor, 'Noncontiguous measure start.')
            require(sum(m['groups']) == m['numerator'], 'Invalid meter groups.')
            require(all(g > 0 for g in m['groups']), 'Invalid group size.')
            cursor += Fraction(4*m['numerator'], m['denominator']); index += 1
    require(index-1 == 52 and cursor == 194, 'Reference form mismatch.')
    require(rational(p['duration_q']) == cursor, 'Duration field mismatch.')
    ts = p['tempo_events']
    elapsed = Fraction(0)
    for i,t in enumerate(ts):
        qpm = Fraction(t['bpm']) * rational(t['beat_unit_q'])
        require(qpm > 0 and qpm == rational(t['quarter_bpm']), 'Tempo normalization mismatch.')
        end = rational(ts[i+1]['at_q']) if i+1 < len(ts) else cursor
        elapsed += (end-rational(t['at_q']))*60/qpm
    require(elapsed == Fraction(740,7), 'Reference elapsed time mismatch.')
    require(Fraction(80)*Fraction(3,2) == 120, 'Dotted-quarter normalization failed.')
    return '52 bars / 8 sections / 9 parts / 194 quarter units / 740/7 seconds verified.'

def score_semantics():
    s = load('examples/export-fixture/score.json')
    ids = [p['id'] for p in s['parts']]
    require(len(ids) == len(set(ids)) == 3, 'Three unique fixture parts required.')
    end = rational(s['duration_q'])
    require(end == 25, 'Eight-bar mixed-meter duration mismatch.')
    allids=[]
    for p in s['parts']:
        for note in p['notes']:
            allids.append(note['id'])
            start, dur = rational(note['at_q']), rational(note['duration_q'])
            require(start >= 0 and dur > 0 and start+dur <= end, 'Note outside fixture span.')
            require(0 <= note['midi_note'] <=127 and 1<=note['velocity']<=127, 'Invalid note data.')
    require(len(allids)==len(set(allids)), 'Duplicate note IDs.')
    for ev in s['meter_events']:
        require(sum(ev['meter']['groups']) == ev['meter']['numerator'], 'Meter grouping mismatch.')
    bass = next(p for p in s['parts'] if p['id']=='bass')
    require(min(rational(n['at_q']) for n in bass['notes']) == Fraction(25,4), 'Bass leading rest lost.')
    patch = load('examples/revision-patch.json')
    require(patch['base_revision'] == s['revision'], 'Patch base revision mismatch.')
    require(patch['allowed_part_ids'] == ['bass'], 'Patch roster scope mismatch.')
    original = {n['id']:n for n in bass['notes']}
    for op in patch['operations']:
        require(op['part_id']=='bass', 'Patch escapes declared part.')
        for n in op['notes']:
            old=original[n['id']]
            for k in ['at_q','duration_q','velocity']:
                require(n[k]==old[k], 'Pitch-only example unexpectedly changes timing/velocity.')
    return f'{len(allids)} authored fixture notes and pitch-only patch semantics checked.'

# Independent, bounded SMF reader for the supplied simple fixtures.
def read_smf(path: Path) -> dict:
    data=path.read_bytes()
    require(len(data)<1_000_000, 'Fixture exceeds reader safety bound.')
    require(data[:4]==b'MThd' and len(data)>=14, 'Missing MIDI header.')
    hlen=struct.unpack('>I',data[4:8])[0]
    require(hlen>=6 and 8+hlen<=len(data), 'Invalid header length.')
    fmt,ntracks,ppq=struct.unpack('>HHH',data[8:14])
    require(fmt==0 and ntracks==1, 'Expected individual Type 0 single-track MIDI.')
    require(0<ppq<32768, 'Invalid metrical division.')
    pos=8+hlen
    require(data[pos:pos+4]==b'MTrk', 'Missing track.')
    length=struct.unpack('>I',data[pos+4:pos+8])[0]
    tr=data[pos+8:pos+8+length]
    require(len(tr)==length and pos+8+length==len(data), 'Track/file length mismatch.')
    i=0;absolute=0;running=None;active=defaultdict(deque);notes=[];tempos=[];meters=[];end=None
    def vlq():
        nonlocal i
        val=0
        for _ in range(4):
            require(i<len(tr),'Truncated VLQ.'); b=tr[i];i+=1
            val=(val<<7)|(b&127)
            if not b&128:return val
        raise ValueError('Oversized VLQ.')
    while i<len(tr):
        absolute+=vlq();require(i<len(tr),'Missing event status.')
        if tr[i]&128:
            status=tr[i];i+=1
            if status<0xf0:running=status
        else:
            require(running is not None,'Invalid running status.');status=running
        if status==0xff:
            running=None;require(i<len(tr),'Missing meta type.');typ=tr[i];i+=1;ln=vlq()
            payload=tr[i:i+ln];require(len(payload)==ln,'Truncated meta.');i+=ln
            if typ==0x51:
                require(ln==3,'Invalid tempo length.');tempos.append((absolute,int.from_bytes(payload,'big')))
            elif typ==0x58:
                require(ln==4,'Invalid meter length.');meters.append((absolute,payload[0],2**payload[1]))
            elif typ==0x2f:
                require(ln==0 and i==len(tr),'Invalid EOT.');end=absolute
            continue
        require(status<0xf0,'SysEx/system event prohibited in fixture.')
        kind=status>>4;ch=status&15
        require(kind not in (0xc,0xb),'Patch/controller command not expected in neutral fixture.')
        ln=1 if kind in (0xc,0xd) else 2
        payload=tr[i:i+ln];require(len(payload)==ln and all(x<128 for x in payload),'Bad channel event.');i+=ln
        require(ch==0,'Expected neutral channel 1.')
        if kind==9 and payload[1]>0:
            active[(ch,payload[0])].append((absolute,payload[1]))
        elif kind==8 or (kind==9 and payload[1]==0):
            key=(ch,payload[0]);require(bool(active[key]),'Unmatched note-off.')
            start,vel=active[key].popleft();notes.append((start,absolute,payload[0],vel))
        else:
            raise ValueError(f'Unexpected fixture channel event {hex(status)}.')
    require(end is not None and all(not x for x in active.values()),'Missing EOT or stuck note.')
    return {'format':fmt,'tracks':ntracks,'ppq':ppq,'notes':sorted(notes),'tempo':tempos,'meters':meters,'end':end}

def midi_fixtures():
    s=load('examples/export-fixture/score.json');m=load('examples/export-fixture/export-manifest.json')
    fs=list((ROOT/'examples/export-fixture/midi').glob('*.mid'))
    require(len(fs)==len(s['parts'])==len(m['files'])==3,'Expected exactly three separate files.')
    require({x['part_id'] for x in m['files']}=={x['id'] for x in s['parts']},'Manifest/roster mismatch.')
    parts={p['id']:p for p in s['parts']};maps=[]
    for item in m['files']:
        path=ROOT/'examples/export-fixture/midi'/item['filename']
        require(path.parent.resolve()==(ROOT/'examples/export-fixture/midi').resolve(),'Unsafe filename.')
        require(hashlib.sha256(path.read_bytes()).hexdigest()==item['sha256'],'MIDI hash mismatch.')
        midi=read_smf(path);ppq=m['ppq']
        require(midi['ppq']==ppq and midi['end']==item['end_tick']==24000,'Resolution/end mismatch.')
        expected=[]
        for n in parts[item['part_id']]['notes']:
            on=rational(n['at_q'])*ppq;off=(rational(n['at_q'])+rational(n['duration_q']))*ppq
            require(on.denominator==off.denominator==1,'Fixture note not exact at PPQ.')
            expected.append((int(on),int(off),n['midi_note'],n['velocity']))
        require(midi['notes']==sorted(expected),'Independent reconstruction differs from score.')
        expected_m=[(int(rational(e['at_q'])*ppq),e['meter']['numerator'],e['meter']['denominator']) for e in s['meter_events']]
        require(midi['meters']==expected_m,'Meter metadata differs from score.')
        require(midi['tempo']==[(0,535714)],'Tempo metadata mismatch.')
        maps.append((midi['tempo'],midi['meters'],midi['end']))
    require(all(x==maps[0] for x in maps),'Shared timing maps differ.')
    error=abs(Fraction(535714*25)-Fraction(60000000*25,112))
    require(error==Fraction(50,7),'Tempo rounding report arithmetic mismatch.')
    return '3 Type 0 files independently decoded; exact isolated notes, shared maps/origin/end, hashes and tempo precision verified.'

def catalog_readiness():
    total=0
    for rel in ['catalogs/genre-style-candidates.json','catalogs/instrument-candidates.json','catalogs/theory-capability-candidates.json']:
        rows=load(rel); ids=[x['id'] for x in rows]
        require(len(ids)==len(set(ids)),f'Duplicate catalog IDs in {rel}.')
        require(all(x['state']=='candidate_unresearched' for x in rows),'Catalog readiness inflation.')
        require(all(not x.get('generation_enabled',False) for x in rows),'Unreviewed generation advertised.')
        total+=len(rows)
    return f'{total} distinct-within-catalog candidates remain explicitly unresearched.'

def traceability():
    featurefiles=list((ROOT/'features').glob('F*.md'));features={p.name.split('-')[0] for p in featurefiles}
    phases=load('planning/phase-index.json');pids={p['id'] for p in phases}
    require(len(features)==24 and len(phases)==11,'Expected 24 features and 11 phases.')
    for p in phases:
        require((ROOT/p['path']).is_file(),'Missing phase document.')
        require(set(p['depends_on'])<=pids,'Unknown phase dependency.')
        require(set(p['features'])<=features,'Unknown phase feature.')
    with (ROOT/'planning/requirements-traceability.csv').open(encoding='utf-8',newline='') as f:
        reqs=list(csv.DictReader(f))
    require(len(reqs)==50 and len({x['requirement_id'] for x in reqs})==50,'Expected fifty unique requirements.')
    suites={x['id'] for x in load('qa/acceptance-cases.json')}
    for r in reqs:
        require(r['feature'] in features and r['phase'] in pids and r['acceptance_suite'] in suites,'Broken requirement trace.')
        require(r['status']=='planned','Baseline falsely claims implemented requirement.')
    require(all(x['status']=='not_run_product_unbuilt' for x in load('qa/acceptance-cases.json')),'Product-test status inflation.')
    # Explicit cycle detection.
    graph={p['id']:p['depends_on'] for p in phases};visiting=set();done=set()
    def visit(pid):
        require(pid not in visiting,'Phase dependency cycle.')
        if pid in done:return
        visiting.add(pid)
        for dep in graph[pid]:visit(dep)
        visiting.remove(pid);done.add(pid)
    for pid in graph:visit(pid)
    return '50 requirements / 24 features / 11 acyclic phases linked; product tests remain not run.'

def links():
    checked=0
    for p in ROOT.rglob('*.md'):
        txt=re.sub(r'```.*?```','',p.read_text(encoding='utf-8'),flags=re.S)
        for raw in re.findall(r'\[[^\]]*\]\(([^)]+)\)',txt):
            raw=raw.strip().split(' "')[0]
            if raw.startswith(('http:','https:','mailto:','#')):continue
            loc=unquote(urlsplit(raw).path)
            if not loc:continue
            target=(p.parent/loc).resolve()
            require(target.is_relative_to(ROOT.resolve()),f'Link escapes docs: {p.name}: {raw}')
            require(target.exists(),f'Broken local link: {p.relative_to(ROOT)} -> {raw}')
            checked+=1
    return f'{checked} local Markdown links resolve within docs.'

def inert_package():
    m=load('examples/capability-pack/manifest.json');base=ROOT/'examples/capability-pack'
    require(m['runtime_policy']=='inert_only' and m['readiness']=='draft','Inert fixture incorrectly claims executable readiness.')
    for rel in m['files']:
        p=(base/rel).resolve()
        require(p.is_relative_to(base.resolve()) and p.is_file(),'Unsafe/missing example pack file.')
    return 'Inert draft package references real local files and claims no executable support.'

def main() -> int:
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report',type=Path,help='Optional JSON report path; without it the bundle is not modified.')
    args=parser.parse_args()
    for name,fn in [('JSON readability',json_readability),('Schemas and examples',schemas),('Negative contract cases',negative_contracts),('Full-song arithmetic',plan_semantics),('Score and patch semantics',score_semantics),('Independent MIDI reconstruction',midi_fixtures),('Catalog readiness',catalog_readiness),('Requirement/phase traceability',traceability),('Local documentation links',links),('Inert example package',inert_package)]:
        case(name,fn)
    failed=sum(x['status']=='failed' for x in RESULTS)
    report={'scope':'documentation_and_authored_fixtures_only','application_implemented':False,'fl_studio_tests_run':False,'executed_at_utc':datetime.now(timezone.utc).isoformat(),'passed':len(RESULTS)-failed,'failed':failed,'checks':RESULTS}
    for item in RESULTS:print(f"{item['status'].upper():6} {item['name']}: {item['detail']}")
    if args.report:
        args.report.parent.mkdir(parents=True,exist_ok=True)
        args.report.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print(f'\n{len(RESULTS)-failed}/{len(RESULTS)} documentation checks passed. No product/FL tests were run.')
    return 1 if failed else 0

if __name__=='__main__':
    sys.exit(main())
