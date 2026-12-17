<script lang="ts">
  import { tick } from 'svelte';
  import {
    degrees, draftSections, editCycle, globalCycle, openingDegrees, parseCycle, resetSection, triadNames, type Studio
  } from './studio';

  export let value: Studio;
  export let structure: string;
  export let songKey: string;
  export let seed: string;
  export let disabled: boolean;
  export let onChange: (value: Studio) => void;

  let target = '';
  let slots: HTMLDivElement;
  $: sections = draftSections(structure);
  $: section = sections.find(item => item.id === target);
  $: scope = section?.id ?? '';
  $: overrides = Object.entries(value.section_progressions);
  $: local = Object.hasOwn(value.section_progressions, scope);
  $: cycle = local ? value.section_progressions[scope] : globalCycle(value, seed);
  $: tokens = parseCycle(cycle);
  $: triads = triadNames(songKey);
  $: custom = local || value.progression === 'custom';
  $: bars = section ? openingDegrees(tokens, section, custom) : [];

  function edit(text: string) {
    onChange(editCycle(value, scope, text));
  }

  async function changeSlot(index: number, degree?: string) {
    const next = [...tokens];
    if (degree) next[index] = degree;
    else next.splice(index, 1);
    edit(next.join(', '));
    await tick();
    slots.querySelectorAll('select')[Math.min(index, next.length - 1)]?.focus();
  }
</script>

<section class="cycle-editor" aria-label="Chord cycle editor">
  <div class="cycle-heading">
    <h3>Chord cycle</h3>
    <select aria-label="Edit chord cycle for" value={scope} {disabled} onchange={e => target = e.currentTarget.value}>
      <option value="">Global progression</option>
      {#each sections as item, i}
        <option value={item.id}>
          {i + 1} · {item.name} · {item.bars} {item.bars === 1 ? 'bar' : 'bars'}{Object.hasOwn(value.section_progressions, item.id) ? ' · custom' : ''}
        </option>
      {/each}
    </select>
    {#if local}
      <button {disabled} onclick={() => onChange(resetSection(value, scope))}>Use global</button>
    {:else if scope}
      <span>Uses global</span>
    {:else if value.progression !== 'auto'}
      <button {disabled} onclick={() => onChange({...value, progression: 'auto'})}>Use seed</button>
    {/if}
    <span class="tonality">{triads.length ? `${songKey} · Triad names` : 'Choose a supported key'}</span>
  </div>

  <div class="slots" bind:this={slots}>
    {#each tokens as degree, i}
      <div class="slot">
        <span>{String(i + 1).padStart(2, '0')}</span>
        <button aria-label={`Remove chord ${i + 1}`} title="Remove chord"
          disabled={disabled || tokens.length === 1} onclick={() => changeSlot(i)}>×</button>
        <select aria-label={`Chord ${i + 1}`} {disabled} value={degree}
          onchange={e => changeSlot(i, e.currentTarget.value)}>
          {#each degrees as roman, j}
            <option value={roman}>{roman}{triads[j] ? ` · ${triads[j]}` : ''}</option>
          {/each}
        </select>
      </div>
    {/each}
    {#if tokens.length && tokens.length < 16}
      <button class="add" aria-label="Add chord" title="Append degree I"
        {disabled} onclick={() => changeSlot(tokens.length, 'I')}>+ Add</button>
    {/if}
  </div>

  <label class="cycle-text">
    Roman degrees
    <input value={cycle} {disabled} maxlength="256" spellcheck="false" placeholder="I, VI, IV, V"
      aria-invalid={!tokens.length} aria-describedby="cycle-help" oninput={e => edit(e.currentTarget.value)}>
    <span aria-hidden="true">{tokens.length} / 16</span>
  </label>
  {#if bars.length}
    <div class="bars">
      <span>{bars.length === 1 ? 'Bar 1' : `Bars 1–${bars.length}`}</span>
      {#each bars as degree}<strong>{triads[degrees.indexOf(degree)] || degree}</strong>{/each}
    </div>
  {/if}
  <p id="cycle-help" class:warning={!tokens.length} aria-live="polite">
    {#if !tokens.length}
      Enter 1–16 degrees from I to VII, separated by spaces or commas.
    {:else if scope && !local}
      Editing here gives this section its own cycle, one chord per bar.
    {:else if local}
      One chord per bar. Use global to restore the shared cycle.
    {:else if custom}
      One chord per bar. The cycle restarts at each section and repeats as needed.
    {:else}
      {value.progression === 'auto' ? 'Seeded' : 'Preset'} cycle. Intros hold each chord for two bars, bridges start on chord 3 and outros end on I. Edit to use one chord per bar.
    {/if}
  </p>

  {#if overrides.length}
    <div class="overrides">
      <p>Custom cycles follow section numbers. Check their placement after changing Structure.</p>
      {#each overrides as [id, text] (id)}
        {@const match = sections.find(item => item.id === id)}
        {@const number = id.replace('section.', '')}
        {@const valid = parseCycle(text).length > 0}
        <div class="override" class:warning={!match || !valid}>
          {#if match}
            <button {disabled} aria-pressed={scope === id} title={text} onclick={() => target = id}>
              {number} · {match.name}{valid ? '' : ' · Invalid cycle'}
            </button>
          {:else}
            <span>Missing section {number}</span>
          {/if}
          <button {disabled} aria-label={`Remove custom cycle for section ${number}`} title="Remove custom cycle"
            onclick={() => onChange(resetSection(value, id))}>×</button>
        </div>
      {/each}
    </div>
  {/if}
</section>

<style>
  .cycle-editor {
    padding: 14px;
    margin: 0 0 12px;
    background: #0d1a24;
    border: 1px solid #34535f;
    border-radius: 9px;
    font-size: 11px;
    color: #afc6d4;
  }
  .cycle-heading, .slots, .overrides, .cycle-text {
    display: flex;
    flex-wrap: wrap;
    align-items: center;
    gap: 8px;
  }
  .cycle-heading h3 { margin: 0 4px 0 0; color: #e1edef; }
  .cycle-heading select { width: auto; max-width: min(100%, 188px); }
  input, select, button { padding: 6px 8px; font-size: 12px; }
  .tonality { margin-left: auto; color: #a8dfdc; overflow-wrap: anywhere; }
  .slots { margin: 12px 0; align-items: stretch; gap: 6px; }
  .slot {
    display: grid;
    grid-template-columns: 1fr 26px;
    align-items: center;
    flex: 1 0 90px;
    max-width: 130px;
    border-radius: 7px;
    border: 1px solid #39636b;
    background: linear-gradient(120deg, #19383f, #182d39);
  }
  .slot span { padding-left: 9px; color: #97cbc9; font-variant-numeric: tabular-nums; }
  .slot button { background: transparent; border: none; color: #bdd9df; padding: 2px; font-size: 15px; }
  .slot select {
    grid-column: span 2;
    border: none;
    color: #e2f8f6;
    background: transparent;
    font-size: 13px;
    padding: 2px 4px 6px;
  }
  .slot:focus-within, .slot:hover { border-color: #79c3c3; }
  .slot option { background: #122430; }
  .add { border-style: dashed; background: transparent; min-height: 44px; }
  .cycle-text input { flex: 1 1 150px; min-width: 0; }
  .cycle-text span { font-variant-numeric: tabular-nums; }
  input[aria-invalid="true"] { border-color: #efab96; }
  .bars { display: flex; align-items: baseline; flex-wrap: wrap; margin-top: 12px; gap: 6px; }
  .bars strong { min-width: 36px; font-size: 12px; font-weight: 500; text-align: center; color: #a8dfdc; border-left: 1px solid #39636b; }
  p { margin: 8px 0 0; line-height: 1.45; color: #a1bbc9; }
  .overrides p { width: 100%; }
  .override {
    display: flex;
    align-items: center;
    max-width: 100%;
    border: 1px solid #36606b;
    border-radius: 6px;
    color: #c0e8e6;
  }
  .override button { color: inherit; background: transparent; border: none; font-size: 11px; }
  .override button:first-child { white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
  .override button:last-child { font-size: 15px; padding-block: 2px; }
  .override button[aria-pressed="true"] { background: #23505a; }
  .override span { margin-left: 8px; }
  .warning { color: #ffc3b1; border-color: #ad7464; }
</style>
