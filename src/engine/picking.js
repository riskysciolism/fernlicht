// ----- picking and collision
const pickable = p => p[1] === 2 || p[1] === 3 || p[1] === 7;
function pick(mx, my) {
  const q = cv.getBoundingClientRect(),
    X = (((mx - q.left) / q.width) * 2 - 1) * B.tx,
    Y = (1 - ((my - q.top) / q.height) * 2) * B.ty,
    d = [0, 1, 2].map(i => B.fr[i] + B.r[i] * X + B.u[i] * Y),
    l = Math.hypot(...d);
  d.forEach((v, i) => (d[i] = v / l));
  const o = [S.cam.x, S.cam.y, S.cam.z];
  let best = 1e9,
    hit = null;
  for (const p of prims) {
    const bx = p[0] === 2,
      g = (bx ? 0 : p[8]) + (pickable(p) ? 0.2 : 0);
    let O = o,
      Q = d,
      lo,
      hi;
    if (bx) {
      const A = axes(p),
        r = [o[0] - p[2], o[1] - p[3], o[2] - p[4]];
      O = A.map(a => dot(a, r));
      Q = A.map(a => dot(a, d));
      lo = [-p[5], -p[6], -p[7]];
      hi = [p[5], p[6], p[7]];
    } else {
      lo = [0, 1, 2].map(i => Math.min(p[2 + i], p[5 + i]));
      hi = [0, 1, 2].map(i => Math.max(p[2 + i], p[5 + i]));
    }
    let a = 0,
      b = best;
    for (let i = 0; i < 3; i++) {
      let u = (lo[i] - g - O[i]) / Q[i],
        v = (hi[i] + g - O[i]) / Q[i];
      if (u > v) [u, v] = [v, u];
      a = Math.max(a, u);
      b = Math.min(b, v);
    }
    if (a <= b && a > 0 && a < best && (bx || pickable(p) || (p[2] === p[5] && p[4] === p[7]))) {
      best = a;
      hit = p;
    }
  }
  return hit && pickable(hit) ? hit : null;
}
function collide(c) {
  for (const p of prims) {
    if (p[0] === 1) {
      if (p[8] < 0.1) continue;
      const b = [p[5] - p[2], p[6] - p[3], p[7] - p[4]],
        a = [c.x - p[2], c.y - p[3], c.z - p[4]],
        t = Math.max(
          0,
          Math.min(1, (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) / (b[0] ** 2 + b[1] ** 2 + b[2] ** 2 || 1)),
        ),
        d = a.map((v, i) => v - b[i] * t),
        l = Math.hypot(...d),
        m = p[8] + (p[8] < 0.1 ? 0 : 0.45);
      if (p[8] >= 0.1 && l < m && l > 0) {
        c.x += (d[0] / l) * (m - l);
        c.y += (d[1] / l) * (m - l);
        c.z += (d[2] / l) * (m - l);
      }
    } else {
      const g = 0.45,
        r = [c.x - p[2], c.y - p[3], c.z - p[4]];
      if (dot(r, r) > (p[5] + p[6] + p[7] + 1) ** 2) continue;
      const A = axes(p);
      let m = 1e9,
        k = 0,
        sg = 1;
      for (let i = 0; i < 3; i++) {
        const l = dot(A[i], r),
          e = p[5 + i] + g - Math.abs(l);
        if (e < m) {
          m = e;
          k = i;
          sg = l < 0 ? -1 : 1;
        }
      }
      if (m > 0) {
        c.x += A[k][0] * m * sg;
        c.y += A[k][1] * m * sg;
        c.z += A[k][2] * m * sg;
      }
    }
  }
  SCENE.bounds(c, floorAt);
}
