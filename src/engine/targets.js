const FALLS = SCENE.falls || [];
// ----- render targets
let tg = null,
  scale = calm ? 0.8 : 1;
const maxS = Math.min(4, gl.getParameter(gl.MAX_SAMPLES));
function target(w, h, depth, fmt = gl.RGBA16F) {
  const f = gl.createFramebuffer();
  gl.bindFramebuffer(gl.FRAMEBUFFER, f);
  const t = tex(gl.TEXTURE_2D, 7);
  gl.texStorage2D(gl.TEXTURE_2D, 1, fmt, w, h);
  const par = (a, b) => gl.texParameteri(gl.TEXTURE_2D, a, b);
  par(gl.TEXTURE_MIN_FILTER, gl.LINEAR);
  par(gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
  par(gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
  gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, t, 0);
  let z = null;
  if (depth) {
    z = tex(gl.TEXTURE_2D, 7);
    gl.texStorage2D(gl.TEXTURE_2D, 1, gl.DEPTH_COMPONENT24, w, h);
    par(gl.TEXTURE_MIN_FILTER, gl.NEAREST);
    par(gl.TEXTURE_MAG_FILTER, gl.NEAREST);
    par(gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    par(gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.TEXTURE_2D, z, 0);
  }
  return { f, t, z, w, h };
}
const CAP = { auto: LITE ? 1.1 : 1.5, mobile: 1.1, low: 0.8, high: 1.5, ultra: 2 },
  adaptive = () => LITE || $('qual').value === 'auto',
  // the light version works out haze and glow at half the usual size
  down = LITE ? 1 : 0;
let topS = 1;
function resize() {
  const Q = $('qual').value,
    r = Math.min(devicePixelRatio || 1, CAP[Q]) * (adaptive() ? scale : 1),
    w = Math.max(2, (cv.clientWidth * r) | 0),
    h = Math.max(2, (cv.clientHeight * r) | 0);
  if (tg && tg.w === w && tg.h === h) return;
  if (tg)
    for (const t of [...tg.res, ...tg.his, tg.fog, tg.ao, tg.mix, ...tg.dn, ...tg.up]) {
      gl.deleteFramebuffer(t.f);
      gl.deleteTexture(t.t);
      t.z && gl.deleteTexture(t.z);
    }
  cv.width = w;
  cv.height = h;
  const d = [1, 2, 3, 4, 5, 6].map(i => [Math.max(2, w >> (i + down)), Math.max(2, h >> (i + down))]);
  tg = {
    w,
    h,
    i: 0,
    n: 0,
    res: [target(w, h, true), target(w, h, true)],
    his: [target(w, h), target(w, h)],
    fog: target(...d[0]),
    ao: LITE ? target(2, 2, false, gl.R8) : target(...d[0], false, gl.R8),
    mix: target(w, h),
    dn: d.map(q => target(...q)),
    up: d.slice(0, 5).map(q => target(...q)),
  };
  dirty = true;
}
new ResizeObserver(resize).observe(cv);
const bind = (u, t) => {
  gl.activeTexture(gl.TEXTURE0 + u);
  gl.bindTexture(gl.TEXTURE_2D, t);
};
const quad = (P, to, set) => {
  gl.useProgram(P.p);
  gl.bindFramebuffer(gl.FRAMEBUFFER, to ? to.f : null);
  gl.viewport(0, 0, to ? to.w : tg.w, to ? to.h : tg.h);
  set(P.u);
  gl.drawArrays(gl.TRIANGLES, 0, 3);
};
