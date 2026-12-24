// ----- a vehicle on errands: comes at odd times, finds its own way every time and leaves tracks that stay.
// It comes in from the coast road, calls at one to three places picked by chance and leaves again. The way is searched on a grid of
// places and headings, so it never turns tighter than it can; what is steep, wet or built over is closed, chance makes some ground
// dearer than other, and ruts that are already there tempt it a little.
const rover = SCENE.rover &&
  meshes?.car && {
    k: SCENE.rover.scale,
    line: null, // the way: { X, Z, n, stops }
    s: 0, // how far the middle of the vehicle has come
    v: 0,
    wait: 0,
    next: 8 + Math.random() * 25, // seconds until the next errand
    dist: 0,
    lamp: 0,
    printed: [0, 0],
  };
const GRID = 0.5, // the way is stored in steps of this length
  KEY = 'kaskade-spuren';
const rides = {
  list: [],
  feet: [], // where people walked, kept the same way
  load() {
    try {
      const all = JSON.parse(localStorage.getItem(KEY));
      this.list = all?.[SCENE.id] ?? [];
      this.feet = all?.[SCENE.id + '-fuss'] ?? [];
    } catch {}
  },
  save() {
    try {
      const all = JSON.parse(localStorage.getItem(KEY)) ?? {};
      all[SCENE.id] = this.list;
      all[SCENE.id + '-fuss'] = this.feet;
      localStorage.setItem(KEY, JSON.stringify(all));
    } catch {}
    $('unprint').hidden = !this.list.length && !this.feet.length;
  },
};
// ways are kept as steps of a tenth of a metre, two bytes each
const packWay = p => {
  const b = [],
    q = p.map(v => Math.round(v * 10));
  const put = v => b.push(v & 255, (v >> 8) & 255);
  put(q[0]);
  put(q[1]);
  for (let i = 2; i < q.length; i++) b.push((q[i] - q[i - 2]) & 255);
  return btoa(String.fromCharCode(...b));
};
const unpackWay = t => {
  const b = Uint8Array.from(atob(t), c => c.charCodeAt(0)),
    s16 = i => ((b[i] | (b[i + 1] << 8)) << 16) >> 16,
    q = [s16(0), s16(2)];
  for (let i = 4; i < b.length; i++) q.push(q[i - 4] + ((b[i] << 24) >> 24));
  return q.map(v => v / 10);
};
// a smooth line through the stored points, in even steps
function lineOf(p) {
  const X = [p[0]],
    Z = [p[1]],
    n = p.length / 2;
  let rest = 0,
    px = p[0],
    pz = p[1];
  for (let i = 0; i < n - 1; i++) {
    const g = (j, c) => p[Math.max(0, Math.min(n - 1, j)) * 2 + c];
    for (let j = 1; j <= 24; j++) {
      const t = j / 24,
        h = c =>
          0.5 *
          (2 * g(i, c) +
            (g(i + 1, c) - g(i - 1, c)) * t +
            (2 * g(i - 1, c) - 5 * g(i, c) + 4 * g(i + 1, c) - g(i + 2, c)) * t * t +
            (3 * g(i, c) - g(i - 1, c) - 3 * g(i + 1, c) + g(i + 2, c)) * t * t * t),
        x = h(0),
        z = h(1);
      let l = Math.hypot(x - px, z - pz);
      while (rest + l >= GRID) {
        const u = (GRID - rest) / l;
        px += (x - px) * u;
        pz += (z - pz) * u;
        X.push(px);
        Z.push(pz);
        l = Math.hypot(x - px, z - pz);
        rest = 0;
      }
      rest += l;
      px = x;
      pz = z;
    }
  }
  return { X, Z, n: X.length };
}
const onLine = (L, s) => {
  const f = Math.max(0, Math.min(L.n - 1.001, s / GRID)),
    i = f | 0,
    t = f - i,
    a = Math.max(0, i - 1),
    b = Math.min(L.n - 1, i + 2);
  return {
    x: L.X[i] + (L.X[i + 1] - L.X[i]) * t,
    z: L.Z[i] + (L.Z[i + 1] - L.Z[i]) * t,
    a: Math.atan2(L.X[b] - L.X[a], L.Z[b] - L.Z[a]),
  };
};

// ----- where it can go
// closed cells for something that needs so much room: reach to the side, headroom, step, lowest and highest ground, steepest slope
const terrainFor = ({ reach, head, step, low, high, steep }) => {
  if (!SCENE.tracks) return null;
  const [X0, Z0, X1, Z1] = SCENE.tracks.box,
    W = X1 - X0,
    H = Z1 - Z0;
  let shut = null,
    use = null;
  const build = () => {
    shut = new Uint8Array(W * H);
    use = new Float32Array(W * H);
    const g = new Float32Array(W * H);
    for (let j = 0, i = 0; j < H; j++)
      for (let k = 0; k < W; k++, i++) {
        const x = X0 + k + 0.5,
          z = Z0 + j + 0.5;
        g[i] = groundAt(x, z);
        const dx = groundAt(x + 2, z) - groundAt(x - 2, z),
          dz = groundAt(x, z + 2) - groundAt(x, z - 2);
        if (g[i] < low || g[i] > high || Math.abs(dx) > steep || Math.abs(dz) > steep) shut[i] = 1;
      }
    const near = (x0, x1, z0, z1, f) => {
      const a = Math.max(0, Math.floor(x0 - reach - X0)),
        b = Math.min(W - 1, Math.ceil(x1 + reach - X0)),
        c = Math.max(0, Math.floor(z0 - reach - Z0)),
        d = Math.min(H - 1, Math.ceil(z1 + reach - Z0));
      for (let j = c; j <= d; j++)
        for (let k = a; k <= b; k++)
          if (!shut[j * W + k] && f(X0 + k + 0.5, Z0 + j + 0.5, g[j * W + k])) shut[j * W + k] = 1;
    };
    for (const p of prims) {
      if (p[1] === 6) continue;
      if (p[0] === 2) {
        const A = axes(p),
          ey = Math.abs(A[0][1]) * p[5] + Math.abs(A[1][1]) * p[6] + Math.abs(A[2][1]) * p[7],
          ex = Math.abs(A[0][0]) * p[5] + Math.abs(A[1][0]) * p[6] + Math.abs(A[2][0]) * p[7],
          ez = Math.abs(A[0][2]) * p[5] + Math.abs(A[1][2]) * p[6] + Math.abs(A[2][2]) * p[7],
          flat = Math.abs(p[13]) < 0.02,
          s = Math.sin(p[12]),
          c = Math.cos(p[12]);
        near(p[2] - ex, p[2] + ex, p[4] - ez, p[4] + ez, (x, z, h) => {
          if (p[3] - ey > h + head || p[3] + ey < h + step) return false;
          const dx = x - p[2],
            dz = z - p[4],
            u = flat ? Math.abs(dx * c - dz * s) - p[5] : Math.abs(dx) - ex,
            v = flat ? Math.abs(dx * s + dz * c) - p[7] : Math.abs(dz) - ez;
          return Math.hypot(Math.max(0, u), Math.max(0, v)) < reach;
        });
      } else {
        const l = Math.hypot(p[5] - p[2], p[6] - p[3], p[7] - p[4]),
          n = Math.max(1, Math.ceil(l / 0.9)),
          r = p[8];
        for (let i = 0; i <= n; i++) {
          const x = p[2] + ((p[5] - p[2]) * i) / n,
            y = p[3] + ((p[6] - p[3]) * i) / n,
            z = p[4] + ((p[7] - p[4]) * i) / n;
          near(x - r, x + r, z - r, z + r, (a, b, h) => {
            if (y - r > h + head || y + r < h + Math.max(step, 0.45)) return false;
            return Math.hypot(a - x, b - z) < reach + r;
          });
        }
      }
    }
    // the yard is no part of the primitives: its things as thick lines
    const y = SCENE.crew && sceneData.m?.yard && sceneData.m.at.at(-1);
    if (y)
      for (const [x0, z0, x1, z1, r] of SCENE.crew.yard) {
        const w = (x, z) => [y[10] + y[1] * x + y[7] * z, y[12] + y[3] * x + y[9] * z],
          a = w(x0, z0),
          b = w(x1, z1);
        for (let t = 0; t <= 1; t += 0.05) {
          const x = a[0] + (b[0] - a[0]) * t,
            z = a[1] + (b[1] - a[1]) * t;
          near(x - r, x + r, z - r, z + r, (u, v) => Math.hypot(u - x, v - z) < reach + r);
        }
      }
    for (const t of rides.list) wear(lineOf(unpackWay(t)));
  };
  const cell = (x, z) => {
    const k = Math.floor(x - X0),
      j = Math.floor(z - Z0);
    return k < 0 || j < 0 || k >= W || j >= H ? -1 : j * W + k;
  };
  const wear = L => {
    if (!use) return;
    for (let i = 0; i < L.n; i += 2) {
      const c = cell(L.X[i], L.Z[i]);
      if (c >= 0) use[c] += 1;
    }
  };
  return {
    X0,
    Z0,
    W,
    H,
    cell,
    wear,
    get shut() {
      if (!shut) build();
      return shut;
    },
    get use() {
      if (!use) build();
      return use;
    },
    clear() {
      use?.fill(0);
    },
  };
};
const terrain = rover
  ? terrainFor({ reach: SCENE.rover.reach, head: 4.6, step: 0.14, low: 0.42, high: 3.1, steep: 0.95 })
  : null;

// ----- finding a way: a search over places and 24 headings, a slice of work per picture so nothing stutters
function* findWay() {
  const T = terrain,
    { W, H, X0, Z0 } = T,
    shut = T.shut,
    use = T.use,
    NH = 24,
    STEP = 1.9,
    TURN = (2 * Math.PI) / NH,
    rnd = Math.random,
    // chance: some ground is dearer today
    F = 9,
    fw = Math.ceil(W / F) + 2,
    lat = Array.from({ length: fw * (Math.ceil(H / F) + 2) }, () => rnd() ** 1.5 * 2.6),
    dear = (x, z) => {
      const u = (x - X0) / F,
        v = (z - Z0) / F,
        i = u | 0,
        j = v | 0,
        a = u - i,
        b = v - j,
        q = j * fw + i;
      return (
        (lat[q] * (1 - a) + lat[q + 1] * a) * (1 - b) + (lat[q + fw] * (1 - a) + lat[q + fw + 1] * a) * b
      );
    },
    habit = rnd() * 0.55, // how much it likes ruts that are there
    // keep away from where somebody stands and looks
    eyes = [
      ...(crew
        ? crewSeen()
            .filter(p => p.out && p.v < 0.1)
            .map(p => ({ x: p.x, y: p.y, z: p.z, r: 3 }))
        : []),
      S.cam,
      ...Object.values(SCENE.views),
      ...(LS.get().views?.[SCENE.id]?.own ?? []),
    ]
      .filter(v => T.cell(v.x, v.z) >= 0 && v.y < groundAt(v.x, v.z) + 6)
      .map(v => [v.x, v.z, v.r ?? (v === S.cam ? 7 : 5)]),
    open = (x, z) => {
      const c = T.cell(x, z);
      return c >= 0 && !shut[c] && !eyes.some(e => Math.hypot(e[0] - x, e[1] - z) < e[2]);
    },
    N = W * H * NH,
    cost = new Float32Array(N),
    from = new Int32Array(N),
    px = new Float32Array(N),
    pz = new Float32Array(N),
    head = new Uint8Array(N);
  let work = 0;
  // one leg; goal(x, z) says when it is there, aim gives the direction of search
  function* leg(x, z, h, goal, aim) {
    cost.fill(1e9);
    const heap = [],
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
      },
      far = (x, z) => Math.hypot(aim[0] === null ? 0 : x - aim[0], z - aim[1]) * 0.75;
    const id0 = T.cell(x, z) * NH + h;
    if (id0 < 0) return null;
    cost[id0] = 0;
    from[id0] = -1;
    px[id0] = x;
    pz[id0] = z;
    head[id0] = 1;
    up(far(x, z), id0);
    for (let n = 0; heap.length && n < 260000; n++) {
      if (++work % 2500 === 0) yield null;
      const [f, id] = pop(),
        x = px[id],
        z = pz[id],
        h = id % NH;
      if (f > cost[id] + far(x, z) + 1e-3) continue;
      if (goal(x, z)) {
        const way = [];
        for (let i = id; i >= 0; i = from[i]) way.push([px[i], pz[i], i % NH]);
        return way.reverse();
      }
      for (let d = -1; d < 2; d++) {
        const h2 = (h + d + NH) % NH,
          a = (h + d / 2) * TURN,
          x2 = x + Math.sin(a) * STEP,
          z2 = z + Math.cos(a) * STEP;
        if (!open(x2, z2) || !open((x + x2) / 2, (z + z2) / 2)) continue;
        const c = T.cell(x2, z2),
          q = c * NH + h2,
          g =
            cost[id] +
            STEP * (0.75 + dear(x2, z2) * 0.55) * (1 - habit * Math.min(1, use[c] / 4)) +
            (d ? 0.35 : 0) +
            (d !== head[id] - 1 ? 0.25 : 0);
        if (g < cost[q] - 1e-4) {
          cost[q] = g;
          from[q] = id;
          px[q] = x2;
          pz[q] = z2;
          head[q] = d + 1;
          up(g + far(x2, z2), q);
        }
      }
    }
    return null;
  }
  const free = (z0, z1) => {
    for (let i = 0; i < 400; i++) {
      const x = X0 + rnd() * W,
        z = z0 + rnd() * (z1 - z0);
      if (open(x, z)) return [x, z];
    }
    return null;
  };
  for (let tries = 0; tries < 12; tries++) {
    const a = free(Z0 + 2, Z0 + 4);
    if (!a) return null;
    let at = [...a, 0],
      way = [at];
    const stops = [],
      calls = 1 + ((rnd() * 2.6) | 0);
    for (let i = 0, miss = 0; i < calls && miss < 6;) {
      const spots = SCENE.rover.spots,
        b = rnd() < 0.4 ? spots[(rnd() * spots.length) | 0] : free(-75, Z0 + H - 6);
      if (!b || !open(b[0], b[1]) || Math.hypot(b[0] - at[0], b[1] - at[1]) < 18) {
        miss++;
        continue;
      }
      const w = yield* leg(at[0], at[1], at[2], (x, z) => Math.hypot(x - b[0], z - b[1]) < 3, b);
      if (!w) {
        miss++;
        continue;
      }
      way = way.concat(w.slice(1));
      at = way[way.length - 1];
      if (rnd() < 0.62) stops.push([way.length - 1, 6 + rnd() * 40]);
      i++;
    }
    if (way.length < 30) continue;
    const w = yield* leg(at[0], at[1], at[2], (x, z) => z < Z0 + 3.5, [null, Z0]);
    if (!w) continue;
    way = way.concat(w.slice(1));
    // beyond the map the coast road runs on
    const pts = [],
      out = 9,
      end = way[way.length - 1],
      sway = [rnd() * 0.3 - 0.1, rnd() * 0.3 - 0.1],
      road = (p, i) => [p[0] + sway[0] * i * 1.5, Z0 + 3 - i * 11];
    for (let i = out; i > 0; i--) pts.push(...road(way[0], i));
    const lead = pts.length / 2;
    for (let i = 0; i < way.length; i++)
      if (i % 3 === 0 || i === way.length - 1) pts.push(way[i][0], way[i][1]);
    sway[0] = sway[1];
    for (let i = 1; i <= out; i++) pts.push(...road(end, i));
    return { pts, lead, stops: stops.map(([i, t]) => [lead + Math.round(i / 3), t]) };
  }
  return null;
}
let search = null;
function sendRover(way) {
  // what is driven is exactly what is stored: rounded first, then drawn
  const code = packWay(way.pts.slice(way.lead * 2 - 2, way.pts.length - way.lead * 2 + 2)),
    inner = unpackWay(code),
    pts = [
      ...way.pts.slice(0, way.lead * 2 - 2),
      ...inner,
      ...way.pts.slice(way.pts.length - way.lead * 2 + 2),
    ],
    L = lineOf(pts);
  // stops: the nearest place on the line
  L.stops = way.stops.map(([i, t]) => {
    let best = 1e9,
      at = 0;
    for (let k = 0; k < L.n; k++) {
      const d = Math.hypot(L.X[k] - pts[i * 2], L.Z[k] - pts[i * 2 + 1]);
      if (d < best) [best, at] = [d, k];
    }
    return [at * GRID, t];
  });
  const hb = SCENE.rover.base * 0.5;
  Object.assign(rover, {
    line: L,
    s: hb + 0.1,
    v: 5,
    wait: 0,
    back: false,
    printed: [0, 0],
    saved: 0,
    code: null,
  });
}

// ----- printing: small strips drawn straight onto the map of tracks
const printer =
  rover &&
  (() => {
    const fb = gl.createFramebuffer(),
      a = gl.createVertexArray(),
      b = gl.createBuffer();
    gl.bindVertexArray(a);
    gl.bindBuffer(gl.ARRAY_BUFFER, b);
    gl.enableVertexAttribArray(0);
    gl.vertexAttribPointer(0, 4, gl.FLOAT, false, 20, 0);
    gl.enableVertexAttribArray(1);
    gl.vertexAttribPointer(1, 1, gl.FLOAT, false, 20, 16);
    gl.bindVertexArray(null);
    gl.bindFramebuffer(gl.FRAMEBUFFER, fb);
    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, trackMap.t, 0);
    gl.bindFramebuffer(gl.FRAMEBUFFER, null);
    let V = [];
    return {
      stale: 0,
      // both belts along the line from s0 to s1
      add(L, s0, s1, k) {
        const half = SCENE.rover.track * 0.5,
          w = 0.72;
        for (let s = s0; s < s1 - 1e-3;) {
          const e = Math.min(s1, (Math.floor(s / GRID + 1e-3) + 1) * GRID),
            p = onLine(L, s),
            q = onLine(L, e);
          for (const g of [-half, half]) {
            const c = (o, u) => {
                const x = o.x + Math.cos(o.a) * (g + u * rover.k),
                  z = o.z - Math.sin(o.a) * (g + u * rover.k);
                return [(x - trackMap.o[0]) / trackMap.s[0], (z - trackMap.o[1]) / trackMap.s[1], u];
              },
              A = [...c(p, -w), s, k],
              B = [...c(p, w), s, k],
              C = [...c(q, w), e, k],
              D = [...c(q, -w), e, k];
            V.push(...A, ...B, ...C, ...A, ...C, ...D);
          }
          s = e;
        }
        if (V.length > 60000) this.flush();
      },
      // one boot
      foot(x, z, a, k) {
        const s = Math.sin(a),
          c = Math.cos(a),
          p = (u, v) => [
            (x + c * u * 0.135 + s * v * 0.235 - trackMap.o[0]) / trackMap.s[0],
            (z - s * u * 0.135 + c * v * 0.235 - trackMap.o[1]) / trackMap.s[1],
            10 + u,
            v,
            k,
          ],
          A = p(-1, -1),
          B = p(1, -1),
          C = p(1, 1),
          D = p(-1, 1);
        V.push(...A, ...B, ...C, ...A, ...C, ...D);
        if (V.length > 60000) this.flush();
      },
      flush() {
        if (!V.length) return;
        gl.bindFramebuffer(gl.FRAMEBUFFER, fb);
        gl.viewport(0, 0, trackMap.w, trackMap.h);
        gl.disable(gl.DEPTH_TEST);
        gl.enable(gl.BLEND);
        gl.blendFunc(gl.ONE, gl.ONE);
        gl.useProgram(PM.p);
        gl.bindVertexArray(a);
        gl.bindBuffer(gl.ARRAY_BUFFER, b);
        gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(V), gl.STREAM_DRAW);
        // the map must not be read while it is written
        gl.activeTexture(gl.TEXTURE0 + 16);
        gl.bindTexture(gl.TEXTURE_2D, null);
        gl.drawArrays(gl.TRIANGLES, 0, V.length / 5);
        gl.bindTexture(gl.TEXTURE_2D, trackMap.t);
        gl.activeTexture(gl.TEXTURE0);
        gl.disable(gl.BLEND);
        gl.bindVertexArray(null);
        V = [];
        this.stale ||= performance.now();
      },
      // smaller versions of the map follow a few times a second
      settle() {
        if (!this.stale || performance.now() - this.stale < 220) return;
        this.stale = 0;
        gl.activeTexture(gl.TEXTURE0 + 16);
        gl.generateMipmap(gl.TEXTURE_2D);
        gl.activeTexture(gl.TEXTURE0);
      },
      clear() {
        gl.activeTexture(gl.TEXTURE0 + 16);
        gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, gl.RGBA, gl.UNSIGNED_BYTE, trackMap.image);
        gl.generateMipmap(gl.TEXTURE_2D);
        gl.activeTexture(gl.TEXTURE0);
      },
    };
  })();
let replay = 0,
  replayed = 0;
if (rover) {
  rides.load();
  $('unprint').hidden = !rides.list.length && !rides.feet.length;
  $('unprint').onclick = () => {
    rides.list = [];
    rides.feet = [];
    replay = replayed = 0;
    rides.save();
    terrain.clear();
    printer.clear();
    // what the present errand has printed so far goes too, the rest of it counts again
    if (rover.line) rover.saved = rover.s;
  };
}
// earlier rides come back from the browser, a few per picture
function replayRides(n) {
  for (; replay < rides.list.length && n > 0; replay++, n--)
    try {
      const L = lineOf(unpackWay(rides.list[replay]));
      printer.add(L, 0, (L.n - 1) * GRID, 1);
    } catch {}
  for (n *= 2; replayed < rides.feet.length && n > 0; replayed++, n--)
    try {
      const L = lineOf(unpackWay(rides.feet[replayed]));
      for (let s = 0, i = 0; s < (L.n - 1) * GRID; s += 0.69 / 2, i++) {
        const p = onLine(L, s),
          o = i & 1 ? 0.1 : -0.1;
        printer.foot(p.x + Math.cos(p.a) * o, p.z - Math.sin(p.a) * o, p.a, 1);
      }
    } catch {}
}
if (rover) {
  replayRides(60);
  printer.flush();
  gl.activeTexture(gl.TEXTURE0 + 16);
  gl.generateMipmap(gl.TEXTURE_2D);
  gl.activeTexture(gl.TEXTURE0);
  printer.stale = 0;
}
// the driven part of the present way, for the store
function keepRide() {
  if (rover.back) return;
  const L = rover.line,
    [x0, z0] = trackMap.o,
    [w, h] = trackMap.s,
    pts = [];
  const from = Math.max(rover.saved, 0);
  for (let s = from; s <= rover.s + SCENE.rover.base * 0.5; s += 5.5) {
    const p = onLine(L, s);
    if (p.x > x0 - 6 && p.x < x0 + w + 6 && p.z > z0 - 6 && p.z < z0 + h + 6) pts.push(p.x, p.z);
  }
  if (pts.length < 6) return;
  const code = packWay(pts);
  if (rover.code !== null && rides.list[rides.list.length - 1] === rover.code) rides.list.pop();
  rover.code = code;
  rides.list.push(code);
  replay = rides.list.length;
  // by then the ground is worn through anyway
  if (rides.list.length > 3000) {
    rides.list.shift();
    replay--;
  }
  rides.save();
}
G0.addEventListener('pagehide', () => rover?.line && keepRide(), { signal: leash.signal });

// ----- driving
const car = { on: false, m: null, units: [], roll: 0 };
function roverStep(dt) {
  if (!rover) return;
  if (replay < rides.list.length || replayed < rides.feet.length) {
    replayRides(25);
    printer.flush();
  }
  printer.settle();
  const run = !val('stop');
  if (!rover.line) {
    car.on = false;
    if (!run || !val('rover')) return;
    if (search) {
      const q = search.next();
      if (q.done) {
        search = null;
        if (q.value) {
          sendRover(q.value);
          crewDepart();
        } else rover.next = 20;
      }
      return;
    }
    // it goes nowhere without somebody to drive it
    if ((rover.next -= dt) < 0 && driverThere()) search = findWay();
    return;
  }
  const L = rover.line,
    R = SCENE.rover,
    hb = R.base * 0.5,
    len = (L.n - 1) * GRID;
  if (run) {
    const p = onLine(L, rover.s),
      off = p.z < trackMap.o[1] ? 7.5 : 4.6;
    // slower in bends and before a stop, and never over somebody's feet
    let want = off;
    for (let a = 0; a < 14; a += 2) {
      const u = onLine(L, rover.s + a),
        w = onLine(L, rover.s + a + 2.5);
      let d = w.a - u.a;
      d = Math.abs(Math.atan2(Math.sin(d), Math.cos(d))) / 2.5;
      want = Math.min(want, Math.sqrt(0.75 / Math.max(d, 1e-3) + 1.6 * a));
    }
    const stop = L.stops[0];
    if (stop) want = Math.min(want, Math.sqrt(1.5 * Math.max(0, stop[0] - rover.s)));
    // it halts for a viewer standing in its way, and after a while goes back where it came from
    const c = S.cam;
    let blocked = false;
    if (c.y < groundAt(c.x, c.z) + 5)
      for (let a = 0; a < 24 && !blocked; a += 1.2) {
        const f = onLine(L, rover.s + hb + a);
        if (Math.hypot(c.x - f.x, c.z - f.z) > 2.7) continue;
        blocked = true;
        want = Math.min(want, Math.sqrt(2.4 * Math.max(0, a - 4)));
      }
    rover.wait = blocked && rover.v < 0.1 ? rover.wait + dt : 0;
    if (rover.wait > 30 && !rover.back) {
      keepRide();
      rover.back = true;
    }
    // the same for people; whoever stands there makes room
    for (const p of crew ? crewSeen() : []) {
      if (!p.out || Math.hypot(p.x - car.c?.[0], p.z - car.c?.[2]) > 28) continue;
      for (let a = 0; a < 16; a += 1) {
        const f = onLine(L, rover.s + hb + a);
        if (Math.hypot(p.x - f.x, p.z - f.z) > 2.3) continue;
        p.shoo = true;
        want = Math.min(want, Math.sqrt(2.4 * Math.max(0, a - 3)));
        break;
      }
    }
    if (rover.back) want = -2.5;
    if (crew && !crew.rover.seats[0]) want = 0;
    rover.v += Math.max(-1.6 * dt, Math.min(0.9 * dt, want - rover.v));
    if (stop && !rover.back && stop[0] - rover.s < 0.12) {
      rover.v = 0;
      if (!stop.seen) {
        stop.seen = true;
        crewHalt(stop);
      }
      stop[1] -= dt;
      if (stop[1] < 0 && !crewBusy()) L.stops.shift();
    }
    if (!rover.back) rover.v = Math.max(0, rover.v);
    rover.s += rover.v * dt;
    rover.dist += rover.v * dt;
    // half of the print comes from the front belts, half from the rear ones
    [rover.s + hb, rover.s - hb].forEach((s, i) => {
      if (s - rover.printed[i] < 0.4) return;
      const to = Math.floor(s / 0.4) * 0.4;
      printer.add(L, rover.printed[i], to, 0.5);
      rover.printed[i] = to;
    });
    printer.flush();
    if ((rover.keep = (rover.keep ?? 0) + dt) > 10) {
      rover.keep = 0;
      keepRide();
    }
    if (rover.s > len - hb - 0.5 || (rover.back && rover.s < hb + 0.5)) {
      keepRide();
      terrain.wear(L);
      rover.line = null;
      car.on = false;
      crewGone();
      // fewer errands at night
      rover.next =
        (R.pause[0] + Math.random() ** 1.6 * (R.pause[1] - R.pause[0])) * (crew && limit() < 2 ? 2.4 : 1);
      return;
    }
  }
  poseRover(L, hb);
}
// each track unit follows the ground on its own, the body rests on all four
function poseRover(L, hb) {
  const k = rover.k,
    ends = [onLine(L, rover.s + hb), onLine(L, rover.s - hb)],
    half = SCENE.rover.track * 0.5,
    y = [];
  car.units = [];
  ends.forEach((p, i) => {
    const f = [Math.sin(p.a), Math.cos(p.a)];
    for (const s of [-1, 1]) {
      // +x of the vehicle lies to the left of where it faces
      const x = p.x + f[1] * s * half,
        z = p.z - f[0] * s * half,
        g = (groundAt(x + f[0] * 0.8, z + f[1] * 0.8) + groundAt(x - f[0] * 0.8, z - f[1] * 0.8)) / 2 - 0.09,
        t = (groundAt(x + f[0], z + f[1]) - groundAt(x - f[0], z - f[1])) / 2,
        l = Math.hypot(1, t),
        d = [f[0] / l, t / l, f[1] / l],
        X = [f[1], 0, -f[0]],
        U = [d[1] * X[2] - d[2] * X[1], d[2] * X[0] - d[0] * X[2], d[0] * X[1] - d[1] * X[0]],
        e = i ? -1 : 1;
      y.push(g);
      car.units.push({
        m: [...X.map(v => v * k * s), 0, ...U.map(v => v * k), 0, ...d.map(v => v * k * e), 0, x, g, z, 1],
        dir: e,
      });
    }
  });
  const [a, b] = ends,
    n = Math.hypot(a.x - b.x, a.z - b.z) || 1,
    shake = Math.min(1, rover.v / 4) * 0.004,
    F = [
      (a.x - b.x) / n,
      ((y[0] + y[1]) / 2 - (y[2] + y[3]) / 2) / n + Math.sin(rover.dist * 2.1) * shake,
      (a.z - b.z) / n,
    ],
    fl = Math.hypot(...F),
    Z = F.map(v => v / fl),
    roll = ((y[1] - y[0] + y[3] - y[2]) / 2 / SCENE.rover.track) * 0.8 + Math.sin(rover.dist * 1.37) * shake,
    X0 = [Z[2], 0, -Z[0]],
    xl = Math.hypot(X0[0], roll, X0[2]),
    X = [X0[0] / xl, roll / xl, X0[2] / xl],
    U = [Z[1] * X[2] - Z[2] * X[1], Z[2] * X[0] - Z[0] * X[2], Z[0] * X[1] - Z[1] * X[0]],
    mid = SCENE.rover.mid * k,
    c = [
      (a.x + b.x) / 2,
      y.reduce((p, q) => p + q) / 4 + Math.sin(rover.dist * 1.8) * shake * 2,
      (a.z + b.z) / 2,
    ],
    o = c.map((v, i) => v - Z[i] * mid);
  Object.assign(car, { on: true, X, U, Z, c, o });
  car.m = [...X.map(v => v * k), 0, ...U.map(v => v * k), 0, ...Z.map(v => v * k), 0, ...o, 1];
  car.at = q => o.map((v, i) => v + (X[i] * q[0] + U[i] * q[1] + Z[i] * q[2]) * k);
}
function drawRover(U) {
  if (!car.on) return;
  const d = car.c.map((v, i) => v - [S.cam.x, S.cam.y, S.cam.z][i]);
  if (dot(d, B.f) < -8) return;
  const { car: q, belt, wheels, shoes, pitch } = meshes;
  gl.bindVertexArray(q.a);
  gl.vertexAttrib4f(4, 0, 8, 0, 1);
  gl.uniform4fv(U['belt[0]'], belt);
  gl.uniform3fv(U['wheel[0]'], wheels);
  gl.uniform1f(U.car, 1);
  gl.uniformMatrix4fv(U.Mm, false, car.m);
  gl.drawArrays(gl.TRIANGLES, q.list[0].first, q.list[0].n);
  gl.uniform1f(U.car, 2);
  for (const t of car.units) {
    const run = (rover.dist / rover.k) * t.dir,
      n = shoes * pitch;
    gl.uniformMatrix4fv(U.Mm, false, t.m);
    // shoes: how many places on; wheels: metres rolled
    gl.uniform3f(U.roll, (((run % n) + n) % n) / pitch, run % 4000, shoes);
    gl.drawArrays(gl.TRIANGLES, q.list[1].first, q.list[1].n);
  }
  gl.uniform1f(U.car, 0);
}
// what the shaders need to know for headlamps and shadow
function roverLight(U) {
  if (!U.hPos && !U.hBox) return;
  const k = car.on ? cur.lamp : 0;
  if (U.hPos) gl.uniform4f(U.hPos, ...(car.on ? car.at([0, 2.3, 5.5]) : [0, 0, 0]), k * 230);
  if (U.hDir && car.on) {
    const d = car.Z.map((v, i) => v - car.U[i] * 0.13),
      l = Math.hypot(...d);
    gl.uniform3f(U.hDir, ...d.map(v => v / l));
  }
  if (U.hBox) gl.uniform4f(U.hBox, ...(car.on ? car.c : [0, 0, 0]), car.on ? 1 : 0);
  if (U.hTurn && car.on) gl.uniform2f(U.hTurn, car.Z[0], car.Z[2]);
}
// nobody walks through it
function besideRover(c) {
  if (!car.on) return;
  const k = rover.k,
    d = [c.x - car.c[0], c.y - car.c[1], c.z - car.c[2]],
    x = d[0] * car.X[0] + d[2] * car.X[2],
    z = d[0] * car.Z[0] + d[2] * car.Z[2],
    hx = 2.5 * k + 0.5,
    hz = 5.0 * k + 0.5;
  if (d[1] > 5 * k || d[1] < -1 || Math.abs(x) > hx || Math.abs(z) > hz) return;
  const p =
    hx - Math.abs(x) < hz - Math.abs(z)
      ? [(hx - Math.abs(x)) * Math.sign(x || 1), 0]
      : [0, (hz - Math.abs(z)) * Math.sign(z || 1)];
  c.x += car.X[0] * p[0] + car.Z[0] * p[1];
  c.z += car.X[2] * p[0] + car.Z[2] * p[1];
}
let motor = null;
function roverSound() {
  if (!rover || !au || !$('snd').checked) return;
  if (motor?.x !== au.x) {
    const x = au.x,
      g = x.createGain(),
      f = x.createBiquadFilter(),
      s = x.createBufferSource(),
      w = x.createGain(),
      o = x.createOscillator(),
      og = x.createGain();
    s.buffer = au.brown;
    s.loop = true;
    f.type = 'lowpass';
    f.frequency.value = 140;
    f.Q.value = 1.1;
    o.type = 'triangle';
    o.frequency.value = 38;
    og.gain.value = 0.16;
    w.gain.value = 0.9;
    g.gain.value = 0;
    s.connect(w).connect(f);
    o.connect(og).connect(f);
    f.connect(g).connect(au.master);
    s.start();
    o.start();
    motor = { x, g, f, o };
  }
  const t = au.x.currentTime,
    d = car.on ? Math.hypot(S.cam.x - car.c[0], S.cam.y - car.c[1], S.cam.z - car.c[2]) : 999,
    v = Math.abs(rover.v) / 5;
  motor.g.gain.setTargetAtTime(
    car.on && !val('stop') ? (0.75 / (1 + (d / 13) ** 1.7)) * (0.5 + 0.5 * v) * (inside(S.cam) ? 0.2 : 1) : 0,
    t,
    0.5,
  );
  motor.o.frequency.setTargetAtTime(30 + 13 * v, t, 0.6);
  motor.f.frequency.setTargetAtTime(105 + 130 * v + 260 / (1 + d / 8), t, 0.6);
}
if (rover) setInterval(roverSound, 200);
