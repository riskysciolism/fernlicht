// ----- people: how a figure stands, walks, works and is drawn. Limbs hang on the joints of tools/geometry/kueste_people.hpp.
// Feet are planted on the ground and stay where they are until it is their turn to step; hips, chest and head follow with
// weight and a little delay. Hands are led to places: beside the body, to the own strap, or to a point on a real object.
const JOINT = {
  hip: 0.93,
  chest: [0, 1.05, 0],
  head: [0, 1.53, 0],
  arm: [0.225, 1.44, 0],
  elbow: 0.27,
  fore: 0.275,
  leg: 0.1,
  thigh: 0.425,
  shin: 0.415,
  ankle: 0.09,
};
// places in the list of parts, see people() in the geometry
const FOLK = {
  body: 0,
  helm: 1,
  kit: 5,
  pack: 9,
  mask: 13,
  tool: 14,
  hole: 23,
  leaf: 24,
  door: 25,
  lobby: 27,
};
const TOOLS = ['torch', 'weld', 'wrench', 'scan', 'brush', 'probe', 'case', 'tablet', 'box'];
const V3 = {
  add: (a, b, k = 1) => [a[0] + b[0] * k, a[1] + b[1] * k, a[2] + b[2] * k],
  sub: (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]],
  mix: (a, b, k) => [a[0] + (b[0] - a[0]) * k, a[1] + (b[1] - a[1]) * k, a[2] + (b[2] - a[2]) * k],
  // a point given in a frame of three axes, and back
  at: (o, F, x, y, z) => [0, 1, 2].map(i => o[i] + F[0][i] * x + F[1][i] * y + F[2][i] * z),
  cross: (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]],
  unit: a => {
    const l = Math.hypot(...a) || 1;
    return a.map(v => v / l);
  },
  len: a => Math.hypot(a[0], a[1], a[2]),
};
const mixV = (a, b, c, s) => a.map((v, i) => v * c + b[i] * s),
  // forwards, turn to the left, tilt to the left side
  nod = (F, a) => [
    F[0],
    mixV(F[1], F[2], Math.cos(a), Math.sin(a)),
    mixV(F[2], F[1], Math.cos(a), -Math.sin(a)),
  ],
  spin = (F, a) => [
    mixV(F[0], F[2], Math.cos(a), -Math.sin(a)),
    F[1],
    mixV(F[2], F[0], Math.cos(a), Math.sin(a)),
  ],
  tilt = (F, a) => [
    mixV(F[0], F[1], Math.cos(a), Math.sin(a)),
    mixV(F[1], F[0], Math.cos(a), -Math.sin(a)),
    F[2],
  ],
  // a frame whose z points along d and whose y leans towards u
  pointing = (d, u) => {
    const Z = V3.unit(d);
    let X = V3.cross(u, Z);
    if (V3.len(X) < 1e-3) X = V3.cross([0.01, 0.02, 1], Z);
    X = V3.unit(X);
    return [X, V3.cross(Z, X), Z];
  },
  UPRIGHT = [
    [1, 0, 0],
    [0, 1, 0],
    [0, 0, 1],
  ],
  turnTo = (a, b) => Math.atan2(Math.sin(b - a), Math.cos(b - a)),
  clampTo = (v, a) => Math.max(-a, Math.min(a, v)),
  ease01 = k => k * k * (3 - 2 * k),
  // follows its target with weight: w is how quick, z how much it swings past (1 not at all)
  spring = (s, to, w, z, dt) => {
    const n = Math.max(1, Math.ceil((dt * w) / 0.5)),
      h = dt / n;
    for (let i = 0; i < n; i++) {
      s.v += (w * w * (to - s.x) - 2 * z * w * s.v) * h;
      s.x += s.v * h;
    }
    return s.x;
  },
  newSpring = (x = 0) => ({ x, v: 0 });
// Hands are given from the shoulder: outwards, up, forwards; the arm is 0.54 long. el: how far the elbow points outwards.
const POSES = {
  stand: { l: [0.045, -0.5, 0.05], r: [0.045, -0.5, 0.05], lean: 0.01 },
  look: { l: [0.045, -0.5, 0.03], r: [0.045, -0.5, 0.04], lean: -0.04, nod: -0.04 },
  back: { l: [-0.15, -0.42, -0.17], r: [-0.13, -0.4, -0.18], lean: -0.04, el: 0.8 },
  hips: { l: [0.0, -0.4, 0.06], r: [0.0, -0.4, 0.06], lean: -0.02, el: 1.6 },
  strap: { l: [-0.1, -0.13, 0.21], r: [0.045, -0.5, 0.04], lean: 0.0, el: 0.7 },
  brow: { l: [0.045, -0.5, 0.03], r: [-0.12, 0.22, 0.24], lean: -0.03, el: 1.2 },
  wrist: { l: [-0.16, -0.27, 0.27], r: [-0.13, -0.25, 0.33], lean: 0.06, nod: 0.3, el: 0.9 },
  adjust: { l: [-0.1, -0.08, 0.2], r: [-0.1, -0.08, 0.2], lean: 0.03, nod: 0.12, el: 0.9 },
  tablet: { l: [-0.09, -0.27, 0.33], r: [-0.17, -0.22, 0.36], lean: 0.04, nod: 0.3, el: 0.6 },
  talk: { l: [0.02, -0.46, 0.12], r: [-0.02, -0.34, 0.26], lean: 0.0 },
  sit: { l: [-0.06, -0.4, 0.28], r: [-0.05, -0.41, 0.27], lean: 0.2, nod: -0.06, seat: true },
  climb: { l: [-0.05, 0.3, 0.3], r: [-0.05, 0.3, 0.3], lean: 0.06, low: 0.02 },
  work: {
    l: [-0.08, -0.25, 0.36],
    r: [-0.05, -0.25, 0.38],
    lean: 0.1,
    nod: 0.12,
    work: true,
    wide: 1.5,
    step: 0.1,
  },
  kneel: { l: [-0.05, -0.3, 0.36], r: [-0.04, -0.3, 0.38], lean: 0.18, nod: 0.12, work: true, kneel: true },
};
function newFigure(look) {
  return {
    ...look,
    x: 0,
    y: 0,
    z: 0,
    a: 0,
    v: 0,
    pose: 'stand',
    q: { lean: 0, low: 0, nod: 0, el: 0.35, kneel: 0, seat: 0 },
    hand: [0, 1].map(() => [0.045, -0.5, 0.05].map(newSpring)),
    feet: [0, 1].map(() => ({ p: [0, 0, 0], a: 0, u: 1 })),
    s: Object.fromEntries(
      ['lean', 'twist', 'roll', 'yaw', 'pitch', 'side', 'hip', 'turn', 'bob'].map(k => [k, newSpring()]),
    ),
    hipY: 0,
    wt: Math.random() < 0.5 ? -1 : 1, // the leg that carries more weight
    wtT: Math.random() * 8,
    gazeTo: [0, 0],
    gazeT: 0,
    torch: 0,
    holdL: null, // tools in the hands
    holdR: null,
    task: null, // what the hands do on an object
    grip: 0, // 0 hands free, 1 both on the object
    put: null, // where the case stands meanwhile
    shut: newSpring(), // the welder's mask, 1 is down
    bones: new Float32Array(18 * 12),
    life: Math.random() * 100,
    gait: {
      sway: 0.8 + Math.random() * 0.5,
      arm: 0.8 + Math.random() * 0.45,
      lean: 0.03 + Math.random() * 0.04,
    },
    shown: false,
    out: false,
  };
}
// sets a figure down with both feet on the ground
function putFigure(p, x, y, z, a) {
  Object.assign(p, { x, y, z, a, v: 0, hipY: y + 0.91 * p.size });
  p.feet.forEach((f, i) => {
    const s = (i ? -1 : 1) * JOINT.leg * 1.2 * p.size;
    f.p = [x + Math.cos(a) * s, y, z - Math.sin(a) * s];
    f.a = a;
    f.u = 1;
  });
}
const footFloor = (p, x, z) => (p.y3 ? p.y : groundAt(x, z));
// the joint between two bones that reach from a to b; pole: the side it bends to
function bend(a, b, l1, l2, pole) {
  const d = V3.sub(b, a),
    l = Math.min(Math.max(V3.len(d), Math.abs(l1 - l2) + 0.01), (l1 + l2) * 0.9995),
    u = V3.unit(d),
    x = (l1 * l1 - l2 * l2 + l * l) / (2 * l),
    y = Math.sqrt(Math.max(0, l1 * l1 - x * x)),
    n = V3.unit(V3.add(pole, u, -dot(pole, u)));
  return { mid: [0, 1, 2].map(i => a[i] + u[i] * x + n[i] * y), end: V3.add(a, u, l), n };
}
// the frame of a bone from its lower to its upper end; fwd: roughly where its front looks
const boneFrame = (top, low, fwd) => {
  const Y = V3.unit(V3.sub(top, low)),
    X = V3.unit(V3.cross(Y, fwd));
  return [X, Y, V3.cross(X, Y)];
};
function figureStep(p, dt, printed) {
  const s = p.size,
    f = [Math.sin(p.a), 0, Math.cos(p.a)],
    side = [Math.cos(p.a), 0, -Math.sin(p.a)],
    go = Math.min(1, p.v / 0.95),
    foot = p.feet,
    P = POSES[p.pose],
    q = p.q,
    S1 = p.s;
  p.life += dt;
  const T = p.life,
    e = 1 - Math.exp(-dt * 3.4);
  for (const k of ['lean', 'low', 'nod']) q[k] += ((P[k] ?? 0) - q[k]) * e;
  q.el += ((P.el ?? 0.35) - q.el) * e;
  q.kneel += Math.max(-dt * 0.95, Math.min(dt * 0.85, (P.kneel ? 1 : 0) - q.kneel));
  q.seat += Math.max(-dt * 0.8, Math.min(dt * 0.7, (P.seat ? 1 : 0) - q.seat));
  const kn = ease01(q.kneel),
    st = ease01(q.seat);
  // standing about, the weight goes from one leg to the other now and then
  if ((p.wtT -= dt) < 0) {
    p.wtT = 7 + Math.random() * 14;
    p.wt = -p.wt;
  }
  const rests = go < 0.1 && !P.work && !P.seat && !p.climbs ? 1 : 0;
  // ---- feet
  const rest = i => {
    const m = i ? -1 : 1,
      free = rests && m !== p.wt ? 1 : 0,
      o = m * (JOINT.leg * ((P.wide ?? 1.3) - 0.32 * go) + free * 0.035) * s,
      b = (P.kneel ? (i ? -0.33 : 0.27) : P.seat ? 0.36 + m * 0.05 : P.step ? m * P.step : free * 0.07) * s;
    return [p.x + side[0] * o + f[0] * b, p.y, p.z + side[2] * o + f[2] * b];
  };
  const toeOut = i => p.a + (i ? -1 : 1) * (0.12 + (rests && (i ? -1 : 1) !== p.wt ? 0.2 : 0) - 0.05 * go);
  const want = foot.map((o, i) => {
    const r = rest(i),
      off = [r[0] - o.p[0], p.climbs ? (r[1] - o.p[1]) * 1.6 : 0, r[2] - o.p[2]];
    return o.u < 1 ? 0 : V3.len(off) + Math.abs(turnTo(o.a, toeOut(i))) * 0.12;
  });
  const limit = p.climbs ? 0.2 : 0.075 + 0.27 * go,
    first = want[0] > want[1] ? 0 : 1;
  if (want[first] > limit && foot[1 - first].u >= 1) {
    const o = foot[first];
    Object.assign(o, {
      u: 0,
      from: [...o.p],
      fa: o.a,
      T: (p.climbs ? 0.5 : 0.56 - 0.16 * go) / Math.max(1, p.v / 1.15),
    });
  }
  foot.forEach((o, i) => {
    if (o.u >= 1) return;
    o.u = Math.min(1, o.u + dt / o.T);
    const r = rest(i),
      lead = p.v * (1 - o.u) * o.T + 0.35 * s * go * (p.climbs ? 0 : 1),
      t = [r[0] + f[0] * lead, p.y, r[2] + f[2] * lead];
    t[1] = p.climbs ? p.y : footFloor(p, t[0], t[2]);
    // the foot is pulled out of the snow first, swings through quickly and settles
    const k = ease01(Math.min(1, Math.max(0, o.u * 1.12 - 0.08)));
    o.p = o.from.map((v, j) => v + (t[j] - v) * k);
    o.p[1] += Math.sin(Math.PI * Math.pow(o.u, 0.8)) * (0.05 + 0.09 * go) * s;
    o.a = o.fa + turnTo(o.fa, toeOut(i)) * k;
    if (o.u >= 1) {
      o.p = t;
      S1.bob.v -= 0.16 * go;
      if (!p.y3 && printed) printed(p, t, o.a);
    }
  });
  const swing = foot.map(o => (o.p[0] - p.x) * f[0] + (o.p[2] - p.z) * f[2]),
    step = clampTo((swing[0] - swing[1]) / s, 0.5) * go,
    carry = foot[0].u < 1 ? -1 : foot[1].u < 1 ? 1 : 0; // side of the leg that carries while the other swings
  // ---- hips: as high as both legs allow, over the leg that carries
  const L = (JOINT.thigh + JOINT.shin) * s * 0.997;
  let hy =
    Math.min(foot[0].p[1] - (foot[0].u < 1 ? 0.09 : 0), foot[1].p[1] - (foot[1].u < 1 ? 0.09 : 0)) + 0.1 * s;
  hy =
    Math.max(hy, p.y - 0.3) +
    (0.918 - q.low - 0.012 * go - (rests ? 0.008 : 0) - 0.02 * (P.work ? 1 : 0)) * s;
  for (const [i, o] of foot.entries()) {
    const r = rest(i),
      heel = o.u < 1 ? 0.1 : Math.min(0.1, Math.max(0, -swing[i] - 0.12) * 0.5),
      h2 = (o.p[0] - r[0]) ** 2 + (o.p[2] - r[2]) ** 2;
    if (o.u >= 1 || p.climbs)
      hy = Math.min(hy, o.p[1] + JOINT.ankle * s + heel + Math.sqrt(Math.max(0.05, L * L - h2)));
  }
  hy += (p.y + 0.475 * s - hy) * kn;
  hy += (p.y + ((p.seatY ?? 0.465) + 0.115) * 1 - hy) * st;
  p.hipY += (hy - p.hipY) * (1 - Math.exp(-dt * 13));
  spring(S1.bob, 0, 11, 0.55, dt);
  spring(
    S1.side,
    (carry * 0.026 * p.gait.sway * go + (rests ? p.wt * 0.042 : 0)) * s,
    go > 0.1 ? 8 : 3.2,
    0.9,
    dt,
  );
  // leaning into the walk and against stopping
  const pull = clampTo((p.v - (p.v0 ?? 0)) / Math.max(dt, 1e-3), 2);
  p.v0 = p.v;
  const spinV = clampTo(turnTo(p.a0 ?? p.a, p.a) / Math.max(dt, 1e-3), 2.5);
  p.a0 = p.a;
  // ---- where the head looks: at the work, at somebody, down the path, or round the place
  const eye = [p.x, p.hipY + 0.72 * s, p.z];
  let yaw, pitch;
  const see = p.task && p.grip > 0.2 ? p.task.look : p.eye;
  if (see) {
    const d = V3.sub(see, eye);
    yaw = clampTo(turnTo(p.a, Math.atan2(d[0], d[2])), 1.15);
    pitch = clampTo(-Math.atan2(d[1], Math.hypot(d[0], d[2])), 0.75);
  } else {
    if ((p.gazeT -= dt) < 0) {
      p.gazeT = go > 0.3 ? 1.5 + Math.random() * 4 : 1.8 + Math.random() * 5;
      const w = go > 0.3 ? 0.45 : 1.0;
      p.gazeTo = [(Math.random() - 0.5) * 2 * w * Math.random(), (Math.random() - 0.35) * 0.35];
    }
    yaw = p.gazeTo[0] + clampTo(spinV * 0.35, 0.5);
    pitch = p.gazeTo[1] + q.nod + 0.06 * go;
  }
  spring(S1.yaw, yaw, 6.5, 0.85, dt);
  spring(S1.pitch, pitch, 7, 0.9, dt);
  // ---- chest against the hips, with a little swing
  const reach = p.reach ?? 0,
    sit = st * 0.04;
  spring(
    S1.lean,
    q.lean + (p.gait.lean + 0.02) * go + pull * 0.045 + reach * 0.55 + sit + Math.sin(T * 1.35) * 0.007,
    7.5,
    0.72,
    dt,
  );
  spring(S1.twist, -step * 0.36 * p.gait.arm + S1.yaw.x * (0.24 - 0.1 * go) + (p.lead ?? 0), 8, 0.7, dt);
  spring(S1.turn, step * 0.3 * p.gait.sway, 9, 0.8, dt);
  spring(S1.roll, carry * 0.075 * p.gait.sway * go + (rests ? p.wt * 0.055 : 0), 6, 0.75, dt);
  const B = p.bones,
    set = (n, F, r, joint, k = s) => {
      for (let i = 0; i < 3; i++) {
        const o = (n - 1) * 12 + i * 4;
        B[o] = F[0][i] * k;
        B[o + 1] = F[1][i] * k;
        B[o + 2] = F[2][i] * k;
        B[o + 3] = joint[i] - (F[0][i] * r[0] + F[1][i] * r[1] + F[2][i] * r[2]) * k;
      }
    },
    base = spin(UPRIGHT, p.a),
    lean = S1.lean.x,
    back = lean * (0.16 + 0.12 * (P.work ? 1 : 0)) * s,
    hip = [
      p.x + side[0] * S1.side.x - f[0] * back,
      p.hipY + S1.bob.x * s,
      p.z + side[2] * S1.side.x - f[2] * back,
    ],
    pel = nod(tilt(spin(base, S1.turn.x), S1.roll.x), lean * 0.3 - st * 0.12 + 0.05 * kn),
    waist = V3.at(hip, pel, 0, (JOINT.chest[1] - JOINT.hip) * s, 0),
    chest = nod(tilt(spin(base, S1.twist.x), -S1.roll.x * 0.75 - S1.side.x * 0.5), lean),
    neck = V3.at(waist, chest, 0, (JOINT.head[1] - JOINT.chest[1]) * s, 0.012 * s),
    head = nod(tilt(spin(base, S1.yaw.x), -S1.yaw.x * 0.06), S1.pitch.x + lean * 0.12);
  set(1, pel, [0, JOINT.hip, 0], hip);
  set(2, chest, JOINT.chest, waist);
  set(3, head, JOINT.head, neck);
  spring(p.shut, p.maskDown ? 1 : 0, 7, 0.8, dt);
  set(18, nod(head, -1.35 * (1 - p.shut.x)), [0, 1.7, 0], V3.at(neck, head, 0, 0.17 * s, 0));
  // ---- hands
  const lit = p.torch > 0.5 && !p.climbs && p.grip < 0.05,
    job = p.task ? workHands(p, dt) : null,
    g = ease01(p.grip);
  let far = -0.2;
  p.held = {};
  for (const i of [0, 1]) {
    const m = i ? -1 : 1,
      to = (i ? P.r : P.l).slice(),
      loaded = !i && p.holdL && p.holdL !== 'tablet' && !p.put,
      sh = V3.at(waist, chest, m * JOINT.arm[0] * s, (JOINT.arm[1] - JOINT.chest[1]) * s, 0);
    // the arm swings against the leg of its side, the elbow gives way in front
    const sw = p.climbs ? 0 : -step * m * (loaded ? 0.12 : i && lit ? 0.1 : 0.78) * p.gait.arm;
    if (go > 0.05 && !(i && lit) && !loaded) {
      const a = sw + 0.1;
      const l = 0.51 - Math.max(0, a) * 0.07 - 0.02 * go,
        w = [0.05 - Math.max(0, a) * 0.09, -Math.cos(a) * l, Math.sin(a) * l + Math.max(0, a) * 0.03];
      for (let j = 0; j < 3; j++) to[j] += (w[j] - to[j]) * go;
    }
    if (p.pose === 'talk' && !p.put) {
      // one of them speaks, the other listens
      const speak = Math.max(0, Math.sin(T * 0.37 + (p.voice ?? 0))) ** 0.7,
        b = Math.sin(T * 2.1 + i * 1.3) * 0.5 + Math.sin(T * 3.3 + i) * 0.5;
      to[0] += (i ? 0.05 : 0.02) * speak * Math.sin(T * 1.1);
      to[1] += speak * ((i ? 0.12 : 0.05) + 0.055 * b);
      to[2] += speak * (0.06 + 0.04 * Math.sin(T * 1.7 + i));
    } else if (p.pose === 'climb') {
      const k = Math.sin(p.y * 7 + (i ? Math.PI : 0));
      to[1] += 0.13 * k;
      to[2] += 0.05 * k;
    } else if (p.pose === 'tablet' && i) {
      to[0] += 0.035 * Math.sin(T * 0.9);
      to[2] += 0.025 * Math.max(0, Math.sin(T * 4.1)) * (Math.sin(T * 0.7) > 0 ? 1 : 0);
    } else if (p.pose === 'wrist' && i)
      to[2] -= 0.03 * Math.max(0, Math.sin(T * 5)) * (Math.sin(T * 1.1) > 0 ? 1 : 0);
    if (loaded) for (let j = 0; j < 3; j++) to[j] = [0.075, -0.515, 0.02 + sw * 0.3][j];
    // the torch lights the way; in a talk it points at the ground
    if (i && lit) {
      const t = p.pose === 'talk' ? [0.03, -0.42, 0.2] : [0.0, -0.31, 0.3];
      for (let j = 0; j < 3; j++) to[j] = t[j] + 0.008 * Math.sin(T * (0.9 + j * 0.3) + j);
    }
    to[1] += Math.sin(T * 1.35 + 0.4) * 0.003;
    const spr = p.hand[i],
      quick = p.pose === 'talk' ? 6 : loaded ? 11 : 8.5;
    for (let j = 0; j < 3; j++) spring(spr[j], to[j], quick, go > 0.1 ? 0.62 : 0.8, dt);
    // given in the frame of the chest, but upright: arms hang down also when the back bends
    const F = nod(chest, -lean * (0.75 - 0.35 * (P.work ? 1 : 0)));
    let wrist = V3.at(sh, F, spr[0].x * m * s, spr[1].x * s, spr[2].x * s);
    const task = job && (i ? job.r : job.l);
    if (task) {
      // bending forward helps across, not upwards
      const d = V3.sub(task.at, sh),
        dy = Math.min(0.46, Math.abs(d[1]) / s);
      far = Math.max(
        far,
        d[1] < 0 ? V3.len(d) / s - 0.505 : Math.hypot(d[0], d[2]) / s - Math.sqrt(0.505 ** 2 - dy * dy),
      );
      // a hand comes to the object in an arc, not along a line
      wrist = V3.mix(wrist, task.at, g);
      wrist[1] += Math.sin(Math.PI * g) * 0.05;
    }
    const el = q.el * (task ? 1 - 0.3 * g : 1),
      pole = V3.unit(
        [0, 1, 2].map(j => base[0][j] * m * el - base[1][j] * (0.75 - 0.5 * st) - base[2][j] * 0.75),
      ),
      arm = bend(sh, wrist, JOINT.elbow * s, JOINT.fore * s, pole),
      out = side.map(v => v * m),
      up = boneFrame(sh, arm.mid, V3.add(f, arm.n, -0.4)),
      dirF = V3.unit(V3.sub(arm.end, arm.mid)),
      fore = boneFrame(arm.mid, arm.end, V3.add(V3.add(f, [0, 1, 0], 0.6), out, -0.25));
    set(4 + i * 2, up, [m * JOINT.arm[0], JOINT.arm[1], 0], sh);
    set(5 + i * 2, fore, [m * JOINT.arm[0], JOINT.arm[1] - JOINT.elbow, 0], arm.mid);
    // ---- the hand turns towards what it holds
    const tool = i ? (lit ? 'torch' : p.holdR) : p.holdL;
    let hd = dirF,
      thumb = V3.add(f, [0, 1, 0], 0.45);
    if (task?.dir) hd = V3.unit(V3.mix(dirF, task.dir, 0.75 * g));
    if (task?.thumb) thumb = V3.mix(thumb, task.thumb, g);
    if (loaded || (go > 0.05 && !task && !lit)) hd = V3.unit(V3.mix(dirF, [0, -1, 0], 0.45));
    const h = boneFrame(arm.end, V3.add(arm.end, hd, 1), thumb);
    set(14 + i, h, [m * 0.228, 0.895, 0], arm.end);
    if (!tool) continue;
    let o = V3.at(arm.end, h, -m * 0.03 * s, -0.078 * s, 0.004 * s),
      TF = null;
    if (tool === 'torch') TF = [h[0], h[2], h[1].map(v => -v)];
    else if (task?.tool) {
      // in the work the tool sits exactly where it belongs
      o = V3.mix(o, task.tool.o, g);
      TF = task.tool.F;
      if (g < 0.98)
        TF = pointing(
          V3.mix(
            h[1].map(v => -v),
            TF[2],
            g,
          ),
          V3.mix(h[2], TF[1], g),
        );
    } else if (tool === 'tablet') TF = pointing(V3.add(f, side, -0.12), V3.add([0, 0.86, 0], f, -0.5));
    else if (loaded) TF = pointing(f, [0, 1, 0]);
    else
      TF = pointing(
        V3.mix(
          h[1].map(v => -v),
          f,
          0.35,
        ),
        h[2],
      );
    if (!i && p.put && tool !== 'tablet') {
      o = p.put.o;
      TF = p.put.F;
    }
    set(16 + i, TF, [0, 0, 0], o);
    p.held[i] = tool;
    if (tool === 'torch') {
      p.lens = V3.at(o, TF, 0, 0, 0.15 * s);
      p.ray = V3.unit(V3.add(TF[2], [0, -1, 0], 0.06));
    }
  }
  if (p.put && p.holdL && p.holdL !== 'tablet' && !p.held[0]) p.held[0] = p.holdL;
  // what lies too far away draws the shoulders after it
  p.reach = job
    ? Math.max(0, Math.min(0.95, (p.reach ?? 0) + clampTo(far * 7, 1) * dt * 1.3 * g))
    : (p.reach ?? 0) * Math.exp(-dt * 3);
  // ---- legs: two bones between hip and ankle, the knee points where the foot points
  for (const i of [0, 1]) {
    const m = i ? -1 : 1,
      o = foot[i],
      late = o.u >= 1 ? Math.max(0, -swing[i] / s - 0.1) * go : 0,
      toe =
        (o.u < 1 ? 0.95 * (1 - o.u) ** 1.6 * go - 0.34 * Math.sin(Math.PI * o.u) * o.u * go : late * 2.1) *
          (1 - kn) +
        (i ? 1.12 * kn : 0),
      ff = [Math.sin(o.a), 0, Math.cos(o.a)],
      F = nod(spin(UPRIGHT, o.a), toe),
      an = [
        o.p[0] + ff[0] * late * 0.06,
        o.p[1] + (JOINT.ankle + Math.sin(Math.max(0, toe)) * 0.13) * s,
        o.p[2] + ff[2] * late * 0.06,
      ],
      h = V3.at(hip, pel, m * JOINT.leg * s, 0, 0),
      fwd = V3.unit(V3.add(V3.add(ff, f), side, m * (0.14 + 0.3 * st))),
      leg = bend(h, an, JOINT.thigh * s, JOINT.shin * s, fwd),
      n = leg.n;
    set(8 + i * 3, boneFrame(h, leg.mid, n), [m * JOINT.leg, JOINT.hip, 0], h);
    set(9 + i * 3, boneFrame(leg.mid, an, n), [m * JOINT.leg, JOINT.hip - JOINT.thigh, 0], leg.mid);
    set(10 + i * 3, F, [m * JOINT.leg, JOINT.ankle, 0], an);
  }
}
// ----- hands on an object. A task has: at a point on its surface, n the way out of it, along a second direction on it.
// Returns for both hands where the wrist belongs, where the fingers point, and where the tool sits.
const REACH = 0.085; // from the wrist to the middle of the palm
function workHands(p, dt) {
  const w = p.task,
    s = p.size,
    { at, n, along } = w,
    t = (w.t = (w.t ?? 0) + dt * (p.grip > 0.95 ? 1 : 0)),
    chestAt = [p.x, p.hipY + 0.4 * s, p.z],
    r = { r: null, l: null };
  // the hand behind a grip point; from: the way the arm comes from
  const hold = (g, from, thumb) => {
      const d = V3.unit(V3.sub(g, from));
      return { at: V3.add(g, d, -REACH * s), dir: d, thumb };
    },
    elbow = (g, m) =>
      V3.add(V3.add(V3.mix(g, chestAt, 0.7), [Math.cos(p.a), 0, -Math.sin(p.a)], m * 0.2), [0, 1, 0], -0.12),
    withTool = (o, F, m, thumb) => ({ ...hold(o, elbow(o, m), thumb), tool: { o, F } }),
    rest = (q, m) => hold(q, elbow(q, m), [0, 1, 0]);
  w.look = at;
  p.lead = 0;
  if (w.do === 'weld') {
    // the tip creeps along the seam with small sideways strokes
    const c = w.span ? Math.min(1, (t * 0.012) % 1.1) - 0.5 : 0,
      ang = w.round ? c * w.span : 0;
    let tip = V3.add(at, along, w.round ? 0 : c * (w.span ?? 0)),
      nn = n;
    if (w.round) {
      // round a pipe: axis, radius
      const u = V3.cross(w.round.axis, n);
      nn = V3.unit(mixV(n, u, Math.cos(ang), Math.sin(ang)));
      tip = V3.add(V3.add(at, n, -w.round.r), nn, w.round.r);
    }
    tip = V3.add(V3.add(tip, nn, 0.012), along, 0.004 * Math.sin(t * 5.2));
    const d = V3.unit(V3.add(V3.add(nn, along, -0.55), [0, 1, 0], 0.35)).map(v => -v),
      F = pointing(d, V3.add([0, 1, 0], nn, 0.4)),
      o = V3.at(tip, F, 0, 0.024 * s, -0.262 * s);
    r.r = withTool(o, F, -1, [0, 1, 0]);
    r.l = rest(V3.add(V3.add(at, along, 0.2), nn, 0.035), 1);
    w.tip = tip;
    w.look = tip;
  } else if (w.do === 'wrench') {
    // pull through, set back, pull again
    const c = (t * 0.55) % 1,
      a = (w.from ?? 0) + (c < 0.62 ? ease01(c / 0.62) : 1 - ease01((c - 0.62) / 0.38)) * 0.75 - 0.35,
      u = V3.cross(n, along),
      d = mixV(along, u, Math.cos(a), Math.sin(a)),
      lift = c > 0.62 ? Math.sin(((c - 0.62) / 0.38) * Math.PI) * 0.018 : 0,
      o = V3.add(V3.add(at, d, 0.24 * s), n, 0.012 + lift),
      F = [
        V3.cross(
          n,
          d.map(v => -v),
        ),
        n,
        d.map(v => -v),
      ];
    r.r = withTool(o, F, -1, n);
    r.l = rest(w.brace ?? V3.add(V3.add(at, along, -0.2), n, 0.03), 1);
    p.lead = c < 0.62 ? 0.1 : -0.04;
  } else if (w.do === 'panel') {
    // presses, waits, looks at the tablet in the other hand
    const k = Math.floor(t / 1.7),
      c = (t / 1.7) % 1,
      h = i => (Math.sin(k * 12.9898 + i * 78.2) * 43758.5) % 1,
      u = V3.cross(n, along),
      q = V3.add(V3.add(at, along, h(1) * 0.09), u, h(2) * 0.08),
      away = 0.012 + 0.075 * (1 - Math.min(1, Math.sin(Math.PI * Math.min(1, c * 1.7)) * 1.6)),
      tipQ = V3.add(q, n, Math.max(0.012, away));
    r.r = hold(V3.add(tipQ, n, 0.075), V3.add(tipQ, n, 0.4), [0, 1, 0]);
    r.r.dir = n.map(v => -v);
    w.look = Math.sin(t * 0.55) > 0.45 ? V3.add([p.x, p.hipY + 0.28, p.z], n, -0.32) : q;
    p.lead = 0.06;
  } else if (w.do === 'scan') {
    // the ring travels slowly over the surface, a hand's breadth away
    const u = V3.cross(n, along),
      q = V3.add(V3.add(at, along, 0.2 * Math.sin(t * 0.5)), u, 0.1 * Math.sin(t * 0.83)),
      F = pointing(
        n.map(v => -v),
        [0, 1, 0],
      ),
      o = V3.add(V3.add(q, n, 0.25), [0, 1, 0], -0.054);
    r.r = withTool(
      o,
      F,
      -1,
      n.map(v => -v),
    );
    w.look = Math.sin(t * 0.4) > 0.5 ? o : q;
  } else if (w.do === 'wipe') {
    const u = V3.cross(n, along),
      a = t * 3.1,
      k = Math.sin(t * 0.33) * 0.16,
      q = V3.add(V3.add(at, along, k + 0.075 * Math.cos(a)), u, 0.055 * Math.sin(a)),
      F = pointing(
        V3.add(
          u.map(v => (u[1] < 0 ? -v : v)),
          n,
          -0.12,
        ),
        n,
      ),
      o = V3.add(V3.add(q, n, 0.055), F[2], -0.15 * s);
    r.r = withTool(o, F, -1, F[2]);
    r.l = rest(w.brace ?? V3.add(V3.add(at, along, 0.34), n, 0.03), 1);
    w.look = q;
    p.lead = 0.05 * Math.cos(a);
  } else if (w.do === 'probe') {
    // down into the ground with both hands, turn, read, pull a little, on
    const c = Math.min(1, t / 7),
      d = 0.6 - 0.17 * ease01(c) + 0.012 * Math.sin(t * 2.2) * (c < 1 ? 1 : 0.15),
      o = V3.add(at, [0, 1, 0], d * s),
      a = Math.sin(t * 1.1) * 0.35 * (c < 1 ? 1 : 0.1),
      b = spin(UPRIGHT, p.a + a),
      F = [b[0], b[2], [0, -1, 0]];
    r.r = withTool(o, F, -1, [0, 1, 0]);
    r.r.at = V3.add(V3.add(o, b[0], -0.035 * s), [0, 1, 0], 0.07 * s);
    r.r.dir = [0, -1, 0];
    r.l = { at: V3.add(V3.add(o, b[0], 0.045 * s), [0, 1, 0], 0.07 * s), dir: [0, -1, 0], thumb: b[2] };
    w.look = V3.add(at, [0, 1, 0], 0.2);
  }
  return r;
}
// draws those that can be seen, and the doors that are moving
function drawFolk(U) {
  if (!crew) return;
  const q = meshes.folk,
    c = [S.cam.x, S.cam.y, S.cam.z];
  gl.bindVertexArray(q.a);
  gl.vertexAttrib4f(4, 0, 8, 0, 1);
  // nobody darkens himself with the shape that stands in for him on the ground
  gl.uniform1i(U.folks, 0);
  gl.uniform1f(U.car, 3);
  for (const p of crewSeen()) {
    if (p.hidden) continue;
    const d = [p.x - c[0], p.y + 1 - c[1], p.z - c[2]],
      l = Math.hypot(...d);
    if (l > (LITE ? 160 : 320) * Math.max(1, zoom) || dot(d, B.f) < -2) continue;
    gl.uniform4fv(U['bone[0]'], p.bones);
    gl.uniform3fv(U.tintA, p.suit);
    gl.uniform3fv(U.tintB, p.plate);
    gl.uniform3fv(U.tintC, p.mark);
    const piece = k => gl.drawArrays(gl.TRIANGLES, q.list[k].first, q.list[k].n);
    piece(FOLK.body);
    piece(FOLK.kit + p.kit);
    gl.uniform3fv(U.tintB, p.shell);
    piece(FOLK.helm + p.helm);
    if (p.holdR === 'weld' || p.shut.x > 0.05) piece(FOLK.mask);
    gl.uniform3fv(U.tintB, p.bag);
    piece(FOLK.pack + p.pack);
    for (const k in p.held) piece(FOLK.tool + TOOLS.indexOf(p.held[k]));
  }
  gl.uniform1f(U.car, 2);
  const part = (k, m) => {
    gl.uniformMatrix4fv(U.Mm, false, m);
    gl.drawArrays(gl.TRIANGLES, q.list[k].first, q.list[k].n);
  };
  for (const v of crew.cars) {
    if (v.door < 0.004 || (v === crew.rover && !car.on)) continue;
    const { X, U: Y, Z, o } = v.frame(),
      k = v.k,
      s = v.side,
      m4 = (x, z, t) => [...x.map(w => w * k), 0, ...Y.map(w => w * k), 0, ...z.map(w => w * k), 0, ...t, 1],
      out = X.map(w => w * s);
    part(FOLK.hole, m4(out, Z, o));
    // the hinge sits at the front edge
    const h = o.map((w, i) => w + (out[i] * 1.665 + Z[i] * 3.74) * k),
      a = v.door * 1.75;
    part(FOLK.leaf, m4(mixV(out, Z, Math.cos(a), Math.sin(a)), mixV(Z, out, Math.cos(a), -Math.sin(a)), h));
  }
  for (const d of Object.values(crew.doors)) {
    if (!d.leaf) continue;
    const { o, x, kind } = d.leaf,
      out = [-x[2], 0, x[0]],
      w = 1 - d.shut,
      m4 = t => [...x, 0, 0, 1, 0, 0, ...out, 0, ...t, 1];
    // the one outside the wall runs along it and uncovers a lit lobby, the inner one disappears into the wall
    if (!kind) {
      if (w > 0.004) part(FOLK.lobby, m4(o.map((v, i) => v + x[i] * 0.09 - out[i] * 0.1)));
      part(FOLK.door, m4(o.map((v, i) => v + x[i] * w * 1.88)));
    } else if (d.shut > 0.004) part(FOLK.door + 1, m4(o.map((v, i) => v - x[i] * w * 2.12)));
  }
  gl.uniform1f(U.car, 0);
}
// shadows and torches for all shaders that light something
function folkLight(U) {
  if (U['folk[0]']) {
    gl.uniform1i(U.folks, crew ? crew.shade.length / 4 : 0);
    if (crew?.shade.length) gl.uniform4fv(U['folk[0]'], crew.shade);
  }
  if (U.weldAt) gl.uniform4f(U.weldAt, ...(crew ? crew.arc : [0, 0, 0, 0]));
  if (U['tPos[0]']) {
    gl.uniform1i(U.torches, crew ? crew.beams.length / 4 : 0);
    if (crew?.beams.length) {
      gl.uniform4fv(U['tPos[0]'], crew.beams);
      gl.uniform3fv(U['tDir[0]'], crew.rays);
    }
  }
  if (U.crew)
    gl.uniform2f(
      U.crew,
      ...(crew ? crew.cars.map(v => v.seats.reduce((n, p, i) => n + (p ? 1 << i : 0), 0)) : [0, 0]),
    );
}
