<script lang="ts">
  import { native, displayQ, type Plan, type Prompts, type Meter } from './bridge';
  import { formatTime } from './workspace';
  export let plan: Plan | undefined;
  export let prompts: Prompts;
  export let focus: boolean;
  export let openStudio: () => void;
  let picked = 0;

  function meterName(m?: Meter) {
    return m ? m.numerator + '/' + m.denominator : '—';
  }
  function form(value: Plan) {
    const tempos = [...(value.tempo_events || [])].reverse();
    return value.sections.map(section => {
      const tempo = tempos.find(t => displayQ(t.at_q) <= displayQ(section.at_q));
      const meters = Array.from(new Set(section.bars.map(b => meterName(b.meter))));
      return { name: section.name, bars: section.bars.length, meter: section.bars[0]?.meter,
        signatures: meters.join(' · '), bpm: tempo?.bpm, unit: tempo?.beat_unit_q,
        seconds: 60 * displayQ(section.duration_q) / displayQ(tempo?.quarter_bpm) };
    });
  }

  // A decorative line study. Its lobes reflect the number of beat groups.
  function contours(groups: number) {
    return Array.from({length:52}, (_, i) => {
      const twist = i / 52 * Math.PI * 2;
      const points = [];
      for (let j=0; j<=196; j++) {
        const t = j / 196 * Math.PI * 2;
        const r = 112 + 32 * Math.cos(t * groups + twist) + 12 * Math.cos(2*t + twist);
        const x = 207 + 1.19 * r * Math.cos(t) + 22 * Math.sin(t * groups + twist);
        const y = 114 + .49 * r * Math.sin(t) - 30 * Math.cos(t) + 23 * Math.sin(t * groups + twist);
        points.push(x.toFixed(1) + ',' + y.toFixed(1));
      }
      return 'M' + points.join('L') + 'Z';
    });
  }
  $: sections = plan ? form(plan) : [];
  $: selected = sections[picked] || sections[0];
  $: bars = sections.reduce((n,s) => n+s.bars, 0);
  $: length = sections.reduce((n,s) => n+s.seconds, 0);
  $: groups = selected?.meter?.groups ?? [];
  $: paths = focus ? [] : contours(Math.min(8,groups.length || 3));
  $: names = plan?.parts?.map(p=>p.name) ?? prompts.include.replace(/^Instruments:\s*/i,'').split(/[,;\n]/).map(s=>s.trim()).filter(Boolean);
</script>

<section class="draft panel" aria-label="Draft arrangement">
  {#if !focus}
    <svg class="contours" viewBox="0 0 420 235" aria-hidden="true">
      <defs><linearGradient id="filament" x1="0" x2="1" y1="0" y2=".3">
        <stop stop-color="#98aeff"/><stop offset=".5" stop-color="#61bedd"/><stop offset="1" stop-color="#99ffdc"/>
      </linearGradient></defs>
      {#each paths as d}<path {d} fill="none" stroke="url(#filament)" stroke-width=".82" stroke-opacity=".64"/>{/each}
    </svg>
  {/if}
  <div class="overview">
    <div class="eyebrow">{plan ? 'Draft arrangement' : native ? 'Composition draft' : 'Interface preview'}</div>
    <h2>{plan?.key || prompts.key}</h2>
    {#if plan}
      <div class="numbers">{bars} bars <span>/</span> {sections.length} sections <span>/</span> {formatTime(length)}</div>
      <p>Generate a candidate to audition this form and inspect each part.</p>
    {:else}
      <p>{native ? 'Check the composition brief to preview your form and timing.' : 'Open the standalone app or VST3 for native planning, generation, audition and export.'}</p>
    {/if}
    <button onclick={openStudio}>Shape chords &amp; groove <span>→</span></button>
  </div>
</section>

{#if sections.length}
  <section class="panel box">
    <div class="section-heading"><h3>Song form</h3><span class="muted">Select a section to inspect timing</span></div>
    <div class="form">
      {#each sections as s, i}
        <button style:flex-grow={s.bars} class:current={selected===s} aria-pressed={selected===s} onclick={()=>picked=i}>
          <small>{String(i+1).padStart(2,'0')}</small><strong>{s.name}</strong>{s.bars} bars
        </button>
      {/each}
    </div>
    {#if selected}
      <div class="timing">
        <strong>{selected.bpm} BPM</strong>
        {#if selected.unit && displayQ(selected.unit)!==1}<span>Beat {selected.unit.n}/{selected.unit.d} q</span>{/if}
        <span>{selected.signatures}</span>
        {#if groups.length}
          <div class="grouping" aria-label="Opening meter groups">
            {#if selected.meter.numerator<=32}
              {#each groups as size}<div>{#each Array(size) as _,i}<i class:accented={i===0}></i>{/each}</div>{/each}
            {/if}
            <span>{groups.join(' + ')}</span>
          </div>
        {/if}
        <span>{formatTime(selected.seconds)}</span>
      </div>
    {/if}
  </section>
{/if}

<section class="panel box">
  <div class="section-heading"><h3>{plan ? 'Ensemble' : 'Requested instruments'}</h3><span class="muted">{names.length} {names.length===1?'part':'parts'}</span></div>
  <div class="parts">{#each names.slice(0,128) as name,i}<span><i style:background={'hsl('+(165+i*22)+' 55% 71%)'}></i>{name}</span>{/each}</div>
  <p>Each part exports to its own MIDI file. Give layers distinct names in Include.</p>
</section>
<style>
  .draft {position:relative;overflow:hidden;background:radial-gradient(ellipse at 78% 53%,#20415499,transparent 61%),linear-gradient(110deg,#142733,#0d1926);isolation:isolate}
  .draft:before {content:'';position:absolute;inset:0;background:radial-gradient(#76a7b845 .75px,transparent 1px) 0 0/18px 18px;mask-image:linear-gradient(90deg,transparent,#000);z-index:-2}
  .contours {position:absolute;inset:0 0 0 auto;height:100%;width:58%;z-index:-1}
  .overview {padding:clamp(20px,2.2vw,36px);max-width:52%}
  h2 {font-size:clamp(30px,3.3vw,48px);letter-spacing:-1.5px;font-weight:400;line-height:1.1;margin:16px 0 12px}
  .numbers {color:#c1d7e1;font-size:14px}
  .numbers span {margin:0 6px;color:#638998}
  p {font-size:12px;line-height:1.6;color:var(--dim);margin:12px 0 0}
  .overview p {max-width:295px;color:#adbecd}
  .overview button {margin-top:18px;color:var(--mint);border-color:#41626a;background:#19313b}
  .overview button:hover {background:#244350}
  button span {margin-left:9px}
  .box {padding:20px;margin-top:14px}
  .form {display:flex;gap:5px;overflow:auto;padding:4px;margin:14px -4px}
  .form button {text-align:left;min-width:92px;flex-basis:0;max-width:230px;background:#192b39;border:1px solid #2b4357;border-top:2px solid #658797;padding:10px;color:#a9c5d3;font-size:11px}
  .form button:nth-child(3n) {border-top-color:#a49acf}
  .form button.current,.form button:hover {background:#1c4046;border-color:#75cfc1;color:var(--mint)}
  .form strong {display:block;font-size:13px;color:#e1ecf3;margin:10px 0 4px;overflow-wrap:anywhere}
  .form small {font:10px Consolas,monospace}
  .timing,.grouping,.parts,.parts span,.grouping div {display:flex;align-items:center;gap:10px;flex-wrap:wrap}
  .timing {font-size:12px;color:#c7dce6;gap:18px;font-variant-numeric:tabular-nums;overflow-wrap:anywhere}
  .timing span:last-child {color:#9bb1bf}
  .grouping div {gap:3px}
  .grouping i {height:9px;width:5px;border-radius:2px;background:#477783}
  .grouping i.accented {height:16px;background:var(--mint)}
  .parts {margin-top:16px;gap:8px}
  .parts span {background:#192b39;border:1px solid var(--line);border-radius:6px;padding:8px 11px;overflow-wrap:anywhere;max-width:100%;font-size:12px}
  .parts i {width:6px;height:6px;border-radius:100%}
  @media(max-width:1020px) {.overview{max-width:62%}.contours{width:49%}.box{padding:14px}}
  @media(max-width:550px) {.contours{opacity:.3;width:70%}.overview{max-width:100%}}
</style>
