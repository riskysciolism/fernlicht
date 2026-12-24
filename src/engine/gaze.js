// ----- the label belongs to the gaze: the flight under the pointer, or in the middle of the view, and only if it is really visible
let mouse = [-1, -1],
  since = 0,
  cand = null,
  shown2 = null,
  lost = 0;
addEventListener(
  'pointermove',
  e => {
    mouse = [e.clientX, e.clientY];
  },
  { passive: true },
);
function gazed() {
  const W = cv.clientWidth,
    H = cv.clientHeight,
    point = !document.body.classList.contains('idle') && !pts.size;
  let best = null,
    m = 1;
  for (const q of aloft) {
    if (!seer.seen.get(q.a.hex) || !q.at) continue;
    const x = q.at[0] * W,
      y = (1 - q.at[1]) * H,
      half = ((q.size * LEN[q.kind]) / (SCENE.far * 0.9) / B.ty) * H * 0.25,
      c = Math.hypot(x - W / 2, y - H / 2) / (H * 0.13 + half),
      p = point ? Math.hypot(x - mouse[0], y - mouse[1]) / (30 + half) : 9,
      k = Math.min(p, c + (point ? 0.25 : 0));
    if (k < m) {
      m = k;
      best = q;
    }
  }
  return best;
}
