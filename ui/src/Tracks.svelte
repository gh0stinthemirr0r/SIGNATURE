<script lang="ts">
  import { displayQ, type Score, type Part } from './bridge';
  export let score: Score;
  export let muted: string[];
  export let solo: string[];
  export let audible: string[];
  export let busy: boolean;
  export let playhead: number | undefined;
  export let locks: string[];
  export let mix: (action:'mute'|'solo'|'reset', id?:string) => void;

  function sketch(part: Part, length: number) {
    const notes = part.notes;
    const count = Math.min(notes.length, 1200);
    let path = '';
    for (let i=0; i<count; i++) {
      const n = notes[Math.floor(i * notes.length / count)];
      const x = displayQ(n.at_q) / length * 1000;
      const width = displayQ(n.duration_q) / length * 1000;
      path += 'M' + x.toFixed(2) + ' ' + (34 - (n.midi_note%24)*1.25).toFixed(2) + 'h' + Math.max(1.6,width).toFixed(2);
    }
    return path;
  }
  $: lanes = score.parts.map(part=>sketch(part, displayQ(score.duration_q)));
</script>

<section class="panel tracks">
  <div class="section-heading">
    <h3>Audition mix</h3>
    <button disabled={busy || !(muted.length || solo.length)} onclick={()=>mix('reset')}>Reset mix</button>
  </div>
  <p class="muted">Mute or solo parts for preview. Changes restart playback and leave exports unchanged.</p>
  {#each score.parts as part,i}
    <div class="track" style:--ink={'hsl('+(165+i*22)+' 55% 71%)'}>
      <span class="idx">{String(i+1).padStart(2,'0')}</span>
      <div class="name"><strong>{part.name}</strong><small>{part.notes.length} notes · {part.instrument_profile.replace('local.','').replace('@1','')}{locks.includes(part.id)?' · Locked':''}</small></div>
      <div class="lane" class:quiet={!audible.includes(part.id)}>
        <svg viewBox="0 0 1000 40" preserveAspectRatio="none" aria-hidden="true"><path d={lanes[i]} stroke="var(--ink)" stroke-width="2.75" stroke-linecap="round"/></svg>
        {#if playhead!==undefined}<i style:left={100*playhead/displayQ(score.duration_q)+'%'}></i>{/if}
      </div>
      <button aria-pressed={muted.includes(part.id)} disabled={busy} aria-label={'Mute '+part.name} onclick={()=>mix('mute',part.id)}>Mute</button>
      <button aria-pressed={solo.includes(part.id)} disabled={busy} aria-label={'Solo '+part.name} onclick={()=>mix('solo',part.id)}>Solo</button>
    </div>
  {/each}
  {#if score.parts.some(p=>p.notes.length>1200)}<small>Each overview lane samples up to 1,200 notes across the song.</small>{/if}
</section>
<style>
  .tracks {padding:18px}
  .track {display:grid;grid-template-columns:20px minmax(96px,1fr) minmax(60px,3fr) auto auto;gap:8px;align-items:center;padding:10px 0;border-top:1px solid var(--line)}
  .idx {color:var(--ink);font:11px Consolas,monospace}
  .name {overflow-wrap:anywhere;font-size:12px}
  strong {font-weight:550}
  small {display:block;margin-top:3px;color:var(--dim);font-size:10px}
  button {padding:6px 9px;font-size:11px}
  .lane {position:relative;height:34px;margin:0 5px;background:repeating-linear-gradient(90deg,#304453 0px,#304453 1px,transparent 1px,transparent 12.5%)}
  svg {height:100%;width:100%}
  i {position:absolute;top:0;height:100%;width:1px;background:#ffe2a6}
  .quiet svg {opacity:.22}
  @media(max-width:490px){.track{grid-template-columns:18px 1fr auto auto}.lane{display:none}}
</style>
