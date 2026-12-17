<script lang="ts">
  import { onMount } from 'svelte';
  import * as THREE from 'three';
  import { OrbitControls } from 'three/addons/controls/OrbitControls.js';
  import { displayQ, type Score } from './bridge';
  export let score: Score | undefined;
  export let playhead: number | undefined = undefined;
  export let start = 0, end = 0;
  export let onUnavailable: () => void;
  let updateCursor: (position: number | undefined) => void = () => {};
  $: updateCursor(playhead);
  let canvas: HTMLCanvasElement;
  let failure = '';
  let resetView = () => {};
  let rotateView = (direction:number) => {};
  let zoomView = (amount:number) => {};
  onMount(() => {
    let renderer: THREE.WebGLRenderer | undefined;
    let observer: ResizeObserver | undefined;
    const scene = new THREE.Scene();
    try {
      renderer = new THREE.WebGLRenderer({ canvas, antialias: true, alpha: true });
      renderer.setPixelRatio(Math.min(window.devicePixelRatio, 1.5));
      const camera = new THREE.PerspectiveCamera(42, 1, .1, 100);
      camera.position.set(0, 3.5, 9); camera.lookAt(0, 0, 0);
      const controls = new OrbitControls(camera, canvas);
      controls.enableDamping = false; controls.enablePan = true; controls.minDistance = 3; controls.maxDistance = 24;
      controls.saveState();
      resetView = () => { controls.reset(); draw(); };
      rotateView = direction => { const offset=camera.position.clone().sub(controls.target); offset.applyAxisAngle(new THREE.Vector3(0,1,0),direction*.2); camera.position.copy(controls.target).add(offset); controls.update(); draw(); };
      zoomView = amount => { const offset=camera.position.clone().sub(controls.target); offset.setLength(Math.max(3,Math.min(24,offset.length()*amount))); camera.position.copy(controls.target).add(offset); controls.update(); draw(); };
      const grid = new THREE.GridHelper(12, 24, 0x365762, 0x20313a); grid.position.y=-2; scene.add(grid);
      const parts = score?.parts.slice(0,32) || [];
      const widthQ = Math.max(.000001, end - start);
      const xAt = (q: number) => (Math.max(0, (q - start) / widthQ) - .5) * 10;
      for (let p = 0; p < Math.min(parts.length, 32); p++) {
        const points = parts[p].notes.slice(0, 1000).map(n => new THREE.Vector3(xAt(displayQ(n.at_q)), (n.midi_note - 60) / 24, (p - (parts.length - 1) / 2) * .18));
        const geometry = new THREE.BufferGeometry().setFromPoints(points);
        const material = new THREE.PointsMaterial({ color: new THREE.Color().setHSL(.45 + p * .047, .65, .65), size: .12 });
        scene.add(new THREE.Points(geometry, material));
        scene.add(new THREE.Line(geometry.clone(), new THREE.LineBasicMaterial({color:material.color,transparent:true,opacity:.18})));
      }
      const meter = score?.meter_events.filter(event => displayQ(event.at_q) <= start).at(-1)?.meter;
      if (meter) {
        const ring = new THREE.Mesh(new THREE.TorusGeometry(2.5, .007, 8, 96), new THREE.MeshBasicMaterial({ color: 0x527b75 }));
        ring.rotation.x = Math.PI / 2; scene.add(ring);
        const boundaries = new Set<number>(); let offset = 0; for (const group of meter.groups) { boundaries.add(offset); offset += group; }
        const ticks: THREE.Vector3[] = [];
        for (let i = 0; i < Math.min(meter.numerator, 255); i++) { const angle = i / meter.numerator * Math.PI * 2; const radius = boundaries.has(i) ? 2.85 : 2.65; ticks.push(new THREE.Vector3(Math.cos(angle) * 2.5, 0, Math.sin(angle) * 2.5), new THREE.Vector3(Math.cos(angle) * radius, 0, Math.sin(angle) * radius)); }
        scene.add(new THREE.LineSegments(new THREE.BufferGeometry().setFromPoints(ticks), new THREE.LineBasicMaterial({ color: 0xb1d5b8 })));
      }
      const cursor = new THREE.Line(new THREE.BufferGeometry().setFromPoints([
        new THREE.Vector3(0,-2,0), new THREE.Vector3(0,2.8,0)
      ]), new THREE.LineBasicMaterial({color:0xffdfa1}));
      cursor.visible = false;
      scene.add(cursor);
      const draw = () => {
        if (!renderer || document.hidden || failure) return;
        const { width, height } = canvas.getBoundingClientRect();
        if (!width || !height) return;
        const scale = renderer.getPixelRatio();
        if (canvas.width !== Math.floor(width*scale) || canvas.height !== Math.floor(height*scale)) {
          renderer.setSize(width, height, false);
        }
        camera.aspect = width / height;
        camera.updateProjectionMatrix();
        renderer.render(scene, camera);
      };
      updateCursor = position => {
        cursor.visible = position !== undefined && position >= start && position <= end;
        if (position !== undefined) cursor.position.x = xAt(position);
        draw();
      };
      controls.addEventListener('change', draw);
      observer = new ResizeObserver(draw); observer.observe(canvas); document.addEventListener('visibilitychange', draw);
      const lost = (e: Event) => { e.preventDefault(); failure = 'Graphics context lost. All composition controls remain available.'; };
      canvas.addEventListener('webglcontextlost', lost);
      const restored = () => { failure = ''; draw(); }; canvas.addEventListener('webglcontextrestored', restored);
      return () => { controls.dispose(); observer?.disconnect(); document.removeEventListener('visibilitychange', draw); canvas.removeEventListener('webglcontextlost', lost); canvas.removeEventListener('webglcontextrestored', restored); scene.traverse(o => { if (o instanceof THREE.Mesh || o instanceof THREE.Points || o instanceof THREE.Line) { o.geometry.dispose(); if (Array.isArray(o.material)) o.material.forEach(m => m.dispose()); else o.material.dispose(); } }); renderer?.dispose(); };
    } catch { renderer?.dispose(); onUnavailable(); }
  });
</script>
<div class="scene">
  <canvas bind:this={canvas} aria-label="Interactive note constellation. Drag to orbit, scroll to zoom, right-drag to pan. Horizontal position is time, height is pitch, depth is part. Traces connect successive notes. Long marks on the ring indicate meter groups."></canvas>
  <div class="scene-tools">
    <button onclick={()=>rotateView(-1)} aria-label="Rotate constellation left">↶</button>
    <button onclick={()=>rotateView(1)} aria-label="Rotate constellation right">↷</button>
    <button onclick={()=>zoomView(.8)} aria-label="Zoom constellation in">+</button>
    <button onclick={()=>zoomView(1.25)} aria-label="Zoom constellation out">−</button>
    <button onclick={()=>resetView()}>Reset view</button>
  </div>
  <span class="scene-label">Drag to orbit · Scroll to zoom<br>Time / pitch / part · Up to 32 parts and 1,000 notes each</span>
  {#if failure}<p role="status">{failure}</p>{/if}
</div>
