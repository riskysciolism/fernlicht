function airTag(now) {
  const el = $('tag'),
    W = cv.clientWidth,
    H = cv.clientHeight,
    e = [S.cam.x, S.cam.y, S.cam.z];
  for (const q of aloft) q.at = q.p && onScreen(q.p, e);
  if (glass.on) {
    shown2 = cand = null;
    $('tag').className = '';
    return;
  }
  let g = gazed();
  if (g?.a !== cand) {
    cand = g?.a;
    since = now;
  }
  if (g && now - since > 260 && shown2 !== g.a) {
    shown2 = g.a;
    const f = () => {
      if (shown2 !== g.a) return;
      const t = facts(g.a);
      ['tn', 'tr', 'tm', 'ti'].forEach((id, i) => ($(id).textContent = t[i]));
    };
    f();
    if (g.a.flight && !air.routes.has(g.a.flight)) route(g.a.flight).then(f);
  }
  if (g && g.a === shown2) lost = now;
  const q = aloft.find(q => q.a.hex === shown2?.hex),
    s = q?.at;
  if (!s || now - lost > 900 || (!seer.seen.get(shown2.hex) && now - lost > 350)) {
    el.className = '';
    if (now - lost > 900) shown2 = null;
    return;
  }
  if (now % 1000 < 20) {
    const t = facts(q.a);
    $('ti').textContent = t[3];
  }
  const w = el.offsetWidth,
    h = el.offsetHeight,
    X = s[0] * W,
    Y = (1 - s[1]) * H,
    left = X > w + 90,
    x = Math.max(10, Math.min(W - w - 10, left ? X - w - 56 : X + 56)),
    y = Math.max(66, Math.min(H - h - 10, Y - h - 22));
  el.className = 'on' + (left ? ' l' : '');
  el.style.transform = `translate(${x.toFixed(1)}px,${y.toFixed(1)}px)`;
  const dx = X - x - (left ? w : 0),
    dy = Y - y - h,
    ln = $('tl');
  ln.style.left = left ? '100%' : '0';
  ln.style.width = Math.max(0, Math.hypot(dx, dy) - 10) + 'px';
  ln.style.transform = `rotate(${Math.atan2(dy, dx)}rad)`;
}

const veil = (() => {
  const n = 9000,
    a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(Float32Array.from({ length: n * 4 }, Math.random));
  gl.enableVertexAttribArray(0);
  gl.vertexAttribPointer(0, 4, gl.FLOAT, false, 0, 0);
  gl.vertexAttribDivisor(0, 1);
  return { a, n };
})();
