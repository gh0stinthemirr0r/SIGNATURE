import type { Prompts } from "./bridge";
export function freshPrompts(): Prompts { return { structure: '[Global]\n[Tempo: 112 BPM; beat=quarter]\n[Meter: 7/8; groups=2+2+3]\n[Section: Intro; bars=4]\n[Section: Verse; bars=8]\n[Section: Chorus; bars=8]\n[Section: Bridge; bars=8]\n[Meter sequence: 7/8, 11/16; repeat=4]\n[Section: Final Chorus; bars=8]', style: '', include: 'Kick, Clap, Hats, Sub Bass, Analog Pad, Synth Pluck, Arp, Mono Lead', key: 'D dorian', exclude: '', seed: '73019' }; }
export function randomStructure(mixed = false, random = Math.random, currentStructure = ''): string {
  const pick = <T>(values: T[]): T => values[Math.floor(random() * values.length)];
  const meters = ['4/4; groups=2+2', '5/4; groups=2+3', '6/8; groups=3+3', '7/8; groups=2+2+3'];
  const global = currentStructure.split(/\[Section\s*:/i)[0];
  const currentBpm = Number(global.match(/\[Tempo\s*:\s*([0-9.]+)\s*BPM/i)?.[1] ?? 120);
  const currentMeter = global.match(/\[Meter\s*:\s*(\d+)\s*\/\s*(\d+)/i);
  const signature = currentMeter ? `${Number(currentMeter[1])}/${Number(currentMeter[2])}` : '4/4';
  const bpm = pick([96, 108, 112, 120, 128, 132, 140].filter(value => value !== currentBpm));
  const globalMeter = pick(meters.filter(value => value.split(';')[0] !== signature));
  const sections = pick([
    ['Intro', 'Verse', 'Chorus', 'Verse 2', 'Chorus 2', 'Bridge', 'Final Chorus', 'Outro'],
    ['Intro', 'Build', 'Chorus', 'Breakdown', 'Build 2', 'Final Chorus', 'Outro'],
    ['Intro', 'Verse', 'Chorus', 'Bridge', 'Final Chorus', 'Outro']
  ]);
  const lines = ['[Global]', `[Tempo: ${bpm} BPM; beat=quarter]`, `[Meter: ${globalMeter}]`];
  for (const name of sections) {
    lines.push(`[Section: ${name}; bars=${pick(name === 'Intro' || name === 'Outro' ? [4, 8] : [8, 16])}]`);
    if (mixed && (name === 'Bridge' || name === 'Breakdown')) {
      const alternatives = meters.filter(m => m !== globalMeter);
      lines.push(`[Meter: ${pick(alternatives)}]`);
    }
  }
  return lines.join('\n');
}
