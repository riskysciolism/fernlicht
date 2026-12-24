// ----- the light in the third tower: on clear nights it comes out onto the rails, crosses to the second tower, then to the first
const wisp = { p: [0, -999, 0], k: 0, at: -1 },
  railAt = d => {
    const r = SCENE.rail;
    for (let i = 1; i < r.length; i++) {
      const a = r[r.length - i],
        b = r[r.length - i - 1],
        l = Math.hypot(b[0] - a[0], b[2] - a[2]);
      if (d <= l || i === r.length - 1) return a.map((v, j) => v + (b[j] - v) * Math.min(1, d / l));
      d -= l;
    }
  };
// clouds ride on the wind of the place; its changes bend their course but never make them jump
const drift = { x: 0, y: 0, z: 0, th: 0.62, k: 0 };
function cloudStep(dt) {
  const C = SCENE.clouds;
  if (!C) return;
  const W = sky(),
    n = val('puffs') / 100,
    v = Math.hypot(env.wx, env.wz) || 1,
    sp = Math.max(C.calm, v * C.wind) / v;
  if (!val('stop')) {
    drift.x += env.wx * sp * dt;
    drift.z += env.wz * sp * dt;
    drift.y += C.calm * 0.05 * dt;
  }
  const want = C.th - 0.1 * (env.cloud - 0.5) - 0.05 * Math.max(0, W.mist - 1) - 0.1 * (n - 0.6);
  drift.th += (want - drift.th) * Math.min(1, dt * 1.5);
  drift.k +=
    ((n < 0.01
      ? 0
      : C.density * (0.45 + 0.9 * n) * (0.55 + 0.45 * env.cloud) * Math.min(1.5, 0.7 + 0.3 * W.mist)) -
      drift.k) *
    Math.min(1, dt * 1.5);
}
let heard = 0,
  nextStep = 0;
function loreStep(dt) {
  if (!SCENE.rail) {
    wisp.k = 0;
    return;
  }
  const night = env.alt < -7 && env.cloud < 0.62 && !val('stop'),
    t = wisp.force ?? (Date.now() / 1000) % 1560,
    on = night && t < 620;
  wisp.k += ((on ? 1 : 0) * 26 - wisp.k) * Math.min(1, dt * 0.6);
  if (t < 620) wisp.p = railAt(t * 1.6);
  wisp.on = on;
  if (!au || !$('snd').checked) return;
  const c = S.cam,
    T = au.x.currentTime,
    home = inside(c),
    near = Math.hypot(c.x - 41, c.z - 133) < 60;
  // steel rings on steel near the top of the shaft, then steps come down
  if (night && t > 640 && t < 645 && heard !== 1 && near) {
    heard = 1;
    clang(T + 0.3, 0.1);
    clang(T + 2.1, 0.07);
    for (let i = 0; i < 34; i++) foot(T + 9 + i * 0.62 + ((i / 8) | 0) * 1.3, 0.012 + 0.0016 * i);
  }
  if (t < 600 && heard === 1) heard = 0;
  // otherwise now and then: steps from below that stop at the landing, and pipes ticking as they cool
  if (home && T > nextStep) {
    if (nextStep && night && (t < 560 || t > 760)) {
      const n = (12 + Math.random() * 10) | 0;
      for (let i = 0; i < n; i++) foot(T + i * 0.66, 0.006 + 0.022 * (i / n) ** 2);
    }
    nextStep = T + 110 + Math.random() * 170;
  }
  if (home && Math.random() < dt * 0.1) tick(T);
}
const blip = (t, f, d, v, q = 6, type = 'bandpass') => {
  const x = au.x,
    s = x.createBufferSource(),
    b = x.createBiquadFilter(),
    g = x.createGain();
  s.buffer = au.pink;
  b.type = type;
  b.frequency.value = f;
  b.Q.value = q;
  g.gain.setValueAtTime(0, t);
  g.gain.linearRampToValueAtTime(v, t + 0.008);
  g.gain.exponentialRampToValueAtTime(1e-4, t + d);
  s.connect(b).connect(g).connect(au.master);
  s.start(t, Math.random() * 9);
  s.stop(t + d + 0.05);
};
const foot = (t, v) => {
    blip(t, 150, 0.2, v * 9, 1.2);
    blip(t + 0.012, 720 + Math.random() * 90, 0.34, v * 2.2, 14);
  },
  tick = t => blip(t, 1500 + Math.random() * 500, 0.05, 0.05, 9),
  clang = (t, v) => {
    const x = au.x;
    for (const [f, a, d] of [
      [311, 1, 4.5],
      [523, 0.5, 3.2],
      [847, 0.28, 2.2],
    ]) {
      const o = x.createOscillator(),
        g = x.createGain();
      o.frequency.value = f;
      g.gain.setValueAtTime(0, t);
      g.gain.linearRampToValueAtTime(v * a * 0.5, t + 0.012);
      g.gain.exponentialRampToValueAtTime(1e-4, t + d);
      o.connect(g).connect(au.master);
      o.start(t);
      o.stop(t + d + 0.1);
    }
  };
// lamps outside get a small halo, so they read from afar
const halos = SCENE.ground
  ? prims.filter(
      p => (p[1] === 3 || p[1] === 7) && !SCENE.inside({ x: p[2], y: p[3], z: p[4] }) && p[9] + p[11] > 5,
    )
  : [];
function haloAdd(e, add) {
  const day = Math.min(1, cur.flood);
  for (const p of halos) {
    if (p.lit === false || cur.lamp < 0.05) continue;
    const bx = p[0] === 2,
      q = bx ? [p[2], p[3], p[4]] : [(p[2] + p[5]) / 2, (p[3] + p[6]) / 2, (p[4] + p[7]) / 2],
      d = q.map((v, i) => e[i] - v),
      l = Math.hypot(...d);
    if (l < 6) continue;
    const m = Math.max(p[9], p[10], p[11]),
      k = Math.min(1, m / 26) * cur.lamp;
    add(
      q.map((v, i) => v + (d[i] / l) * 1.3),
      -(1.0 + l * 0.0075) * (1 - 0.3 * day),
      [p[9] / m, (p[10] / m) * 0.9, (p[11] / m) * 0.8],
      k * (1.5 - 0.8 * day),
    );
  }
  if (car.on && cur.lamp > 0.05) {
    // headlamps glare at those who stand in front, the beacons turn
    for (const x of [-1.22, 1.22]) {
      const q = car.at([x, 2.3, 5.62]),
        d = q.map((v, i) => e[i] - v),
        l = Math.hypot(...d),
        f = Math.max(0, dot(d, car.Z) / l);
      if (l > 6 && f > 0.05)
        add(
          q.map((v, i) => v + (d[i] / l) * 0.5),
          -(0.8 + l * 0.007) * (1 - 0.3 * day),
          [1, 0.9, 0.78],
          cur.lamp * f ** 1.5 * (1.0 - 0.45 * day),
        );
    }
    for (const x of [-0.8, 0.8]) {
      const q = car.at([x, 4.66, 1.34]),
        l = Math.hypot(...q.map((v, i) => e[i] - v)),
        k = 0.5 + 0.5 * Math.sin(time * 2.4 + x * 2);
      if (l > 6) add(q, 0.5 + l * 0.006, [1, 0.36, 0.06], cur.lamp * (0.12 + 0.3 * k * k) * (1 - 0.4 * day));
    }
  }
  // a torch dazzles only when it points this way
  if (crew)
    for (let i = 0; i < crew.beams.length / 4; i++) {
      const q = crew.beams.slice(i * 4, i * 4 + 3),
        d = q.map((v, j) => e[j] - v),
        l = Math.hypot(...d),
        f = Math.max(0, dot(d, crew.rays.slice(i * 3, i * 3 + 3)) / l);
      if (l > 3)
        add(
          q.map((v, j) => v + (d[j] / l) * 0.3),
          0.22 + l * 0.0045,
          [1, 0.92, 0.78],
          0.1 + 0.75 * f ** 3,
        );
    }
  if (crew) {
    const [x, y, z, k] = crew.arc;
    if (k > 0.1) {
      const d = V3.sub(e, [x, y, z]),
        l = Math.hypot(...d);
      add(
        V3.add([x, y, z], d, 0.12 / l),
        -(0.35 + l * 0.006) * (1 - 0.35 * day),
        [0.66, 0.84, 1],
        (k / 9) * 1.5,
      );
      add(V3.add([x, y, z], d, 0.1 / l), 0.05 + l * 0.0012, [1, 1, 1], (k / 9) * 2.2);
    }
    for (const q of crew.sparks) {
      const f = 1 - q.t / q.T;
      add(
        q.p,
        0.014 + 0.0009 * Math.hypot(...V3.sub(e, q.p)),
        [1, 0.35 + 0.45 * f, 0.08 + 0.3 * f * f],
        0.9 * f,
      );
    }
  }
  if (wisp.k > 0.3) {
    const l = Math.hypot(...wisp.p.map((v, i) => e[i] - v));
    add(
      wisp.p.map((v, i) => v + ((e[i] - v) / l) * 4.5),
      1.4 + l * 0.02,
      [1, 0.62, 0.28],
      wisp.k * 0.09,
    );
  }
}
// falls: [x, half width, lip y, lip z], [vx, vz, thickness, opacity], layers, drops
function airSound() {
  if (!au) return;
  const n = aloft.reduce((m, q) => Math.min(m, q.s.far), 99),
    t = au.x.currentTime;
  au.pass.gain.setTargetAtTime(
    val('stop') ? 0 : Math.min(0.5, 1.1 / (n + 1)) * (SCENE.inside(S.cam) ? 0.3 : 1) * (n < 14 ? 1 : 0),
    t,
    1.5,
  );
  au.passF.frequency.setTargetAtTime(160 + 500 / (n + 1), t, 1.5);
}
setInterval(airSound, 150);
const inside = SCENE.inside;
