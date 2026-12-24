// ----- smooth solids: a rounded profile turned around an axis; every panel keeps its own tone
const solids = (() => {
  const V = [],
    out = [],
    h1 = (a, b) => {
      const x = Math.sin(a * 127.1 + b * 311.7) * 43758.5453;
      return x - Math.floor(x);
    };
  solidData.forEach((q, id) => {
    const [c, d, e, prof, closed, a0, a1, seg, pan, mat, col, vary, rim] = q,
      g = [d[1] * e[2] - d[2] * e[1], d[2] * e[0] - d[0] * e[2], d[0] * e[1] - d[1] * e[0]].map(v => -v),
      n = prof.length,
      m = closed ? n : n - 1;
    // the profile becomes strips: straight runs and small arcs with bending normals
    const run = [];
    for (let i = 0; i < m; i++) {
      const a = prof[i],
        b = prof[(i + 1) % n],
        l = Math.hypot(b[0] - a[0], b[1] - a[1]);
      run.push({ a, b, l, u: [(b[0] - a[0]) / l, (b[1] - a[1]) / l] });
    }
    const cut = i => {
      const p = prof[(i + n) % n][2];
      if (!p || (!closed && (i === 0 || i === n - 1))) return 0;
      return Math.min(p, 0.45 * run[(i - 1 + m) % m].l, 0.45 * run[i % m].l);
    };
    const rows = [];
    let sv = 0;
    for (let i = 0; i < m; i++) {
      const r = run[i],
        c0 = cut(i),
        c1 = cut(i + 1),
        N = [r.u[1], -r.u[0]],
        at = t => [r.a[0] + r.u[0] * t, r.a[1] + r.u[1] * t],
        w0 = c0 > 0.3 ? 0.35 : 0,
        w1 = c1 > 0.3 ? 0.35 : 0,
        L = r.l - c0 - c1;
      rows.push([at(c0), at(r.l - c1), N, N, sv, sv + L, w0, w0 + L, w0 + L + w1, i]);
      sv += L;
      if (c1 > 0) {
        const o = run[(i + 1) % m],
          N2 = [o.u[1], -o.u[0]],
          p = r.b,
          A = at(r.l - c1),
          B = [p[0] + o.u[0] * c1, p[1] + o.u[1] * c1],
          k = c1 > 0.6 ? 5 : c1 > 0.2 ? 3 : c1 > 0.06 ? 2 : 1,
          pt = t => [
            (1 - t) ** 2 * A[0] + 2 * t * (1 - t) * p[0] + t * t * B[0],
            (1 - t) ** 2 * A[1] + 2 * t * (1 - t) * p[1] + t * t * B[1],
          ],
          nm = t => {
            const x = N[0] * (1 - t) + N2[0] * t,
              y = N[1] * (1 - t) + N2[1] * t,
              l = Math.hypot(x, y) || 1;
            return [x / l, y / l];
          },
          v = c1 > 0.3 ? 0.35 : c1 * 0.4;
        for (let j = 0; j < k; j++) {
          const s = (c1 * 1.6) / k;
          rows.push([pt(j / k), pt((j + 1) / k), nm(j / k), nm((j + 1) / k), sv, sv + s, v, v, v * 2, i]);
          sv += s;
        }
      }
    }
    const R = Math.max(...prof.map(p => p[0])),
      full = a1 - a0 > 6.28,
      per = Math.max(1, Math.round(seg / pan)),
      S = per * pan,
      first = V.length / 16;
    const put = (a, p, N, u, s, wp, v, len, up, t, f) => {
      const x = Math.cos(a),
        y = Math.sin(a),
        P = [0, 1, 2].map(i => c[i] + d[i] * p[1] + (e[i] * x + g[i] * y) * p[0]),
        Q = f || [0, 1, 2].map(i => d[i] * N[1] + (e[i] * x + g[i] * y) * N[0]);
      V.push(...P, mat, ...Q, u, s, wp, v, len, ...t, up);
    };
    const W = ((a1 - a0) / pan) * R,
      off = id * 7.3;
    for (let k = 0; k < S; k++) {
      const a = a0 + ((a1 - a0) * k) / S,
        b = a0 + ((a1 - a0) * (k + 1)) / S,
        P = (k / per) | 0,
        ua = ((k % per) / per) * W,
        ub = (((k % per) + 1) / per) * W;
      for (const r of rows) {
        const f = 1 - vary / 2 + vary * h1(P + id * 13, r[9]),
          t = col.map(v => v * f),
          A = a * R + off,
          Bb = b * R + off;
        put(a, r[0], r[2], A, r[4], W, r[6], r[8], ua, t);
        put(b, r[0], r[2], Bb, r[4], W, r[6], r[8], ub, t);
        put(b, r[1], r[3], Bb, r[5], W, r[7], r[8], ub, t);
        put(a, r[1], r[3], A, r[5], W, r[7], r[8], ua, t);
      }
    }
    if (rim)
      for (const [a, s] of [
        [a0, -1],
        [a1, 1],
      ]) {
        const x = Math.cos(a),
          y = Math.sin(a),
          T = [0, 1, 2].map(i => (-e[i] * y + g[i] * x) * s);
        for (const r of rows) {
          const q = (p, N) => [p[0] - N[0] * rim, p[1] - N[1] * rim];
          for (const [p, h] of [
            [r[0], 0],
            [r[1], 0],
            [q(r[1], r[3]), rim],
            [q(r[0], r[2]), rim],
          ])
            put(a, p, r[2], h, r[4], 1e3, h, rim * 2, 500, col, T);
        }
      }
    const cnt = V.length / 16 - first;
    let lo = [1e9, 1e9, 1e9],
      hi = [-1e9, -1e9, -1e9];
    for (let i = first; i < first + cnt; i++)
      for (let j = 0; j < 3; j++) {
        const v = V[i * 16 + j];
        lo[j] = Math.min(lo[j], v);
        hi[j] = Math.max(hi[j], v);
      }
    out.push({
      first: (first / 4) * 6,
      n: (cnt / 4) * 6,
      c: lo.map((v, i) => (v + hi[i]) / 2),
      r: Math.hypot(...lo.map((v, i) => hi[i] - v)) / 2,
    });
  });
  const nq = V.length / 64,
    ix = new Uint32Array(nq * 6);
  for (let i = 0; i < nq; i++)
    ix.set(
      [0, 1, 2, 0, 2, 3].map(v => v + i * 4),
      i * 6,
    );
  const a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(new Float32Array(V));
  for (let i = 0; i < 4; i++) {
    gl.enableVertexAttribArray(i);
    gl.vertexAttribPointer(i, 4, gl.FLOAT, false, 64, i * 16);
  }
  buf(ix, gl.ELEMENT_ARRAY_BUFFER);
  gl.bindVertexArray(null);
  return { a, list: out, n: nq * 2 };
})();
function drawSolids(e) {
  gl.vertexAttrib4f(4, 0, 8, 0, 1);
  const Z = e && B,
    kx = Z && Math.hypot(1, B.tx),
    ky = Z && Math.hypot(1, B.ty),
    seen = q => {
      if (!Z) return true;
      const v = [q.c[0] - e[0], q.c[1] - e[1], q.c[2] - e[2]],
        w = dot(v, B.f);
      return (
        w >= -q.r &&
        Math.abs(dot(v, B.r)) <= w * B.tx + q.r * kx &&
        Math.abs(dot(v, B.uq)) <= w * B.ty + q.r * (ky + Math.abs(B.ts))
      );
    };
  gl.bindVertexArray(solids.a);
  for (const q of solids.list) if (seen(q)) gl.drawElements(gl.TRIANGLES, q.n, gl.UNSIGNED_INT, q.first * 4);
  if (!meshes) return;
  gl.bindVertexArray(meshes.a);
  for (const q of meshes.list) if (seen(q)) gl.drawArrays(gl.TRIANGLES, q.first, q.n);
}

// every voxel knows its three strongest lamps and their shares, so one lamp's light can be taken out
const lampOn = new Uint8Array(256).fill(1),
  lut = (() => {
    const t = [];
    for (let f = 0; f <= 24; f++) {
      const r = (t[f] = new Uint8Array(256));
      for (let v = 0; v < 256; v++)
        r[v] = Math.round((Math.log2(1 + ((2 ** ((v / 255) * 13) - 1) * f) / 24) / 13) * 255);
    }
    return t;
  })(),
  lit = vol[0].slice();
