// ---------- ebb and flood: moon and sun pull twice a day, strongest when both stand in line ----------
let tideNow = 0;
function pull(ms) {
  const p = place || { lat: 50, lon: 10 },
    r = Math.PI / 180,
    d = ms / 864e5 - 10957.5,
    st = (18.697374558 + 24.06570982441908 * d) * 15 + p.lon,
    ms1 = 218.316 + 13.176396 * d + 6.289 * Math.sin((134.963 + 13.064993 * d) * r),
    su = 280.459 + 0.98564736 * d;
  return Math.cos(2 * (st - ms1 - 28) * r) + 0.46 * Math.cos(2 * (st - su - 28) * r);
}
// flood is the level of the picture, ebb lies a little under four metres lower
const levelOf = v => Math.max(-3.7, Math.min(0.12, -1.8 + (1.75 * v) / 1.15));
let tKey = '';
function tideText(ms) {
  let a = pull(ms),
    up = pull(ms + 3e5) > a,
    t = ms,
    v = a;
  for (let i = 0; i < 90; i++) {
    const n = pull(t + 6e5);
    if (up ? n < v : n > v) break;
    v = n;
    t += 6e5;
  }
  const h = new Intl.DateTimeFormat('de-DE', { timeZone: zone(), hour: '2-digit', minute: '2-digit' }).format(
    new Date(Math.round(t / 6e5) * 6e5),
  );
  return [up ? 'Auflaufendes Wasser, Flut gegen ' + h : 'Ablaufendes Wasser, Ebbe gegen ' + h, a];
}
function tideStep(dt) {
  if (!SCENE.tide) return 0;
  const ms = moment(),
    live = $('tlive').checked,
    k = Math.floor(ms / 6e4) + [live, place?.lon, $('tset').value, zone()].join();
  if (k !== tKey) {
    tKey = k;
    const [t, a] = tideText(ms);
    if (live) $('tset').value = Math.round(((levelOf(a) + 3.7) / 3.82) * 100);
    $('cs').textContent = live ? t : 'Pegel eingestellt';
    $('tnote').textContent = live
      ? t + '. Berechnet aus Mond und Sonne, kein Tidenkalender.'
      : 'Von Hand eingestellt.';
  }
  const want = live ? levelOf(pull(ms)) : -3.7 + (3.82 * $('tset').value) / 100;
  tideNow += (want - tideNow) * Math.min(1, dt * (live && $('live').checked ? 0.8 : 2.2));
  return tideNow;
}
$('tset').addEventListener('input', () => {
  $('tlive').checked = false;
});
