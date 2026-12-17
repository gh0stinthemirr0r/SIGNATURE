<script lang="ts">
  import Explorer from '../ui/src/Explorer.svelte';
  import score from './explorer-score.json';
  const q=(n:number)=>({n:String(n),d:'1'});
  const sections=[{id:'intro',name:'Intro',at_q:q(0),duration_q:q(16),bars:Array(4).fill({})},{id:'chorus',name:'Chorus',at_q:q(16),duration_q:q(32),bars:Array(8).fill({})}];
  let scope='No revision selection';
</script>
<div style="max-width:1200px;margin:25px auto;padding:20px"><p>Development fixture · 12 bars · 6 parts · no project changes</p><Explorer {score} {sections} onScope={(start,end,id)=>scope=`Revision selection: ${start} to ${end}; ${id || 'entire ensemble'}`}/><p role="status">{scope}</p></div>
