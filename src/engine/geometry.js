// ----- geometry: instanced boxes, thick and thin capsules
const buf = (d, t = gl.ARRAY_BUFFER) => {
  const b = gl.createBuffer();
  gl.bindBuffer(t, b);
  gl.bufferData(t, d, gl.STATIC_DRAW);
  return b;
};
const boxV = [];
for (let f = 0; f < 6; f++) {
  const a = f >> 1,
    s = f & 1;
  for (const [u, v] of [
    [0, 0],
    [1, 0],
    [1, 1],
    [0, 0],
    [1, 1],
    [0, 1],
  ]) {
    const p = [0, 0, 0];
    p[a] = s;
    p[(a + 1) % 3] = u;
    p[(a + 2) % 3] = v;
    boxV.push(...p, f);
  }
}
// the same box with broken edges: every corner has one point per face, faces shrink and strips round them off
const bevV = (() => {
  const o = [],
    P = (c, a) => [c & 1, (c >> 1) & 1, (c >> 2) & 1, a * 2 + ((c >> a) & 1) + 8],
    tri = (...p) => p.forEach(q => o.push(...q));
  for (let a = 0; a < 3; a++) {
    const u = 1 << ((a + 1) % 3),
      w = 1 << ((a + 2) % 3);
    for (const s of [0, 1 << a]) {
      const q = [s, s | u, s | u | w, s | w].map(c => P(c, a));
      tri(q[0], q[1], q[2], q[0], q[2], q[3]);
    }
    const A = (a + 1) % 3,
      B = (a + 2) % 3;
    for (let k = 0; k < 4; k++) {
      const c = (k & 1 ? 1 << A : 0) | (k & 2 ? 1 << B : 0),
        d = c | (1 << a);
      tri(P(c, A), P(d, A), P(d, B), P(c, A), P(d, B), P(c, B));
    }
  }
  for (let c = 0; c < 8; c++) tri(P(c, 0), P(c, 1), P(c, 2));
  return o;
})();
const cylV = n => {
  const o = [],
    at = (q, k) => {
      const a = (k / n) * 2 * Math.PI;
      return [q[0] * Math.cos(a), q[0] * Math.sin(a), q[1], q[2]];
    },
    R = [
      [0, -1, 0],
      [0.91, -1, 0],
      [1, 0, 2],
      [1, 0, 3],
      [0.91, 1, 1],
      [0, 1, 1],
    ];
  for (let i = 0; i < 5; i++)
    for (let k = 0; k < n; k++) {
      const a = at(R[i], k),
        b = at(R[i], k + 1),
        c = at(R[i + 1], k),
        d = at(R[i + 1], k + 1);
      if (i) o.push(...a, ...b, ...d);
      if (i < 4) o.push(...a, ...d, ...c);
    }
  return o;
};
const caps = (n, rings) => {
  const o = [],
    R = [];
  for (let i = 0; i <= rings; i++) {
    const a = -Math.PI / 2 + ((Math.PI / 2) * i) / rings;
    R.push([Math.cos(a), Math.sin(a), 0]);
  }
  for (let i = 0; i <= rings; i++) {
    const a = ((Math.PI / 2) * i) / rings;
    R.push([Math.cos(a), Math.sin(a), 1]);
  }
  const at = (r, k) => {
    const a = (k / n) * 2 * Math.PI;
    return [r[0] * Math.cos(a), r[0] * Math.sin(a), r[1], r[2]];
  };
  for (let i = 0; i < R.length - 1; i++)
    for (let k = 0; k < n; k++) {
      const a = at(R[i], k),
        b = at(R[i], k + 1),
        c = at(R[i + 1], k),
        d = at(R[i + 1], k + 1);
      o.push(...a, ...b, ...d, ...a, ...d, ...c);
    }
  return o;
};
const dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2],
  axes = p =>
    (p.ax ??= (() => {
      const s = Math.sin(p[12]),
        c = Math.cos(p[12]),
        a = Math.sin(p[13]),
        b = Math.cos(p[13]);
      return [
        [c, 0, -s],
        [s * a, b, c * a],
        [s * b, -a, c * b],
      ];
    })());
// boxes whose faces share a plane get different ranks, smaller ones on top, so they never flicker through each other
{
  const bs = prims
    .filter(p => p[0] === 2)
    .map(p => ({ p, R: Math.hypot(p[5], p[6], p[7]), l: 0 }))
    .sort((a, b) => b.R - a.R);
  const share = (p, q, r) => {
    const A = axes(p),
      Q = axes(q),
      d = [0, 0, 0],
      gap = [0, 0, 0];
    for (let k = 0; k < 3; k++) {
      d[k] = dot(A[k], r);
      let e = p[5 + k];
      for (let n = 0; n < 3; n++) e += q[5 + n] * Math.abs(dot(A[k], Q[n]));
      gap[k] = e - Math.abs(d[k]);
      if (gap[k] < -0.005) return false;
    }
    for (let k = 0; k < 3; k++) {
      if (gap[(k + 1) % 3] < 0.02 || gap[(k + 2) % 3] < 0.02) continue;
      for (let n = 0; n < 3; n++)
        if (Math.abs(dot(A[k], Q[n])) > 0.9999) {
          const t = q[5 + n] - p[5 + k];
          if (Math.abs(d[k] + t) < 0.004 || Math.abs(d[k] - t) < 0.004) return true;
        }
    }
    return false;
  };
  for (let i = 0; i < bs.length; i++) {
    const b = bs[i],
      p = b.p,
      used = new Set();
    let top = -1;
    for (let j = 0; j < i; j++) {
      const o = bs[j],
        q = o.p,
        x = q[2] - p[2],
        y = q[3] - p[3],
        z = q[4] - p[4],
        s = b.R + o.R;
      if (x * x + y * y + z * z < s * s && share(p, q, [x, y, z])) {
        used.add(o.l);
        top = Math.max(top, o.l);
      }
    }
    let l = top + 1;
    if (l > 9) {
      l = 0;
      while (used.has(l) && l < 16) l++;
    }
    b.l = p.rank = l;
  }
}
// each set: mesh, which parts it draws, and a finer mesh for the parts close by
const pill = p => p[0] === 1 && !p[13] && !p[15];
const sets = [
  [boxV, p => p[0] === 2 && !p[15], bevV],
  [LITE ? caps(16, 3) : caps(32, 4), p => pill(p) && p[8] >= 0.8, LITE && caps(32, 4)],
  [LITE ? caps(8, 1) : caps(16, 2), p => pill(p) && p[8] < 0.8 && p[8] >= 0.2, LITE && caps(16, 2)],
  [LITE ? caps(4, 1) : caps(6, 1), p => pill(p) && p[8] < 0.2, LITE && caps(6, 1)],
  [LITE ? cylV(12) : cylV(28), p => p[0] === 1 && p[13] && !p[15], LITE && cylV(28)],
].map(([v, f, close], si) => {
  const ps = prims.filter(f),
    c = ps.length,
    d = new Float32Array(c * 14),
    b = new Float32Array(c * 5);
  ps.forEach((p, i) => {
    const bx = p[0] === 2;
    d.set(
      [
        p[2],
        p[3],
        p[4],
        p[1],
        p[5],
        p[6],
        p[7],
        bx ? -1 - p.rank : p[8],
        p[9],
        p[10],
        p[11],
        p[1] === 8 ? p[8] : 1,
        bx ? p[12] : p[13] ? 1 : 0,
        bx ? p[13] : 9,
      ],
      i * 14,
    );
    if (bx) {
      const h = [p[5], p[6], p[7]].sort((a, b) => a - b);
      b.set([p[2], p[3], p[4], Math.hypot(...h), h[1]], i * 5);
    } else
      b.set(
        [
          (p[2] + p[5]) / 2,
          (p[3] + p[6]) / 2,
          (p[4] + p[7]) / 2,
          Math.hypot(p[5] - p[2], p[6] - p[3], p[7] - p[4]) / 2 + p[8],
          p[8] * 1.6,
        ],
        i * 5,
      );
    p.at = [si, i * 14 + 11];
  });
  const mesh = v => buf(new Float32Array(v)),
    vb = mesh(v),
    vao = (ib, vb) => {
      const a = gl.createVertexArray();
      gl.bindVertexArray(a);
      gl.bindBuffer(gl.ARRAY_BUFFER, vb);
      gl.enableVertexAttribArray(0);
      gl.vertexAttribPointer(0, 4, gl.FLOAT, false, 0, 0);
      gl.bindBuffer(gl.ARRAY_BUFFER, ib);
      for (let i = 0; i < 4; i++) {
        gl.enableVertexAttribArray(i + 1);
        gl.vertexAttribPointer(i + 1, i < 3 ? 4 : 2, gl.FLOAT, false, 56, i * 16);
        gl.vertexAttribDivisor(i + 1, 1);
      }
      return a;
    };
  const ib = buf(d),
    db = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, db);
  gl.bufferData(gl.ARRAY_BUFFER, d.byteLength, gl.DYNAMIC_DRAW);
  return {
    a: vao(ib, vb),
    va: vao(db, vb),
    near: close ? vao(db, mesh(close)) : null,
    nn: close ? close.length / 4 : 0,
    m0: 0,
    db,
    d,
    b,
    o: new Float32Array(c * 14),
    bin: new Uint8Array(c),
    n: v.length / 4,
    c,
    m: c,
  };
});
// keep what is in view and big enough to see, nearest first so hidden pixels are skipped early
let seenFrom = null,
  dirty = true;
redo = () => (dirty = true);
const bins = new Int32Array(33);
function cull(e) {
  const { f, r, uq: u, tx, ty } = B;
  if (
    !dirty &&
    seenFrom &&
    seenFrom.a === tx &&
    Math.hypot(e[0] - seenFrom.e[0], e[1] - seenFrom.e[1], e[2] - seenFrom.e[2]) < 0.35 &&
    dot(f, seenFrom.f) > 0.99985
  )
    return;
  dirty = false;
  seenFrom = { e: [...e], f: [...f], a: tx };
  const kx = Math.hypot(1, tx),
    ky = Math.hypot(1, ty),
    tiny = ((ty * 2) / (LITE ? Math.max(tg.h, 1200) : tg.h)) * 0.3;
  for (const q of sets) {
    const { b, d, o, bin, c } = q;
    bins.fill(0);
    for (let i = 0, j = 0; i < c; i++, j += 5) {
      const x = b[j] - e[0],
        y = b[j + 1] - e[1],
        z = b[j + 2] - e[2],
        R = b[j + 3] + 0.5,
        w = x * f[0] + y * f[1] + z * f[2];
      bin[i] = 255;
      if (w < -R) continue;
      const ex = w * 0.02 + 0.4;
      if (
        Math.abs(x * r[0] + y * r[1] + z * r[2]) > w * tx + R * kx + ex ||
        Math.abs(x * u[0] + y * u[1] + z * u[2]) > w * ty + R * (ky + Math.abs(B.ts)) + ex
      )
        continue;
      const l = Math.max(0, Math.sqrt(x * x + y * y + z * z) - R);
      if (b[j + 4] < l * tiny) continue;
      const k = Math.min(31, (Math.log2(l + 1) * 4) | 0);
      bin[i] = k;
      bins[k + 1]++;
    }
    for (let k = 0; k < 32; k++) bins[k + 1] += bins[k];
    q.m = bins[32];
    for (let i = 0; i < c; i++) {
      const k = bin[i];
      if (k === 255) continue;
      const t = bins[k]++ * 14,
        s = i * 14;
      for (let n = 0; n < 14; n++) o[t + n] = d[s + n];
    }
    gl.bindBuffer(gl.ARRAY_BUFFER, q.db);
    gl.bufferSubData(gl.ARRAY_BUFFER, 0, o, 0, q.m * 14);
    // the list runs from near to far: its first part gets the finer mesh, the rest the plain one
    if (q.near) {
      q.m0 = LITE ? bins[14] : fine() ? bins[21] : 0;
      gl.bindVertexArray(q.va);
      for (let i = 0; i < 4; i++)
        gl.vertexAttribPointer(i + 1, i < 3 ? 4 : 2, gl.FLOAT, false, 56, q.m0 * 56 + i * 16);
      gl.bindVertexArray(null);
    }
  }
}
const fine = () => $('qual').value !== 'low';
