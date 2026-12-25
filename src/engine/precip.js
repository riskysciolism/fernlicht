// ----- rain and snow, drawn over the finished picture: drops need it to show what lies behind them
const veil = (() => {
  const n = LITE ? 7000 : 18000,
    a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(Float32Array.from({ length: n * 4 }, Math.random));
  gl.enableVertexAttribArray(0);
  gl.vertexAttribPointer(0, 4, gl.FLOAT, false, 0, 0);
  gl.vertexAttribDivisor(0, 1);
  gl.bindVertexArray(null);
  return { a, n };
})();
// edge of the box, fade in, fade out, how much one streak stands for, share of all streaks
const SHELLS = {
    rain: [
      [9, 0.7, 2.9, 1, 0.16],
      [28, 3.6, 9, 1.8, 0.34],
      [86, 11, 28, 3.4, 0.5],
    ],
    snow: [
      [7, 0.6, 2.2, 1, 0.16],
      [19, 2.8, 6, 1.7, 0.34],
      [54, 8, 18, 3.1, 0.5],
    ],
  },
  around = (a, n) => ((a % n) + n) % n;
const wetness = () => Math.max(env.rain, env.snow);
// how much of the light rain and snow swallow per metre; strong wind whirls snow up
const murk = () =>
  (0.0052 * env.rain ** 1.7 + 0.0046 * env.snow ** 1.4 * (1 + Math.min(1, wind.v / 14))) *
  (SCENE.sky.veil ?? 1);
// the far part of it: curtains in the haze
function curtains(U) {
  if (!U.pour) return;
  const sn = env.snow > env.rain,
    vy = sn ? 1.6 : 9.5,
    cap = v => Math.max(-2.2, Math.min(2.2, v / vy));
  gl.uniform4f(U.pour, cap(env.wx), cap(env.wz), murk(), sn ? 1 : 0);
  // 27170 m: both patterns, turned as they are, fit in without a jump
  gl.uniform3f(U.pw, around(wind.sx * 0.6, 27170), around(wind.sz * 0.6, 27170), around(vy * time, 4800));
}
function drawPrecip(com, M, ty, from, depth) {
  const sn = env.snow > env.rain,
    k = sn ? env.snow : env.rain,
    lens = [tg.w / 2, tg.h / 2, tg.h / ty / 2, 9 + 140 * glass.a];
  bind(4, from);
  bind(13, depth);
  gl.enable(gl.BLEND);
  gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
  gl.bindVertexArray(veil.a);
  gl.useProgram(PR.p);
  com(PR.u);
  const U = PR.u;
  gl.uniformMatrix4fv(U.M, false, M);
  gl.uniform1i(U.Z, 13);
  gl.uniform4f(U.lens, ...lens);
  gl.uniform2f(U.kind, sn ? 1 : 0, murk() * 0.7);
  // the furthest first
  for (const [box, a, b, size, share] of [...SHELLS[sn ? 'snow' : 'rain']].reverse()) {
    gl.uniform4f(U.cas, box, a, b, size);
    gl.uniform4f(U.fall, wind.x, wind.z, around(wind.sx, box), around(wind.sz, box));
    gl.drawArraysInstanced(gl.TRIANGLES, 0, 6, (veil.n * share * Math.min(1, 0.16 + 0.84 * k)) | 0);
  }
  if (PQ && !sn && k > 0.1) {
    gl.useProgram(PQ.p);
    com(PQ.u);
    gl.uniformMatrix4fv(PQ.u.M, false, M);
    gl.uniform1i(PQ.u.Z, 13);
    gl.uniform4f(PQ.u.lens, ...lens);
    groundUniforms(PQ.u);
    gl.drawArraysInstanced(gl.TRIANGLES, 0, 6, ((LITE ? 260 : 900) * k) | 0);
  }
  gl.disable(gl.BLEND);
  gl.bindVertexArray(nil);
}
