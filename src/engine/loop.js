// ----- loop
const E = (a, b, k) => a + (b - a) * k,
  sm = t => t * t * t * (t * (t * 6 - 15) + 10);
const thunder = () => {
  if (!au || !$('snd').checked) return;
  const x = au.x,
    t = x.currentTime + 1 + Math.random() * 2.5,
    s = x.createBufferSource(),
    f = x.createBiquadFilter(),
    g = x.createGain();
  s.buffer = au.brown;
  f.type = 'lowpass';
  f.frequency.setValueAtTime(170, t);
  f.frequency.linearRampToValueAtTime(60, t + 7);
  g.gain.setValueAtTime(0, t);
  g.gain.linearRampToValueAtTime(0.55, t + 0.9);
  g.gain.linearRampToValueAtTime(0.3, t + 2.2);
  g.gain.linearRampToValueAtTime(0, t + 8);
  s.connect(f).connect(g).connect(au.master);
  s.start(t, Math.random() * 8);
  s.stop(t + 8.1);
};
let lampE = 1,
  last = 0,
  acc = 0,
  cnt = 0,
  shown = '';
function step(dt, now) {
  const c = S.cam,
    q = 1 - Math.exp(-dt * 3);
  windStep(dt, val('stop'));
  tideStep(dt);
  cloudStep(dt);
  loreStep(dt);
  airStep(dt, now);
  roverStep(dt);
  crewStep(dt);
  scopeStep(dt);
  paneStep(dt);
  {
    const q = air.track && aloft.find(q => q.a.hex === air.track);
    if ((air.track && !air.list.has(air.track)) || walk || fly) air.track = null;
    else if (q && !pts.size) {
      let y = Math.atan2(q.d[0], q.d[2]) - c.yaw;
      y = Math.atan2(Math.sin(y), Math.cos(y));
      const u = q.s.el * RAD - c.pitch,
        far = Math.hypot(y * Math.cos(c.pitch), u),
        k = 1 - Math.exp(-dt * (3 + Math.max(0, zoom - 1) * 0.7 * Math.exp(-far * 40)));
      swing = glass.on ? far : 0;
      c.yaw += y * k;
      c.pitch += u * k;
    } else swing = 0;
  }
  eyeE = E(
    eyeE,
    (inside(c) ? (SCENE.eyes ?? 1.75) : 1) * (1 + 0.9 * (1 - Math.min(1, cur.flood))),
    1 - Math.exp(-dt * 1.6),
  );
  const run = !val('stop');
  if (run) time += dt;
  cur.flow = E(cur.flow, val('flow') / 100, q * 0.6);
  const W = sky(),
    sl = q * 0.35;
  env.cloud = E(env.cloud, W.cloud, sl);
  env.rain = E(env.rain, W.rain, sl);
  env.snow = E(env.snow, W.snow, sl);
  env.mist = E(env.mist, W.mist, sl);
  cur.mist = E(cur.mist, (val('mist') / 40) * env.mist, q);
  const D = sunNow(),
    fast = val('live') ? sl : Math.min(1, dt * 9);
  {
    const a = env.alt,
      low = Math.exp(-(((a - 0.5) / 5) ** 2)) * (1 - 0.8 * env.cloud),
      dusk = ramp(1, -6, a),
      g = 0.45 * env.cloud;
    env.warm = E(env.warm, low, fast);
    const base = [0.47, 0.76, 0.84],
      warm = [0.98, 0.58, 0.4],
      blue = [0.34, 0.52, 0.95],
      gray = [0.6, 0.73, 0.78];
    for (let i = 0; i < 3; i++) {
      let v = base[i] + (gray[i] - base[i]) * g;
      v += (warm[i] - v) * low * 0.22;
      v += (blue[i] - v) * dusk * 0.7;
      env.tint[i] = E(env.tint[i], v, fast);
    }
    const veil = env.cloud,
      m = ramp(0, 16, a),
      h = ramp(12, 50, a),
      red = [1, 0.4, 0.14],
      gold = [1, 0.68, 0.38],
      white = [1, 0.86, 0.68],
      pale = [0.8, 0.92, 0.95],
      clear = Math.max((1 - veil) ** 1.3, 0.2),
      day = ramp(-0.9, 7, a) * SUN * clear,
      glow = ramp(-8, -1.5, a) * ramp(6, -1, a) * 7 * (1 - 0.6 * veil),
      t = ramp(-1, -7, a),
      luna = env.moon
        ? ramp(-7.5, -10, a) * ramp(-1, 8, env.mo.alt) * env.mo.lit ** 1.5 * 4.5 * (1 - veil) ** 1.1
        : 0,
      grey = ramp(0.35, 0.95, veil);
    env.soft = E(env.soft, Math.max(ramp(0.3, 1, veil), env.moon ? 0 : ramp(2, -3, a) * 0.9), fast);
    if (env.moon !== env.was) {
      env.sc.fill(0);
      env.was = env.moon;
    }
    for (let i = 0; i < 3; i++) {
      let c = (red[i] + (gold[i] - red[i]) * m) * (1 - h) + white[i] * h;
      c += (pale[i] - c) * grey * 0.8;
      const g = [1, 0.5, 0.34][i] + ([0.42, 0.5, 0.95][i] - [1, 0.5, 0.34][i]) * t;
      env.sc[i] = E(env.sc[i], day * c + (env.moon ? 0 : glow * g) + luna * [0.58, 0.74, 1][i], fast);
    }
  }
  env.flash *= Math.exp(-dt * 5);
  if (W.storm && run && !calm && stamp() > nextBolt) {
    if (nextBolt) {
      env.flash = 0.55 + Math.random() * 0.4;
      thunder();
    }
    nextBolt = stamp() + 7000 + Math.random() * 14000;
  }
  if (!W.storm) nextBolt = 0;
  lampE = E(lampE, val('lamp') ? 1 : 0, q);
  cur.lamp = lampE;
  cur.flood = E(
    cur.flood,
    D ** 1.6 * (1 - 0.42 * env.cloud) * (0.86 + 0.42 * (1 - env.cloud) * ramp(0, 30, env.alt)),
    q,
  );
  cur.red = E(cur.red, val('red') ? 1 : 0, q);
  if (walk && (fly || tgtY !== null || Object.entries(keys).some(([k, v]) => v && k !== 'shift'))) {
    walk = null;
    label();
  }
  if (walk) {
    walk.s += dt * 3.1;
    const at = s => {
      let i = 1,
        l = 0;
      for (; i < WALK.length; i++) {
        const a = WALK[i - 1],
          b = WALK[i],
          d = Math.hypot(b[0] - a[0], b[2] - a[2]);
        if (s < l + d || i === WALK.length - 1) {
          const k = Math.min(1, (s - l) / d);
          return [E(a[0], b[0], k), E(a[1], b[1], k), E(a[2], b[2], k), s >= l + d];
        }
        l += d;
      }
    };
    const soft = s => {
      const o = [0, 0, 0];
      for (let k = -2; k <= 2; k++) {
        const p = at(Math.max(0, s + k * 0.6));
        for (let i = 0; i < 3; i++) o[i] += p[i] / 5;
      }
      return o;
    };
    const p = soft(walk.s),
      n = soft(walk.s + 4.5),
      end = at(walk.s)[3];
    c.x = p[0];
    c.z = p[2];
    c.y = p[1] + (calm ? 0 : Math.sin(walk.s * 4) * 0.025);
    if (!end && !pts.size) {
      let y = Math.atan2(n[0] - p[0], n[2] - p[2]) - c.yaw;
      y = Math.atan2(Math.sin(y), Math.cos(y));
      const t = 1 - Math.exp(-dt * 1.7);
      c.yaw += y * t;
      c.pitch += (0.03 - c.pitch) * t;
    }
    if (end) {
      walk = null;
      label();
    }
    vel.fill(0);
  } else if (fly) {
    fly.t += dt / fly.T;
    const k = sm(Math.min(1, fly.t));
    for (const x of 'xyz') c[x] = E(fly.a[x], fly.v[x], k);
    c.yaw = fly.a.yaw + fly.dy * k;
    c.pitch = E(fly.a.pitch, fly.v.pitch, k);
    if (fly.t >= 1) fly = null;
    vel.fill(0);
  } else {
    const a = (keys.shift ? 120 : 44) * dt * (SCENE.pace?.(c) ?? 1),
      K = k => (keys[k] ? 1 : 0);
    const r = K('d') - K('a'),
      f = K('w') - K('s'),
      u = K('e') - K('q');
    if (r || f || u) {
      tgtY = null;
      for (let i = 0; i < 3; i++) vel[i] += (B.r[i] * r + B.f[i] * f) * a;
      vel[1] += u * a;
    }
    if (tgtY !== null) {
      vel[1] = (tgtY - c.y) * 2.2;
      if (Math.abs(tgtY - c.y) < 0.05) {
        tgtY = null;
        vel[1] = 0;
      }
    }
    if (Math.hypot(...vel) > 0.01) {
      c.x += vel[0] * dt;
      c.y += vel[1] * dt;
      c.z += vel[2] * dt;
      const d = Math.exp(-dt * 2.6);
      for (let i = 0; i < 3; i++) vel[i] *= d;
      collide(c);
      besideRover(c);
    }
  }
  const t = Math.round(c.y) + ' m';
  if (t !== shown) {
    $('dm').textContent = shown = t.replace('-', '−');
    shown = t;
  }
  if (tgtY === null) $('dep').value = c.y;
  return calm || !run
    ? [0, 0]
    : [Math.sin(time * 0.31) * 0.12 * (SCENE.sway ?? 1), Math.sin(time * 0.43) * 0.09 * (SCENE.sway ?? 1)];
}
const least = LITE ? 0.5 : 0.65; // smallest share of the full resolution
function frame(now) {
  if (dead) return;
  const rest =
    document.body.classList.contains('idle') &&
    !air.track &&
    Math.abs(zoom - zoomTo) < 0.01 &&
    !walk &&
    !fly &&
    !pts.size &&
    tgtY === null &&
    Math.hypot(...vel) < 0.02 &&
    !'wasdqe'.split('').some(k => keys[k]);
  if (now - last < (rest ? 30 : LITE ? 14 : 0)) return requestAnimationFrame(frame);
  const raw = (now - last) / 1000;
  last = now;
  const dt = Math.min(0.05, raw);
  const s = step(dt, now);
  if (stale) relight();
  draw(s);
  airTag(now);
  glassDraw(now, dt);
  // drop or raise the resolution to hold a smooth frame rate
  if (rest) {
    if (raw > 0.055 && raw < 0.5 && ++cnt > 40) {
      ((topS = scale * 0.95), (scale = Math.max(least, scale * 0.87)));
      cnt = 0;
    }
  } else if (raw < 0.5) {
    acc += raw;
    if (++cnt === 40) {
      const a = acc / 40;
      if (a > 0.03 && scale > least) ((topS = scale * 0.95), (scale = Math.max(least, scale * 0.87)));
      else if (a < 0.0175 && scale < topS) scale = Math.min(topS, scale * 1.06);
      acc = cnt = 0;
    }
  }
  requestAnimationFrame(frame);
}
cv.addEventListener('webglcontextlost', e => {
  e.preventDefault();
  if (dead) return;
  cv.classList.remove('go');
  $('load').hidden = false;
  fail('Die 3D-Ansicht wurde unterbrochen. Lade die Seite neu.');
});
resize();
draw([0, 0]);
cv.classList.add('go');
$('load').hidden = true;
if (location.hash.startsWith('#test')) {
  window.T = {
    rover,
    car,
    scope,
    land,
    board,
    panes,
    rides,
    terrain,
    findWay,
    sendRover,
    lineOf,
    keepRide,
    trackMap,
    wind,
    murk,
    crew,
    send,
    footing,
    wayOnFoot,
    outside,
    darkness,
    SC: SCENE,
    crewHalt,
    workAt,
    walkTo,
    visit,
    sitDown,
    siteAt,
    yardFrame,
    crewDepart,
    packWay,
    groundAt,
    LITE,
    drift,
    cloudStep,
    swap,
    wisp,
    loreStep,
    tideStep,
    floorAt,
    pull,
    setTide: v => (tideNow = v),
    SCENE,
    glass,
    glassDraw,
    openGlass,
    closeGlass,
    nextShip,
    lock,
    air,
    byHand,
    poll,
    airTag,
    kindOf,
    near,
    facts,
    spot,
    seer,
    skyOf: () => aloft,
    zoomOf: v => (zoom = zoomTo = v),
    sets,
    moonPos,
    orchestra,
    env,
    sunPos,
    south: v => (SOUTH = v),
    setNow: f => (stamp = f),
    setPlace,
    clock,
    sky,
    setB: () => (B = basis()),
    ey: v => (eyeE = v),
    walkS: () => walk,
    toggle,
    relight,
    prims,
    setTime: v => (time = v),
    cv,
    S,
    cur,
    VIEWS,
    draw,
    step,
    go,
    setOn,
    pick,
    basis,
  };
} else
  requestAnimationFrame(t => {
    last = t;
    frame(t);
  });
