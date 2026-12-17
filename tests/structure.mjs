import assert from 'node:assert/strict';
import { randomStructure, freshPrompts } from '../ui/src/structure.ts';
import { mkdtempSync, writeFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { spawnSync } from 'node:child_process';
const dir = mkdtempSync(join(tmpdir(), 'signature-structure-'));
try {
  let previous = freshPrompts().structure;
  for (let i = 0; i < 48; ++i) {
    let seed = i + 1;
    const random = () => { seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0; return seed / 4294967296; };
    const prompts = freshPrompts();
    prompts.structure = randomStructure(i % 2 === 1, random, previous);
    const tempo = text => text.match(/\[Tempo: ([0-9]+) BPM/)[1];
    const meter = text => text.match(/\[Meter: ([0-9]+\/[0-9]+)/)[1];
    assert.notEqual(tempo(prompts.structure), tempo(previous));
    assert.notEqual(meter(prompts.structure), meter(previous));
    assert.equal((prompts.structure.match(/\[Meter:/g) || []).length, i % 2 === 1 ? 2 : 1);
    previous = prompts.structure;
    const input = join(dir, `input-${i}.json`), output = join(dir, `score-${i}.json`);
    writeFileSync(input, JSON.stringify(prompts));
    const result = spawnSync(resolve('build/signature_cli_artefacts/Release/signature_cli.exe'), ['compose', input, output], {encoding:'utf8'});
    if (result.status !== 0) throw new Error(`${prompts.structure}\n${result.stderr}`);
  }
  console.log('48 consecutive randomizations changed BPM and global meter, obeyed the section-meter option, and passed native composition.');
} finally { rmSync(dir, {recursive:true, force:true}); }
