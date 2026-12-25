// ----- faceted parts: stored once in scene.json, set in place here; drawn with the shader of the solids
const meshes = (() => {
  const src = sceneData.m;
  if (!src) return null;
  const parts = src.parts.map(p => new DataView(Uint8Array.from(atob(p.d), c => c.charCodeAt(0)).buffer)),
    SIZE = 35;
  // writes one part; m places it for good, without m it stays in its own coordinates and the shader moves it
  const write = (V, o, k, m) => {
    const d = parts[k],
      big = m ? Math.hypot(m[0], m[1], m[2]) : 1, // placed larger than stored
      q = [0, 0, 0],
      n = [0, 0, 0],
      lo = [1e9, 1e9, 1e9],
      hi = [-1e9, -1e9, -1e9];
    for (let t = 0, i = 0; t < src.parts[k].n; t++, i += SIZE) {
      // 3 glows; 13 is cab glass: it looks into the cab, so it needs the turn of the vehicle and places in its own coordinates
      const mat = d.getUint8(i),
        tag = d.getUint8(i + 4),
        glass = mat === 13,
        glow = mat === 3,
        shoe = tag > 0 && tag < 100 ? src.belt[tag - 1] : null,
        col = glass
          ? m
            ? [m[6], m[8], 1]
            : [0, 1, 1]
          : [1, 2, 3].map(j => (d.getUint8(i + j) / 255) ** 2 * (glow ? 16 : 1)),
        a = [6, 7, 8].map(x =>
          Math.abs(d.getInt8(i + 5 + x) + d.getInt8(i + 15 + x) + d.getInt8(i + 25 + x)),
        ),
        // surface coordinates: the two directions the facet does not face
        [u, v] = a[0] > a[1] && a[0] > a[2] ? [2, 1] : a[1] > a[2] ? [0, 2] : [0, 1];
      for (let j = 0; j < 3; j++) {
        const b = i + 5 + j * 10;
        for (let x = 0; x < 3; x++) {
          q[x] = d.getInt16(b + x * 2, true) / 1000;
          n[x] = d.getInt8(b + 6 + x) / 127;
        }
        const su = q[u],
          sv = q[v];
        if (m && shoe) {
          // a shoe lies in its own frame: across, outwards, along the belt
          const [y, z, ty, tz] = shoe,
            [, h, s] = q,
            [, nh, ns] = n;
          q[1] = y + tz * h + ty * s;
          q[2] = z - ty * h + tz * s;
          n[1] = tz * nh + ty * ns;
          n[2] = -ty * nh + tz * ns;
        }
        for (let x = 0; x < 3; x++) {
          const w = m ? q[0] * m[x] + q[1] * m[3 + x] + q[2] * m[6 + x] + m[9 + x] : q[x];
          V[o + x] = w;
          lo[x] = Math.min(lo[x], w);
          hi[x] = Math.max(hi[x], w);
          V[o + 4 + x] = m ? (n[0] * m[x] + n[1] * m[3 + x] + n[2] * m[6 + x]) / big : n[x];
        }
        V[o + 3] = mat;
        V[o + 7] = glass ? q[0] : su;
        V[o + 8] = glass ? q[1] : sv;
        // from 2000 on this place tells the shader which moving piece the point belongs to
        V[o + 9] = glass ? q[2] : m ? 1e3 : 2e3 + tag;
        V[o + 10] = d.getUint8(b + 9) / 250;
        V[o + 11] = 1e3;
        V.set(col, o + 12);
        V[o + 15] = glow ? 1 : 500;
        o += 16;
      }
    }
    return { c: lo.map((v, i) => (v + hi[i]) / 2), r: Math.hypot(...lo.map((v, i) => hi[i] - v)) / 2 };
  };
  const place = list => {
    const V = new Float32Array(list.reduce((n, q) => n + src.parts[q[0]].n, 0) * 48),
      out = [];
    let first = 0;
    for (const [k, ...m] of list) {
      const n = src.parts[k].n * 3;
      out.push({ first, n, ...write(V, first * 16, k, m.length ? m : null) });
      first += n;
    }
    const a = gl.createVertexArray();
    gl.bindVertexArray(a);
    buf(V);
    for (let i = 0; i < 4; i++) {
      gl.enableVertexAttribArray(i);
      gl.vertexAttribPointer(i, 4, gl.FLOAT, false, 64, i * 16);
    }
    gl.bindVertexArray(null);
    return { a, list: out };
  };
  const still = place(src.at);
  still.place = place;
  // the vehicle that drives: its body and one track unit, drawn four times
  if (src.car?.[0] >= 0) {
    still.car = place(src.car.map(k => [k]));
    still.belt = new Float32Array(36 * 4);
    src.belt.forEach((q, i) => still.belt.set(q, i * 4));
    still.wheels = new Float32Array(10 * 3);
    src.wheels.forEach((q, i) => still.wheels.set(q, i * 3));
    still.shoes = src.belt.length;
    still.pitch = src.pitch;
  }
  // people: the figure, four packs, opening and leaf of the cab door, two sliding doors, a lobby
  if (src.crew) still.folk = place([...src.crew, ...src.hatch, ...src.doors].map(k => [k]));
  return still;
})();
