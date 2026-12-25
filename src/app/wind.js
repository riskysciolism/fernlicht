// ---------- wind: strength and direction of the place, or set by hand; everything that drifts in the scenes asks here ----------
const wind = {
  // now, with gusts, in metres a second along x and z of the scene
  x: 1.5,
  z: 0.8,
  // the way the air has gone since the page was opened
  sx: 0,
  sz: 0,
  v: 3,
  gust: 5,
  // where it comes from, as a vector on the compass: north, east
  n: -0.34,
  e: -0.94,
  t: Math.random() * 1000,
};
// v and gusts in m/s, from in degrees clockwise from north
function windWant() {
  if (!$('wlive').checked) {
    const v = +$('wspd').value / 3.6;
    return { v, from: +$('wdir').value, gust: v * 1.45 + 0.4 };
  }
  return met?.wind ?? { v: 3, from: 250, gust: 5 };
}
const kmh = v => Math.round(v * 3.6);
const windFrom = a => WIND[(Math.round((a - 180) / 45) + 16) % 8];
let windShown = '';
function windStep(dt, still) {
  const w = windWant(),
    live = $('wlive').checked,
    k = 1 - Math.exp(-dt * (live ? 0.6 : 2.5)),
    a = (w.from * Math.PI) / 180;
  wind.v += (w.v - wind.v) * k;
  wind.gust += (Math.max(w.gust, w.v) - wind.gust) * k;
  wind.n += (Math.cos(a) - wind.n) * k;
  wind.e += (Math.sin(a) - wind.e) * k;
  if (!still) wind.t += dt;
  // gusts come and go over ten to thirty seconds, the direction wavers with them
  const t = wind.t,
    g =
      Math.max(
        0,
        0.5 + 0.32 * Math.sin(t * 0.31) + 0.24 * Math.sin(t * 0.83 + 1.7) + 0.14 * Math.sin(t * 2.1 + 0.4),
      ) ** 2,
    v = Math.min(28, wind.v * (0.82 + 0.18 * Math.min(1, g)) + (wind.gust - wind.v) * Math.min(1, g)),
    from = Math.atan2(wind.e, wind.n) + 0.13 * Math.sin(t * 0.19) + 0.07 * Math.sin(t * 0.57 + 2),
    // compass to view angle of the scene; it blows to the other side
    y = (SOUTH * Math.PI) / 180 + from,
    mean = (SOUTH * Math.PI) / 180 + Math.atan2(wind.e, wind.n);
  wind.x = Math.sin(y) * v;
  wind.z = Math.cos(y) * v;
  env.wx = Math.sin(mean) * wind.v;
  env.wz = Math.cos(mean) * wind.v;
  if (!still) {
    wind.sx += wind.x * dt;
    wind.sz += wind.z * dt;
  }
  if (live && met?.wind) {
    // the sliders start from what it was outside
    $('wspd').value = kmh(w.v);
    $('wdir').value = Math.round(w.from / 5) * 5;
  }
  const s =
    live && !met?.wind
      ? ''
      : w.v < 0.3
        ? 'Windstill'
        : `${kmh(w.v)} km/h aus ${windFrom(w.from)}` +
          (live && w.gust > w.v + 2 ? `, Böen ${kmh(w.gust)}` : '');
  if (s !== windShown) {
    windShown = s;
    $('windT').textContent = s;
    $('windT').hidden = !s;
  }
}
