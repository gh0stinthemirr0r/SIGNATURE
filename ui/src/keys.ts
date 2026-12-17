import type { Prompts } from './bridge';
export const roots = ['C', 'C#', 'D', 'Eb', 'E', 'F', 'F#', 'G', 'Ab', 'A', 'Bb', 'B'];
export const modes = ['major', 'minor', 'dorian', 'mixolydian'];
export const allKeys = modes.flatMap(mode => roots.map(root => `${root} ${mode}`));
export function randomKey(current: string, random = Math.random): string {
  const choices = allKeys.filter(key => key !== current);
  return choices[Math.floor(random() * choices.length)];
}
export function normalizePrompts(value: Omit<Prompts, 'include' | 'key'> & { include?: string; key?: string }): Prompts {
  const legacy = value.include === undefined && /^(Instruments|Key):/i.test(value.style.trim());
  const include = value.include ?? (legacy ? value.style : '');
  const clauses = include.split(/[;\n]/).map(s => s.trim()).filter(Boolean);
  const keys = clauses.filter(s => /^Key:/i.test(s));
  // Preserve ambiguous declarations so the native validator can report the conflict.
  const migrate = value.key === undefined && keys.length === 1;
  return { ...value, style: legacy ? '' : value.style,
    include: migrate ? clauses.filter(s => !/^Key:/i.test(s)).join('; ') : include,
    key: value.key ?? (migrate ? keys[0].slice(4).trim() : 'C major') };
}
