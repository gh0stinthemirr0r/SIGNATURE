<script lang="ts">
  import styles from '../../docs/catalogs/genre-style-candidates.json';
  import instruments from '../../docs/catalogs/instrument-candidates.json';
  import theory from '../../docs/catalogs/theory-capability-candidates.json';
  let query = '', category = 'styles';
  $: catalog = category === 'styles' ? styles : category === 'instruments' ? instruments : theory;
  $: results = catalog.filter(item => `${item.name} ${item.navigation_group}`.toLowerCase().includes(query.toLowerCase()));
</script>
<details class="panel library"><summary>Capability library · research backlog</summary><p>These {styles.length + instruments.length + theory.length} catalog entries are unresearched candidates. They are searchable reference labels, not installed generation profiles. The local engine supports only the electronic profiles listed in the prompt guide.</p><div class="control-row"><label>Search<input bind:value={query} placeholder="Find a style, instrument or theory concept"></label><label>Catalog<select bind:value={category}><option value="styles">Styles · {styles.length}</option><option value="instruments">Instruments · {instruments.length}</option><option value="theory">Theory · {theory.length}</option></select></label></div><p>{results.length} matches · showing up to 50</p><ul>{#each results.slice(0, 50) as item}<li><div><strong>{item.name}</strong><small>{item.navigation_group}</small></div><span>UNRESEARCHED · GENERATION DISABLED</span></li>{/each}</ul></details>
<style>.library{padding:18px 22px;margin-top:20px}.library p{max-width:760px}.library ul{padding:0;max-height:350px;overflow:auto;list-style:none}.library li{display:flex;justify-content:space-between;gap:12px;padding:12px 0;border-top:1px solid #334236}.library strong{font-weight:500;font-size:12px}.library small{display:block;font-size:10px;margin-top:4px}.library li>span{font-size:8px;color:#abc1a5}.control-row label:first-child{flex:2}</style>
