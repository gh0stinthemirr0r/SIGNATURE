import { defineConfig } from 'vite';
import { svelte } from '@sveltejs/vite-plugin-svelte';
export default defineConfig({
  plugins: [svelte()], base: './',
  build: { cssCodeSplit: false, rolldownOptions: { output: { entryFileNames: 'app.js', codeSplitting: false, assetFileNames: 'app.[ext]' } } }
});
