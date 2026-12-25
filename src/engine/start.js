LITE = wantsLite();
// everything this scene hooks into the page is undone by quit()
const leash = new AbortController(),
  ticks = [],
  G0 = globalThis;
let dead = false;
const addEventListener = (t, f, o) => G0.addEventListener(t, f, { ...(o || {}), signal: leash.signal }),
  setInterval = (f, t) => {
    const i = G0.setInterval(f, t);
    ticks.push(i);
    return i;
  };
const {
  COMMON,
  HQ,
  VS_P,
  FS_P,
  VS_W,
  FS_W,
  VS_S,
  FS_S,
  VS_V,
  FS_V,
  FS_L,
  VS_J,
  FS_J,
  VS_E,
  FS_E,
  VS_R,
  FS_R,
  VS_Q,
  FS_F,
  FS_K,
  FS_A,
  FS_C,
  FS_X,
  FS_D,
  FS_U,
  FS_T,
  VS_G,
  FS_G,
  VS_B,
  FS_B,
  VS_Y,
  FS_Y,
  VS_H,
  FS_H,
  VS_M,
  FS_M,
  VS_O,
  FS_O,
  FS_RK,
  VS_BI,
  FS_BI,
  VS_N,
  FS_N,
  VS_I,
  FS_I,
  VS_PIC,
  FS_PIC,
  VS_PANE,
  FS_PANE,
} = shaders();
quit = () => {
  dead = true;
  leash.abort();
  ticks.forEach(clearInterval);
  if (glass.on) {
    glass.on = false;
    document.body.classList.remove('glass');
  }
  hx.clearRect(0, 0, hud.width, hud.height);
  try {
    au?.x.close();
  } catch {}
  au = null;
  redo = null;
  gl.getExtension('WEBGL_lose_context')?.loseContext();
};
const gl = cv.getContext('webgl2', { antialias: false, alpha: false, powerPreference: 'high-performance' });
if (!gl) return fail('Dieser Browser zeigt keine 3D-Inhalte (WebGL 2 fehlt). Du siehst das Standbild.');
const hdr = gl.getExtension('EXT_color_buffer_float') || gl.getExtension('EXT_color_buffer_half_float');
gl.getExtension('OES_texture_float_linear');
if (!hdr) return fail('Die Grafikkarte unterstützt die nötige Farbtiefe nicht. Du siehst das Standbild.');
await new Promise(r => setTimeout(r, 30));
let png, js, pan;
try {
  [png, js, pan] = await Promise.all([
    get(`scenes/${SCENE.id}/light.png`, 'image/png'),
    get(`scenes/${SCENE.id}/scene.json`, 'application/json'),
    get('assets/panels.png', 'image/png'),
  ]);
} catch (e) {
  console.error(e);
  return fail('Die Daten der Szene konnten nicht geladen werden. Lade die Seite neu.');
}
const sceneData = JSON.parse(await js.text()),
  prims = sceneData.p,
  solidData = sceneData.s;
