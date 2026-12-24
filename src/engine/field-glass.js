// ----- field glass: right click opens it; it finds, holds and reads out ships. Knows nothing about the scene around it.
const glass = {
  on: false,
  a: 0,
  aim: null,
  freed: null,
  since: 0,
  cand: null,
  lockAt: 0,
  openAt: 0,
  m: null,
  mAt: 0,
  said: '',
};
const viewBrg = () => (((S.cam.yaw / RAD - SOUTH + 180) % 360) + 360) % 360,
  fit = q => Math.max(6, Math.min(90, 0.27 / ((q.size * LEN[q.kind]) / (SCENE.far * 0.9))));
// is the line of sight to a ship clear? tested against the solid blocks of whatever scene is loaded, one ship per frame
const clearMap = new Map();
let turnOf = 0;
function lineFree(q) {
  const l = Math.hypot(...q.d),
    d = q.d.map(v => v / l),
    o = [S.cam.x, S.cam.y, S.cam.z];
  for (const p of prims) {
    const bx = p[0] === 2;
    if (bx ? Math.max(p[5], p[6], p[7]) < 0.6 : p[8] < 0.6) continue;
    const x = (bx ? p[2] : (p[2] + p[5]) / 2) - o[0],
      y = (bx ? p[3] : (p[3] + p[6]) / 2) - o[1],
      z = (bx ? p[4] : (p[4] + p[7]) / 2) - o[2],
      w = x * d[0] + y * d[1] + z * d[2],
      r = bx ? p[5] + p[6] + p[7] : p[8] + Math.hypot(p[5] - p[2], p[6] - p[3], p[7] - p[4]) / 2;
    if (w < -r || x * x + y * y + z * z - w * w > r * r) continue;
    if (!bx) {
      if (p[2] !== p[5] || p[4] !== p[7]) continue;
      const n = d[0] * d[0] + d[2] * d[2] || 1e-9,
        t = (x * d[0] + z * d[2]) / n,
        h = o[1] + d[1] * t;
      if (
        t > 0 &&
        (x - d[0] * t) ** 2 + (z - d[2] * t) ** 2 < p[8] ** 2 &&
        h > Math.min(p[3], p[6]) &&
        h < Math.max(p[3], p[6])
      )
        return false;
      continue;
    }
    const A = axes(p);
    let a = 0,
      b = 1e9;
    for (let i = 0; i < 3; i++) {
      const c = x * A[i][0] + y * A[i][1] + z * A[i][2],
        v = dot(A[i], d) || 1e-9;
      let u = (c - p[5 + i]) / v,
        k = (c + p[5 + i]) / v;
      if (u > k) [u, k] = [k, u];
      a = Math.max(a, u);
      b = Math.min(b, k);
    }
    if (a <= b && b > 0) return false;
  }
  return true;
}
const isFree = q => seer.seen.get(q.a.hex) || clearMap.get(q.a.hex) === true;
const aimed = () => (air.track ? aloft.find(q => q.a.hex === air.track) : null);
function lock(q) {
  if (air.track !== q.a.hex) {
    glass.lockAt = performance.now();
    glass.m = null;
  }
  air.track = q.a.hex;
  glass.aim = null;
  glass.freed = null;
  zoomTo = fit(q);
  if (q.a.flight && !air.routes.has(q.a.flight)) route(q.a.flight).then(() => (glass.m = null));
  listFlights();
}
function openGlass(x, y) {
  walk = null;
  label();
  fly = null;
  tgtY = null;
  vel.fill(0);
  const W = cv.clientWidth,
    H = cv.clientHeight;
  glass.on = true;
  glass.openAt = performance.now();
  glass.freed = null;
  document.body.classList.add('glass');
  $('tag').className = '';
  // the ship under the pointer, else the visible one closest to it, else simply where the pointer is
  let best = null,
    m = x == null ? 1e9 : Math.max(W, H) * 0.35;
  const px = x ?? W / 2,
    py = y ?? H / 2;
  for (const q of aloft) {
    if (!q.at || !seer.seen.get(q.a.hex)) continue;
    const d = Math.hypot(q.at[0] * W - px, (1 - q.at[1]) * H - py);
    if (d < m) {
      m = d;
      best = q;
    }
  }
  for (const q of aloft) clearMap.set(q.a.hex, lineFree(q));
  if (aimed()) return void lock(aimed());
  if (best) return lock(best);
  if (nextShip()) return;
  air.track = null;
  zoomTo = 5;
  const X = ((px / W) * 2 - 1) * B.tx,
    Y = (1 - (py / H) * 2) * B.ty,
    d = [0, 1, 2].map(i => B.fr[i] + B.r[i] * X + B.u[i] * Y);
  glass.aim = [Math.atan2(d[0], d[2]), Math.atan2(d[1], Math.hypot(d[0], d[2]))];
}
function closeGlass() {
  glass.on = false;
  glass.aim = null;
  zoomTo = 1;
  air.track = null;
  document.body.classList.remove('glass');
  listFlights();
}
const toggleGlass = (x, y) => (glass.on ? closeGlass() : openGlass(x, y));
function nextShip() {
  const v = S.cam.yaw,
    off = q => {
      const y = Math.atan2(q.d[0], q.d[2]) - v;
      return Math.atan2(Math.sin(y), Math.cos(y));
    },
    l = aloft.filter(q => q.a.hex !== air.track && isFree(q) && q.s.el > 1.5);
  if (!l.length) return false;
  const past = aimed() ? l.filter(q => off(q) > 0) : [];
  const w = past.length ? past : l;
  lock(w.sort((p, q) => (aimed() ? off(p) - off(q) : Math.abs(off(p)) - Math.abs(off(q))))[0]);
  return true;
}
const ring = () => {
  const W = cv.clientWidth,
    H = cv.clientHeight,
    wide = W > H * 1.25 && W > 760;
  return {
    W,
    H,
    wide,
    x: W / 2,
    y: H / 2,
    R: wide ? Math.min(H * 0.425, W / 2 - 215) : Math.min(W / 2 - 46, H * 0.25),
  };
};
// a click picks a mark on the ring or a ship in the glass
function glassClick(x, y) {
  const g = ring();
  let best = null,
    m = 22;
  for (const q of aloft) {
    const t = (q.s.brg - viewBrg() - 90) * RAD,
      d = Math.hypot(g.x + Math.cos(t) * (g.R + 13) - x, g.y + Math.sin(t) * (g.R + 13) - y);
    if (d < m) {
      m = d;
      best = q;
    }
    if (q.at && seer.seen.get(q.a.hex)) {
      const e = Math.hypot(q.at[0] * g.W - x, (1 - q.at[1]) * g.H - y) - 20;
      if (e < m) {
        m = e;
        best = q;
      }
    }
  }
  if (best) lock(best);
}
function glassStep(dt, now) {
  const c = S.cam;
  if (!glass.on) return;
  if (aloft.length) {
    const q = aloft[turnOf++ % aloft.length];
    clearMap.set(q.a.hex, lineFree(q));
  }
  if (glass.aim && !pts.size) {
    const k = 1 - Math.exp(-dt * 5);
    let y = glass.aim[0] - c.yaw;
    y = Math.atan2(Math.sin(y), Math.cos(y));
    c.yaw += y * k;
    c.pitch += (glass.aim[1] - c.pitch) * k;
    if (Math.abs(y) + Math.abs(glass.aim[1] - c.pitch) < 0.002) glass.aim = null;
  }
  // a ship held near the middle for a moment is caught; one you have just pulled away from is left alone until it is out of the way
  if (!air.track && !pts.size && !glass.aim) {
    const g = ring();
    let n = null,
      m = 0.3;
    for (const q of aloft) {
      if (!q.at || !seer.seen.get(q.a.hex)) continue;
      const d = Math.hypot(q.at[0] * g.W - g.x, (1 - q.at[1]) * g.H - g.y) / g.R;
      if (q.a.hex === glass.freed) {
        if (d > 0.45) glass.freed = null;
        continue;
      }
      if (d < m) {
        m = d;
        n = q;
      }
    }
    if (n?.a !== glass.cand) {
      glass.cand = n?.a;
      glass.since = now;
    }
    if (n && now - glass.since > 350) lock(n);
  }
}
const gc = (a, b) => {
  const p = Math.sin(((b[0] - a[0]) * RAD) / 2),
    q = Math.sin(((b[1] - a[1]) * RAD) / 2);
  return (
    12742 * Math.asin(Math.min(1, Math.sqrt(p * p + Math.cos(a[0] * RAD) * Math.cos(b[0] * RAD) * q * q)))
  );
};
const span = s =>
  s < 60
    ? Math.round(s) + ' s'
    : Math.floor(s / 60) + ':' + String(Math.floor(s % 60)).padStart(2, '0') + ' min';
function metrics(a) {
  const s = spot(a),
    v = a.gs * 0.000514444,
    vx = Math.sin(a.trk * RAD) * v,
    vy = Math.cos(a.trk * RAD) * v,
    rate = ((s.x * vx + s.y * vy) / s.far) * 3600,
    t = v > 0.001 ? -(s.x * vx + s.y * vy) / (v * v) : -1,
    r = air.routes.get(a.flight),
    f = facts(a),
    climb = a.vs == null ? null : a.vs * 0.00508,
    o = { s, f, r, rate, alt: a.alt * 0.3048, kmh: a.gs * 1.852 };
  const L = [
    ['Höhe', de(o.alt) + ' m'],
    climb == null
      ? null
      : [
          Math.abs(climb) < 0.6 ? 'Flughöhe' : climb < 0 ? 'Sinkt' : 'Steigt',
          Math.abs(climb) < 0.6
            ? 'gleichbleibend'
            : Math.abs(climb).toLocaleString('de-DE', { maximumFractionDigits: 1 }) + ' m/s',
        ],
    ['Tempo', de(o.kmh) + ' km/h'],
    a.mach
      ? ['Mach', a.mach.toLocaleString('de-DE', { minimumFractionDigits: 2, maximumFractionDigits: 2 })]
      : null,
    [
      'Kurs',
      (Math.round(a.trk) % 360) +
        '° ' +
        ['Nord', 'Nordost', 'Ost', 'Südost', 'Süd', 'Südwest', 'West', 'Nordwest'][
          Math.round(a.trk / 45) % 8
        ],
    ],
  ];
  const Rr = [
    [
      'Entfernung',
      s.far.toLocaleString('de-DE', { minimumFractionDigits: 1, maximumFractionDigits: 1 }) + ' km',
    ],
    [rate < 0 ? 'Kommt näher' : 'Entfernt sich', de(Math.abs(rate)) + ' km/h'],
    t > 0 && t < 3600
      ? [
          'Am nächsten',
          Math.hypot(s.x + vx * t, s.y + vy * t, s.z)
            .toFixed(1)
            .replace('.', ',') +
            ' km in ' +
            span(t),
        ]
      : null,
    ['Schall braucht', span(s.far / 0.32)],
    a.oat != null ? ['Luft dort oben', Math.round(a.oat) + ' °C'.replace('-', '−')] : null,
    a.ws != null ? ['Wind dort oben', de(a.ws * 1.852) + ' km/h'] : null,
  ];
  o.left = L.filter(Boolean);
  o.right = Rr.filter(Boolean).map(([k, x]) => [k, x.replace(/^-/, '−')]);
  if (r?.a && r?.b && !a.local) {
    const p = [a.lat, a.lon],
      all = gc(r.a, r.b),
      d = gc(r.a, p),
      e = gc(p, r.b);
    if (all > 60 && d + e < all * 1.3 + 120 && a.gs > 80)
      o.way = {
        k: Math.max(0.01, Math.min(0.99, d / (d + e))),
        d,
        e,
        at: new Date(moment0() + (e / (a.gs * 1.852)) * 36e5),
      };
  }
  return o;
}
const moment0 = () => stamp();
const hud = $('hud'),
  hx = hud.getContext('2d'),
  FONT = '"Barlow Semi Condensed","Segoe UI","Helvetica Neue",Roboto,Arial,sans-serif',
  ICE = '#a9dce8',
  HOT = '#ffb27a';
let hudOld = false;
function glassDraw(now, dt) {
  const z = glass;
  z.a = calm ? +z.on : E(z.a, z.on ? 1 : 0, 1 - Math.exp(-dt * 9));
  if (z.a < 0.01) {
    if (hudOld) {
      hx.setTransform(1, 0, 0, 1, 0, 0);
      hx.clearRect(0, 0, hud.width, hud.height);
      hudOld = false;
    }
    return;
  }
  hudOld = true;
  const g = ring(),
    { W, H, x: cx, y: cy, R, wide } = g,
    D = Math.min(2, devicePixelRatio || 1);
  if (hud.width !== ((W * D) | 0) || hud.height !== ((H * D) | 0)) {
    hud.width = (W * D) | 0;
    hud.height = (H * D) | 0;
  }
  const c = hx;
  c.setTransform(D, 0, 0, D, 0, 0);
  c.clearRect(0, 0, W, H);
  c.globalAlpha = z.a;
  const fold = (s, w) => {
      c.font = '17px ' + FONT;
      const o = [''];
      for (const x of s.split(' ')) {
        const n = (o[o.length - 1] + ' ' + x).trim();
        if (c.measureText(n).width > w) o.push(x);
        else o[o.length - 1] = n;
      }
      return o;
    },
    T0 = Math.PI * 2,
    text = (s, x, y, px, col = ICE, al = 'left', w = 400) => {
      c.font = w + ' ' + px + 'px ' + FONT;
      c.textAlign = al;
      c.fillStyle = col;
      c.fillText(s, x, y);
      return c.measureText(s).width;
    },
    line = (...p) => {
      c.beginPath();
      c.moveTo(p[0], p[1]);
      for (let i = 2; i < p.length; i += 2) c.lineTo(p[i], p[i + 1]);
      c.stroke();
    };
  // the tube around the picture
  const RR = R * (1.12 - 0.12 * z.a);
  c.fillStyle = 'rgba(3,9,12,.86)';
  c.beginPath();
  c.rect(0, 0, W, H);
  c.arc(cx, cy, RR, 0, T0, true);
  c.fill();
  const v = c.createRadialGradient(cx, cy, R * 0.72, cx, cy, RR);
  v.addColorStop(0, 'rgba(3,9,12,0)');
  v.addColorStop(1, 'rgba(3,9,12,.55)');
  c.fillStyle = v;
  c.beginPath();
  c.arc(cx, cy, RR, 0, T0);
  c.fill();
  // a darker foot in the glass carries the writing on any sky
  if (wide) {
    const f = c.createLinearGradient(0, cy + R * 0.3, 0, cy + R * 0.62);
    f.addColorStop(0, 'rgba(3,12,16,0)');
    f.addColorStop(1, 'rgba(3,12,16,.66)');
    c.fillStyle = f;
    c.beginPath();
    c.arc(cx, cy, RR, 0, T0);
    c.fill();
  }
  {
    const f = c.createLinearGradient(0, cy - R * 0.72, 0, cy - R * 0.94);
    f.addColorStop(0, 'rgba(3,12,16,0)');
    f.addColorStop(1, 'rgba(3,12,16,.5)');
    c.fillStyle = f;
    c.beginPath();
    c.arc(cx, cy, RR, 0, T0);
    c.fill();
  }
  c.strokeStyle = ICE;
  c.lineWidth = 1.2;
  c.beginPath();
  c.arc(cx, cy, RR, 0, T0);
  c.stroke();
  // compass ring: turns with the view, ships sit on it at their bearing
  const b = viewBrg();
  c.lineWidth = 1;
  for (let k = 0; k < 72; k++) {
    const t = (k * 5 - b - 90) * RAD,
      big = k % 9 === 0,
      r1 = RR + (big ? 5 : 8),
      r2 = RR + (big ? 20 : 15);
    c.globalAlpha = z.a * (big ? 0.95 : 0.4);
    line(cx + Math.cos(t) * r1, cy + Math.sin(t) * r1, cx + Math.cos(t) * r2, cy + Math.sin(t) * r2);
    if (big) {
      c.textBaseline = 'middle';
      text(
        ['N', 'NO', 'O', 'SO', 'S', 'SW', 'W', 'NW'][k / 9],
        cx + Math.cos(t) * (RR + 31),
        cy + Math.sin(t) * (RR + 31),
        14,
        ICE,
        'center',
        500,
      );
      c.textBaseline = 'alphabetic';
    }
  }
  c.globalAlpha = z.a;
  c.fillStyle = ICE;
  c.beginPath();
  c.moveTo(cx, cy - RR + 3);
  c.lineTo(cx - 6, cy - RR + 13);
  c.lineTo(cx + 6, cy - RR + 13);
  c.fill();
  const q = aimed(),
    clear = q && seer.seen.get(q.a.hex);
  let open = 0,
    behind = 0;
  for (const p of aloft) {
    if (p.s.el < 0) continue;
    const t = (p.s.brg - b - 90) * RAD,
      x = cx + Math.cos(t) * (RR + 12),
      y = cy + Math.sin(t) * (RR + 12),
      vis = isFree(p),
      me = p === q;
    vis ? open++ : behind++;
    c.fillStyle = c.strokeStyle = me ? HOT : ICE;
    c.lineWidth = 1.6;
    c.beginPath();
    c.moveTo(x, y - 7);
    c.lineTo(x + 6, y);
    c.lineTo(x, y + 7);
    c.lineTo(x - 6, y);
    c.closePath();
    c.fillStyle = me ? HOT : vis ? ICE : '#0a1a20';
    c.fill();
    c.stroke();
  }
  c.save();
  c.beginPath();
  c.arc(cx, cy, RR - 1, 0, T0);
  c.clip();
  c.shadowColor = 'rgba(2,8,11,.9)';
  c.shadowBlur = 6;
  c.strokeStyle = ICE;
  c.lineWidth = 1.2;
  text(
    zoom.toLocaleString('de-DE', { maximumFractionDigits: zoom < 10 ? 1 : 0 }) + '×',
    cx - 10,
    cy - RR + 36,
    18,
    ICE,
    'right',
    500,
  );
  text(
    Math.round(S.cam.pitch / RAD) + '° hoch'.replace('-', '−'),
    cx + 10,
    cy - RR + 36,
    18,
    ICE,
    'left',
    500,
  );
  if (!q || !clear) {
    const r = R * 0.075;
    c.globalAlpha = z.a * 0.8;
    c.beginPath();
    c.arc(cx, cy, r, 0, T0);
    c.stroke();
    for (const [i, j] of [
      [1, 0],
      [-1, 0],
      [0, 1],
      [0, -1],
    ])
      line(cx + i * r * 1.5, cy + j * r * 1.5, cx + i * r * 3.4, cy + j * r * 3.4);
    c.globalAlpha = z.a;
    if (!z.aim && now - z.openAt > 900 && !(q && (swing > 0.02 || now - z.lockAt < 1500))) {
      const m = q
        ? ['Verdeckt', 'Von hier aus versperrt etwas die Sicht.']
        : open
          ? ['Kein Schiff im Blick', 'Klick auf eine Raute am Ring oder drück N.']
          : behind
            ? [
                'Kein freier Blick auf ein Schiff',
                (behind === 1 ? 'Eins ist' : behind + ' sind') + ' verdeckt. Weiter oben siehst du mehr.',
              ]
            : [
                'Kein Schiff am Himmel',
                air.mode === 'off'
                  ? 'Der Flugverkehr ist ausgeschaltet.'
                  : 'Die Taste F startet eins von Hand.',
              ];
      if (!wide) c.restore();
      const my = wide ? cy + R * 0.5 : cy + R + 46;
      text(m[0], cx, my, wide ? 24 : 20, '#f0f8f9', 'center', 500);
      fold(m[1], wide ? R * 1.3 : W - 40).forEach((l, i) =>
        text(l, cx, my + 24 + i * 20, wide ? 17 : 15, '#dcebee', 'center'),
      );
      if (!wide) c.save();
    }
  }
  if (q && clear) {
    if (!z.m || now - z.mAt > 250) {
      z.m = metrics(q.a);
      z.mAt = now;
    }
    const m = z.m,
      k = calm ? 1 : Math.min(1, (now - z.lockAt) / 420),
      e = 1 - (1 - k) ** 3,
      x = q.at ? q.at[0] * W : cx,
      y = q.at ? (1 - q.at[1]) * H : cy,
      h = Math.max(20, ((q.size * LEN[q.kind]) / (SCENE.far * 0.9) / B.ty) * H * 0.27) * (1 + 1.4 * (1 - e)),
      l = h * 0.32;
    // where it is heading: a dotted line ahead of it
    c.fillStyle = HOT;
    const eye = [S.cam.x, S.cam.y, S.cam.z];
    for (let i = 1; i <= 30; i++) {
      const w = dome(spot(q.a, (-i * 16) / zoom), SCENE.far * 0.9),
        p = onScreen(
          w.map((v, j) => v + eye[j]),
          eye,
        );
      if (!p) break;
      const X = p[0] * W,
        Y = (1 - p[1]) * H;
      if (Math.hypot(X - x, Y - y) < h * 1.15) continue;
      if (Math.hypot(X - cx, Y - cy) > R) break;
      c.globalAlpha = z.a * e * (i % 5 ? 0.5 : 1);
      c.beginPath();
      c.arc(X, Y, i % 5 ? 1.5 : 3, 0, T0);
      c.fill();
    }
    c.globalAlpha = z.a * Math.min(1, e * 1.5);
    c.strokeStyle = HOT;
    c.lineWidth = 2;
    for (const [i, j] of [
      [-1, -1],
      [1, -1],
      [1, 1],
      [-1, 1],
    ])
      line(x + i * h, y + j * (h - l), x + i * h, y + j * h, x + i * (h - l), y + j * h);
    // scales on the rim: height left, speed right
    c.globalAlpha = z.a * e;
    const gauge = (side, val, max, n) => {
      const at = u => (side < 0 ? Math.PI + (0.5 - u) * -1.05 : (0.5 - u) * 1.05);
      c.strokeStyle = ICE;
      c.lineWidth = 1;
      for (let i = 0; i <= n; i++) {
        const t = at(i / n),
          r2 = RR - 10 - (i % 2 ? 5 : 10);
        c.globalAlpha = z.a * e * (i % 2 ? 0.45 : 0.85);
        line(
          cx + Math.cos(t) * (RR - 10),
          cy + Math.sin(t) * (RR - 10),
          cx + Math.cos(t) * r2,
          cy + Math.sin(t) * r2,
        );
      }
      c.globalAlpha = z.a * e;
      c.strokeStyle = HOT;
      c.lineWidth = 3;
      const u = Math.min(1, val / max);
      c.beginPath();
      c.arc(cx, cy, RR - 6, at(0), at(u), side > 0);
      c.stroke();
    };
    gauge(-1, m.alt, 13000, 13);
    gauge(1, m.kmh, 1100, 11);
    // who it is and how far it has come
    c.globalAlpha = z.a * e;
    const big = wide ? Math.max(20, Math.min(30, R * 0.105)) : 21,
      sm = wide ? 16 : 15,
      w = R * (wide ? 0.62 : 0.8),
      ty = wide ? cy + R * 0.5 : cy - R - 84;
    if (!wide) c.restore();
    const fitT = (s, X, Y, px, col, wt, max) => {
      c.font = wt + ' ' + px + 'px ' + FONT;
      const u = c.measureText(s).width;
      text(s, X, Y, u > max ? Math.max(13, (px * max) / u) : px, col, 'center', wt);
    };
    fitT(m.f[0] + (q.a.reg && m.f[0] !== q.a.reg ? '  ' + q.a.reg : ''), cx, ty, sm + 2, HOT, 500, R * 1.5);
    fitT(m.f[1], cx, ty + big, big, '#f0f8f9', 500, wide ? R * 1.45 : W - 30);
    fitT(m.f[2], cx, ty + big + sm + 5, sm, '#cfe3e7', 400, wide ? R * 1.3 : W - 30);
    if (m.way) {
      const y0 = wide ? ty + big + sm + 22 : cy + R + 34,
        q2 = m.way;
      c.strokeStyle = 'rgba(169,220,232,.35)';
      c.lineWidth = 3;
      line(cx - w, y0, cx + w, y0);
      c.strokeStyle = HOT;
      line(cx - w, y0, cx - w + 2 * w * q2.k * e, y0);
      const tm = new Intl.DateTimeFormat('de-DE', {
        hour: '2-digit',
        minute: '2-digit',
        timeZone: zone(),
      }).format(q2.at);
      fitT(
        'noch ' + de(q2.e) + ' km, Ankunft gegen ' + tm + ' Uhr',
        cx,
        y0 + sm + 5,
        sm,
        '#cfe3e7',
        400,
        wide ? R * 1.05 : W - 30,
      );
    }
    if (wide) c.restore();
    // readings on both sides, or as a small table below on a narrow screen
    const cell = (p, X, Y, al, i) => {
      c.globalAlpha = z.a * Math.max(0, Math.min(1, e * 2 - i * 0.15));
      text(p[0], X, Y, 15, ICE, al);
      text(p[1], X, Y + 25, wide ? 24 : 19, '#f0f8f9', al, 400);
    };
    if (wide) {
      const st = Math.min(66, (H * 0.8) / 6),
        col = (a, X, al) =>
          a
            .slice(0, Math.floor((H * 0.86) / st))
            .forEach((p, i, l) => cell(p, X, cy - (l.length * st) / 2 + i * st + 18, al, i));
      col(m.left, cx - R - 52, 'right');
      col(m.right, cx + R + 52, 'left');
    } else {
      const all = m.left.concat(m.right),
        y0 = cy + R + (m.way ? 82 : 44),
        rows = Math.max(1, Math.floor((H - y0 - 10) / 47));
      all
        .slice(0, rows * 2)
        .forEach((p, i) =>
          cell(p, i % 2 ? cx + 14 : Math.max(16, cx - R), y0 + (i >> 1) * 47 + 8, 'left', i >> 1),
        );
    }
    const say = m.f[0] + ', ' + m.f[1];
    if (say !== z.said) $('hudsay').textContent = z.said = say;
  } else c.restore();
  c.globalAlpha = z.a * Math.max(0, Math.min(1, (9000 - (now - z.openAt)) / 800));
  if (wide && W > 1240 && c.globalAlpha > 0)
    text('Mausrad zoomt. N nimmt das nächste Schiff. Rechtsklick schließt.', 14, H - 14, 15, '#cfe3e7');
  c.globalAlpha = 1;
}
