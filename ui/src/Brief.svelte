<script lang="ts">
  import { onDestroy } from 'svelte';
  import { command, native, type Plan, type Prompts } from './bridge';
  import { roots, modes, allKeys, randomKey } from './keys';
  import { randomStructure } from './structure';

  export let prompts: Prompts;
  export let plan: Plan | undefined;
  export let busy: boolean;
  export let candidate: boolean;
  export let locked: boolean;
  export let generate: () => void;
  let mixed = false;
  let previous: string | undefined;
  let diagnostic = '', validating = false;
  let timer: ReturnType<typeof setTimeout>;
  let generation = 0;
  function validate(input: Prompts) {
    if (!native) return;
    const id = ++generation;
    clearTimeout(timer);
    diagnostic = '';
    validating = true;
    timer = setTimeout(async () => {
      try {
        const result = await command('plan', input);
        if (generation === id) plan = result.plan;
      } catch (error) {
        if (generation === id) {
          diagnostic = error instanceof Error ? error.message : String(error);
          plan = undefined;
        }
      } finally {
        if (generation === id) validating = false;
      }
    }, 300);
  }
  $: validate(prompts);
  onDestroy(() => { generation++; clearTimeout(timer); });

  function shuffle() {
    previous = prompts.structure;
    prompts.structure = randomStructure(mixed, Math.random, prompts.structure);
  }
</script>

<aside class="brief panel" aria-label="Composition brief">
  <fieldset class="brief-fields" disabled={busy}>
    <div class="section-heading"><h2>Composition brief</h2><span class="eyebrow">Draft</span></div>
    <div class="field-title"><label for="structure">Structure</label>
      <div>
        {#if previous !== undefined}
          <button class="link" onclick={() => { prompts.structure = previous!; previous = undefined; }}>Undo randomize</button>
        {/if}
        <button class="link" aria-label="Randomize structure" onclick={shuffle}>↻ Randomize</button>
      </div>
    </div>
    <textarea id="structure" bind:value={prompts.structure} spellcheck="false" rows="9" oninput={() => previous = undefined}></textarea>
    <label class="check"><input type="checkbox" bind:checked={mixed}>Vary meter when randomizing</label>
    <label for="style">Style <small>Creative notes</small></label>
    <textarea id="style" bind:value={prompts.style} rows="2" placeholder="Atmospheric electronica, warm textures, expansive chorus" aria-describedby="style-help"></textarea>
    <small id="style-help">Saved with the song. Use Creative Studio to change how it sounds.</small>
    <label for="include">Include <small>Instruments</small></label>
    <textarea id="include" bind:value={prompts.include} rows="2" spellcheck="false" placeholder="Piano, Pad, Sub Bass, Synth Pluck"></textarea>
    <div class="field-title"><label for="key">Key</label><button class="link" aria-label="Randomize key" onclick={() => prompts.key = randomKey(prompts.key)}>↻ Randomize</button></div>
    <select id="key" bind:value={prompts.key}>
      {#if !allKeys.includes(prompts.key)}<option value={prompts.key}>{prompts.key}</option>{/if}
      {#each modes as mode}<optgroup label={mode}>{#each roots as root}<option value={root + ' ' + mode}>{root} {mode}</option>{/each}</optgroup>{/each}
    </select>
    <label for="exclude">Exclude <small>Hard constraints</small></label>
    <textarea id="exclude" bind:value={prompts.exclude} rows="1" placeholder="Snare, Open Hat" spellcheck="false"></textarea>
    <div class="seed-row"><label for="seed">Seed</label><input id="seed" bind:value={prompts.seed} maxlength="64"><button aria-label="Randomize seed" onclick={() => prompts.seed = String(crypto.getRandomValues(new Uint32Array(1))[0])}>↻</button></div>
    <details><summary>Offline prompt guide</summary>
      <p>Use bracketed Section, Tempo, Meter and Meter sequence directives. Each section needs a name and bar count, for example <code>[Section: Verse; bars=8]</code>. Section timing changes apply until the next section. Omitted tempo and meter default to 120 quarter BPM and 4/4.</p>
      <p>Separate instruments with commas or lines. Give layers distinct names such as Glass (pluck) and Cloud (pad). Exclude accepts the same roles. The local generator saves Style as text and does not interpret prose.</p>
      <p>Supported roles include Kick, Snare, Hats, Clap, Open Hat, Shaker, Rim, Toms, Percussion, Bass, Sub Bass, Reese Bass, Acid Bass, Pad, Synth Keys, Piano, Pluck, Chord Stab, Arp, Lead, Drone and Texture.</p>
    </details>
  </fieldset>
  <div class="generate-area">
    {#if locked}<p>Unlock all parts to generate a new song. You can revise unlocked parts separately.</p>
    {:else if diagnostic}<p role="alert" class="error">{diagnostic}</p>
    {:else if native}<p aria-live="polite">{validating ? 'Checking draft…' : plan ? '✓ Form and instruments checked' : 'Enter a composition brief'}</p>{/if}
    <button class="primary generate" disabled={busy || locked || !native} onclick={generate}>
      {candidate ? 'Replace candidate' : 'Generate candidate'} <span>→</span>
    </button>
  </div>
</aside>
<style>
  .brief {display:flex;flex-direction:column;min-width:0;overflow:hidden}
  .brief-fields {padding:18px;border:0;margin:0;min-width:0;overflow:auto;flex:1}
  .brief-fields>label:not(.check), .field-title {display:flex;align-items:center;justify-content:space-between;gap:6px;margin:15px 0 7px}
  .field-title div {display:flex;gap:8px;flex-wrap:wrap}
  label {font-size:12px;font-weight:600}
  small,.check {color:var(--dim);font-size:11px;font-weight:400}
  #style-help {display:block;line-height:1.45;margin-top:5px}
  #structure {font:11.5px/1.58 Consolas,monospace;white-space:pre-wrap}
  .seed-row {display:flex;align-items:center;gap:12px;margin-top:14px}
  .seed-row input {min-width:0}
  .generate-area {padding:12px 18px 16px;border-top:1px solid var(--line);background:#12212b}
  .generate-area p {font-size:11px;line-height:1.45;margin:0 0 9px;max-height:85px;overflow:auto;overflow-wrap:anywhere}
  .generate {width:100%;display:flex;align-items:center;justify-content:space-between;font-size:13px;padding:11px 14px}
  .generate span {font-size:16px}
  .link {font-size:11px;padding:2px 0}
  @media(max-width:760px) {.brief-fields{overflow:visible}}
</style>
