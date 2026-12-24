let stale = false;
function relight() {
  stale = false;
  const src = vol[0],
    n = src.length / 4;
  for (let i = 0, w = 0, o = 0; i < n; i++, w += 6, o += 4) {
    let k = 0;
    for (let j = 0; j < 3; j++) if (lampOn[who[w + j]]) k += who[w + 3 + j];
    const t =
      lut[k >= 23 && lampOn[who[w]] && lampOn[who[w + 1]] && lampOn[who[w + 2]] ? 24 : Math.min(24, k)];
    lit[o] = t[src[o]];
    lit[o + 1] = t[src[o + 1]];
    lit[o + 2] = t[src[o + 2]];
  }
  gl.activeTexture(gl.TEXTURE0);
  gl.texSubImage3D(gl.TEXTURE_3D, 0, 0, 0, 0, NX, NZ, NY, gl.RGBA, gl.UNSIGNED_BYTE, lit);
}
const toggle = (p, v) => {
  const l = p[14];
  if (l < 0) return setOn(p, v);
  lampOn[l] = v ? 1 : 0;
  for (const q of prims) if (q[14] === l) setOn(q, v);
  stale = true;
};
const setOn = (p, v) => {
  p.lit = v;
  sets[p.at[0]].d[p.at[1]] = v ? 1 : 0;
  dirty = true;
};
if (S.off.length && lampsOff(SCENE.id).n !== prims.length) S.off = [];
S.off.forEach(i => prims[i] && toggle(prims[i], false));
allLampsOn = () => {
  S.off.forEach(i => prims[i] && toggle(prims[i], true));
  S.off = [];
};
if (stale) relight();
const sheet = (() => {
  const v = [],
    X = 72,
    Y = 110;
  for (let y = 0; y < Y; y++)
    for (let x = 0; x < X; x++) {
      const a = (x / X) * 2 - 1,
        b = ((x + 1) / X) * 2 - 1,
        c = y / Y,
        d = (y + 1) / Y;
      v.push(a, c, b, c, b, d, a, c, b, d, a, d);
    }
  const a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(new Float32Array(v));
  gl.enableVertexAttribArray(0);
  gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);
  return { a, n: v.length / 2 };
})();
const drops = (() => {
  const n = 9000,
    a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(Float32Array.from({ length: n * 4 }, Math.random));
  gl.enableVertexAttribArray(0);
  gl.vertexAttribPointer(0, 4, gl.FLOAT, false, 0, 0);
  return { a, n };
})();
const nil = gl.createVertexArray();
