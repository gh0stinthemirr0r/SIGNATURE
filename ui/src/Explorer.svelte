<script lang="ts">
  import type { Score, Snapshot } from './bridge';
  import { displayQ } from './bridge';
  import { inspectScore, pitchNames, pitchLabel } from './exploration';
  import Scene from './Scene.svelte';
  export let score: Score | undefined;
  export let sections: NonNullable<Snapshot['plan']>['sections'] = [];
  export let onScope: (start:number,end:number,partId:string) => void;
  export let sectionId = '';
  export let onSection: ((id: string) => void) | undefined = undefined;
  export let canRevise = true;
  export let playhead: number | undefined = undefined;
  export let soloPart: ((id: string) => void) | undefined = undefined;
  export let solo: string[] = [];
  export let busy = false;
  let view = 'Constellation', partId = '', zoom = 1, position = 0;
  let inspected = '';
  $: section = sections.find(s => s.id === sectionId);
  $: start = section ? displayQ(section.at_q) : 0;
  $: end = section ? start + displayQ(section.duration_q) : displayQ(score?.duration_q);
  $: analysis = inspectScore(score, partId, start, end);
  $: windowLength = Math.max(.01,(end-start)/zoom);
  $: windowStart = start + (end-start-windowLength)*position/100;
  $: inWindow = analysis.notes.filter(n => n.at < windowStart+windowLength && n.at+n.duration > windowStart);
  $: visible = inWindow.slice(0,2000);
  $: pitchSpan = analysis.high - analysis.low + 2;
  $: filtered = score ? {...score,parts:score.parts.filter(p => !partId || p.id === partId).map(p => ({...p,notes:p.notes.filter(n=>displayQ(n.at_q)<end && displayQ(n.at_q)+displayQ(n.duration_q)>start)}))} : undefined;
  $: peak = Math.max(1,...analysis.pitches);
  function chooseSection(id:string) { if (onSection) onSection(id); else sectionId = id; }
  function resetWindow(_id: string) { position=0; zoom=1; inspected=''; }
  $: resetWindow(sectionId);
  $: cursor = playhead === undefined ? -1 : (playhead - windowStart) / windowLength;
</script>

<section class="mindspace panel" aria-label="Composition explorer">
  <div class="explorer-top">
    <h3>{section?.name || 'Full song'} <span class="muted"> · {analysis.notes.length.toLocaleString()} notes</span></h3>
    <div class="view-switch" aria-label="Visualization">{#each ['Constellation','Piano roll'] as item}<button class:active={view===item} aria-pressed={view===item} onclick={()=>view=item}>{item}</button>{/each}</div>
  </div>
  <div class="explorer-controls">
    <label>Inspect part<select bind:value={partId} onchange={()=>inspected=''}><option value="">Entire ensemble</option>{#each score?.parts || [] as part}<option value={part.id}>{part.name}</option>{/each}</select></label>
    {#if partId && soloPart}<button disabled={busy} aria-pressed={solo.includes(partId)} onclick={()=>soloPart?.(partId)}>{solo.includes(partId) ? 'Unsolo' : 'Solo'}</button>{/if}
    {#if canRevise}<button class="revision-link" disabled={busy || !score || !analysis.notes.length} onclick={()=>onScope(start,end,partId)}>Use selection for revision ↗</button>{/if}
  </div>
  <div class="mindspace-body"><div class="visual-stage">
    {#if view==='Constellation'}
      {#key filtered}<Scene score={filtered} {playhead} {start} {end} onUnavailable={()=>view='Piano roll'}/>{/key}
    {:else}
      <div class="roll-tools"><label>Zoom <input aria-label="Piano roll zoom" type="range" min="1" max="8" step=".5" bind:value={zoom}></label><label>Position <input aria-label="Piano roll position" type="range" min="0" max="100" bind:value={position} disabled={zoom===1}></label><span>Quarter {windowStart.toFixed(1)} — {(windowStart+windowLength).toFixed(1)}</span></div>
      <svg class="piano-roll" viewBox="0 0 800 300" role="img" aria-label="Piano roll: horizontal axis song time, vertical axis MIDI pitch. Focus a part and use zoom to inspect notes.">
        {#each Array.from({length:13},(_,i)=>i) as line}<line x1="42" x2="795" y1={16+line*21} y2={16+line*21} stroke="#263a43"/>{/each}
        {#each Array.from({length:9},(_,i)=>i) as line}<line x1={45+line*93} x2={45+line*93} y1="12" y2="275" stroke="#263a43"/><text x={45+line*93} y="295" fill="#8ba6b1" font-size="9">{(windowStart+line*windowLength/8).toFixed(1)}</text>{/each}
        <text x="3" y="25" fill="#8ba6b1" font-size="10">{pitchLabel(analysis.high+1)}</text><text x="3" y="271" fill="#8ba6b1" font-size="10">{pitchLabel(analysis.low-1)}</text>
        {#each visible as note}{@const x=Math.max(0,(note.at-windowStart)/windowLength)*746}{@const finish=Math.min(1,(note.at+note.duration-windowStart)/windowLength)*746}<rect x={45+x} y={18+(analysis.high+1-note.midi_note)/pitchSpan*247} width={Math.max(1,finish-x)} height={Math.min(10,240/pitchSpan)} rx="1.5" fill={`hsl(${165+note.index*27} 58% 68%)`} opacity={inspected && pitchNames[note.midi_note%12]!==inspected ? .1 : .35+note.velocity/200}><title>{note.partName} · {pitchLabel(note.midi_note)} · quarter {note.at} · velocity {note.velocity}</title></rect>{/each}
        {#if cursor>=0 && cursor<=1}
          <line x1={45+cursor*746} x2={45+cursor*746} y1="8" y2="277" stroke="#ffe2a6" stroke-width="2" pointer-events="none"/>
        {/if}
      </svg>
      <div class="roll-summary">{inWindow.length>2000 ? 'Showing up to 2,000 visible notes. Focus a part or zoom in for detail.' : 'Hover a note for its pitch, timing and velocity.'}</div>
    {/if}
    {#if !score}<div class="explorer-empty"><span>YOUR NEXT IDEA, IN FOCUS</span><strong>A space for musical connections.</strong><p>Generate a composition to reveal its notes, tonal balance and form.</p></div>{/if}
  </div><aside class="tonal-inspector"><div class="eyebrow">PITCH-CLASS ACTIVITY</div><p>Note count in the current selection, including percussion MIDI pitches.</p><div class="pitch-bars">{#each analysis.pitches as count,i}<button class:highlighted={inspected===pitchNames[i]} aria-label={`${pitchNames[i]}: ${count} note events`} onclick={()=>inspected=inspected===pitchNames[i]?'':pitchNames[i]}><span>{pitchNames[i]}</span><i style:width={`${count/peak*100}%`}></i><small>{count}</small></button>{/each}</div><div class="inspector-readout"><span>{inspected || 'PITCH RANGE'}</span><strong>{inspected ? `${analysis.pitches[pitchNames.indexOf(inspected)]} events` : analysis.notes.length ? `${pitchLabel(analysis.low)} – ${pitchLabel(analysis.high)}` : '—'}</strong><small>Average velocity {analysis.velocity || '—'}</small></div></aside></div>
  {#if sections.length}
    <div class="form-path" aria-label="Explore song sections"><button disabled={busy} class:active={!sectionId} aria-pressed={!sectionId} onclick={()=>chooseSection('')}>Full song</button>{#each sections as item,i}<button disabled={busy} class:active={sectionId===item.id} aria-pressed={sectionId===item.id} onclick={()=>chooseSection(item.id)}><span>{String(i+1).padStart(2,'0')}</span>{item.name}<small>{item.bars.length} bars</small></button>{/each}</div>
  {/if}
</section>
