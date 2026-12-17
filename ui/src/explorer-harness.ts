// Development-only test entry. Not included in the production build.
import { mount } from 'svelte';
import Harness from '../../tests/ExplorerHarness.svelte';
import './style.css';
import './cerebral.css';
mount(Harness,{target:document.getElementById('app')!});
