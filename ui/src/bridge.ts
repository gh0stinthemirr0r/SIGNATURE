import type { Studio } from './studio';
export type Rational = { n: string; d: string };
export type Note = { id: string; at_q: Rational; duration_q: Rational; midi_note: number; velocity: number };
export type Part = { id: string; name: string; instrument_profile: string; notes: Note[] };
export type Meter = { numerator: number; denominator: number; groups: number[] };
export type Tempo = { at_q: Rational; bpm: string; beat_unit_q: Rational; quarter_bpm: Rational };
export type Section = { id: string; name: string; at_q: Rational; duration_q: Rational; bars: { meter: Meter }[] };
export type Plan = {
  key: string; defaults: string; sections: Section[]; studio?: Studio;
  tempo_events?: Tempo[]; parts?: Omit<Part,'notes'>[];
};
export type Score = { parts: Part[]; duration_q: Rational; revision: number; seed: string; tempo_events: Tempo[]; meter_events: { at_q: Rational; meter: Meter }[] };
export type Prompts = { structure: string; style: string; include: string; key: string; exclude: string; seed: string; studio?: Studio };
export { normalizePrompts } from './keys';
export type Snapshot = {
  revision: number; accepted?: Score; candidate?: Score; candidate_digest: string;
  locks: string[]; can_undo: boolean; can_redo: boolean;
  prompts?: Prompts; plan?: Plan; accepted_plan?: Plan;
};
export type Transport = {
  playing: boolean; candidate: boolean; looping: boolean; seconds: number;
  duration_seconds: number; position_q: number; audio_overloads: number;
  start_q: Rational; end_q: Rational; part_ids: string[];
};
declare global { interface Window { __JUCE__?: { backend: { addEventListener: (name: string, callback: (event: any) => void) => void; emitEvent: (name: string, data: unknown) => void } } } }
export const native = Boolean(window.__JUCE__?.backend);
let counter = 0;
const pending = new Map<number, { resolve: (v: any) => void; timer: ReturnType<typeof setTimeout> }>();
window.__JUCE__?.backend.addEventListener('__juce__complete', (event) => {
  const p = pending.get(event.promiseId); if (!p) return;
  clearTimeout(p.timer); pending.delete(event.promiseId); p.resolve(event.result);
});
export async function command(action: string, payload: Record<string, unknown> = {}): Promise<any> {
  if (!native) throw new Error('Native engine unavailable. Open the SIGNATURE standalone app or VST3. Browser preview shows the interface only.');
  const resultId = counter++;
  const response = await new Promise<any>((resolve, reject) => {
    const timer = setTimeout(() => { pending.delete(resultId); reject(new Error('Native request timed out. Refresh the snapshot before retrying.')); }, 120000);
    pending.set(resultId, { resolve, timer });
    try {
      window.__JUCE__!.backend.emitEvent('__juce__invoke', { name: 'command', params: [{ protocol: 1, request_id: `ui.${crypto.randomUUID()}`, action, payload }], resultId });
    } catch (error) {
      clearTimeout(timer);
      pending.delete(resultId);
      reject(error);
    }
  });
  if (!response.ok) throw new Error(`${response.code}: ${response.message}`);
  return response.data;
}
// Display projection only. All authoritative time arithmetic stays in C++.
export const displayQ = (q?: Rational) => q ? Number(q.n) / Number(q.d) : 0;
