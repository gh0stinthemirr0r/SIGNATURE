export type ChoiceKey = 'progression' | 'chords' | 'melody' | 'contour' | 'bass' | 'register' | 'drums' | 'fills' | 'sound' | 'effects';
export type Studio = Record<ChoiceKey, string> & {
  custom_progression: string;
  section_progressions: Record<string, string>;
  swing: number;
  brightness: number;
  decay: number;
  mix: number;
};

const cycles = {
  rise: 'I, VI, IV, V',
  resolve: 'I, IV, VI, V',
  wistful: 'I, V, VI, IV',
  modal: 'I, VII, IV, V'
};

export const defaultStudio = (): Studio => ({
  progression: 'auto', chords: 'develop', melody: 'balanced', bass: 'grouped',
  drums: 'grouped', sound: 'warm', effects: 'dry', contour: 'motif', register: 'normal',
  fills: 'off', custom_progression: cycles.rise, section_progressions: {},
  swing: 50, brightness: 50, decay: 100, mix: 100
});
const recipe = (value: Partial<Studio>): Studio => ({...defaultStudio(), ...value});
export const recipes: Record<string, Studio> = {
  'House': recipe({progression:'rise',chords:'sevenths',melody:'balanced',bass:'pulse',drums:'house',sound:'bright',effects:'space',fills:'subtle'}),
  'Ambient': recipe({progression:'modal',chords:'ninths',melody:'sparse',bass:'sustained',drums:'halftime',sound:'soft',effects:'space',decay:160}),
  'Broken beat': recipe({progression:'wistful',chords:'sevenths',melody:'busy',bass:'syncopated',drums:'breakbeat',sound:'random',effects:'grit',fills:'busy'}),
  'Lo-fi': recipe({progression:'resolve',chords:'sevenths',melody:'sparse',bass:'grouped',drums:'halftime',sound:'warm',effects:'lofi',brightness:30,mix:65})
};
export const fields: {key:ChoiceKey; label:string; options:[string,string][]}[] = [
  {key:'progression',label:'Global progression',options:[
    ['auto','Seeded choice'],
    ...Object.entries(cycles).map(([id, cycle]): [string, string] => [id, cycle.replaceAll(', ', ' – ')]),
    ['custom','Custom degrees']
  ]},
  {key:'chords',label:'Chord colour',options:[['develop','Develop by section'],['triads','Triads'],['sevenths','Sevenths'],['ninths','Ninths']]},
  {key:'melody',label:'Phrase density',options:[['sparse','Spacious'],['balanced','Balanced'],['busy','Fast sequence']]},
  {key:'contour',label:'Melody contour',options:[['motif','Recurring motif'],['ascending','Rising'],['descending','Falling'],['arch','Arch']]},
  {key:'bass',label:'Bass movement',options:[['grouped','Follow meter groups'],['sustained','Sustained foundation'],['pulse','Eighth-note pulse'],['syncopated','Syncopated fifths']]},
  {key:'register',label:'Bass register',options:[['low','Octave lower'],['normal','Normal'],['high','Octave higher']]},
  {key:'drums',label:'Drum groove',options:[['grouped','Follow meter groups'],['house','Four on the floor'],['breakbeat','Broken beat'],['halftime','Half-time']]},
  {key:'fills',label:'End-of-phrase fills',options:[['off','Off'],['subtle','Two hits'],['busy','Four hits']]},
  {key:'sound',label:'Synth character',options:[['warm','Warm harmonics'],['bright','Bright harmonics'],['soft','Soft sine'],['random','Seeded patch per part']]},
  {key:'effects',label:'Effect chain',options:[['dry','Dry'],['space','Stereo echo'],['grit','Saturation'],['lofi','Filter + bit reduction']]}
];
export function randomStudio(value:Studio, keys:ChoiceKey[], random=Math.random):Studio {
  const next = {...value};
  for (const key of keys) { const options = fields.find(f=>f.key===key)!.options.map(o=>o[0]).filter(v=>v!==value[key]); next[key]=options[Math.floor(random()*options.length)]; }
  if (keys.includes('sound')) { next.brightness=25+Math.floor(random()*76); next.decay=25+Math.floor(random()*176); }
  if (keys.includes('effects')) next.mix=25+Math.floor(random()*76);
  // Swing affects several parts. The Drums randomizer alone must leave them untouched.
  if (fields.every(field => keys.includes(field.key))) {
    const swing = 50 + Math.floor(random() * 25);
    next.swing = swing >= value.swing ? swing + 1 : swing;
  }
  return next;
}

export function applyRecipe(value: Studio, preset: Studio): Studio {
  return { ...preset, custom_progression: value.custom_progression, section_progressions: {...value.section_progressions} };
}

// Project the native harmony/v2 choice for the draft. The generator owns the final notes.
export function globalCycle(value: Studio, seed: string): string {
  if (value.progression === 'custom') return value.custom_progression;
  if (value.progression !== 'auto') {
    return Object.hasOwn(cycles, value.progression) ? cycles[value.progression as keyof typeof cycles] : '';
  }
  let state = 2166136261;
  for (const byte of new TextEncoder().encode(seed + '/harmony/v2')) {
    state = Math.imul(state ^ byte, 16777619);
  }
  if (state === 0) state = 1;
  state ^= state << 13;
  state ^= state >>> 17;
  state ^= state << 5;
  return Object.values(cycles)[(state >>> 0) % 4];
}

export function editCycle(value: Studio, sectionId: string, text: string): Studio {
  if (!sectionId) return { ...value, progression: 'custom', custom_progression: text };
  return { ...value, section_progressions: { ...value.section_progressions, [sectionId]: text } };
}

export function resetSection(value: Studio, sectionId: string): Studio {
  const overrides = { ...value.section_progressions };
  delete overrides[sectionId];
  return { ...value, section_progressions: overrides };
}

// Draft projection of canonical Section directives. The native parser validates Structure.
export function draftSections(structure: string) {
  const pattern = /\[\s*Section\s*:([^;[\]]+);\s*bars\s*=\s*([0-9]{1,6})\s*\]/g;
  return Array.from(structure.matchAll(pattern), (match, i) => ({
    id: `section.${i + 1}`, name: match[1].trim(), bars: Number(match[2])
  })).slice(0, 128);
}

export const degrees = ['I', 'II', 'III', 'IV', 'V', 'VI', 'VII'];

export function parseCycle(text: string) {
  if (typeof text !== 'string' || text.length > 256) return [];
  const tokens = text.split(/[, ]+/).map(token => token.trim().toUpperCase()).filter(Boolean);
  if (!tokens.length || tokens.length > 16 || !tokens.every(token => degrees.includes(token))) return [];
  return tokens;
}

// The global presets have sectional variants. A custom cycle is always literal.
export function openingDegrees(tokens: string[], section: {name: string; bars: number}, custom: boolean) {
  if (!tokens.length) return [];
  const name = section.name.toLowerCase();
  const hold = !custom && name.includes('intro') ? 2 : 1;
  const start = !custom && name.includes('bridge') ? 2 : 0;
  const resolve = !custom && name.includes('outro');
  return Array.from({length: Math.min(section.bars, 8)}, (_, i) => {
    if (resolve && i === section.bars - 1) return 'I';
    return tokens[(Math.floor(i / hold) + start) % tokens.length];
  });
}

const scales: Record<string, number[]> = {
  major: [0, 2, 4, 5, 7, 9, 11],
  minor: [0, 2, 3, 5, 7, 8, 10],
  dorian: [0, 2, 3, 5, 7, 9, 10],
  mixolydian: [0, 2, 4, 5, 7, 9, 10]
};

/** Spell each scale degree with its own letter, even in keys such as C♯ major. */
export function triadNames(key: string): string[] {
  const match = /^([A-G])([#b]?)\s+(major|minor|dorian|mixolydian)$/i.exec(key.trim());
  if (!match) return [];
  const letters = 'CDEFGAB';
  const tonic = letters.indexOf(match[1].toUpperCase());
  const root = scales.major[tonic] + (match[2] === '#' ? 1 : match[2] === 'b' ? -1 : 0);
  const scale = scales[match[3].toLowerCase()];
  return scale.map((offset, i) => {
    const letter = (tonic + i) % 7;
    const alteration = root + offset - scales.major[letter] - (tonic + i >= 7 ? 12 : 0);
    const accidental = alteration < 0 ? '♭'.repeat(-alteration) : '♯'.repeat(alteration);
    const interval = (n: number) => (scale[(i + n) % 7] - offset + 12) % 12;
    const quality = interval(4) === 6 ? '°' : interval(2) === 3 ? 'm' : '';
    return letters[letter] + accidental + quality;
  });
}
