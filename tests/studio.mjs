import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import {
  applyRecipe, defaultStudio, degrees, draftSections, editCycle, fields,
  globalCycle, openingDegrees, parseCycle, randomStudio, recipes, resetSection, triadNames
} from '../ui/src/studio.ts';
const original=defaultStudio();
for (const field of fields) {
  const changed=randomStudio(original,[field.key],()=>0);
  assert.notEqual(changed[field.key],original[field.key]);
  for (const other of fields) if (other.key!==field.key) assert.equal(changed[other.key],original[other.key]);
  assert.equal(changed.swing, original.swing);
}
for (const recipe of Object.values(recipes)) for (const field of fields) assert(field.options.some(([id])=>recipe[field.key]===id));

assert.equal(original.swing, 50);
assert.equal(randomStudio({...original, swing: 62}, ['drums', 'fills'], () => 0).swing, 62);
for (let swing = 50; swing <= 75; swing++) {
  const choices = new Set();
  for (let i = 0; i < 25; i++) {
    const changed = randomStudio({...original, swing}, fields.map(f => f.key), () => (i + .5) / 25);
    assert.ok(Number.isInteger(changed.swing) && changed.swing >= 50 && changed.swing <= 75);
    assert.notEqual(changed.swing, swing);
    choices.add(changed.swing);
  }
  assert.equal(choices.size, 25);
}

assert.deepEqual(triadNames('D dorian'), ['Dm', 'Em', 'F', 'G', 'Am', 'B°', 'C']);
assert.deepEqual(triadNames('C# major'), ['C♯', 'D♯m', 'E♯m', 'F♯', 'G♯', 'A♯m', 'B♯°']);
assert.deepEqual(triadNames('E minor'), ['Em', 'F♯°', 'G', 'Am', 'Bm', 'C', 'D']);
assert.deepEqual(triadNames('Ab mixolydian'), ['A♭', 'B♭m', 'C°', 'D♭', 'E♭m', 'Fm', 'G♭']);
assert.deepEqual(triadNames('Imported'), []);
assert.deepEqual(parseCycle('  I,ii III, Iv  v, vi, VII '), degrees);
assert.equal(parseCycle('I '.repeat(16)).length, 16);
for (const invalid of ['', 'I '.repeat(17), 'I' + ' '.repeat(256), ',,', 'VIII', 'I, 3', 'C#', 'I\tVI']) {
  assert.deepEqual(parseCycle(invalid), []);
}

// The native fixture has four intro bars then eight chorus bars in D dorian.
// Compare the projected sequence with the actual bass note on each downbeat.
const fixture = JSON.parse(readFileSync(new URL('explorer-score.json', import.meta.url), 'utf8'));
const bass = fixture.parts.find(part => part.name === 'Bass');
const roots = bass.notes.filter(n => {
  const position = Number(n.at_q.n) / Number(n.at_q.d);
  return position >= 16 && position < 32 && position % 4 === 0;
}).map(n => n.midi_note % 12);
const projected = parseCycle(globalCycle(original, fixture.seed));
assert.deepEqual(projected.map(d => [2,4,5,7,9,11,0][degrees.indexOf(d)]), roots);
assert.deepEqual(openingDegrees(projected, {name:'Intro', bars:4}, false), ['I','I','V','V']);
assert.deepEqual(openingDegrees(projected, {name:'Bridge 2', bars:4}, false), ['VI','IV','I','V']);
assert.deepEqual(openingDegrees(projected, {name:'Outro', bars:4}, false), ['I','V','VI','I']);
for (const name of ['Intro','Bridge','Outro']) {
  assert.deepEqual(openingDegrees(['VI','IV','V'], {name, bars:5}, true), ['VI','IV','V','VI','IV']);
}
assert.equal(openingDegrees(['VI'], {name:'Chorus', bars:10000}, false).length, 8);
for (const [seed, name] of [['1','rise'], ['2','resolve'], ['19','wistful'], ['8','modal'], ['🎵','wistful']]) {
  assert.equal(globalCycle(original, seed), globalCycle({...original, progression:name}, 'other'));
}

const structure = '[Global][Section: Intro; bars=4]\n[Meter: 5/4]\n[ Section : A ; bars = 6 ][Section: A; bars=8]';
assert.deepEqual(draftSections(structure), [
  {id:'section.1', name:'Intro', bars:4},
  {id:'section.2', name:'A', bars:6},
  {id:'section.3', name:'A', bars:8}
]);
assert.deepEqual(draftSections('[Section: Incomplete; bars='), []);
assert.equal(draftSections('[Section: A; bars=1]'.repeat(130)).length, 128);

const custom = editCycle(original, '', 'V, VI');
assert.equal(globalCycle(custom, '19'), 'V, VI');
const edited = editCycle(editCycle(custom, 'section.2', 'III'), 'section.3', 'i iv V');
assert.equal(globalCycle(edited, '19'), 'V, VI');
assert.deepEqual(edited.section_progressions, {'section.2':'III', 'section.3':'i iv V'});
assert.deepEqual(original, defaultStudio());
assert.deepEqual(custom.section_progressions, {});
for (const preset of Object.values(recipes)) {
  const next = applyRecipe(edited, preset);
  assert.equal(next.progression, preset.progression);
  assert.equal(next.custom_progression, custom.custom_progression);
  assert.deepEqual(next.section_progressions, edited.section_progressions);
  assert.deepEqual(preset.section_progressions, {});
}
assert.deepEqual(randomStudio(edited, fields.map(f => f.key), () => 0).section_progressions, edited.section_progressions);
const reset = resetSection(edited, 'section.3');
assert.deepEqual(reset.section_progressions, {'section.2':'III'});
assert.equal(edited.section_progressions['section.3'], 'i iv V');
assert.deepEqual(resetSection(reset, 'section.2'), custom);
console.log('Studio recipes, randomization, swing, seeded harmony, triad spelling and per-section cycles passed.');
