"""Independent checks that each composition control changes its intended material."""
import json, tempfile
from bisect import bisect_right
from fractions import Fraction
from pathlib import Path
from collections import Counter
from acceptance import run, q, rat, verify


def swing_time(position, origin, length, percentage):
    """Independent piecewise interpolation of an eighth pair inside one bar."""
    beat, phase = divmod(position - origin, 1)
    if beat >= int(length):
        return position
    midpoint = Fraction(percentage, 100)
    if phase <= Fraction(1, 2):
        return origin + beat + phase * 2 * midpoint
    return origin + beat + midpoint + (phase * 2 - 1) * (1 - midpoint)


with tempfile.TemporaryDirectory(prefix='signature-studio-') as tmp:
    root = Path(tmp)
    serial = 0
    def compose(studio, meter="", form="[Section: Chorus; bars=8]", roster="Pad, Lead, Bass, Kick, Snare, Hats"):
        global serial
        serial += 1
        source, output = root/f'{serial}.json', root/f'{serial}-score.json'
        source.write_text(json.dumps({'structure':'[Tempo: 120 BPM; beat=quarter]'+meter+form, 'style':'','include':roster,'key':'D dorian','exclude':'','seed':'91','studio':studio}))
        run('compose',source,output)
        return json.loads(output.read_text())
    def notes(score,index): return score['parts'][index]['notes']
    base=compose({})
    for key, values, index in [('chords',['triads','sevenths','ninths'],0),('melody',['sparse','balanced','busy'],1),('bass',['sustained','pulse','syncopated'],2),('drums',['house','breakbeat','halftime'],3),('progression',['rise','resolve','wistful','modal'],0)]:
        variants=[compose({key:value}) for value in values]
        assert len({json.dumps(notes(score,index)) for score in variants})==len(values),key
        for score in variants:
            assert len(score['parts'])==6
        if key=='chords':
            assert [max(Counter(q(n['at_q']) for n in notes(score,0)).values()) for score in variants]==[3,4,5]
        if key=='melody':
            assert len(notes(variants[0],1)) < len(notes(variants[1],1)) < len(notes(variants[2],1))
        if key not in ('progression','chords'):
            assert all(notes(score,0)==notes(base,0) for score in variants), 'Unrelated harmony changed'
    for key, values, index in [('contour',['ascending','descending','arch'],1),('fills',['off','subtle','busy'],4)]:
        variants=[compose({key:value}) for value in values]
        assert len({json.dumps(notes(score,index)) for score in variants})==len(values),key
    for register, shift in [('low',-12),('high',12)]:
        score=compose({'register':register})
        assert [n['midi_note'] for n in notes(score,2)]==[n['midi_note']+shift for n in notes(base,2)]
        assert notes(score,0)==notes(base,0)
    custom=compose({'progression':'custom','custom_progression':'I, III, V','bass':'sustained'})
    assert [n['midi_note'] % 12 for n in notes(custom,2)] == [2,5,9,2,5,9,2,5]

    # Distinguish identically named sections by position. Test all notes before and
    # after an override, including the inversions of sustained chords.
    form = '[Section: Verse; bars=2][Section: Verse; bars=4][Section: Verse; bars=2]'
    harmony = {'progression': 'custom', 'custom_progression': 'I V', 'bass': 'sustained'}
    original = compose(harmony, form=form)
    alternate = compose({**harmony, 'section_progressions': {'section.2': 'ii, vi VII'}}, form=form)
    assert [n['midi_note'] % 12 for n in notes(alternate, 2)] == [2, 9, 4, 11, 0, 4, 2, 9]
    for i in range(6):
        def unaffected(score):
            return [n for n in notes(score, i) if not 8 <= q(n['at_q']) < 24]
        assert unaffected(original) == unaffected(alternate), (i, 'override leaked across section')
        assert (notes(original, i) != notes(alternate, i)) == (i < 3), (i, 'wrong part changed')
    bookends = compose({'progression': 'rise', 'bass': 'sustained',
                        'section_progressions': {'section.1': 'IV ii', 'section.2': 'iii'}},
                       form='[Section: Intro; bars=2][Section: Outro; bars=2]')
    assert [n['midi_note'] % 12 for n in notes(bookends, 2)] == [7, 4, 5, 5]

    form = '[Section: Chorus; bars=8][Meter sequence: 11/16, 1/16, 4/4, 7/8; repeat=2]'
    roster = ('Kick, Snare, Hats, Clap, Shaker, Toms, Open Hat, Rim, Percussion, Bass, Acid Bass, '
              'Lead, Arp, Pluck, Chord Stab, Pad, Piano, Synth Keys, Texture, Drone')
    rhythm = {'melody': 'busy', 'bass': 'pulse', 'drums': 'breakbeat', 'fills': 'busy',
              'section_progressions': {'section.1': 'I IV VII'}}
    straight = compose(rhythm, form=form, roster=roster)
    assert compose({**rhythm, 'swing': 50}, form=form, roster=roster) == straight
    boundaries = [q(m['at_q']) for m in straight['meter_events']] + [q(straight['duration_q'])]
    for percentage in (51, 60, 75):
        swung = compose({**rhythm, 'swing': percentage}, form=form, roster=roster)
        for field in ('duration_q', 'meter_events', 'tempo_events'):
            assert straight[field] == swung[field]
        for before, after in zip(straight['parts'], swung['parts'], strict=True):
            if before['name'] in {'Pad', 'Piano', 'Synth Keys', 'Texture', 'Drone'}:
                assert before == after
                continue
            for old, new in zip(before['notes'], after['notes'], strict=True):
                start = q(old['at_q'])
                bar = bisect_right(boundaries, start) - 1
                origin, limit = boundaries[bar:bar+2]
                onset = swing_time(start, origin, limit - origin, percentage)
                end = swing_time(start + q(old['duration_q']), origin, limit - origin, percentage)
                assert origin <= onset < end <= limit
                assert new == {**old, 'at_q': rat(onset), 'duration_q': rat(end - onset)}, before['name']
        # Decode every emitted SMF and compare exact positions, gates, common PPQ and alignment.
        folder = root / f'swing-{percentage}'
        run('export', root / f'{serial}-score.json', folder)
        verify(swung, folder)
    for meter in ['[Meter: 5/4; groups=2+3]','[Meter: 7/8; groups=2+2+3]','[Meter: 1/16; groups=1]']:
        for fill in ['subtle','busy']:
            score=compose({'fills':fill},meter)
            for part in score['parts']:
                ends={}
                for n in sorted(part['notes'],key=lambda n:q(n['at_q'])):
                    pitch=n['midi_note']; start=q(n['at_q'])
                    assert ends.get(pitch,0)<=start, 'Overlapping repeated pitch'
                    ends[pitch]=start+q(n['duration_q'])
    # Optional ghosts must never double a backbeat or land in a preceding bar.
    for meter, groove, expected in [
        ('1/8; groups=1', 'grouped', Fraction(1, 4)),
        ('1/32; groups=1', 'grouped', Fraction(1, 16)),
        ('5/16; groups=5', 'house', Fraction(1)),
        ('13/16; groups=13', 'breakbeat', Fraction(3)),
    ]:
        score = compose({'drums': groove, 'swing': 67}, f'[Meter: {meter}]',
                        form='[Section: Chorus; bars=4]', roster='Snare')
        final_bar = q(score['meter_events'][-1]['at_q'])
        assert q(notes(score, 0)[-1]['at_q']) == final_bar + expected
        assert len(notes(score, 0)) == (8 if expected == 3 else 4)
    kicks = compose({'swing': 67}, '[Meter: 4/64; groups=1+1+1+1]',
                    form='[Section: Verse; bars=1]', roster='Kick')
    assert [q(n['duration_q']) for n in notes(kicks, 0)] == [Fraction(1, 16)] * 4
    invalid_cycles = [[], {'section.01': 'I'}, {'section.2': 'I'}, {'section.1': 'VIII'},
                      {'section.1': ''}, {'section.1': 2}, {'section.1': 'I ' * 17}, {'section.1': 'I' * 257}]
    for invalid in [{'progression':'custom','custom_progression':'VIII'}, {'mix':101}, {'decay':24},
                    {'brightness':-1}, {'swing':49}, {'swing':76},
                    *({'section_progressions': cycle} for cycle in invalid_cycles)]:
        source=root/'invalid.json'
        source.write_text(json.dumps({'structure':'[Section: Chorus; bars=4]', 'style':'','include':'Piano','key':'C major','exclude':'','seed':'1','studio':invalid}))
        run('compose',source,root/'invalid-score.json',error='E_STUDIO')
    for settings in [{'sound':'soft'},{'sound':'random'},{'effects':'space'},{'effects':'grit'},{'effects':'lofi'}]:
        score=compose(settings)
        assert all(notes(score,i)==notes(base,i) for i in range(6)), 'Sound/FX changed MIDI notes'
print('Studio controls, section isolation, exact mixed-meter swing and MIDI round trips passed.')
