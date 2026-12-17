<script lang="ts">
  import { applyRecipe, defaultStudio, fields, recipes, randomStudio, type Studio, type ChoiceKey } from './studio';
  import ChordEditor from './ChordEditor.svelte';
  export let value: Studio = defaultStudio();
  export let structure = '';
  export let songKey = 'C major';
  export let seed = '1';
  export let disabled = false;
  export let onChange: (value: Studio) => void;
  const modules: {title:string; description:string; keys:ChoiceKey[]}[] = [
    {title:'Harmony',description:'Set the default cycle and how many notes each chord uses.',keys:['progression','chords']},
    {title:'Melody & arps',description:'Shape repeating phrases around the chords.',keys:['melody','contour']},
    {title:'Bass & 808',description:'Choose how the bass follows the chord roots.',keys:['bass','register']},
    {title:'Drums',description:'Set the beat and add fills near section endings.',keys:['drums','fills']},
    {title:'Synth sounds',description:'Adjust the character and envelopes of the native synth.',keys:['sound']},
    {title:'Effects',description:'Process the stereo audition and WAV files. MIDI stays dry.',keys:['effects']}
  ];
</script>
<section class="panel creative-studio">
  <div class="section-heading">
    <div>
      <div class="eyebrow">CREATIVE STUDIO</div>
      <h3>Composition &amp; sound</h3>
    </div>
    <button {disabled} onclick={() => onChange(randomStudio(value, fields.map(f=>f.key)))}>Randomize all</button>
  </div>
  <p class="muted">Generate a candidate to hear these settings. Recipes keep your instruments and custom section cycles.</p>
  <div class="recipe-row">
    <span>Starting recipes</span>
    {#each Object.entries(recipes) as [name, recipe]}
      <button {disabled} onclick={() => onChange(applyRecipe(value, recipe))}>{name}</button>
    {/each}
  </div>
  <ChordEditor {value} {structure} {songKey} {seed} {disabled} {onChange}/>
  <div class="engine-grid">
    {#each modules as module}
      <section class="engine-card">
        <div class="section-heading">
          <h3>{module.title}</h3>
          <button {disabled} aria-label={`Randomize ${module.title}`}
            onclick={() => onChange(randomStudio(value, module.keys))}>Randomize</button>
        </div>
        <p>{module.description}</p>
        {#each module.keys as key}
          {@const field = fields.find(f => f.key === key)!}
          <label>
            {field.label}
            <select {disabled} value={value[key]} onchange={e => onChange({...value, [key]: e.currentTarget.value})}>
              {#each field.options as [id, label]}<option value={id}>{label}</option>{/each}
            </select>
          </label>
        {/each}
        {#if module.keys.includes('drums')}
          <label>
            Shared eighth-note swing · {value.swing}%{value.swing === 50 ? ' (straight)' : ''}
            <input type="range" min="50" max="75" step="1" value={value.swing} {disabled}
              aria-valuetext={value.swing === 50 ? '50%, straight' : `${value.swing}%`}
              oninput={e => onChange({...value, swing: Number(e.currentTarget.value)})}>
          </label>
          <small>Delays offbeats in full quarter notes. Resets each bar. Affects drums, bass, lead, arps, plucks and stabs.</small>
        {/if}
        {#if module.keys.includes('sound')}
          <label>Harmonic colour · {value.brightness}%
            <input type="range" min="0" max="100" disabled={disabled || value.sound === 'soft'} value={value.brightness}
              oninput={e => onChange({...value, brightness: Number(e.currentTarget.value)})}>
          </label>
          <label>Decay length · {value.decay}%
            <input type="range" min="25" max="200" {disabled} value={value.decay}
              oninput={e => onChange({...value, decay: Number(e.currentTarget.value)})}>
          </label>
          <small>Colour affects harmonic voices. Decay affects plucks, keys and percussion.</small>
        {/if}
        {#if module.keys.includes('effects')}
          <label>Effect amount · {value.mix}%
            <input type="range" min="0" max="100" disabled={disabled || value.effects === 'dry'} value={value.mix}
              oninput={e => onChange({...value, mix: Number(e.currentTarget.value)})}>
          </label>
        {/if}
      </section>
    {/each}
  </div>
</section>

<style>
  .creative-studio { padding: 16px; container-type: inline-size; }
  .creative-studio > .section-heading { gap: 12px; flex-wrap: wrap; }
  .creative-studio > .section-heading h3 { font-size: 18px; margin-top: 6px; }
  .creative-studio > .muted { font-size: 12px; margin: 10px 0; line-height: 1.5; }
  .recipe-row { display: flex; align-items: center; flex-wrap: wrap; margin: 12px 0 14px; gap: 6px; }
  .recipe-row span, .engine-card p, .engine-card small { font-size: 11px; color: #a5bdce; }
  .recipe-row button, .engine-card button { font-size: 11px; padding: 6px 8px; }
  .engine-grid { display: grid; grid-template-columns: repeat(3, minmax(0, 1fr)); gap: 12px; }
  .engine-card { min-width: 0; padding: 14px; background: #0d1823; border: 1px solid #2b4352; border-radius: 9px; }
  .engine-card:nth-child(1) { border-top-color: #7fc0be; }
  .engine-card:nth-child(2) { border-top-color: #9186ad; }
  .engine-card:nth-child(3) { border-top-color: #6da1b7; }
  .engine-card:nth-child(4) { border-top-color: #baaa80; }
  .engine-card:nth-child(5) { border-top-color: #78b2b0; }
  .engine-card:nth-child(6) { border-top-color: #aa8ca9; }
  .engine-card .section-heading { align-items: center; gap: 6px; flex-wrap: wrap; }
  .engine-card h3 { margin: 0; }
  .engine-card p { min-height: 32px; line-height: 1.45; margin: 9px 0 0; }
  .engine-card small { display: block; line-height: 1.45; margin-top: 10px; }
  .engine-card label { display: block; color: #bed0db; font-size: 11px; margin-top: 10px; }
  .engine-card select, .engine-card input { display: block; width: 100%; margin-top: 6px; }
  .engine-card select { padding: 7px; font-size: 12px; }
  .engine-card input[type="range"] { accent-color: #9cddd7; padding: 0; }
  @container (max-width: 716px) {
    .engine-grid { grid-template-columns: repeat(2, minmax(0, 1fr)); }
  }
  @container (max-width: 450px) {
    .engine-grid { grid-template-columns: 1fr; }
    .engine-card p { min-height: 0; }
  }
</style>
