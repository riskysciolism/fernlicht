const $ = i => document.getElementById(i);
let cv = $('c');
{
  let id = location.hash.match(/szene=(\w+)/)?.[1];
  try {
    id ??= JSON.parse(localStorage.getItem('kaskade'))?.scene;
  } catch {}
  if (SCENES[id]) SCENE = SCENES[id];
}
const fail = t => {
  $('msg').textContent = t;
  $('bar').hidden = true;
  $('pan').hidden = $('deep').hidden = $('top').hidden = $('pad').hidden = true;
};
const calm = matchMedia('(prefers-reduced-motion:reduce)').matches;
const HINT = matchMedia('(pointer:coarse)').matches
  ? 'Wischen zum Umsehen. Lampe oder Fenster antippen schaltet sie samt Lichtschein aus und ein. Lange drücken öffnet das Fernglas.'
  : 'Ziehen zum Umsehen, WASD zum Fliegen, Q und E für ab und auf, Umschalt für schneller. Klick auf eine Lampe oder ein Fenster schaltet sie samt Lichtschein aus und ein. F startet ein Raumschiff, ein Rechtsklick öffnet das Fernglas. H blendet die Bedienung aus.';
$('hint').textContent = HINT;
// look-at helper: yaw 0 looks along +z
let VIEWS = SCENE.views;
// walk: terrace, stairs, footbridge, house, passage, tunnel
let WALK = SCENE.walk;
const S = { cam: { ...Object.values(VIEWS)[0] }, off: [] },
  vel = [0, 0, 0],
  keys = {};
let walk = null,
  fly = null,
  tgtY = null,
  lastIn = 0;
const val = i => ($(i).type === 'checkbox' ? $(i).checked : +$(i).value),
  IDS = ['flow', 'mist', 'lamp', 'red', 'stop'];
if (calm) $('stop').checked = true;
const cur = { flow: 0.85, mist: 1, lamp: 1, flood: 1, red: 0 };

// reads a data file: from the page itself in the single-file build, otherwise over the network
async function get(path, type) {
  const own = $(path);
  if (!own) {
    const r = await fetch(path);
    if (!r.ok) throw Error(path + ': ' + r.status);
    return r.blob();
  }
  const b = atob(own.textContent.trim()),
    n = b.length,
    a = new Uint8Array(n);
  for (let i = 0; i < n; i++) a[i] = b.charCodeAt(i);
  return new Blob([a], { type });
}

// handed over by the running scene
let redo = null,
  quit = null,
  goTo = null,
  tour = null;
