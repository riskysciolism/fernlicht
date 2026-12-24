// ----- people: how a figure stands, walks and is drawn. Limbs hang on the joints of tools/geometry/kueste_people.hpp.
// Feet are planted on the ground and stay where they are until it is their turn to step, everything above follows them.
const JOINT = {
  hip: 0.93,
  chest: [0, 1.05, 0],
  head: [0, 1.53, 0],
  arm: [0.225, 1.44, 0],
  elbow: 0.27,
  leg: 0.1,
  thigh: 0.425,
  shin: 0.415,
  ankle: 0.09,
};
const V3 = {
  add: (a, b, k = 1) => [a[0] + b[0] * k, a[1] + b[1] * k, a[2] + b[2] * k],
  // a point given in a frame of three axes
  at: (o, F, x, y, z) => [0, 1, 2].map(i => o[i] + F[0][i] * x + F[1][i] * y + F[2][i] * z),
  cross: (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]],
  unit: a => {
    const l = Math.hypot(...a) || 1;
    return a.map(v => v / l);
  },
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
  UPRIGHT = [
    [1, 0, 0],
    [0, 1, 0],
    [0, 0, 1],
  ],
  turnTo = (a, b) => Math.atan2(Math.sin(b - a), Math.cos(b - a));
// arms: lift, spread, elbow for left and right; lean of the chest, how deep the knees bend, nod of the head
const POSES = {
  stand: { l: [0.03, 0.1, 0.28], r: [0.05, 0.1, 0.3], lean: 0.02, low: 0, nod: 0 },
  look: { l: [0.42, 0.16, 2.0], r: [0.42, 0.16, 2.0], lean: -0.03, low: 0, nod: -0.06 },
  work: { l: [0.72, 0.02, 0.95], r: [0.8, 0.02, 0.85], lean: 0.12, low: 0.02, nod: 0.22 },
  kneel: { l: [0.75, 0.1, 0.5], r: [0.95, 0, 0.45], lean: 0.42, low: 0.34, nod: 0.3 },
  talk: { l: [0.08, 0.12, 0.5], r: [0.32, 0.12, 1.15], lean: 0.02, low: 0, nod: 0.02 },
  climb: { l: [1.9, 0.12, 0.75], r: [1.9, 0.12, 0.75], lean: 0.08, low: 0.03, nod: -0.05 },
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
    q: JSON.parse(JSON.stringify(POSES.stand)),
    feet: [0, 1].map(() => ({ p: [0, 0, 0], a: 0, u: 1 })),
    hipY: 0,
    gaze: 0,
    gazeTo: 0,
    gazeT: 0,
    torch: 0,
    bones: new Float32Array(15 * 12),
    life: Math.random() * 100,
    shown: false,
    out: false,
  };
}
// sets a figure down with both feet on the ground
function putFigure(p, x, y, z, a) {
  Object.assign(p, { x, y, z, a, v: 0, hipY: y + 0.91 * p.size });
  p.feet.forEach((f, i) => {
    const s = (i ? -1 : 1) * JOINT.leg * 1.1 * p.size;
    f.p = [x + Math.cos(a) * s, y, z - Math.sin(a) * s];
    f.a = a;
    f.u = 1;
  });
}
const footFloor = (p, x, z) => (p.y3 ? p.y : groundAt(x, z));
function figureStep(p, dt, printed) {
  const s = p.size,
    f = [Math.sin(p.a), 0, Math.cos(p.a)],
    side = [Math.cos(p.a), 0, -Math.sin(p.a)],
    go = Math.min(1, p.v / 0.9),
    foot = p.feet;
  p.life += dt;
  // ---- feet
  const rest = i => {
    const o = (i ? -1 : 1) * JOINT.leg * (1.32 - 0.24 * go) * s,
      b = p.pose === 'kneel' ? (i ? -0.2 : 0.16) * s : 0;
    return [p.x + side[0] * o + f[0] * b, p.y, p.z + side[2] * o + f[2] * b];
  };
  const want = foot.map((q, i) => {
    const r = rest(i),
      back = p.climbs
        ? [0, 1, 2].map(j => (r[j] - q.p[j]) * (j === 1 ? 1.6 : 1))
        : [r[0] - q.p[0], 0, r[2] - q.p[2]];
    return q.u < 1 ? 0 : Math.hypot(...back) + Math.abs(turnTo(q.a, p.a)) * 0.12;
  });
  const limit = p.climbs ? 0.2 : 0.07 + 0.26 * go,
    first = want[0] > want[1] ? 0 : 1;
  if (want[first] > limit && foot[1 - first].u >= 1) {
    const q = foot[first];
    Object.assign(q, { u: 0, from: [...q.p], fa: q.a, T: p.climbs ? 0.5 : 0.5 - 0.12 * go });
  }
  foot.forEach((q, i) => {
    if (q.u >= 1) return;
    q.u = Math.min(1, q.u + dt / q.T);
    const r = rest(i),
      lead = p.v * (1 - q.u) * q.T + 0.33 * s * go * (p.climbs ? 0 : 1),
      t = [r[0] + f[0] * lead, p.y, r[2] + f[2] * lead];
    t[1] = p.climbs ? p.y : footFloor(p, t[0], t[2]);
    const k = q.u * q.u * (3 - 2 * q.u);
    q.p = q.from.map((v, j) => v + (t[j] - v) * k);
    q.p[1] += Math.sin(Math.PI * q.u) * (0.06 + 0.07 * go) * s;
    q.a = q.fa + turnTo(q.fa, p.a) * k;
    if (q.u >= 1) {
      q.p = t;
      if (!p.y3 && printed) printed(p, t, q.a);
    }
  });
  // ---- posture glides from one to the next
  const P = POSES[p.pose],
    e = 1 - Math.exp(-dt * 3.2),
    q = p.q,
    swing = foot.map(o => (o.p[0] - p.x) * f[0] + (o.p[2] - p.z) * f[2]),
    T = p.life,
    lit = p.torch > 0.5,
    aim = {
      l: P.l.slice(),
      r: P.r.slice(),
    };
  if (p.pose === 'work') {
    aim.l[2] += 0.16 * Math.sin(T * 1.7);
    aim.r[2] += 0.2 * Math.sin(T * 2.3 + 1);
    aim.r[0] += 0.1 * Math.sin(T * 1.1);
  } else if (p.pose === 'kneel') aim.r[2] += 0.15 * Math.sin(T * 1.9);
  else if (p.pose === 'talk') {
    const g = Math.max(0, Math.sin(T * 0.43 + p.size * 40));
    aim.r[0] += 0.35 * g * (0.6 + 0.4 * Math.sin(T * 1.6));
    aim.r[2] += 0.35 * g * Math.sin(T * 1.3);
    aim.r[1] += 0.12 * g;
  } else if (p.pose === 'climb') {
    aim.l[0] += 0.35 * Math.sin(p.y * 7);
    aim.r[0] -= 0.35 * Math.sin(p.y * 7);
  }
  if (p.case && !p.climbs && p.pose !== 'work') aim.l = [0.02, 0.13, 0.08];
  // the torch lights the way; in a talk it points at the ground
  if (lit && !p.climbs)
    aim.r =
      p.pose === 'talk'
        ? [0.12, 0.14, 0.62]
        : [0.32 + 0.03 * Math.sin(T * 0.7), 0.05, 1.04 + 0.03 * Math.sin(T * 1.1)];
  for (let i = 0; i < 3; i++) {
    q.l[i] += (aim.l[i] - q.l[i]) * e;
    q.r[i] += (aim.r[i] - q.r[i]) * e;
  }
  for (const k of ['lean', 'low', 'nod']) q[k] += (P[k] - q[k]) * e;
  // the head looks round now and then when there is time
  if ((p.gazeT -= dt) < 0) {
    p.gazeT = 2 + Math.random() * 6;
    p.gazeTo =
      p.pose === 'look' || p.pose === 'stand' ? (Math.random() - 0.5) * 1.3 : (Math.random() - 0.5) * 0.35;
  }
  p.gaze += (p.gazeTo - p.gaze) * (1 - Math.exp(-dt * 1.6));
  // ---- hips: as high as both legs allow
  const L = (JOINT.thigh + JOINT.shin) * s * 0.996;
  let hy =
    Math.min(foot[0].p[1] - (foot[0].u < 1 ? 0.08 : 0), foot[1].p[1] - (foot[1].u < 1 ? 0.08 : 0)) + 0.1 * s;
  hy = Math.max(hy, p.y - 0.3) + (0.915 - q.low) * s;
  for (const [i, o] of foot.entries()) {
    const r = rest(i),
      heel = o.u < 1 ? 0.1 : Math.min(0.1, Math.max(0, -swing[i] - 0.12) * 0.5),
      h2 = (o.p[0] - r[0]) ** 2 + (o.p[2] - r[2]) ** 2;
    if (o.u >= 1 || p.climbs)
      hy = Math.min(hy, o.p[1] + JOINT.ankle * s + heel + Math.sqrt(Math.max(0.05, L * L - h2)));
  }
  p.hipY += (hy - p.hipY) * (1 - Math.exp(-dt * 14));
  // ---- bones
  const B = p.bones,
    set = (n, F, rest, joint) => {
      const r = rest.map(v => v * s);
      for (let i = 0; i < 3; i++) {
        const o = (n - 1) * 12 + i * 4;
        B[o] = F[0][i] * s;
        B[o + 1] = F[1][i] * s;
        B[o + 2] = F[2][i] * s;
        B[o + 3] = joint[i] - F[0][i] * r[0] - F[1][i] * r[1] - F[2][i] * r[2];
      }
    },
    base = spin(UPRIGHT, p.a),
    step = Math.max(-0.4, Math.min(0.4, (swing[0] - swing[1]) / s)) * go,
    sway = (foot[0].u < 1 ? -1 : foot[1].u < 1 ? 1 : 0) * 0.018 * go,
    breath = Math.sin(T * 1.5) * 0.006;
  p.sway = (p.sway ?? 0) + (sway - (p.sway ?? 0)) * (1 - Math.exp(-dt * 6));
  const hip = [
      p.x + side[0] * p.sway - f[0] * q.lean * 0.12,
      p.hipY,
      p.z + side[2] * p.sway - f[2] * q.lean * 0.12,
    ],
    pel = tilt(spin(base, -step * 0.16), -p.sway * 1.6),
    waist = V3.at(hip, pel, 0, (JOINT.chest[1] - JOINT.hip) * s, 0),
    chest = nod(spin(base, step * 0.2), q.lean + 0.05 * go + breath),
    neck = V3.at(waist, chest, 0, (JOINT.head[1] - JOINT.chest[1]) * s, 0),
    head = nod(spin(base, p.gaze * (1 - 0.6 * go)), q.nod + q.lean * 0.35 + 0.04 * go);
  set(1, pel, [0, JOINT.hip, 0], hip);
  set(2, chest, JOINT.chest, waist);
  set(3, head, JOINT.head, neck);
  for (const i of [0, 1]) {
    const m = i ? -1 : 1,
      w = i ? q.r : q.l,
      calmArm = (i && lit) || (!i && p.case) ? 0.2 : 1,
      sw = p.climbs ? 0 : step * m * -0.95 * calmArm,
      j = V3.at(waist, chest, m * JOINT.arm[0] * s, (JOINT.arm[1] - JOINT.chest[1]) * s, 0),
      up = nod(tilt(chest, m * w[1]), -(w[0] + sw)),
      el = V3.at(j, up, 0, -JOINT.elbow * s, 0),
      fore = nod(up, -(w[2] + Math.max(0, sw) * 0.5)),
      wrist = V3.at(el, fore, 0, -0.36 * s, 0.012 * s);
    set(4 + i * 2, up, [m * JOINT.arm[0], JOINT.arm[1], 0], j);
    set(5 + i * 2, fore, [m * JOINT.arm[0], JOINT.arm[1] - JOINT.elbow, 0], el);
    if (i) {
      if (lit) {
        set(14, fore, [-JOINT.arm[0], JOINT.arm[1] - JOINT.elbow, 0], el);
        p.lens = V3.at(el, fore, 0, -0.5 * s, 0.012 * s);
        p.ray = V3.unit(fore[1].map(v => -v));
      } else B.fill(0, 13 * 12, 14 * 12);
    } else if (p.case && !p.climbs)
      set(
        15,
        p.pose === 'work' || p.pose === 'kneel' ? base : base,
        [0, 0, 0],
        p.pose === 'work' || p.pose === 'kneel'
          ? V3.add(foot[0].p, [side[0] * 0.32, 0.31, side[2] * 0.32])
          : wrist,
      );
    else B.fill(0, 14 * 12, 15 * 12);
    // ---- legs: two bones between hip and ankle, the knee points forwards
    const o = foot[i],
      late = o.u >= 1 ? Math.max(0, -swing[i] / s - 0.12) : 0,
      toe = o.u < 1 ? 0.75 * (1 - o.u) ** 2 * go - 0.28 * Math.sin(Math.PI * o.u) * o.u * go : late * 1.9,
      ff = [Math.sin(o.a), 0, Math.cos(o.a)],
      F = nod(spin(UPRIGHT, o.a), toe),
      an = [
        o.p[0] + ff[0] * late * 0.06,
        o.p[1] + (JOINT.ankle + Math.sin(Math.max(0, toe)) * 0.13) * s,
        o.p[2] + ff[2] * late * 0.06,
      ],
      h = V3.at(hip, pel, m * JOINT.leg * s, 0, 0),
      d = an.map((v, k) => v - h[k]),
      a = JOINT.thigh * s,
      b = JOINT.shin * s,
      l = Math.min(Math.hypot(...d), (a + b) * 0.999),
      u = V3.unit(d),
      x = (a * a - b * b + l * l) / (2 * l),
      y = Math.sqrt(Math.max(0, a * a - x * x)),
      fwd = V3.unit(V3.add(V3.add(ff, f), side, m * 0.12)),
      n = V3.unit(V3.add(fwd, u, -dot(fwd, u))),
      knee = h.map((v, k) => v + u[k] * x + n[k] * y),
      leg = (p0, p1) => {
        const Y = V3.unit(p0.map((v, k) => v - p1[k])),
          X = V3.unit(V3.cross(Y, n)),
          X2 = dot(X, side) < 0 ? X.map(v => -v) : X;
        return [X2, Y, V3.cross(X2, Y)];
      };
    set(8 + i * 3, leg(h, knee), [m * JOINT.leg, JOINT.hip, 0], h);
    set(9 + i * 3, leg(knee, an), [m * JOINT.leg, JOINT.hip - JOINT.thigh, 0], knee);
    set(10 + i * 3, F, [m * JOINT.leg, JOINT.ankle, 0], an);
  }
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
    gl.uniform3fv(U.tintB, p.shell);
    gl.drawArrays(gl.TRIANGLES, q.list[0].first, q.list[0].n);
    gl.uniform3fv(U.tintB, p.bag);
    gl.drawArrays(gl.TRIANGLES, q.list[1 + p.pack].first, q.list[1 + p.pack].n);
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
    part(5, m4(out, Z, o));
    // the hinge sits at the front edge
    const h = o.map((w, i) => w + (out[i] * 1.665 + Z[i] * 3.74) * k),
      a = v.door * 1.75;
    part(6, m4(mixV(out, Z, Math.cos(a), Math.sin(a)), mixV(Z, out, Math.cos(a), -Math.sin(a)), h));
  }
  for (const d of Object.values(crew.doors)) {
    if (!d.leaf) continue;
    const { o, x, kind } = d.leaf,
      out = [-x[2], 0, x[0]],
      w = 1 - d.shut,
      m4 = t => [...x, 0, 0, 1, 0, 0, ...out, 0, ...t, 1];
    // the one outside the wall runs along it and uncovers a lit lobby, the inner one disappears into the wall
    if (!kind) {
      if (w > 0.004) part(9, m4(o.map((v, i) => v + x[i] * 0.09 - out[i] * 0.1)));
      part(7, m4(o.map((v, i) => v + x[i] * w * 1.88)));
    } else if (d.shut > 0.004) part(8, m4(o.map((v, i) => v - x[i] * w * 2.12)));
  }
  gl.uniform1f(U.car, 0);
}
// shadows and torches for all shaders that light something
function folkLight(U) {
  if (U['folk[0]']) {
    gl.uniform1i(U.folks, crew ? crew.shade.length / 4 : 0);
    if (crew?.shade.length) gl.uniform4fv(U['folk[0]'], crew.shade);
  }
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
