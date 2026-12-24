// ----- people who live and work here. Everyone has a day of errands with several variants; chance shifts the hours,
// picks the places and fills quiet stretches. A few are out at a time, never many. An errand is a generator that is
// handed the seconds that have passed, so it reads like a list of what somebody does.
const crew =
  SCENE.crew && meshes?.folk && rover
    ? (() => {
        const C = SCENE.crew,
          folk = C.people.map(q => ({
            ...newFigure({ ...q }),
            at: q.driver ? 'away' : q.home, // where somebody is while there is no errand
            go: null,
            plan: [],
            slot: -1,
            nerve: Math.random(),
          })),
          m = sceneData.m.at[0],
          still = { X: m.slice(1, 4), U: m.slice(4, 7), Z: m.slice(7, 10), o: m.slice(10, 13) },
          vehicle = (k, frame) => ({
            k,
            frame,
            seats: [null, null, null, null],
            door: 0,
            open: false,
            side: 1,
            busy: false,
          });
        return {
          folk,
          doors: Object.fromEntries(
            Object.entries(C.doors).map(([k, d]) => [
              k,
              { ...d, shut: d.leaf?.kind ? 0 : 1, close: !d.leaf?.kind, busy: false },
            ]),
          ),
          parked: vehicle(1, () => still),
          rover: vehicle(SCENE.rover.scale, () => car),
          get cars() {
            return [this.parked, this.rover];
          },
          shade: [],
          beams: [],
          rays: [],
          taken: new Set(), // places somebody is working at
          arc: [0, 0, 0, 0],
          sparks: [],
          hold: 0, // errands the vehicle waits for
          day: '',
          next: 6 + Math.random() * 14,
          calm: 0,
          rides: 0,
        };
      })()
    : null;
const footing = crew
  ? terrainFor({ reach: 0.5, head: 2.1, step: 0.4, low: 0.3, high: 4.2, steep: 2.2 })
  : null;
const pickOne = l => l[(Math.random() * l.length) | 0],
  between = (a, b) => a + Math.random() * (b - a),
  hourNow = () => +$('tod').value / 60;
const crewSeen = () => (val('folk') ? crew.folk.filter(p => p.shown) : []);

// ----- finding the way on foot: a search over cells of a metre, then straightened where nothing is in between
function wayOnFoot(x0, z0, x1, z1, extra = []) {
  const T = footing,
    { W, H, X0, Z0 } = T,
    shut = T.shut,
    eyes = [
      ...Object.values(SCENE.views)
        .filter(v => v.y < groundAt(v.x, v.z) + 4)
        .map(v => [v.x, v.z, 2.2]),
      [S.cam.x, S.cam.z, S.cam.y < groundAt(S.cam.x, S.cam.z) + 4 ? 2.4 : 0],
      ...extra,
    ],
    open = (x, z) => {
      const c = T.cell(x, z);
      return c >= 0 && !shut[c] && !eyes.some(e => Math.hypot(e[0] - x, e[1] - z) < e[2]);
    },
    // the nearest open cell, for starts and goals close to walls
    snap = (x, z) => {
      if (open(x, z)) return [x, z];
      let best = null,
        d0 = 6;
      for (let j = -6; j <= 6; j++)
        for (let i = -6; i <= 6; i++) {
          const a = Math.floor(x) + 0.5 + i,
            b = Math.floor(z) + 0.5 + j,
            d = Math.hypot(a - x, b - z);
          if (d < d0 && open(a, b)) [best, d0] = [[a, b], d];
        }
      return best;
    },
    a = snap(x0, z0),
    b = snap(x1, z1);
  if (!a || !b) return null;
  const N = W * H,
    cost = new Float32Array(N).fill(1e9),
    from = new Int32Array(N).fill(-1),
    ox = Math.random() * 90,
    oz = Math.random() * 90,
    // nobody takes quite the same way twice
    mood = (i, j) => 0.45 * (1 + Math.sin(i * 0.21 + ox) * Math.sin(j * 0.17 + oz)),
    goal = T.cell(...b),
    gi = goal % W,
    gj = (goal / W) | 0,
    heap = [],
    up = (f, id) => {
      let i = heap.length;
      heap.push([f, id]);
      while (i) {
        const p = (i - 1) >> 1;
        if (heap[p][0] <= f) break;
        heap[i] = heap[p];
        i = p;
      }
      heap[i] = [f, id];
    },
    pop = () => {
      const top = heap[0],
        e = heap.pop();
      if (heap.length) {
        let i = 0;
        for (;;) {
          let c = 2 * i + 1;
          if (c >= heap.length) break;
          if (c + 1 < heap.length && heap[c + 1][0] < heap[c][0]) c++;
          if (heap[c][0] >= e[0]) break;
          heap[i] = heap[c];
          i = c;
        }
        heap[i] = e;
      }
      return top;
    };
  const s = T.cell(...a);
  cost[s] = 0;
  up(0, s);
  let found = false;
  while (heap.length) {
    const [f, id] = pop(),
      i = id % W,
      j = (id / W) | 0,
      h = Math.hypot(i - gi, j - gj);
    if (id === goal) {
      found = true;
      break;
    }
    if (f > cost[id] + h + 1e-3) continue;
    for (let dj = -1; dj < 2; dj++)
      for (let di = -1; di < 2; di++) {
        if (!di && !dj) continue;
        const u = i + di,
          v = j + dj;
        if (u < 0 || v < 0 || u >= W || v >= H) continue;
        const x = X0 + u + 0.5,
          z = Z0 + v + 0.5;
        if (!open(x, z) || (di && dj && (shut[j * W + u] || shut[v * W + i]))) continue;
        const q = v * W + u,
          g = cost[id] + Math.hypot(di, dj) * (1 + mood(u, v));
        if (g < cost[q] - 1e-4) {
          cost[q] = g;
          from[q] = id;
          up(g + Math.hypot(u - gi, v - gj), q);
        }
      }
  }
  if (!found) return null;
  const cells = [];
  for (let i = goal; i >= 0; i = from[i]) cells.push([X0 + (i % W) + 0.5, Z0 + ((i / W) | 0) + 0.5]);
  cells.reverse();
  cells[0] = a;
  if (cells.length > 1) cells[cells.length - 1] = b;
  else cells.push(b);
  const free = (p, q) => {
      const l = Math.hypot(q[0] - p[0], q[1] - p[1]);
      for (let t = 0.4; t < l; t += 0.4)
        if (!open(p[0] + ((q[0] - p[0]) * t) / l, p[1] + ((q[1] - p[1]) * t) / l)) return false;
      return true;
    },
    out = [cells[0]];
  for (let i = 0; i < cells.length - 1;) {
    let j = Math.min(cells.length - 1, i + 9);
    while (j > i + 1 && !free(cells[i], cells[j])) j--;
    out.push(cells[j]);
    i = j;
  }
  return out;
}

// ----- small moves
const nearCar = (x, z, room) => {
  if (!car.on) return false;
  const dx = x - car.c[0],
    dz = z - car.c[2];
  return (
    Math.abs(dx * car.X[0] + dz * car.X[2]) < 2.35 * rover.k + room &&
    Math.abs(dx * car.Z[0] + dz * car.Z[2]) < 5.6 * rover.k + room
  );
};
// the footprint of the vehicle as round obstacles
const carRounds = () =>
  car.on ? [-3.6, -1.2, 1.2, 3.6].map(q => [car.c[0] + car.Z[0] * q, car.c[2] + car.Z[2] * q, 3.1]) : [];
function face(p, dt, a, k = 2.4) {
  const d = turnTo(p.a, a);
  p.a += Math.max(-k * dt, Math.min(k * dt, d * Math.min(1, dt * 5)));
  return Math.abs(d);
}
function* idle(p, t, a) {
  const pose = p.pose,
    free = pose === 'stand' || pose === 'look';
  let gest = 0;
  p.fidget ??= between(5, 14);
  while (t > 0) {
    const dt = yield;
    t -= dt;
    p.v = Math.max(0, p.v - 2.5 * dt);
    if (a !== undefined) face(p, dt, a, 1.5);
    // nobody stands like a post: a strap is pulled straight, the wrist device read, the hand shades the visor
    if (free && !p.y3) {
      if (gest > 0) {
        if ((gest -= dt) <= 0 || t < 0.8) {
          gest = 0;
          p.pose = pose;
          p.fidget = between(7, 20);
        }
      } else if ((p.fidget -= dt) < 0 && t > 5) {
        p.pose = pickOne(
          p.holdL
            ? ['strap']
            : pose === 'look'
              ? ['brow', 'back', 'hips', 'brow', 'strap']
              : ['hips', 'wrist', 'strap', 'adjust', 'back'],
        );
        gest = ['back', 'hips'].includes(p.pose) ? between(6, 16) : between(2.5, 5);
      }
    }
    if (p.shoo) {
      p.shoo = false;
      if (gest) p.pose = pose;
      gest = 0;
      yield* makeRoom(p);
    }
  }
  if (free) p.pose = pose;
}
// out of the way of the vehicle, square to where it is going
function* makeRoom(p) {
  if (!car.on || p.y3) return;
  const pose = p.pose,
    dx = p.x - car.c[0],
    dz = p.z - car.c[2],
    s = dx * car.X[0] + dz * car.X[2] < 0 ? -1 : 1;
  p.pose = 'stand';
  for (const q of [s, -s])
    for (const l of [4.5, 6.5]) {
      const x = p.x + car.X[0] * q * l,
        z = p.z + car.X[2] * q * l,
        c = footing.cell(x, z);
      if (c < 0 || footing.shut[c]) continue;
      yield* walkTo(p, x, z, { brisk: 1.25, calm: true });
      yield* idle(p, 5, Math.atan2(car.c[0] - p.x, car.c[2] - p.z));
      p.pose = pose;
      return;
    }
}
// across open ground
function* walkTo(p, x, z, o = {}) {
  p.y3 = false;
  p.pose = 'stand';
  let extra = [],
    tries = 0;
  for (;;) {
    const way = wayOnFoot(p.x, p.z, x, z, extra);
    if (!way) return false;
    if (Math.hypot(way[0][0] - p.x, way[0][1] - p.z) > 0.3) way.unshift([p.x, p.z]);
    else way[0] = [p.x, p.z];
    // a goal beside a wall lies in a closed cell; the last steps lead there all the same
    if (o.exact && Math.hypot(way.at(-1)[0] - x, way.at(-1)[1] - z) > 0.2) way.push([x, z]);
    const L = lineOf(way.flat()),
      len = (L.n - 1) * GRID;
    let s = 0,
      again = false,
      stuck = 0;
    const walked = [];
    while (s < len - 0.12) {
      const dt = yield,
        q = onLine(L, s),
        f = onLine(L, s + 1.0),
        off = face(p, dt, Math.atan2(f.x - p.x, f.z - p.z) || p.a),
        n = onLine(L, s + 1.7);
      let want =
        p.pace * (o.brisk ?? 1) * Math.min(1, Math.max(0, 1.25 - off)) * Math.min(1, 0.25 + (len - s) * 0.9);
      if (o.busy && !o.busy()) return true;
      // the vehicle goes first when it moves, and is walked around when it stands
      if (car.on && nearCar(n.x, n.z, 0.35)) {
        if (Math.abs(rover.v) > 0.1) want = 0;
        else if (!o.car) again = true;
      } else if (car.on && Math.abs(rover.v) > 0.3 && Math.hypot(p.x - car.c[0], p.z - car.c[2]) < 24) {
        const path = a => {
          for (let i = 0; i < 18; i += 1.5) {
            const g = onLine(rover.line, rover.s + i);
            if (Math.hypot(a.x - g.x, a.z - g.z) < 2.5) return true;
          }
          return false;
        };
        if (!path(p) && [1.5, 3, 4.5].some(a => path(onLine(L, s + a)))) want = 0;
      }
      // whoever watches is walked around too
      const c = S.cam;
      if (c.y < p.y + 3.2 && Math.hypot(c.x - n.x, c.z - n.z) < 1.1) again = true;
      if (Math.hypot(c.x - p.x, c.z - p.z) < 0.75 && c.y < p.y + 2.4) want = Math.min(want, 0.3);
      // two who meet pass each other on the right
      let pass = 0;
      for (const w of crew.folk)
        if (w !== p && w.shown && Math.hypot(w.x - p.x, w.z - p.z) < 2.6) pass = Math.max(pass, 1);
      p.pass = (p.pass ?? 0) + (pass * 0.42 - (p.pass ?? 0)) * Math.min(1, dt * 1.6);
      p.shoo = false;
      if (again && tries < 6) break;
      again = false;
      stuck = want < 0.05 ? stuck + dt : 0;
      p.v += Math.max(-2.2 * dt, Math.min(1.3 * dt, want - p.v));
      s += p.v * dt;
      const h = onLine(L, s);
      p.x = h.x - Math.cos(h.a) * p.pass * Math.min(1, (len - s) / 1.5);
      p.z = h.z + Math.sin(h.a) * p.pass * Math.min(1, (len - s) / 1.5);
      p.y = groundAt(p.x, p.z);
      if (!walked.length || s - walked.s > 3) {
        walked.push(q.x, q.z);
        walked.s = s;
      }
    }
    keepWalk(p, walked);
    if (!again) return true;
    tries++;
    extra = carRounds();
    yield* idle(p, 0.4);
  }
}
// the last steps up to something: slowly, straight there, looking at it
function* closeUp(p, x, z, a) {
  p.pose = 'stand';
  for (let t = 0; t < 8;) {
    const dt = yield,
      dx = x - p.x,
      dz = z - p.z,
      l = Math.hypot(dx, dz),
      off = face(p, dt, a, 2.2);
    t += dt;
    if (l < 0.012 && off < 0.06) break;
    p.v += clampTo(Math.min(0.62, 0.06 + l * 1.5) - p.v, 1.6 * dt);
    const s = Math.min(l, p.v * dt);
    if (l > 1e-4) {
      p.x += (dx / l) * s;
      p.z += (dz / l) * s;
    }
    p.y = groundAt(p.x, p.z);
  }
  p.v = 0;
}
// along given points in space: through doors, up stairs, over the ledge of a cab
function* follow(p, pts, pace = p.pace, o = {}) {
  p.y3 = true;
  for (const [i, t] of pts.entries()) {
    const at = typeof t === 'function' ? t : () => t;
    for (;;) {
      const dt = yield,
        q = at(),
        d = [q[0] - p.x, q[1] - p.y, q[2] - p.z],
        l = Math.hypot(...d),
        flat = Math.hypot(d[0], d[2]),
        a =
          o.face !== undefined
            ? typeof o.face === 'function'
              ? o.face(i)
              : o.face
            : flat > 0.05
              ? Math.atan2(d[0], d[2])
              : p.a,
        off = face(p, dt, a, 3.4),
        last = i === pts.length - 1 && !o.on;
      const want =
        pace *
        (o.face === undefined ? Math.min(1, Math.max(0.12, 1.3 - off)) : 1) *
        (last ? Math.min(1, 0.25 + l) : 1);
      p.v += Math.max(-3 * dt, Math.min(1.6 * dt, want - p.v));
      const s = p.v * dt;
      if (l <= Math.max(s, 0.04)) break;
      p.x += (d[0] / l) * s;
      p.y += (d[1] / l) * s;
      p.z += (d[2] / l) * s;
    }
  }
}
const onGround = q => [q[0], q[1] ?? groundAt(q[0], q[2]), q[2]];

// ----- buildings
function* leaveHouse(p) {
  const name = p.at,
    d = crew.doors[name],
    way = d.way.map(onGround);
  if (d.slots) {
    // down from the chamber, or from further up
    if (!p.shown) {
      const q = way[way.length - 3];
      putFigure(p, q[0], q[1], q[2], 0);
      p.shown = true;
    }
    p.slot = -1;
    p.pose = 'stand';
    p.holdL = null;
    p.inside = true;
    yield* follow(p, way.slice(0, -1).reverse());
  } else {
    while (d.busy) yield* idle(p, 1);
    d.busy = true;
    const lock = d.leaf.kind;
    d.close = !!lock;
    if (lock) while (d.shut < 1) yield;
    const q = way.at(-1),
      r = way.at(-2);
    putFigure(p, ...q, Math.atan2(r[0] - q[0], r[2] - q[2]));
    p.shown = true;
    p.inside = true;
    p.y3 = true;
    yield* idle(p, 0.8);
    d.close = false;
    while (d.shut > 0.1) yield;
    yield* follow(p, way.slice(0, -1).reverse(), p.pace, { on: true });
    d.busy = false;
    d.close = !lock;
  }
  p.at = null;
  p.inside = false;
  p.y3 = false;
}
function* enterHouse(p, name) {
  const d = crew.doors[name],
    way = d.way.map(onGround);
  yield* walkTo(p, way[0][0], way[0][2]);
  if (!d.slots) while (d.busy) yield* idle(p, 1, Math.atan2(way[1][0] - p.x, way[1][2] - p.z));
  d.busy = !d.slots;
  p.inside = true;
  if (d.slots) {
    const free = d.slots.findIndex((_, i) => !crew.folk.some(q => q.at === name && q.slot === i));
    p.at = name;
    p.slot = free;
    yield* follow(p, way.slice(1, free < 0 ? -2 : undefined), p.pace, { on: free >= 0 });
    if (free < 0) p.shown = false;
    else {
      const t = d.slots[free];
      yield* follow(p, [t.at], 0.7);
      p.pose = t.pose;
      p.holdL = t.holdL ?? null;
      yield* idle(p, 1.5, Math.atan2(t.to[0] - t.at[0], t.to[2] - t.at[2]));
    }
  } else {
    const lock = d.leaf.kind;
    if (!lock) {
      d.close = false;
      while (d.shut > 0.15) p.v = Math.max(0, p.v - 2 * (yield));
    }
    yield* follow(p, way.slice(1));
    // turns round while the door closes
    d.close = true;
    while (d.shut < 1) face(p, yield, Math.atan2(way[0][0] - p.x, way[0][2] - p.z), 1.6);
    p.shown = false;
    p.holdL = p.holdR = p.put = null;
    p.at = name;
    yield* idle(p, 3 + Math.random() * 3);
    d.close = !lock;
    d.busy = false;
  }
}

// ----- vehicles: over the ladder between the track units onto the ledge and through the door of the cab
const seatFree = (v, front) => (front ? 0 : ([1, 2, 3].find(i => !v.seats[i]) ?? -1));
const onCar = (v, x, y, z) => {
  const { X, U, Z, o } = v.frame();
  return o.map((q, i) => q + (X[i] * x * v.side + U[i] * y + Z[i] * z) * v.k);
};
const carWay = v => {
  const foot = () => {
    const q = onCar(v, 2.75, 0, 2.17);
    return [q[0], groundAt(q[0], q[2]), q[2]];
  };
  return {
    foot,
    in: () => {
      const { X } = v.frame();
      return Math.atan2(-X[0] * v.side, -X[2] * v.side);
    },
    up: [
      () => {
        const q = onCar(v, 2.2, 0, 2.17);
        return [q[0], groundAt(q[0], q[2]), q[2]];
      },
      () => onCar(v, 2.12, 1.86, 2.17),
      () => onCar(v, 1.98, 1.87, 2.62),
      () => onCar(v, 1.94, 1.95, 3.22),
      () => onCar(v, 1.25, 2.08, 3.24),
    ],
  };
};
// the side where somebody can stand and which is nearer
function carSide(v, p) {
  const { X, Z, o } = v.frame(),
    d = s => {
      const x = o[0] + (X[0] * 2.9 * s + Z[0] * 2.17) * v.k,
        z = o[2] + (X[2] * 2.9 * s + Z[2] * 2.17) * v.k,
        c = footing.cell(x, z);
      return (c < 0 || groundAt(x, z) < 0.3 ? 100 : 0) + Math.hypot(p.x - x, p.z - z);
    };
  return d(1) < d(-1) ? 1 : -1;
}
function* climbIn(p, v, seat) {
  while (v.busy) yield* idle(p, 1);
  v.busy = true;
  v.side = carSide(v, p);
  const w = carWay(v),
    f = w.foot();
  const ok = yield* walkTo(p, f[0], f[2], { exact: true, car: v === crew.rover });
  if (!ok) {
    v.busy = false;
    return false;
  }
  yield* idle(p, 0.9, w.in());
  Object.assign(p, { holdL: null, holdR: null, put: null });
  v.open = true;
  yield* idle(p, 0.8, w.in());
  p.climbs = true;
  p.pose = 'climb';
  yield* follow(p, w.up.slice(0, 2), 0.52, { face: w.in, on: true });
  p.pose = 'stand';
  yield* follow(p, w.up.slice(2), 0.62, { face: w.in, on: true });
  p.shown = false;
  p.climbs = p.y3 = false;
  p.pose = 'stand';
  p.at = v === crew.rover ? 'rover' : 'parked';
  v.seats[seat] = p;
  yield* idle(p, 0.7);
  v.open = false;
  v.busy = false;
  return true;
}
function* climbOut(p, v) {
  while (v.busy) yield* idle(p, 1);
  v.busy = true;
  const o = v.frame().o;
  v.side = carSide(v, p.to ? { x: p.to[0], z: p.to[1] } : { x: o[0] + 5, z: o[2] });
  const w = carWay(v);
  v.open = true;
  yield* idle(p, 1.3);
  v.seats[v.seats.indexOf(p)] = null;
  putFigure(p, ...w.up[4](), w.in());
  p.at = null;
  p.shown = true;
  p.climbs = p.y3 = true;
  // backwards down the ladder
  yield* follow(p, [w.up[3], w.up[2], w.up[1]], 0.6, { face: w.in, on: true });
  p.pose = 'climb';
  yield* follow(p, [w.up[0]], 0.5, { face: w.in, on: true });
  p.pose = 'stand';
  yield* follow(p, [w.foot], 0.6, { face: w.in });
  v.open = false;
  v.busy = false;
  p.climbs = p.y3 = false;
}

// ----- work on real objects. A site names a point on a surface, the way out of it and what is to be done there; it may
// belong to the yard, to the parked vehicle or to the place itself.
const yardFrame = () => {
  const m = sceneData.m.at.at(-1);
  return { X: m.slice(1, 4), U: m.slice(4, 7), Z: m.slice(7, 10), o: m.slice(10, 13) };
};
function siteAt(p, q) {
  const F = q.on === 'yard' ? yardFrame() : q.on === 'parked' ? crew.parked.frame() : null,
    put = v => (F ? V3.at(F.o, [F.X, F.U, F.Z], ...v) : v),
    dir = v => (F ? V3.at([0, 0, 0], [F.X, F.U, F.Z], ...v) : v),
    at = put(q.at),
    n = V3.unit(dir(q.n)),
    flat = q.from ? dir(q.from) : n,
    l = Math.hypot(flat[0], flat[2]) || 1,
    a = Math.atan2(-flat[0], -flat[2]),
    left = [Math.cos(a), 0, -Math.sin(a)],
    d = (q.dist ?? (q.low ? 0.6 : 0.56)) * p.size,
    x = at[0] + (flat[0] / l) * d + left[0] * (q.side ?? 0.08),
    z = at[2] + (flat[2] / l) * d + left[2] * (q.side ?? 0.08);
  if (q.up !== undefined) at[1] = groundAt(x, z) + q.up;
  return {
    x,
    z,
    a,
    low: q.low,
    zone: q.zone ?? q,
    task: {
      do: q.do,
      at,
      n,
      along: q.along ? dir(q.along) : left,
      span: q.span,
      round: q.round && { axis: dir(q.round.axis), r: q.round.r },
      from: q.turn,
      brace: q.brace && put(q.brace),
      look: at,
    },
  };
}
const HANDS = { weld: 'weld', wrench: 'wrench', scan: 'scan', wipe: 'brush', probe: 'probe' };
// hands to the object and back
function* reachFor(p, to, a) {
  while (Math.abs(p.grip - to) > 0.001) {
    const dt = yield;
    p.grip += clampTo(to - p.grip, dt / (to ? 1.0 : 0.8));
    p.v = 0;
    face(p, dt, a, 1.2);
  }
}
function* workAt(p, q, t) {
  const w = siteAt(p, q),
    tool = HANDS[q.do],
    carried = p.holdL;
  if (crew.taken.has(w.zone)) return false;
  crew.taken.add(w.zone);
  try {
    if (!(yield* walkTo(p, w.x - Math.sin(w.a) * 0.75, w.z - Math.cos(w.a) * 0.75))) return false;
    p.eye = w.task.at;
    yield* closeUp(p, w.x, w.z, w.a);
    yield* idle(p, 0.7, w.a);
    if (carried && carried !== 'tablet') {
      // the case goes down beside the feet
      const sd = [Math.cos(w.a), 0, -Math.sin(w.a)],
        f = [Math.sin(w.a), 0, Math.cos(w.a)],
        x = p.x + sd[0] * 0.46 - f[0] * 0.05,
        z = p.z + sd[2] * 0.46 - f[2] * 0.05;
      p.pose = 'kneel';
      yield* idle(p, 1.3, w.a);
      p.put = { o: [x, groundAt(x, z) + 0.285 * p.size, z], F: pointing(f, [0, 1, 0]) };
      yield* idle(p, 0.8, w.a);
      if (!w.low) p.pose = 'hips';
    } else p.pose = 'hips';
    yield* idle(p, 1.0, w.a);
    p.holdR = tool ?? null;
    if (q.do === 'panel') p.holdL = 'tablet';
    p.pose = w.low ? 'kneel' : 'work';
    yield* idle(p, 1.3, w.a);
    while (t > 0) {
      p.task = w.task;
      if (q.do === 'weld') p.maskDown = true;
      yield* reachFor(p, 1, w.a);
      for (let b = between(9, 22); b > 0 && t > 0;) {
        const dt = yield;
        b -= dt;
        t -= dt;
        p.v = 0;
        face(p, dt, w.a, 1.2);
        if (q.do === 'weld') {
          // short beads with pauses between them
          p.bead = (p.bead ?? 1) - dt;
          if (p.bead < 0) {
            p.arc = !p.arc;
            p.bead = p.arc ? between(1.6, 4.2) : between(0.7, 1.8);
          }
        }
        if (p.shoo) break;
      }
      p.arc = false;
      yield* reachFor(p, 0, w.a);
      p.maskDown = false;
      p.task = null;
      if (p.shoo) break;
      // a step back from the work: what does it look like?
      if (t > 6) {
        p.pose = w.low ? 'kneel' : pickOne(['hips', 'stand', 'wrist']);
        const c = between(2.5, 6);
        t -= c;
        yield* idle(p, c, w.a);
        p.pose = w.low ? 'kneel' : 'work';
      }
    }
    if (p.put) {
      p.pose = 'kneel';
      yield* idle(p, 1.6, w.a);
      p.put = null;
    } else {
      p.pose = 'hips';
      yield* idle(p, 0.9, w.a);
    }
    p.holdR = null;
    p.holdL = carried;
    p.pose = 'stand';
    p.eye = null;
    yield* idle(p, 1.3);
    return true;
  } finally {
    crew.taken.delete(w.zone);
    Object.assign(p, { task: null, holdR: null, put: null, eye: null, maskDown: false, arc: false });
  }
}
// kneels down somewhere and puts the probe into the ground
const sample = (x, z) => ({
  do: 'probe',
  at: [x, 0, z],
  n: [Math.sin(x * 3), 0, Math.cos(z * 2)],
  up: 0,
  low: true,
  dist: 0.4,
  side: 0.02,
});
const mend = (p, kinds) => {
  const l = SCENE.crew.works.filter(q => (!kinds || kinds.includes(q.do)) && !crew.taken.has(q.zone ?? q));
  return l.length ? pickOne(l) : null;
};
// ----- errands
function* visit(p, q, t) {
  if (q[4] === 'probe') {
    const w = sample(q[0] + between(-1.5, 1.5), q[1] + between(-1.5, 1.5));
    p.holdL ??= 'box';
    return yield* workAt(p, w, t);
  }
  const x = q[0] + between(-0.6, 0.6),
    z = q[1] + between(-0.6, 0.6),
    a = Math.atan2(q[2] - q[0], q[3] - q[1]);
  if (!(yield* walkTo(p, x, z))) return;
  yield* idle(p, 0.8, a);
  p.pose = q[4];
  yield* idle(p, t, a);
  p.pose = 'stand';
  yield* idle(p, 1.2);
}
// on the bench; w.seat 0 or 1
function* sitDown(p, w, seat, t) {
  const F = yardFrame(),
    [x, z] = SCENE.crew.bench[seat],
    at = (a, b) => V3.at(F.o, [F.X, F.U, F.Z], a, 0, b),
    front = at(x, z - 0.36),
    before = at(x, z - 1.0),
    a = Math.atan2(-F.Z[0], -F.Z[2]);
  if (!(yield* walkTo(p, before[0], before[2]))) return false;
  yield* idle(p, 0.4);
  yield* closeUp(p, front[0], front[2], a);
  p.seatY = F.o[1] + 0.465 - p.y;
  const b = at(x, z),
    slide = function* (from, to) {
      for (let k = 0; k < 1;) {
        const dt = yield;
        k = Math.min(1, k + dt / 1.5);
        p.x = from[0] + (to[0] - from[0]) * ease01(k);
        p.z = from[2] + (to[2] - from[2]) * ease01(k);
        p.v = 0;
      }
    };
  p.pose = 'sit';
  p.still = true;
  yield* slide([p.x, 0, p.z], b);
  w.there++;
  for (; t > 0; t -= 1) {
    // now and then a look at the neighbour
    const o = crew.folk.find(q => q !== p && q.pose === 'sit');
    if (o && t % 9 < 1) p.eye = Math.random() < 0.6 ? [o.x, o.hipY + 0.65, o.z] : null;
    yield* idle(p, 1, a);
  }
  p.eye = null;
  p.pose = 'stand';
  yield* slide(b, front);
  p.still = false;
  yield* idle(p, 0.8);
  return true;
}
const several = (l, n) => [...l].sort(() => Math.random() - 0.5).slice(0, n);
const homeOf = p => (p.home && crew.doors[p.home] ? p.home : 'haus');
const ERRANDS = {
  // to another building, and stay there
  *change(p, to) {
    if (to === p.at) return;
    yield* leaveHouse(p);
    yield* enterHouse(p, to);
  },
  *round(p) {
    const back = p.at;
    yield* leaveHouse(p);
    for (let i = 0, n = 2 + ((Math.random() * 2) | 0); i < n; i++) {
      const q = Math.random() < 0.55 && mend(p, ['panel', 'scan', 'wipe']);
      if (q) yield* workAt(p, q, between(20, 50));
      else yield* visit(p, pickOne(SCENE.crew.near), between(12, 35));
    }
    yield* enterHouse(p, Math.random() < 0.6 ? back : pickOne(Object.keys(crew.doors)));
  },
  // one place, with tools, for longer; the mechanics weld
  *job(p) {
    const back = p.at,
      q =
        mend(p, p.tools && Math.random() < 0.65 ? ['weld'] : ['wrench', 'wipe', 'panel', 'scan']) ?? mend(p);
    yield* leaveHouse(p);
    if (q) {
      if (q.do !== 'weld') p.holdL = 'case';
      yield* workAt(p, q, between(100, 230));
      const r = Math.random() < 0.4 && mend(p, ['wrench', 'scan', 'panel']);
      if (r) yield* workAt(p, r, between(30, 80));
    }
    yield* enterHouse(p, back);
  },
  // a break on the bench, alone or in pairs
  *rest(p, w) {
    const back = p.at;
    yield* leaveHouse(p);
    yield* sitDown(p, w, w.host === p ? 0 : 1, w.time);
    yield* enterHouse(p, back);
  },
  // far out into the empty land
  *far(p) {
    const back = p.at;
    yield* leaveHouse(p);
    for (const q of several(SCENE.crew.far, Math.random() < 0.5 ? 1 : 2)) yield* visit(p, q, between(25, 80));
    yield* enterHouse(p, back);
  },
  *sea(p) {
    const back = p.at;
    yield* leaveHouse(p);
    yield* visit(p, pickOne(SCENE.crew.sea), between(80, 220));
    yield* enterHouse(p, back);
  },
  // sit in the parked vehicle for a while
  *cab(p) {
    const v = crew.parked,
      back = p.at,
      seat = v.seats[0] ? seatFree(v) : 0;
    if (seat < 0) return;
    yield* leaveHouse(p);
    if (yield* climbIn(p, v, v.seats[seat] ? Math.max(1, seatFree(v)) : seat)) {
      yield* idle(p, between(150, 600));
      p.to = null;
      yield* climbOut(p, v);
    }
    yield* enterHouse(p, back);
  },
  // two meet for a word
  *meet(p, w) {
    const back = p.at;
    yield* leaveHouse(p);
    const s = w.host === p ? 0.62 : -0.62,
      a = w.turn;
    yield* walkTo(p, w.x + Math.sin(a) * s, w.z + Math.cos(a) * s);
    w.there++;
    const to = a + (s > 0 ? Math.PI : 0);
    p.voice = s > 0 ? 0 : Math.PI;
    const other = () => crew.folk.find(q => q !== p && q.meets === w);
    p.meets = w;
    yield* idle(p, 0.8, to);
    for (let t = 0; w.there < 2 && t < 150; t += 1) yield* idle(p, 1, to);
    p.pose = 'talk';
    if (w.there > 1)
      for (; w.time > 0; w.time -= 0.5) {
        const o = other();
        p.eye = o && Math.random() < 0.85 ? [o.x, o.hipY + 0.72, o.z] : null;
        yield* idle(p, 1, to);
      }
    p.pose = 'stand';
    p.meets = p.eye = null;
    yield* idle(p, w.host === p ? 0.5 : 3);
    yield* enterHouse(p, back);
  },
  // with the vehicle: walk to it, take a seat, gone until a later ride
  *board(p) {
    yield* leaveHouse(p);
    const i = seatFree(crew.rover);
    if (i > 0 && car.on) {
      const ok = yield* climbIn(p, crew.rover, i);
      crew.hold--;
      if (ok) return;
    } else crew.hold--;
    yield* enterHouse(p, homeOf(p));
  },
  *alight(p) {
    const name = pickOne(Object.keys(crew.doors)),
      w = crew.doors[name].way[0];
    p.to = [w[0], w[2]];
    yield* climbOut(p, crew.rover);
    crew.hold--;
    yield* enterHouse(p, name);
  },
  // the driver sees to something close by; until he is back the vehicle stays where it is
  *driver(p) {
    const q = [...SCENE.crew.near, ...SCENE.crew.far]
      .map(q => [Math.hypot(q[0] - car.c[0], q[1] - car.c[2]), q])
      .filter(q => q[0] > 6 && q[0] < 38)
      .sort((a, b) => a[0] - b[0])
      .slice(0, 3);
    const s = q.length ? pickOne(q)[1] : null;
    p.to = s ?? null;
    yield* climbOut(p, crew.rover);
    if (s) yield* visit(p, s, between(25, 70));
    else {
      // once round the vehicle
      p.pose = 'look';
      yield* idle(p, between(12, 30));
    }
    while (!(yield* climbIn(p, crew.rover, 0))) yield* idle(p, 3);
    crew.hold--;
  },
};
function send(p, what, arg) {
  p.what = what;
  p.go = ERRANDS[what](p, arg);
}

// ----- what the vehicle has to do with them
const driverThere = () => !crew || crew.folk.some(p => p.driver && p.at === 'away');
const crewBusy = () => crew && (crew.hold > 0 || !crew.rover.seats[0]);
function crewDepart() {
  if (!crew) return;
  const v = crew.rover,
    away = several(
      crew.folk.filter(p => p.at === 'away'),
      9,
    ),
    d = away.find(p => p.driver);
  v.seats = [d, null, null, null];
  d.at = 'rover';
  crew.hold = 0;
  for (const p of away) {
    const i = seatFree(v);
    if (p === d || p.driver || i < 0 || Math.random() < 0.3) continue;
    v.seats[i] = p;
    p.at = 'rover';
    p.fresh = true;
  }
}
// the vehicle has come to a halt: somebody gets out, somebody gets in, or nothing of the kind
function crewHalt(stop) {
  if (!crew || !val('folk')) return;
  const v = crew.rover,
    inTown = car.c[2] > 10;
  crew.hold = 0;
  for (const p of v.seats.slice(1))
    if (p?.fresh && inTown && !p.go) {
      p.fresh = false;
      crew.hold++;
      send(p, 'alight');
    }
  const idlers = crew.folk.filter(p => !p.go && crew.doors[p.at] && !p.driver),
    gone = crew.folk.filter(p => !p.driver && (p.at === 'away' || v.seats.includes(p))).length;
  if (inTown && !crew.hold && gone < 2 && idlers.length && outside() < limit() + 1 && Math.random() < 0.45) {
    crew.hold++;
    send(pickOne(idlers), 'board');
  } else if (!crew.hold && Math.random() < 0.6) {
    crew.hold++;
    send(v.seats[0], 'driver');
  }
}
function crewGone() {
  if (!crew) return;
  for (const p of crew.rover.seats) if (p) Object.assign(p, { at: 'away', go: null });
  crew.rover.seats = [null, null, null, null];
}

// ----- the day
const outside = () => crew.folk.filter(p => p.go && !['rover', 'parked'].includes(p.at)).length;
// so many at once, and no more
const limit = () => {
  const h = hourNow();
  return h < 5 || h >= 22.5 ? 1 : h < 7 || h >= 19 ? 2 : 3;
};
function newDay() {
  for (const p of crew.folk) {
    const days = SCENE.crew.days[p.shift];
    p.plan = days ? pickOne(days).map(([t, ...w]) => ({ t: t + between(-0.4, 0.4), w })) : [];
  }
}
const ready = () => crew.folk.filter(p => !p.go && crew.doors[p.at]);
function meetUp(p) {
  const other = ready().filter(q => q !== p);
  if (!other.length || outside() + 2 > limit() + 1) return false;
  const [x, z] = pickOne(SCENE.crew.meet),
    w = { x, z, turn: Math.random() * 6.28, host: p, there: 0, time: between(70, 200) };
  send(p, 'meet', w);
  send(pickOne(other), 'meet', w);
  return true;
}
function sitUp(p) {
  if (crew.folk.some(q => q.what === 'rest')) return false;
  const other = ready().filter(q => q !== p),
    w = { host: p, there: 0, time: between(100, 260) };
  send(p, 'rest', w);
  if (other.length && outside() < limit() + 1 && Math.random() < 0.7) send(pickOne(other), 'rest', w);
  return true;
}
let crewTick = 0;
function crewStep(dt) {
  if (!crew || val('stop')) return;
  // the first picture: some are already at their places in the tower
  if (!crew.day) {
    crew.day = 'x';
    newDay();
    for (const p of crew.folk) {
      const d = crew.doors[p.at];
      const i =
        d?.slots?.findIndex((_, i) => !crew.folk.some(q => q.at === p.at && q.slot === i && q !== p)) ?? -1;
      if (i < 0) continue;
      const t = d.slots[i];
      p.slot = i;
      p.shown = p.inside = p.y3 = true;
      putFigure(p, ...t.at, Math.atan2(t.to[0] - t.at[0], t.to[2] - t.at[2]));
      p.pose = t.pose;
      p.holdL = t.holdL ?? null;
    }
  }
  const dark = darkness();
  for (const p of crew.folk) {
    if (p.go && p.go.next(dt).done) {
      p.go = null;
      p.v = 0;
      p.what = null;
    }
    if (!p.shown) continue;
    if (!p.go) p.v = 0;
    p.out = !p.inside && !p.climbs;
    const lit = !p.inside && !p.climbs && dark > (p.torch > 0.5 ? 0.42 : 0.5) + p.nerve * 0.12;
    p.torch = lit ? 1 : 0;
    // nobody needs to breathe where nobody looks
    const far = Math.hypot(p.x - S.cam.x, p.z - S.cam.z);
    p.hidden = p.inside && p.y > 1.9 && p.at !== null && !inside(S.cam) && far > 14 && p.slot >= 0;
    if (!p.hidden) figureStep(p, dt, val('folk') ? footprint : null);
  }
  for (const v of crew.cars) v.door += Math.max(-dt / 1.1, Math.min(dt / 1.1, (v.open ? 1 : 0) - v.door));
  for (const d of Object.values(crew.doors))
    if (d.leaf) d.shut += Math.max(-dt / 1.9, Math.min(dt / 1.9, (d.close ? 1 : 0) - d.shut));
  // for the shaders: shadows of the nearest, torches of the nearest
  {
    const c = S.cam,
      near = crewSeen()
        .filter(p => !p.inside)
        .map(p => [Math.hypot(p.x - c.x, p.z - c.z), p])
        .sort((a, b) => a[0] - b[0])
        .map(q => q[1]);
    crew.shade = near
      .slice(0, LITE ? 4 : 8)
      .flatMap(p => [
        p.x,
        p.y,
        p.z,
        (1.86 - p.q.low - 0.42 * ease01(p.q.kneel) - 0.45 * ease01(p.q.seat)) * p.size,
      ]);
    const lamps = near.filter(p => p.torch && p.lens).slice(0, LITE ? 2 : 4);
    crew.beams = lamps.flatMap(p => [...p.lens, 46]);
    crew.rays = lamps.flatMap(p => p.ray);
  }
  weldStep(dt);
  // ---- who goes next
  if ((crewTick += dt) < 1) return;
  crewTick = 0;
  const h = hourNow();
  if (crew.hour !== undefined && h < crew.hour - 12) newDay();
  crew.hour = h;
  if (!val('folk')) return;
  const free = ready();
  crew.calm = outside() ? 0 : crew.calm + 1;
  if ((crew.next -= 1) > 0 || !free.length || outside() >= limit()) return;
  for (const p of free) {
    const e = p.plan.find(e => !e.done && (h - e.t + 24) % 24 < 1.1);
    if (!e) continue;
    e.done = true;
    const [what, arg] = e.w;
    if (what === 'change' && arg === p.at) continue;
    if (what === 'meet' ? meetUp(p) : what === 'rest' ? sitUp(p) : (send(p, what, arg), true)) {
      crew.next = between(25, 80);
      return;
    }
  }
  // nothing planned: after a while somebody finds something to do
  if (crew.calm > crew.pauseFor()) {
    const night = limit() < 2,
      p = pickOne(free),
      what = pickOne(
        night
          ? ['round', 'round', 'change', 'far']
          : ['round', 'change', 'sea', 'far', 'job', 'job', 'cab', 'meet', 'rest'],
      );
    if (what === 'meet') meetUp(p);
    else if (what === 'rest') sitUp(p);
    else
      send(p, what, what === 'change' ? pickOne(Object.keys(crew.doors).filter(k => k !== p.at)) : undefined);
    crew.next = between(25, 80);
    crew.first = false;
  }
}
if (crew) {
  crew.first = true;
  crew.pauseFor = () => (crew.first ? 4 : limit() < 2 ? 260 : 90);
}
// 0 clear day, 1 night; fog and driving snow count as well
const darkness = () => {
  const day = Math.min(1, cur.flood * 2.6),
    murk = Math.max(0, env.mist - 1) * 0.16 + env.snow * 0.18 + env.rain * 0.1;
  return Math.min(1, 1 - day + murk * (1 - 0.55 * day));
};

// ----- the welding arc: a small blue light that is not quite steady, and a few sparks that drop and bounce
function weldStep(dt) {
  const p = val('folk') && crew.folk.find(q => q.arc && q.shown && q.grip > 0.95 && q.task?.tip),
    a = crew.arc;
  if (p) {
    const t = p.life;
    crew.glow = 0.8 + 0.12 * Math.sin(t * 31) + 0.08 * Math.sin(t * 53 + 1);
    for (let i = 0; i < 3; i++) a[i] = p.task.tip[i] + p.task.n[i] * 0.02;
    a[3] = (a[3] + (9 * crew.glow - a[3]) * Math.min(1, dt * 22)) * 1;
    crew.due = (crew.due ?? 0) + dt * 34;
    while (crew.due > 1 && crew.sparks.length < 60) {
      crew.due--;
      const h = Math.random() * 6.28,
        r = Math.random() * 1.1;
      crew.sparks.push({
        p: a.slice(0, 3),
        v: [
          Math.cos(h) * r + p.task.n[0] * 0.9,
          0.5 + Math.random() * 1.5,
          Math.sin(h) * r + p.task.n[2] * 0.9,
        ],
        t: 0,
        T: 0.35 + Math.random() * 0.75,
      });
    }
  } else a[3] = a[3] < 0.02 ? 0 : a[3] * Math.exp(-dt * 16);
  crew.sparks = crew.sparks.filter(q => {
    q.v[1] -= 6.5 * dt;
    q.p = V3.add(q.p, q.v, dt);
    const g = groundAt(q.p[0], q.p[2]) + 0.01;
    if (q.p[1] < g) {
      q.p[1] = g;
      q.v = [q.v[0] * 0.5, -q.v[1] * 0.3, q.v[2] * 0.5];
    }
    return (q.t += dt) < q.T;
  });
  // a low crackle, only close by
  if (p && au && $('snd').checked && au.x.currentTime > (crew.crackle ?? 0)) {
    crew.crackle = au.x.currentTime + 0.05 + Math.random() * 0.07;
    const d = Math.hypot(a[0] - S.cam.x, a[1] - S.cam.y, a[2] - S.cam.z);
    if (d < 45)
      blip(
        au.x.currentTime + 0.01,
        1700 + Math.random() * 1500,
        0.07,
        (0.012 / (1 + (d / 6) ** 2)) * (inside(S.cam) ? 0.15 : 1),
        1.1,
      );
  }
}

// ----- footprints: pressed into the same map as the ruts, and kept the same way
function footprint(p, t, a) {
  if (p.climbs || t[1] < 0.25) return;
  printer.foot(t[0], t[2], a, 1);
  printer.flush();
  const d = Math.hypot(t[0] - S.cam.x, t[1] - S.cam.y, t[2] - S.cam.z);
  if (au && d < 16 && $('snd').checked) {
    const v = (0.02 / (1 + (d / 4) ** 2)) * (inside(S.cam) ? 0.2 : 1);
    blip(au.x.currentTime + 0.01, 900 + Math.random() * 300, 0.13, v, 0.8);
    blip(au.x.currentTime + 0.07, 2100, 0.08, v * 0.4, 0.9);
  }
}
function keepWalk(p, w) {
  if (w.length < 6 || !val('folk')) return;
  w.push(p.x, p.z);
  // steps in the store are at most 12 m long
  for (let i = 2; i < w.length; i++) if (Math.abs(w[i] - w[i - 2]) > 12) return;
  rides.feet.push(packWay(w));
  if (rides.feet.length > 2500) rides.feet.shift();
  replayed = rides.feet.length;
  rides.save();
}
