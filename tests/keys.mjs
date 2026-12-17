import assert from 'node:assert/strict';
import { allKeys, randomKey, normalizePrompts } from '../ui/src/keys.ts';
for (const current of allKeys) for (let i=0; i<47; i++) {
  const next = randomKey(current, () => i/47);
  assert(allKeys.includes(next)); assert.notEqual(next, current);
}
const base = {structure:'',style:'',include:'Instruments: Pad; Key: Eb minor',exclude:'',seed:'1'};
assert.equal(normalizePrompts(base).key, 'Eb minor');
assert.equal(normalizePrompts(base).include, 'Instruments: Pad');
assert.equal(normalizePrompts({...base,include:undefined,style:base.include}).key, 'Eb minor');
assert.equal(normalizePrompts({...base,include:'Instruments: Pad',key:'F# dorian'}).key, 'F# dorian');
console.log('Key randomization and legacy migration checks passed.');
