<script lang="ts">
  import type { Plan, Score } from './bridge';
  import { revisionRange, sectionBounds, toggleId, writeQ } from './workspace';

  export let accepted: Score;
  export let plan: Plan | undefined;
  export let pending: boolean;
  export let locks: string[];
  export let busy: boolean;
  export let selected: string[];
  export let from: string;
  export let to: string;
  export let run: (label: string, action: string, payload?: Record<string,unknown>) => void;
  let op = 'velocity', amount = 8;
  let tempoApproval = false;
  let aiInstruction = '', aiModel = '', aiConsent = false;

  $: range = revisionRange(from, to, accepted.duration_q);
  $: chosen = accepted.parts.filter(p => selected.includes(p.id));
  $: names = chosen.map(p => p.name);
  $: protectedParts = chosen.filter(p => locks.includes(p.id));
  $: selection = { part_ids: chosen.map(p=>p.id), base_revision: accepted.revision, ...range };
  $: blocked = busy || pending || !chosen.length || !!protectedParts.length || !range;
  $: validAmount = Number.isInteger(amount) && Math.abs(amount) <= 24 && amount !== 0;
  $: resetConsent(aiInstruction, aiModel, selection);
  function resetConsent(..._dependencies: unknown[]) { aiConsent = false; }

  function setRange(id: string) {
    const bounds = sectionBounds(plan?.sections || [], id, accepted.duration_q);
    from = writeQ(bounds.start_q);
    to = writeQ(bounds.end_q);
  }
  function sendProposal() {
    run('Requesting AI revision', 'ai_revise', {
      ...selection, selected_parts: names, consent: aiConsent, model: aiModel, instruction: aiInstruction
    });
    aiConsent = false;
  }
  function midi(ids: string[]) {
    run('Exporting accepted parts', 'export', { part_ids: ids, approve_tempo_rounding: tempoApproval });
  }
</script>

<section class="panel parts">
  <div class="section-heading">
    <h3>Accepted parts · rev {accepted.revision}</h3>
    <div class="buttons">
      <button disabled={busy} onclick={()=>selected=accepted.parts.map(p=>p.id)}>All</button>
      <button disabled={busy} onclick={()=>selected=accepted.parts.filter(p=>!locks.includes(p.id)).map(p=>p.id)}>Unlocked</button>
      <button disabled={busy} onclick={()=>selected=[]}>None</button>
    </div>
  </div>
  <p class="muted">{chosen.length} of {accepted.parts.length} selected for revision and export. Preview mute and solo only affect audition.</p>
  {#if pending}<p class="hint">You can export the accepted song now. Accept or discard the candidate to make another revision.</p>{/if}
  <div class="choices">
    {#each accepted.parts as p}
      <div>
        <label class="check"><input disabled={busy} type="checkbox" checked={selected.includes(p.id)} onchange={()=>selected=toggleId(selected,p.id)}>{p.name}</label>
        <button aria-pressed={locks.includes(p.id)} disabled={busy || pending} aria-label={(locks.includes(p.id)?'Unlock ':'Lock ')+p.name}
          onclick={()=>run('Updating lock','lock',{part_id:p.id, enabled:!locks.includes(p.id)})}>{locks.includes(p.id)?'Locked':'Lock'}</button>
        <button aria-label={'Export MIDI for '+p.name} disabled={busy} onclick={()=>midi([p.id])}>MIDI ↗</button>
      </div>
    {/each}
  </div>
</section>

<div class="lower-grid">
  <section class="panel revision">
    <h3>Revise selected parts</h3>
    <p class="muted">Use a whole section or enter exact quarter-note positions as decimals or fractions.</p>
    {#if protectedParts.length}
      <p class="hint">Deselect or unlock {protectedParts.map(p=>p.name).join(', ')} to revise.</p>
    {/if}
    <div class="buttons">
      <button onclick={()=>setRange('')}>Full song</button>
      {#each plan?.sections || [] as s}<button onclick={()=>setRange(s.id)}>{s.name}</button>{/each}
    </div>
    <div class="control-row">
      <label>From quarter<input maxlength="41" spellcheck="false" bind:value={from}></label>
      <label>To quarter<input maxlength="41" spellcheck="false" bind:value={to}></label>
    </div>
    {#if !range}<p class="error">Use an increasing range between 0 and {writeQ(accepted.duration_q)} quarters.</p>{/if}
    <div class="control-row">
      <label>Operation<select bind:value={op}>
        <option value="velocity">Adjust velocity</option>
        <option value="transpose">Transpose</option>
        <option value="humanize">Vary velocity</option>
        <option value="thin">Thin notes</option>
      </select></label>
      <label>{op==='transpose'?'Semitones':'Amount'}<input type="number" min="-24" max="24" step="1" bind:value={amount}></label>
    </div>
    {#if !validAmount}
      <p class="error">Enter a nonzero whole number from −24 to 24.</p>
    {:else if op==='thin' || op==='humanize'}
      <p class="muted">{op==='thin' ? Math.abs(amount)*3+'% removal probability per note.' : 'Velocity varies by up to ±'+Math.abs(amount)+'.'}</p>
    {/if}
    <button class="primary full" disabled={blocked || !validAmount}
      onclick={()=>run('Revising selected parts','revise',{...selection,operation:op,amount})}>Preview revision →</button>
  </section>

  <section class="panel export">
    <h3>Export accepted song</h3>
    <p class="muted">Full length with a shared start and end. Each selected part gets a separate file.</p>
    <label class="check"><input type="checkbox" bind:checked={tempoApproval}>Allow MIDI tempo rounding to whole microseconds. The manifest reports the timing error.</label>
    <button class="primary full" disabled={busy || !chosen.length} onclick={()=>midi(selection.part_ids)}>Export {chosen.length} MIDI {chosen.length===1?'file':'files'} ↗</button>
    <button class="full" disabled={busy || !chosen.length} onclick={()=>run('Rendering accepted audio','export_stems',{part_ids: selection.part_ids})}>Export {chosen.length} audio {chosen.length===1?'stem':'stems'}</button>
    <button class="full" disabled={busy} onclick={()=>run('Rendering accepted audio','export_audio')}>Export full stereo WAV</button>
    <p class="muted">WAV uses the accepted synth and effects at 48 kHz, 24-bit. In FL Studio, turn “Realign events” off when importing MIDI to retain leading silence.</p>
  </section>
</div>

<details class="panel ai-panel">
  <summary>Optional OpenAI assistance</summary>
  <p>Propose one of the four revision operations above. You review the candidate before accepting.</p>
  <div class="buttons">
    <button disabled={busy} onclick={()=>run('Opening native credential dialog','set_credential')}>Set key in native dialog</button>
    <button disabled={busy} onclick={()=>run('Removing local credential','remove_credential')}>Remove key</button>
  </div>
  <label>Model identifier<input disabled={busy} bind:value={aiModel} placeholder="Enter a compatible model you can access" maxlength="128"></label>
  <label>Revision instruction<textarea disabled={busy} bind:value={aiInstruction} rows="2" placeholder="Make the selected accompaniment more restrained" maxlength="8192"></textarea></label>
  <p>Selected part names · {names.join(', ') || 'None'}</p>
  <label class="check"><input type="checkbox" disabled={blocked} bind:checked={aiConsent}>Send this instruction and the displayed part names to OpenAI once. No notes, source files or audio are sent. Up to 1,024 output tokens per call and 10 calls per session. Cancelling may incur costs. Response storage is disabled. Provider retention rules still apply.</label>
  <button disabled={blocked || !aiConsent || !aiModel.trim() || !aiInstruction.trim()} onclick={sendProposal}>Propose AI-assisted revision</button>
</details>
<style>
  .panel {padding:18px;min-width:0}
  .buttons {display:flex;gap:6px;flex-wrap:wrap}
  .buttons button,.choices button {padding:5px 8px;font-size:11px}
  .choices {display:grid;gap:0 20px;grid-template-columns:repeat(auto-fit,minmax(min(100%,260px),1fr))}
  .choices>div {display:flex;align-items:center;gap:6px;padding:8px 0;border-top:1px solid var(--line)}
  .choices label {flex:1;min-width:0;overflow-wrap:anywhere;margin:0;color:#deebf4;font-size:12px}
  .lower-grid {display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,315px),1fr));gap:14px;margin-top:14px}
  .control-row {display:flex;gap:10px;margin:12px 0}
  .control-row label {flex:1;min-width:0}
  label {color:#bdcedb;font-size:12px}
  input:not([type=checkbox]),select,textarea {margin-top:6px}
  .full {width:100%;margin-top:9px}
  p {font-size:12px;overflow-wrap:anywhere}
  .hint {color:#f4cd9e}
  .ai-panel {margin-top:14px}
  .ai-panel>label {display:block;margin:14px 0}
  .ai-panel>.check {display:flex}
</style>
