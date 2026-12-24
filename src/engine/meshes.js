// ----- faceted parts: stored once in scene.json, set in place here; drawn with the shader of the solids
const meshes = (() => {
  const src = sceneData.m;
  if (!src) return null;
  const parts = src.parts.map(p => Uint8Array.from(atob(p.d), c => c.charCodeAt(0))),
    total = src.at.reduce((n, q) => n + src.parts[q[0]].n, 0),
    V = new Float32Array(total * 48),
    list = [];
  let o = 0;
  for (const [k, ...m] of src.at) {
    const d = new DataView(parts[k].buffer),
      first = o / 16,
      lo = [1e9, 1e9, 1e9],
      hi = [-1e9, -1e9, -1e9],
      q = [0, 0, 0],
      n = [0, 0, 0];
    for (let t = 0, i = 0; t < src.parts[k].n; t++, i += 34) {
      // 13 is cab glass: it looks into the cab, so it needs the turn of the vehicle and places in its own coordinates
      const mat = d.getUint8(i),
        glass = mat === 13,
        col = glass ? [m[6], m[8], 1] : [1, 2, 3].map(j => (d.getUint8(i + j) / 255) ** 2),
        a = [6, 7, 8].map(x =>
          Math.abs(d.getInt8(i + 4 + x) + d.getInt8(i + 14 + x) + d.getInt8(i + 24 + x)),
        ),
        // surface coordinates: the two directions the facet does not face
        [u, v] = a[0] > a[1] && a[0] > a[2] ? [2, 1] : a[1] > a[2] ? [0, 2] : [0, 1];
      for (let j = 0; j < 3; j++) {
        const b = i + 4 + j * 10;
        for (let x = 0; x < 3; x++) {
          q[x] = d.getInt16(b + x * 2, true) / 1000;
          n[x] = d.getInt8(b + 6 + x) / 127;
        }
        for (let x = 0; x < 3; x++) {
          const w = q[0] * m[x] + q[1] * m[3 + x] + q[2] * m[6 + x] + m[9 + x];
          V[o + x] = w;
          lo[x] = Math.min(lo[x], w);
          hi[x] = Math.max(hi[x], w);
          V[o + 4 + x] = n[0] * m[x] + n[1] * m[3 + x] + n[2] * m[6 + x];
        }
        V[o + 3] = mat;
        V[o + 7] = glass ? q[0] : q[u];
        V[o + 8] = glass ? q[1] : q[v];
        V[o + 9] = glass ? q[2] : 1e3;
        V[o + 10] = d.getUint8(b + 9) / 250;
        V[o + 11] = 1e3;
        V.set(col, o + 12);
        V[o + 15] = 500;
        o += 16;
      }
    }
    list.push({
      first,
      n: o / 16 - first,
      c: lo.map((v, i) => (v + hi[i]) / 2),
      r: Math.hypot(...lo.map((v, i) => hi[i] - v)) / 2,
    });
  }
  const a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(V);
  for (let i = 0; i < 4; i++) {
    gl.enableVertexAttribArray(i);
    gl.vertexAttribPointer(i, 4, gl.FLOAT, false, 64, i * 16);
  }
  gl.bindVertexArray(null);
  return { a, list };
})();
