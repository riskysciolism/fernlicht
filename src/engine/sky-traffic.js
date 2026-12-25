// ----- the sky: every flight in its true direction, at its true pace. Nothing here knows which scene is below.
const TRUE = { wide: 68, cargo: 62, narrow: 38, regio: 29, jet: 19, light: 9, heli: 12, mil: 22 },
  LEN = { wide: 25, cargo: 23, narrow: 15, regio: 11, jet: 9.5, light: 5, heli: 6.5, mil: 12.5 },
  GROW = 3.5;
let aloft = [],
  zoom = 1,
  zoomTo = 1;
const dome = (s, R) => {
  const y = (SOUTH + s.brg - 180) * RAD,
    e = s.el * RAD;
  return [Math.sin(y) * Math.cos(e) * R, Math.sin(e) * R, Math.cos(y) * Math.cos(e) * R];
};
// while the view still swings round to a ship the glass stays wide, then it closes in
let swing = 0;
function airStep(dt, now) {
  const zt = swing > 0.12 ? Math.min(zoomTo, 5) : zoomTo;
  zoom *= (zt / zoom) ** (1 - Math.exp(-dt * 5));
  glassStep(dt, now);
  if (air.mode === 'off') {
    aloft = [];
    return;
  }
  const R = SCENE.far * 0.9;
  for (const [h, a] of air.list) if (a.local && spot(a).km > 60) air.list.delete(h);
  aloft = near()
    .filter(({ s }) => s.el > 0.8 && s.far < 90)
    .slice(0, 40)
    .map(({ a, s }) => {
      const kind = kindOf(a),
        t = (SOUTH + a.trk - 180) * RAD,
        min = 0.0052,
        ang = Math.max(min, Math.min(0.1, (TRUE[kind] / (s.far * 1e3)) * GROW));
      return {
        a,
        s,
        kind,
        d: dome(s, R),
        h: [Math.sin(t), 0, Math.cos(t)],
        size: (ang * R) / LEN[kind],
        acc: a.local ? PAINT[a.paint] : tone(a.flight || a.hex),
      };
    });
}
function airOpaque(U, e) {
  if (!aloft.length) return;
  gl.uniform1f(U.ship, 1);
  for (const q of aloft) {
    q.p = q.d.map((v, i) => v + e[i]);
    q.m = pose(q.p, q.h, 0, q.size);
    gl.uniformMatrix4fv(U.Mm, false, q.m);
    gl.uniform3fv(U.acc, q.acc);
    for (const s of fleet[q.kind].sets) {
      gl.bindVertexArray(s.a);
      gl.drawArraysInstanced(gl.TRIANGLES, 0, s.n, s.c);
    }
  }
  gl.uniform1f(U.ship, 0);
}
// position lights, drives and, up high, condensation trails
function airSparks(e) {
  const d = spark.d,
    R = SCENE.far * 0.9,
    dot1 = (2 * B.ty * R) / tg.h,
    dark = 1 - Math.min(1, cur.flood);
  let n = 0;
  trail.n = 0;
  const add = (p, s, c, a) => {
      if (n < 4000) d.set([...p, s, ...c, a], n++ * 8);
    },
    T0 = performance.now() / 1e3;
  for (const q of aloft) {
    if (!q.m) continue;
    const a = q.a;
    if (a.alt > 25000 && q.kind !== 'heli' && q.kind !== 'light') {
      let l = null;
      for (let i = 0; i < 34 && trail.n < 1600; i++) {
        const b = 0.1 + i * 0.12 + i * i * 0.05,
          s = spot(a, b);
        if (s.el < 1) break;
        const p = dome(s, R).map((v, k) => v + e[k]),
          w = (R / (s.far * 1e3)) * (16 + b * 2.6) * 1.6,
          o = 0.85 * Math.min(1, i / 2) * (1 - i / 33) ** 1.1;
        if (l)
          trail.d.set(
            [...l[0], l[1], ...p, w, l[2], o, b, a.hex.charCodeAt(a.hex.length - 1)],
            trail.n++ * 12,
          );
        l = [p, w, o];
      }
    }
    for (const g of fleet[q.kind].eng)
      add(
        put(q.m, g),
        Math.max(dot1 * 1.6, g[3] * q.size * 3),
        q.kind === 'mil' || q.kind === 'light' ? [1.5, 0.62, 0.24] : [0.34, 0.74, 1.5],
        0.35 + 0.45 * dark,
      );
    const w = LEN[q.kind] * 0.33,
      lamp = dot1 * (2.2 + 1.2 * dark),
      i = 0.18 + 0.8 * dark;
    add(put(q.m, [w, 0, -1]), lamp, [0.2, 1.6, 0.4], i);
    add(put(q.m, [-w, 0, -1]), lamp, [1.8, 0.18, 0.1], i);
    const f = (T0 * 0.9 + a.hex.charCodeAt(a.hex.length - 1) * 0.13) % 1;
    if (f < 0.06 || (f > 0.14 && f < 0.19))
      add(put(q.m, [0, 0.6, -w]), dot1 * (4 + 3 * dark), [1.8, 1.9, 2], 0.5 + 0.5 * dark);
  }
  haloAdd(e, add);
  gl.bindBuffer(gl.ARRAY_BUFFER, trail.b);
  gl.bufferSubData(gl.ARRAY_BUFFER, 0, trail.d, 0, trail.n * 12);
  gl.bindBuffer(gl.ARRAY_BUFFER, spark.b);
  gl.bufferSubData(gl.ARRAY_BUFFER, 0, d, 0, n * 8);
  return n || trail.n;
}
// ----- what can be seen: the finished picture itself answers, so this holds for any scene, building, water or foliage
const seer = (() => {
  const f = gl.createFramebuffer();
  gl.bindFramebuffer(gl.FRAMEBUFFER, f);
  const t = tex(gl.TEXTURE_2D, 7);
  gl.texStorage2D(gl.TEXTURE_2D, 1, gl.RGBA8, 40, 1);
  gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, t, 0);
  const b = gl.createBuffer();
  gl.bindBuffer(gl.PIXEL_PACK_BUFFER, b);
  gl.bufferData(gl.PIXEL_PACK_BUFFER, 160, gl.STREAM_READ);
  gl.bindBuffer(gl.PIXEL_PACK_BUFFER, null);
  return { f, b, fence: null, at: 0, ids: [], seen: new Map(), uv: new Float32Array(80) };
})();
const onScreen = (p, e) => {
  const v = p.map((x, i) => x - e[i]),
    w = dot(v, B.f);
  return w < 1 ? null : [(dot(v, B.r) / w / B.tx) * 0.5 + 0.5, (dot(v, B.uq) / w / B.ty) * 0.5 + 0.5];
};
function airLook(e, res) {
  if (seer.fence) {
    const s = gl.clientWaitSync(seer.fence, 0, 0);
    if (s === gl.TIMEOUT_EXPIRED) return;
    gl.deleteSync(seer.fence);
    seer.fence = null;
    const o = new Uint8Array(160);
    gl.bindBuffer(gl.PIXEL_PACK_BUFFER, seer.b);
    gl.getBufferSubData(gl.PIXEL_PACK_BUFFER, 0, o);
    gl.bindBuffer(gl.PIXEL_PACK_BUFFER, null);
    seer.seen.clear();
    seer.ids.forEach((h, i) => seer.seen.set(h, o[i * 4] > 110));
  }
  // whether something hides a ship need not be asked in every frame
  const now = performance.now();
  if (!aloft.length || now - seer.at < 70) return;
  seer.at = now;
  seer.uv.fill(-1);
  seer.ids = aloft.map((q, i) => {
    const s = q.p && onScreen(q.p, e);
    if (s) {
      seer.uv[i * 2] = s[0];
      seer.uv[i * 2 + 1] = s[1];
    }
    return q.a.hex;
  });
  gl.useProgram(PL.p);
  gl.bindFramebuffer(gl.FRAMEBUFFER, seer.f);
  gl.viewport(0, 0, 40, 1);
  bind(4, res.t);
  bind(13, res.z);
  gl.uniform1i(PL.u.Z, 13);
  gl.uniform2fv(PL.u['at[0]'], seer.uv);
  gl.uniform2f(PL.u.px, 1 / tg.w, 1 / tg.h);
  gl.bindVertexArray(nil);
  gl.drawArrays(gl.TRIANGLES, 0, 3);
  gl.bindBuffer(gl.PIXEL_PACK_BUFFER, seer.b);
  // fresh storage each time: Chrome otherwise drops its copy for quick reading and complains about it
  gl.bufferData(gl.PIXEL_PACK_BUFFER, 160, gl.STREAM_READ);
  gl.readPixels(0, 0, 40, 1, gl.RGBA, gl.UNSIGNED_BYTE, 0);
  gl.bindBuffer(gl.PIXEL_PACK_BUFFER, null);
  seer.fence = gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE, 0);
  gl.flush();
}
