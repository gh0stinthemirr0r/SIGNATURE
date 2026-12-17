import type { Note, Part, Rational, Score, Section } from './bridge';

export const zero: Rational = { n: '0', d: '1' };
export const writeQ = (q: Rational) => q.d === '1' ? q.n : q.n + '/' + q.d;

// Keep editor boundaries exact even for non-decimal MIDI positions.
export function readQ(value: string): Rational | undefined {
  const match = /^(\d{1,20})(?:\.(\d{1,20})|\/(\d{1,20}))?$/.exec(value.trim());
  if (!match) return;
  const n = BigInt(match[1] + (match[2] || ''));
  const d = match[3] ? BigInt(match[3]) : 10n ** BigInt(match[2]?.length || 0);
  if (!d) return;
  let a = n, b = d;
  while (b) [a,b] = [b, a % b];
  if (n / a > 1000000000n || d / a > 1000000000n) return;
  return {n: String(n / a), d: String(d / a)};
}

const compare = (a: Rational, b: Rational) => BigInt(a.n) * BigInt(b.d) - BigInt(b.n) * BigInt(a.d);

export function revisionRange(from: string, to: string, duration: Rational) {
  const start_q = readQ(from), end_q = readQ(to);
  if (!start_q || !end_q || compare(start_q, end_q) >= 0n || compare(end_q, duration) > 0n) return;
  return { start_q, end_q };
}

export function sectionBounds(sections: Section[], id: string, duration: Rational) {
  const index = sections.findIndex(section => section.id === id);
  if (index < 0) return { start_q: zero, end_q: duration };
  return { start_q: sections[index].at_q, end_q: sections[index + 1]?.at_q ?? duration };
}

export function toggleId(list: string[], id: string) {
  return list.includes(id) ? list.filter(x => x !== id) : [...list, id];
}

export function audibleParts(parts: Part[], solo: string[], muted: string[]) {
  const ids = parts.map(p => p.id);
  const active = ids.filter(id => solo.includes(id));
  return active.length ? active : ids.filter(id => !muted.includes(id));
}

export function formatTime(seconds: number) {
  const s = Math.max(0, Math.floor(seconds));
  return Math.floor(s / 60) + ':' + String(s % 60).padStart(2, '0');
}

function sameNote(a: Note, b: Note) {
  return a.midi_note === b.midi_note && a.velocity === b.velocity &&
    a.at_q.n === b.at_q.n && a.at_q.d === b.at_q.d &&
    a.duration_q.n === b.duration_q.n && a.duration_q.d === b.duration_q.d;
}

// Match native event IDs, so a deleted note doesn't shift the rest of a phrase.
export function noteChanges(accepted: Score, candidate: Score) {
  const before = new Map(accepted.parts.map(p => [p.id, p]));
  const after = new Map(candidate.parts.map(p => [p.id, p]));
  return [...new Set([...before.keys(), ...after.keys()])].map(id => {
    const a = before.get(id), b = after.get(id);
    const original = new Map(a?.notes.map(n => [n.id, n]));
    let added = 0, changed = 0;
    for (const note of b?.notes || []) {
      const previous = original.get(note.id);
      if (!previous) added++;
      else if (!sameNote(previous, note)) changed++;
      original.delete(note.id);
    }
    return { id, name: (b ?? a)!.name, added, removed: original.size, changed,
      partChange: !a ? 'New part' : !b ? 'Removed part' : '' };
  }).filter(row => row.partChange || row.added || row.removed || row.changed);
}
