<script lang="ts">
  import { onMount, tick } from 'svelte';
  import { command, native, normalizePrompts, displayQ, type Plan, type Snapshot, type Transport } from './bridge';
  import { freshPrompts } from './structure';
  import { defaultStudio } from './studio';
  import { audibleParts, formatTime, noteChanges, sectionBounds, toggleId, writeQ } from './workspace';
  import icon from '../../assets/signature-icon.ico?inline';
  import Brief from './Brief.svelte';
  import Draft from './Draft.svelte';
  import Studio from './Studio.svelte';
  import Explorer from './Explorer.svelte';
  import Tracks from './Tracks.svelte';
  import Develop from './Develop.svelte';
  import Library from './Library.svelte';

  const empty = (): Snapshot => ({revision:0, candidate_digest:'', locks:[], can_undo:false, can_redo:false});
  const tabs = ['Plan', 'Creative Studio', 'Arrangement', 'Revise & export'];
  const changesScore = ['generate','revise','ai_revise','import','reject','accept','undo','redo','load','new_project','snapshot'];
  const cancellable = ['generate','revise','ai_revise','export_audio','export_stems'];
  let state = empty(), prompts = freshPrompts(), draft: Plan | undefined;
  let status: Transport | undefined;
  let page = 'Plan', mode = 'Studio', content: HTMLDivElement;
  let job = '', action = '', error = '', notice = '', cancelling = false;
  let switchProject = '', workspaceId = 0, request = 0;
  let wakePoll = () => {};
  let candidate = false, loop = false, sectionId = '';
  let solo: string[] = [], muted: string[] = [], selected: string[] = [];
  let from = '0', to = '0';

  $: busy = !!job;
  $: score = candidate ? state.candidate : state.accepted;
  $: plan = candidate ? state.plan : state.accepted_plan ?? state.plan;
  $: sections = plan?.sections || [];
  $: section = sections.find(s=>s.id===sectionId);
  $: changes = state.candidate && state.accepted ? noteChanges(state.accepted,state.candidate) : [];
  $: bars = sections.reduce((n,s)=>n+s.bars.length,0);
  $: noteCount = score?.parts.reduce((n,p)=>n+p.notes.length,0) || 0;
  $: audible = audibleParts(score?.parts || [], solo, muted);
  $: playing = !!status?.playing;
  $: playhead = status?.playing && status.candidate===candidate ? status.position_q : undefined;
  $: openingMeter = section?.bars[0]?.meter ?? score?.meter_events[0]?.meter;
  $: tempo = score?.tempo_events.filter(t=>displayQ(t.at_q)<=displayQ(section?.at_q)).at(-1);

  function navigate(next: string) {
    page = next;
    if (content) content.scrollTop = 0;
  }
  function applySnapshot(next: Snapshot, kind: string) {
    const fresh = ['load','new_project','snapshot'].includes(kind);
    const history = kind==='undo' || kind==='redo';
    const imported = kind==='accept' && next.plan?.key==='Imported';
    state = next;
    if (fresh || history || imported) {
      prompts = next.prompts ? normalizePrompts(next.prompts) : freshPrompts();
      if (kind==='new_project') prompts.seed = String(crypto.getRandomValues(new Uint32Array(1))[0]);
      draft = undefined;
      workspaceId++;
    }
    if (fresh || history || kind==='accept') {
      const ids = next.accepted?.parts.map(p=>p.id) || [];
      selected = fresh || history ? ids : selected.filter(id=>ids.includes(id));
      if (!selected.length) selected = ids;
      from = '0';
      to = next.accepted ? writeQ(next.accepted.duration_q) : '0';
    }
    if (changesScore.includes(kind)) {
      candidate = !!next.candidate;
      if (fresh || history || ['generate','import','reject'].includes(kind)) {
        sectionId = '';
        muted = []; solo = [];
        loop = false;
      }
      navigate(next.candidate || next.accepted ? 'Arrangement' : 'Plan');
    }
  }

  function showError(e: unknown) { error = e instanceof Error ? e.message : String(e); }
  async function run(label: string, kind: string, payload: Record<string,unknown> = {}) {
    if (job) return;
    request++;
    job = label; action = kind; error = ''; notice = '';
    try {
      const data = await command(kind, payload);
      if (data.snapshot && (changesScore.includes(kind) || kind==='lock')) applySnapshot(data.snapshot,kind);
      if (kind==='play' || kind==='stop') status = data;
      else if (data.playing === false || kind==='snapshot') status = undefined;
      if (data.message) notice = data.message;
      else if (kind==='accept') notice = 'Revision '+state.revision+' accepted. Save project to keep a copy.';
      else if (kind==='reject') notice = 'Candidate discarded. Your draft is still editable.';
    } catch (e) {
      showError(e);
      if (kind==='play' && status?.playing) {
        try { status = await command('stop'); } catch (stopError) { showError(stopError); }
      }
    } finally {
      action = ''; job = ''; cancelling = false;
      if (kind==='play' || kind==='snapshot') wakePoll();
    }
  }

  async function cancel() {
    cancelling = true;
    const id = request;
    try { await command(action.startsWith('export_') ? 'cancel_render' : 'cancel'); }
    catch (e) { if (id===request) showError(e); }
    finally { if (id===request) cancelling = false; }
  }
  function replaceProject(kind: string) {
    switchProject = '';
    if (native) run(kind==='load'?'Opening project':kind==='snapshot'?'Refreshing workspace':'Starting new project',kind);
    else applySnapshot(empty(),'new_project');
  }
  function audition() {
    if (!score || !audible.length) return run('Stopping playback','stop');
    return run('Preparing audition','play',{
      candidate, loop,
      ...(audible.length===score.parts.length ? {} : {part_ids:audible}),
      ...(section ? sectionBounds(sections,section.id,score.duration_q) : {})
    });
  }
  async function restart() {
    if (!playing) return;
    await tick();
    await audition();
  }
  function showVersion(next: boolean) {
    if (candidate===next) return;
    const other = next ? state.plan : state.accepted_plan;
    if (!other?.sections.some(s=>s.id===sectionId && s.name===section?.name)) sectionId = '';
    candidate = next;
    restart();
  }
  function mix(kind: 'mute'|'solo'|'reset', id='') {
    if (kind==='reset') { muted=[]; solo=[]; }
    if (kind==='solo') { solo=toggleId(solo,id); muted=muted.filter(v=>v!==id); }
    if (kind==='mute') { muted=toggleId(muted,id); solo=solo.filter(v=>v!==id); }
    restart();
  }
  function setSection(id: string) {
    if (id===sectionId) return;
    sectionId = id;
    restart();
  }
  function reviseSelection(_start: number, _end: number, partId: string) {
    if (!state.accepted || state.candidate) return;
    const bounds = sectionBounds(sections,sectionId,state.accepted.duration_q);
    from = writeQ(bounds.start_q); to = writeQ(bounds.end_q);
    selected = partId ? [partId] : state.accepted.parts.map(p=>p.id);
    navigate('Revise & export');
  }

  function restorePlayback(next: Transport) {
    candidate = next.candidate && !!state.candidate;
    loop = next.looping;
    const song = candidate ? state.candidate : state.accepted;
    if (!song) return;
    const form = (candidate ? state.plan : state.accepted_plan)?.sections || [];
    const full = Number(next.start_q.n)<=0 && writeQ(next.end_q)===writeQ(song.duration_q);
    sectionId = full ? '' : form.find(s => {
      const bounds = sectionBounds(form, s.id, song.duration_q);
      return writeQ(bounds.start_q)===writeQ(next.start_q) && writeQ(bounds.end_q)===writeQ(next.end_q);
    })?.id || '';
    muted = song.parts.filter(p=>!next.part_ids.includes(p.id)).map(p=>p.id);
    solo = [];
  }

  onMount(() => {
    if (!native) return;
    let closed = false, timer: ReturnType<typeof setTimeout>, polling = false;
    async function poll() {
      if (closed || polling) return;
      polling = true;
      if (!document.hidden && !job) {
        const id = request;
        try {
          const next: Transport = await command('status');
          if (!closed && request===id) {
            if (next.playing && !status?.playing) restorePlayback(next);
            status = next;
          }
        } catch (e) { if (!closed && request===id) showError(e); }
      }
      polling = false;
      if (!closed) timer=setTimeout(poll, document.hidden ? 1200 : status?.playing ? 100 : 750);
    }
    wakePoll = () => { clearTimeout(timer); void poll(); };
    run('Restoring workspace','snapshot');
    return () => { closed = true; clearTimeout(timer); };
  });
</script>

<svelte:head><title>SIGNATURE · Composition workspace</title><link rel="icon" href={icon}></svelte:head>

<div class="app" class:immersive={mode==='Immersive'}>
  <header>
    <div class="brand"><img src={icon} alt=""><h1>SIGNATURE</h1></div>
    <nav class="file-controls" aria-label="Project">
      <button disabled={busy} onclick={()=>switchProject='new_project'}>New project</button>
      <button disabled={busy || !native} onclick={()=>state.accepted || state.candidate ? switchProject='load' : replaceProject('load')}>Open</button>
      <button disabled={busy || !native || !!state.candidate} onclick={()=>run('Importing MIDI','import')}>Import MIDI</button>
      <button disabled={busy || !state.accepted} title="Save the accepted composition" onclick={()=>run('Saving project','save')}>Save project</button>
      <button disabled={busy || !state.can_undo || !!state.candidate} onclick={()=>run('Undo','undo')}>↶ Undo</button>
      <button disabled={busy || !state.can_redo || !!state.candidate} onclick={()=>run('Redo','redo')}>↷ Redo</button>
    </nav>
    <nav class="view-switch" aria-label="Workspace view">
      {#each ['Studio','Immersive','Focus'] as view}
        <button class:active={mode===view} aria-pressed={mode===view} onclick={()=>mode=view}>{view}</button>
      {/each}
    </nav>
  </header>
  {#if switchProject}
    <div class="banner" role="alert">
      <strong>{switchProject==='load'?'Open another project?':switchProject==='snapshot'?'Refresh from the engine?':'Start a new project?'}</strong>
      {switchProject==='snapshot'?'Draft inputs will be replaced by the current native snapshot.':'Unsaved changes, prompts and candidates will be discarded.'}
      <button disabled={busy} onclick={()=>switchProject=''}>Cancel</button>
      <button disabled={busy} onclick={()=>replaceProject(switchProject)}>{switchProject==='load'?'Continue to Open':switchProject==='snapshot'?'Refresh draft':'Discard and start new'}</button>
    </div>
  {/if}
  <main>
    {#key workspaceId}
      <Brief bind:prompts bind:plan={draft} {busy} candidate={!!state.candidate} locked={!!state.locks.length}
        generate={()=>run('Composing candidate','generate',prompts)}/>
    {/key}
    <section class="workspace" aria-label="Workspace">
      <nav class="pages" aria-label="Composition tools">
        {#each tabs as tab}
          <button disabled={(tab==='Arrangement' && !score) || (tab==='Revise & export' && !state.accepted)}
            aria-pressed={page===tab} class:current={page===tab} onclick={()=>navigate(tab)}>{tab}</button>
        {/each}
      </nav>
      {#if score}
        <div class="transport panel">
          {#if state.candidate}
            <div class="version-row">
              {#if state.accepted}
                <div class="view-switch" aria-label="Compare versions">
                  <button class:active={!candidate} disabled={busy} aria-pressed={!candidate} onclick={()=>showVersion(false)}>A · Accepted</button>
                  <button class:active={candidate} disabled={busy} aria-pressed={candidate} onclick={()=>showVersion(true)}>B · Candidate</button>
                </div>
              {:else}<span class="eyebrow">Candidate</span>{/if}
              <div>
                <button disabled={busy} onclick={()=>run('Discarding candidate','reject')}>Discard</button>
                <button class="primary" disabled={busy || !candidate} onclick={()=>run('Accepting candidate','accept',{base_revision:state.revision,digest:state.candidate_digest})}>Accept candidate</button>
              </div>
            </div>
          {/if}
          <div class="play-row">
            <button class="play" disabled={busy || (!playing && !audible.length)} onclick={()=>playing?run('Stopping playback','stop'):audition()}>{playing?'■ Stop':'▶ Audition'}</button>
            <button class="loop" aria-pressed={loop} disabled={busy} onclick={()=>{loop=!loop;restart();}}>↻ Loop</button>
            {#if sections.length}
              <select disabled={busy} aria-label="Audition range" value={sectionId} onchange={e=>setSection(e.currentTarget.value)}>
                <option value="">Full song</option>
                {#each sections as s,i}<option value={s.id}>{i+1} · {s.name}</option>{/each}
              </select>
            {/if}
            <span class="time">{formatTime(status?.seconds||0)}{#if playing} / {formatTime(status?.duration_seconds||0)}{/if}</span>
            <span class="mix-status">{audible.length}/{score.parts.length} parts</span>
            {#if muted.length || solo.length}<button class="link" disabled={busy} onclick={()=>mix('reset')}>Reset mix</button>{/if}
          </div>
          <div class="progress"><i style:width={playing && status?.duration_seconds ? Math.min(100,status.seconds/status.duration_seconds*100)+'%' : '0%'}></i></div>
        </div>
      {/if}
      <div class="content" bind:this={content}>
        {#if page==='Plan'}
          <Draft plan={draft} {prompts} focus={mode==='Focus'} openStudio={()=>navigate('Creative Studio')}/>
          <Library/>
        {/if}
        <div hidden={page!=='Creative Studio'}>
          {#key workspaceId}
            <Studio value={{...defaultStudio(), ...prompts.studio}} structure={prompts.structure} songKey={prompts.key} seed={prompts.seed}
              disabled={busy} onChange={value=>prompts={...prompts,studio:value}}/>
          {/key}
        </div>
        {#if score && page==='Arrangement'}
          <div class="metrics">
            <strong>{candidate?'Candidate':'Accepted · rev '+state.revision}</strong>
            <span>{plan?.key}</span>
            <span>{tempo?.bpm} BPM</span>
            {#if openingMeter}<span>{openingMeter.numerator}/{openingMeter.denominator} ({openingMeter.groups.join('+')})</span>{/if}
            {#if bars}<span>{bars} bars</span>{/if}
            <span>{noteCount.toLocaleString()} notes</span>
          </div>
          {#if state.accepted && state.candidate}
            <details class="difference panel">
              <summary>{changes.length ? 'Note changes in '+changes.length+' '+(changes.length===1?'part':'parts') : 'No pitch, velocity or note timing changes'} · Compare A and B</summary>
              <p class="muted">Note events matched by ID. Sound, effects, controllers and tempo can change independently.</p>
              {#each changes as row}
                <div><strong>{row.name} {row.partChange}</strong><span>{row.added} added · {row.changed} changed · {row.removed} removed</span></div>
              {/each}
            </details>
          {/if}
          {#if mode!=='Focus'}
            {#key score}
              <Explorer {score} {sections} {sectionId} {playhead} {busy} {solo} onSection={setSection}
                soloPart={id=>mix('solo',id)} canRevise={!state.candidate} onScope={reviseSelection}/>
            {/key}
          {/if}
          <Tracks {score} {muted} {solo} {audible} {busy} {playhead} {mix} locks={state.locks}/>
          {#if plan?.defaults}<details><summary>Interpreted plan &amp; limitations</summary><p>{plan.defaults}</p></details>{/if}
        {/if}
        {#if state.accepted}
          <div hidden={page!=='Revise & export'}>
            {#key workspaceId}
              <Develop accepted={state.accepted} plan={state.accepted_plan ?? state.plan} pending={!!state.candidate}
                locks={state.locks} {busy} {run} bind:selected bind:from bind:to/>
            {/key}
          </div>
        {/if}
      </div>
    </section>
  </main>
  <footer>
    <span class="engine">{native ? 'Local engine' : 'Interface preview'}</span>
    <span role="status" class:error={!!error}>{cancelling?'Cancelling…':job || error || notice || (state.candidate?'Review the candidate before accepting. Save and export always use the accepted song.':'Draft changes apply when you generate a candidate.')}</span>
    {#if cancellable.includes(action)}<button disabled={cancelling} onclick={cancel}>Cancel</button>{/if}
    {#if status?.audio_overloads}<span class="error">Audio overloads · {status.audio_overloads}</span>{/if}
    {#if native}<button disabled={busy} class="link" title="Reload the current native snapshot, replacing draft changes" onclick={()=>switchProject='snapshot'}>Refresh</button>{/if}
  </footer>
</div>
