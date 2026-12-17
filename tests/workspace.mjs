import assert from 'node:assert/strict';
import { readQ, writeQ, revisionRange, sectionBounds, audibleParts, noteChanges, formatTime } from '../ui/src/workspace.ts';

const q = value => readQ(String(value));
assert.deepEqual(q('0.03125'), { n:'1', d:'32' });
assert.deepEqual(q('000.000'), q(0));
assert.deepEqual(q('3/9'), q('1/3'));
assert.equal(writeQ(q('1500/960')), '25/16');
for (const value of ['', '1/0', '1e-5','2.3/2', '-1', '1/1000000001', '1000000001', 'Infinity']) {
  assert.equal(q(value), undefined);
}
assert.equal(revisionRange('1/3','0.333333',q(1)), undefined);
assert.equal(revisionRange('1/3','1',q('2/3')), undefined);
const sections = [{id:'a',at_q:q(0)}, {id:'b',at_q:q('1/3')}];
assert.deepEqual(sectionBounds(sections,'b',q('7/9')), revisionRange('1/3','7/9',q('7/9')));
assert.deepEqual(sectionBounds(sections,'a',q(5)), revisionRange('0','1/3',q(5)));
assert.deepEqual(sectionBounds([], '', q(8)), revisionRange('0','8',q(8)));
assert.equal(formatTime(61.99), '1:01');

const note = (id, pitch) => ({ id, midi_note:pitch, at_q:q(0), duration_q:q(1), velocity:96 });
const a = { parts:[{id:'p',name:'Pad',notes:[note('a',60),note('b',64),note('c',67)]}, {id:'l',name:'Lead',notes:[]}] };
const b = { parts:[{id:'p',name:'Pad',notes:[note('b',64),note('c',68),note('d',72)]}, {id:'t',name:'Texture',notes:[]}] };
assert.deepEqual(audibleParts(a.parts, [], ['p']), ['l']);
assert.deepEqual(audibleParts(a.parts, ['p'], ['p']), ['p']);
assert.deepEqual(audibleParts(a.parts, ['t'], []), ['p','l']);
assert.deepEqual(audibleParts(b.parts, [], ['p','t']), []);
assert.deepEqual(noteChanges(a,structuredClone(a)), []);
assert.deepEqual(noteChanges(a,b), [
  {id:'p',name:'Pad',added:1,removed:1,changed:1,partChange:''},
  {id:'l',name:'Lead',added:0,removed:0,changed:0,partChange:'Removed part'},
  {id:'t',name:'Texture',added:0,removed:0,changed:0,partChange:'New part'}
]);
console.log('Exact revision boundaries, scoped playback, roster changes and event comparisons passed.');
