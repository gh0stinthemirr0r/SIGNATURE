import type { Score } from './bridge';

const quarter = (q: {n:string;d:string}) => Number(q.n) / Number(q.d);
export const pitchNames = ['C','C♯','D','E♭','E','F','F♯','G','A♭','A','B♭','B'];
export function inspectScore(score: Score | undefined, partId: string, start: number, end: number) {
  const parts = (score?.parts || []).filter(p => !partId || p.id === partId);
  const notes = parts.flatMap((part, index) => part.notes
    .filter(n => quarter(n.at_q) < end && quarter(n.at_q) + quarter(n.duration_q) > start)
    .map(n => ({...n, partName:part.name, partId:part.id, index, at:quarter(n.at_q), duration:quarter(n.duration_q)})));
  const pitches = Array<number>(12).fill(0);
  for (const n of notes) pitches[n.midi_note % 12]++;
  const low = notes.reduce((v,n) => Math.min(v,n.midi_note),127);
  const high = notes.reduce((v,n) => Math.max(v,n.midi_note),0);
  return {notes, pitches, low:notes.length ? low : 48, high:notes.length ? high : 72,
    velocity:notes.length ? Math.round(notes.reduce((v,n) => v+n.velocity,0)/notes.length) : 0};
}
export function pitchLabel(value: number) { value=Math.max(0,Math.min(127,value)); return `${pitchNames[value % 12]}${Math.floor(value / 12)-1}`; }
