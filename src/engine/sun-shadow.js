// ----- sun shadows: the building never moves, so the map is redrawn only when the sun does
const SZ = LITE ? 1536 : matchMedia('(pointer:coarse)').matches ? 2048 : 3072,
  sunMap = (() => {
    const f = gl.createFramebuffer();
    gl.bindFramebuffer(gl.FRAMEBUFFER, f);
    const t = tex(gl.TEXTURE_2D, 9);
    gl.texStorage2D(gl.TEXTURE_2D, 1, gl.DEPTH_COMPONENT24, SZ, SZ);
    for (const [a, b] of [
      [gl.TEXTURE_MIN_FILTER, gl.LINEAR],
      [gl.TEXTURE_MAG_FILTER, gl.LINEAR],
      [gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE],
      [gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE],
      [gl.TEXTURE_COMPARE_MODE, gl.COMPARE_REF_TO_TEXTURE],
      [gl.TEXTURE_COMPARE_FUNC, gl.LEQUAL],
    ])
      gl.texParameteri(gl.TEXTURE_2D, a, b);
    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.TEXTURE_2D, t, 0);
    gl.drawBuffers([gl.NONE]);
    gl.readBuffer(gl.NONE);
    return { f, t };
  })();
let Ms = new Float32Array(16),
  sOld = null;
Ms[15] = 1;
function shadow() {
  const z = env.sd;
  if (env.sc[0] < 0.001 || (sOld && dot(z, sOld) > (LITE ? 0.99999 : 0.9999995))) return;
  sOld = [...z];
  const l = Math.hypot(z[0], z[2]) || 1,
    x = [z[2] / l, 0, -z[0] / l],
    y = [z[1] * x[2] - z[2] * x[1], z[2] * x[0] - z[0] * x[2], z[0] * x[1] - z[1] * x[0]];
  const lo = [1e9, 1e9, 1e9],
    hi = [-1e9, -1e9, -1e9];
  const bx = SCENE.shadow;
  for (let k = 0; k < 8; k++) {
    const p = [0, 1, 2].map(i => ((k >> i) & 1 ? bx.max[i] : bx.min[i]));
    [x, y, z].forEach((v, i) => {
      const d = dot(v, p);
      lo[i] = Math.min(lo[i], d);
      hi[i] = Math.max(hi[i], d);
    });
  }
  hi[2] += bx.reach;
  const s = [2 / (hi[0] - lo[0]), 2 / (hi[1] - lo[1]), -2 / (hi[2] - lo[2])],
    o = [0, 1, 2].map(i => (-s[i] * (hi[i] + lo[i])) / 2);
  for (let i = 0; i < 3; i++) {
    Ms[i * 4] = x[i] * s[0];
    Ms[i * 4 + 1] = y[i] * s[1];
    Ms[i * 4 + 2] = z[i] * s[2];
  }
  Ms[12] = o[0];
  Ms[13] = o[1];
  Ms[14] = o[2];
  gl.activeTexture(gl.TEXTURE0 + 9);
  gl.bindTexture(gl.TEXTURE_2D, null);
  gl.bindFramebuffer(gl.FRAMEBUFFER, sunMap.f);
  gl.viewport(0, 0, SZ, SZ);
  gl.disable(gl.BLEND);
  gl.enable(gl.DEPTH_TEST);
  gl.depthMask(true);
  gl.clear(gl.DEPTH_BUFFER_BIT);
  gl.enable(gl.POLYGON_OFFSET_FILL);
  gl.polygonOffset(1.5, 2);
  gl.useProgram(PZ.p);
  gl.uniformMatrix4fv(PZ.u.M, false, Ms);
  drawSolids();
  for (const q of sets) {
    gl.bindVertexArray(q.a);
    gl.drawArraysInstanced(gl.TRIANGLES, 0, q.n, q.c);
  }
  gl.disable(gl.POLYGON_OFFSET_FILL);
  gl.activeTexture(gl.TEXTURE0 + 9);
  gl.bindTexture(gl.TEXTURE_2D, sunMap.t);
}
