// ----- panes: rain that really falls onto them runs down, each pane has its own share by wind and slope
const panes = (() => {
  if (!sceneData.w) return null;
  const V = [],
    list = [];
  sceneData.w.forEach((w, id) => {
    const n = w.n,
      P = [];
    for (let i = 0; i < w.q.length; i += 3) P.push(w.q.slice(i, i + 3));
    // across: level in the pane, seen from inside to the right; down: with the slope
    const ac = V3.unit([n[2], 0, -n[0]]),
      dn = V3.unit([n[1] * ac[2] - n[2] * ac[1], n[2] * ac[0] - n[0] * ac[2], n[0] * ac[1] - n[1] * ac[0]]),
      d = dn[1] > 0 ? dn.map(v => -v) : dn,
      c = [0, 1, 2].map(k => P.reduce((s, p) => s + p[k], 0) / P.length),
      put = (p, e) => V.push(...p, id, dot(p, ac), dot(p, d), e, 0, ...n);
    for (let i = 0; i < P.length; i++) {
      const a = P[i],
        b = P[(i + 1) % P.length],
        u = V3.sub(b, a),
        l = Math.hypot(...u) || 1,
        v = V3.sub(c, a),
        t = dot(v, u) / (l * l),
        far = Math.hypot(...v.map((q, k) => q - u[k] * t));
      put(c, far);
      put(a, 0);
      put(b, 0);
    }
    list.push({ n, ac, d, wet: 0, run: Math.random() * 40, push: 0, hit: 0 });
  });
  const a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(new Float32Array(V));
  for (const [i, s, o] of [
    [0, 4, 0],
    [1, 4, 16],
    [2, 3, 32],
  ]) {
    gl.enableVertexAttribArray(i);
    gl.vertexAttribPointer(i, s, gl.FLOAT, false, 44, o);
  }
  gl.bindVertexArray(null);
  return { a, n: V.length / 11, list, u: new Float32Array(48) };
})();
function paneStep(dt) {
  if (!panes || val('stop')) return;
  const sn = env.snow > env.rain,
    // the way of the drops
    f = V3.unit([wind.x, sn ? -1.4 : -8.5, wind.z]);
  panes.list.forEach((p, i) => {
    // share that meets the outside of the pane; what the wind carries round the corner and the eaves drip is little
    const hit = Math.max(0, -dot(f, p.n)),
      amt = (sn ? env.snow * 0.35 : env.rain) * Math.min(1, 0.1 + 1.5 * hit),
      to = amt > 0.004 ? Math.min(1, 0.22 + amt * 1.05) : 0;
    p.hit = hit;
    p.wet += (to - p.wet) * Math.min(1, dt * (to > p.wet ? 0.35 : 0.022));
    p.run += dt * (0.1 + 0.95 * p.wet) * (0.35 + 0.65 * Math.abs(p.d[1]));
    const side = dot([wind.x, 0, wind.z], p.ac) * 0.035;
    p.push += (Math.max(-0.5, Math.min(0.5, -side)) - p.push) * Math.min(1, dt * 0.25);
    panes.u.set([p.wet, p.run % 4096, p.push, amt], i * 4);
  });
}
function drawPanes(com, M, ty, from, depth) {
  if (!panes) return;
  bind(4, from);
  bind(13, depth);
  gl.enable(gl.BLEND);
  gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
  gl.disable(gl.DEPTH_TEST);
  gl.useProgram(PGL.p);
  com(PGL.u);
  gl.uniformMatrix4fv(PGL.u.M, false, M);
  gl.uniform1i(PGL.u.Z, 13);
  gl.uniform4f(PGL.u.lens, tg.w / 2, tg.h / 2, tg.h / ty / 2, 0);
  gl.uniform4fv(PGL.u['wt[0]'], panes.u);
  gl.bindVertexArray(panes.a);
  gl.drawArrays(gl.TRIANGLES, 0, panes.n);
  gl.bindVertexArray(null);
  gl.disable(gl.BLEND);
}
