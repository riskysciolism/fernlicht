// ----- the radio telescope: it follows real sources across the real sky of the chosen place
const SKYLIST = [
  // name, what it is, right ascension in hours, declination in degrees, strength, seconds between two pulses
  ['Cassiopeia A', 'Überrest einer Supernova', 23.391, 58.815, 1],
  ['Cygnus A', 'Radiogalaxie', 19.991, 40.734, 0.92],
  ['Taurus A', 'Krebsnebel', 5.5755, 22.015, 0.86],
  ['Virgo A', 'Galaxie M 87', 12.514, 12.391, 0.72],
  ['Orion A', 'Orionnebel', 5.588, -5.39, 0.66],
  ['Sagittarius A*', 'Mitte der Milchstraße', 17.761, -29.008, 0.7],
  ['M 31', 'Andromedagalaxie', 0.7123, 41.269, 0.34],
  ['M 82', 'Zigarrengalaxie', 9.928, 69.68, 0.38],
  ['3C 273', 'Quasar', 12.485, 2.052, 0.52],
  ['PSR B0329+54', 'Pulsar', 3.5497, 54.579, 0.3, 0.7145],
  ['PSR B1919+21', 'Pulsar', 19.3623, 21.884, 0.24, 1.3373],
  ['PSR B0531+21', 'Pulsar im Krebsnebel', 5.5755, 22.015, 0.42, 0.0334],
];
// height above the horizon and bearing from south (west positive), both in degrees
function starPos(ms, ra, dec) {
  const p = place || { lat: 50, lon: 10 },
    r = Math.PI / 180,
    d = ms / 864e5 - 10957.5,
    h = ((18.697374558 + 24.06570982441908 * d) * 15 + p.lon) * r - ra * 15 * r,
    a = p.lat * r,
    e = dec * r;
  return {
    alt: Math.asin(Math.sin(a) * Math.sin(e) + Math.cos(a) * Math.cos(e) * Math.cos(h)) / r,
    az: Math.atan2(Math.sin(h), Math.cos(h) * Math.sin(a) - Math.tan(e) * Math.cos(a)) / r,
  };
}
const scope = (() => {
  const C = SCENE.dish;
  if (!C || !sceneData.dish) return null;
  return {
    C,
    az: 0,
    el: 40,
    va: 0,
    ve: 0,
    k: -1,
    until: 0,
    on: 0,
    moving: false,
    turn: null,
    tip: null,
    body: meshes.place(sceneData.dish.map(k => [k])),
  };
})();
const turnBy = (a, b) => ((((b - a + 180) % 360) + 360) % 360) - 180;
function nextSource(ms) {
  const up = SKYLIST.map((s, i) => ({ i, ...starPos(ms, s[2], s[3]) })).filter(
    q => q.i !== scope.k && q.alt > scope.C.low + 3 && q.alt < 82,
  );
  scope.k = up.length ? up[(Math.random() * up.length) | 0].i : -1;
  scope.until = time + 500 + Math.random() * 700;
}
function scopeStep(dt) {
  if (!scope) return;
  const ms = moment();
  let s = scope.k >= 0 ? SKYLIST[scope.k] : null,
    q = s && starPos(ms, s[2], s[3]);
  if (!s || q.alt < scope.C.low || time > scope.until) {
    const first = scope.until === 0;
    nextSource(ms);
    s = SKYLIST[scope.k];
    q = s && starPos(ms, s[2], s[3]);
    if (first && q) ((scope.az = q.az), (scope.el = q.alt));
  }
  const to = q ? [q.az, q.alt] : [scope.az, 50],
    // quick at a distance, soft at the end; it takes its time to start as well
    go = (d, v) => {
      const want = Math.sign(d) * Math.min(scope.C.slew, Math.sqrt(Math.abs(d) * 0.5), Math.abs(d) * 1.2);
      return v + Math.max(-0.35 * dt, Math.min(0.35 * dt, want - v));
    },
    da = turnBy(scope.az, to[0]),
    de = to[1] - scope.el;
  if (!val('stop')) {
    scope.va = go(da, scope.va);
    scope.ve = go(de, scope.ve);
    scope.az += scope.va * dt;
    scope.el += scope.ve * dt;
  }
  scope.off = Math.hypot(da * Math.cos(scope.el * RAD), de);
  scope.moving = Math.hypot(scope.va, scope.ve) > 0.05;
  scope.on = E(scope.on, s && scope.off < 0.4 ? 1 : 0, 1 - Math.exp(-dt * 0.5));
  // matrices: the head turns on the foot, the bowl tips in the head
  const y = (SOUTH + scope.az) * RAD,
    e = scope.el * RAD,
    { at, base, axle, k } = scope.C,
    X = [Math.cos(y), 0, -Math.sin(y)],
    F = [Math.sin(y), 0, Math.cos(y)],
    Z = [F[0] * Math.cos(e), Math.sin(e), F[2] * Math.cos(e)],
    U = [-F[0] * Math.sin(e), Math.cos(e), -F[2] * Math.sin(e)],
    m = (x, u, z, o) => [...x.map(v => v * k), 0, ...u.map(v => v * k), 0, ...z.map(v => v * k), 0, ...o, 1];
  scope.turn = m(X, [0, 1, 0], F, [at[0], at[1] + base, at[2]]);
  scope.tip = m(X, U, Z, [at[0], at[1] + base + axle, at[2]]);
}
function drawScope(U) {
  if (!scope?.turn) return;
  gl.bindVertexArray(scope.body.a);
  gl.vertexAttrib4f(4, 0, 8, 0, 1);
  gl.uniform1f(U.car, 1);
  scope.body.list.forEach((q, i) => {
    gl.uniformMatrix4fv(U.Mm, false, i ? scope.tip : scope.turn);
    gl.drawArrays(gl.TRIANGLES, q.first, q.n);
  });
  gl.uniform1f(U.car, 0);
}
