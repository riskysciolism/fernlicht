// filled in by build.mjs
const STAMP = '';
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
const KEYS = matchMedia('(pointer:coarse)').matches
  ? [
      ['Wischen', 'umsehen'],
      ['Zwei Finger', 'vor und zurück'],
      ['Antippen', 'Lampe oder Fenster schalten'],
      ['Lang drücken', 'Fernglas'],
    ]
  : [
      ['Ziehen', 'umsehen'],
      ['W A S D', 'fliegen'],
      ['Q E', 'ab und auf'],
      ['Umschalt', 'schneller'],
      ['Klick', 'Lampe oder Fenster schalten'],
      ['Rechtsklick', 'Fernglas'],
      ['F', 'Raumschiff starten'],
      ['H', 'Bedienung ausblenden'],
    ];
for (const [k, t] of KEYS) {
  const a = document.createElement('dt'),
    b = document.createElement('dd');
  a.textContent = k;
  b.textContent = t;
  $('hint').append(a, b);
}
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
    const r = await fetch(path + STAMP);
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
