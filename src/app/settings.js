// ---------- settings: every control of the panel is kept in the browser, but only where it differs from its default ----------
const CONTROLS = [
  ...['flow', 'tlive', 'tset', 'puffs', 'mist', 'live', 'tod', 'doy', 'wx', 'wlive', 'wspd', 'wdir'],
  ...['air', 'kind', 'rover', 'folk', 'lamp', 'red', 'qual', 'sharp', 'snd', 'vol', 'stop'],
];
const readControl = e => (e.type === 'checkbox' ? e.checked : e.value);
const writeControl = (e, v) => {
  if (e.type === 'checkbox') e.checked = !!v;
  else if (e.tagName !== 'SELECT' || [...e.options].some(o => o.value === String(v))) e.value = v;
};
const DEFAULTS = Object.fromEntries(CONTROLS.map(id => [id, readControl($(id))]));
function saveSettings() {
  const ui = {};
  for (const id of CONTROLS) {
    // while they follow the clock, these three move by themselves
    if ((id === 'tod' || id === 'doy') && $('live').checked) continue;
    if (id === 'tset' && $('tlive').checked) continue;
    if ((id === 'wspd' || id === 'wdir') && $('wlive').checked) continue;
    const v = readControl($(id));
    if (v !== DEFAULTS[id]) ui[id] = v;
  }
  LS.set({ ui });
  fitPanel();
}
{
  const o = LS.get();
  // earlier versions kept five of them one by one
  const ui = o.ui ?? Object.fromEntries(['puffs', 'sharp', 'vol', 'qual', 'air'].map(k => [k, o[k]]));
  for (const id of CONTROLS) if (ui[id] != null) writeControl($(id), ui[id]);
}
// on the document, so they run after the control's own handler
for (const n of ['input', 'change'])
  document.addEventListener(n, e => {
    if (CONTROLS.includes(e.target.id)) saveSettings();
  });

// lamps switched off by hand, per scene; the number of parts tells whether the scene is still the same
const lampsOff = id => LS.get().lamps?.[id] ?? { n: 0, off: [] };
function saveLamps(n) {
  LS.set({ lamps: { ...LS.get().lamps, [SCENE.id]: { n, off: S.off } } });
}

let allLampsOn = null;
function resetAll(withPositions) {
  const old = LS.get(),
    views = {};
  if (!withPositions)
    for (const [id, v] of Object.entries(old.views ?? {})) if (v.own?.length) views[id] = { own: v.own };
  LS.clear();
  LS.set({ scene: SCENE.id, views });
  for (const id of CONTROLS) writeControl($(id), DEFAULTS[id]);
  fitPanel();
  editPlace(false);
  $('air').onchange();
  $('snd').onchange?.();
  allLampsOn?.();
  if (old.place) {
    place = null;
    locate(true);
  }
  tKey = sunOf = '';
  clock();
  listPositions();
  $('qual').onchange();
}
$('reset').onclick = () => {
  $('resetAsk').hidden = false;
  $('reset').hidden = true;
  $('resetNote').textContent = '';
  $('resetOwn').checked = false;
  $('resetNo').focus();
  $('resetAsk').scrollIntoView({ block: 'nearest' });
};
const resetDone = text => {
  $('resetAsk').hidden = true;
  $('reset').hidden = false;
  $('resetNote').textContent = text;
  $('reset').focus();
};
$('resetNo').onclick = () => resetDone('');
$('resetYes').onclick = () => {
  resetAll($('resetOwn').checked);
  resetDone('Alles steht wieder auf Standard.');
};
