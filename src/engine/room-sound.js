// ----- sounds of a furnished room: single drops on the panes, embers, the drive of the telescope far off. All of it soft.
let drive = null;
function roomSound() {
  if (!panes || !au || !$('snd').checked || val('stop')) return;
  const x = au.x,
    t = x.currentTime,
    c = S.cam,
    be = inside(c);
  // drops: the more water falls onto the nearest pane, the more of them; dull taps, never clicks
  if (be) {
    const hit = panes.list.reduce((m, p, i) => Math.max(m, panes.u[i * 4 + 3]), 0),
      n = Math.min(7, hit * 7 * Math.random() * 1.6);
    for (let i = 0; i < n; i++)
      blip(
        t + Math.random() * 0.24,
        620 + Math.random() * 900,
        0.045 + Math.random() * 0.04,
        0.012 + 0.03 * Math.random() ** 3,
        3,
      );
    const h = SCENE.hearth;
    if (h && cur.lamp > 0.3 && Math.random() < 0.1) {
      const d = Math.hypot(c.x - h[0], c.y - h[1], c.z - h[2]);
      blip(t + Math.random() * 0.2, 480 + Math.random() * 700, 0.03, 0.1 / (1 + d * d * 0.35), 2);
    }
  }
  if (!scope) return;
  if (drive?.x !== x) {
    const g = x.createGain(),
      f = x.createBiquadFilter(),
      s = x.createBufferSource();
    s.buffer = au.brown;
    s.loop = true;
    s.playbackRate.value = 1.6;
    f.type = 'bandpass';
    f.frequency.value = 92;
    f.Q.value = 3.2;
    g.gain.value = 0;
    s.connect(f).connect(g).connect(au.master);
    s.start();
    drive = { x, g, f };
  }
  const v = Math.min(1, Math.hypot(scope.va, scope.ve)),
    d = Math.hypot(c.x - scope.C.at[0], c.y - scope.C.at[1], c.z - scope.C.at[2]);
  drive.g.gain.setTargetAtTime((v * 0.9 * (be ? 0.35 : 1)) / (1 + d / 60), t, 0.8);
  drive.f.frequency.setTargetAtTime(70 + 46 * v, t, 0.8);
}
if (panes) setInterval(roomSound, 250);
