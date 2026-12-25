// ----- what the instruments show. Every picture is a small canvas that is redrawn now and then and copied into one atlas.
// The values are real where the page knows them: time, weather, wind, flights, where the telescope points and what it follows.
const board = (() => {
  if (!sceneData.d) return null;
  const Q = LITE ? 0.5 : 1,
    W = 2048 * Q,
    MONO = '"Barlow Semi Condensed","Arial Narrow",Arial,sans-serif',
    TYPE = 'ui-monospace,Consolas,"DejaVu Sans Mono",monospace',
    // number: width, height, seconds between two pictures (0: once), stretched by
    SIZE = {
      0: [640, 424, 6, 1.31],
      1: [448, 484, 0.5, 1.28],
      2: [512, 426, 1],
      3: [208, 246, 5],
      4: [256, 96, 1],
      5: [288, 200, 2.5],
      6: [224, 200, 3],
      7: [256, 96, 1],
      8: [320, 244, 4],
      9: [320, 240, 5],
      10: [256, 216, 7],
      11: [256, 216, 0],
      12: [256, 256, 1.5],
      13: [336, 256, 9],
      14: [256, 320, 0],
      15: [288, 256, 0],
      16: [360, 480, 0],
      17: [360, 480, 0],
      18: [360, 480, 0],
      19: [360, 480, 0],
      20: [360, 480, 0],
      21: [400, 290, 1],
      22: [400, 290, 4],
      23: [320, 256, 1],
      24: [200, 200, 2],
      25: [200, 200, 2],
      26: [200, 200, 1],
    },
    cells = {};
  // shelves, tallest first
  let x = 0,
    y = 0,
    row = 0;
  for (const [id, [w, h0, dt, tall = 1]] of Object.entries(SIZE).sort(
    (a, b) => b[1][1] * (b[1][3] ?? 1) - a[1][1] * (a[1][3] ?? 1),
  )) {
    const h = Math.round(h0 * tall);
    if (x + w > 2048) ((x = 0), (y += row + 4), (row = 0));
    const c = document.createElement('canvas');
    c.width = w * Q;
    c.height = h * Q;
    const g = c.getContext('2d');
    g.scale(Q, Q * tall);
    cells[id] = { id: +id, x, y, w, h, h0, dt, c, g, due: 0 };
    x += w + 4;
    row = Math.max(row, h);
  }
  const t = tex(gl.TEXTURE_2D, 17);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, W, W, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
  const an = gl.getExtension('EXT_texture_filter_anisotropic');
  if (an)
    gl.texParameterf(
      gl.TEXTURE_2D,
      an.TEXTURE_MAX_ANISOTROPY_EXT,
      Math.min(LITE ? 2 : 8, gl.getParameter(an.MAX_TEXTURE_MAX_ANISOTROPY_EXT)),
    );
  // two triangles for each picture
  const V = [],
    F = [320, 200]; // one camera picture
  for (const [kind, cell, cx, cy, cz, ux, uy, uz, vx, vy, vz] of sceneData.d) {
    const n = [uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx],
      l = Math.hypot(...n) || 1,
      q = cells[cell],
      // screens look towards the one in front, papers up
      s = kind === 1 ? (n[1] < 0 ? -1 : 1) : -1;
    for (const [a, b] of [
      [-1, -1],
      [1, -1],
      [1, 1],
      [-1, -1],
      [1, 1],
      [-1, 1],
    ]) {
      const u = a * 0.5 + 0.5,
        v = b * 0.5 + 0.5,
        at =
          kind === 2
            ? [((cell & 1) + 0.004 + u * 0.992) / 2, ((cell >> 1) + 0.004 + v * 0.992) / 2]
            : [(q.x + 0.5 + u * (q.w - 1)) / 2048, (q.y + 0.5 + (1 - v) * (q.h - 1)) / 2048];
      V.push(
        cx + ux * a + vx * b,
        cy + uy * a + vy * b,
        cz + uz * a + vz * b,
        kind,
        ...at,
        u,
        v,
        ...n.map(k => (k / l) * s),
        Math.hypot(ux, uy, uz),
      );
    }
  }
  const a = gl.createVertexArray();
  gl.bindVertexArray(a);
  buf(new Float32Array(V));
  for (let i = 0; i < 3; i++) {
    gl.enableVertexAttribArray(i);
    gl.vertexAttribPointer(i, 4, gl.FLOAT, false, 48, i * 16);
  }
  gl.bindVertexArray(null);
  return { t, a, n: V.length / 12, cells, Q, MONO, TYPE, F, feed: null, shot: 0, next: 0, noise: 1, gain: 1 };
})();
// ----- the drawings
const ink = (() => {
  let sd = 4711;
  const rnd = () => (sd = (sd * 16807) % 2147483647) / 2147483647,
    seed = v => (sd = v),
    G = '#5dffa0',
    A = '#ffb545',
    T = '#4fe9d2',
    Y = '#ffe27a',
    R = '#ff5a3c',
    D = '#04090a';
  const f = (g, px, w = 500, mono = false) => (g.font = `${w} ${px}px ${mono ? board.TYPE : board.MONO}`),
    say = (g, s, x, y, c, al = 'left') => {
      g.fillStyle = c;
      g.textAlign = al;
      g.fillText(s, x, y);
    },
    wipe = (g, w, h, c = D) => {
      g.globalAlpha = 1;
      g.fillStyle = c;
      g.fillRect(0, 0, w, h);
      g.textBaseline = 'alphabetic';
    },
    box = (g, x, y, w, h, c, l = 1) => {
      g.strokeStyle = c;
      g.lineWidth = l;
      g.strokeRect(x + 0.5, y + 0.5, w, h);
    },
    num = (v, n = 1) => v.toFixed(n).replace('.', ',').replace('-', '−'),
    two = v => String(v).padStart(2, '0'),
    hms = () => {
      const d = new Date(stamp() + off(stamp(), zone()));
      return `${two(d.getUTCHours())}:${two(d.getUTCMinutes())}:${two(new Date(stamp()).getUTCSeconds())}`;
    },
    src = () => (scope && scope.k >= 0 ? SKYLIST[scope.k] : null),
    // bearing from north, as the instruments count
    north = () => ((((scope?.az ?? 0) + 180) % 360) + 360) % 360,
    line = (g, n, fn, c, l = 1.5) => {
      g.strokeStyle = c;
      g.lineWidth = l;
      g.beginPath();
      for (let i = 0; i < n; i++) g[i ? 'lineTo' : 'moveTo'](...fn(i));
      g.stroke();
    };
  // spectrum of what the bowl hears: noise, a hump, the line of hydrogen while it is on the source
  const spec = (i, n, t) => {
    const x = i / n,
      s = src(),
      k = (scope?.on ?? 0) * (s?.[4] ?? 0),
      w = 0.5 * Math.sin(i * 12.9898 + t * 3.1) + 0.5 * Math.sin(i * 4.1414 + t * 5.3);
    return (
      0.16 +
      0.05 * w +
      0.05 * Math.sin(x * 7 + 1) +
      k * (0.62 * Math.exp(-(((x - 0.52) / 0.018) ** 2)) + 0.24 * Math.exp(-(((x - 0.56) / 0.05) ** 2)) + 0.1)
    );
  };
  const falls = [];
  // printed pages: a head, paragraphs of illegible small type, now and then a drawing
  const page = (g, w, h, s, kind) => {
    seed(s);
    wipe(g, w, h, kind === 2 ? '#d2cbb6' : '#d3d6d4');
    g.fillStyle = '#23262a';
    const L = 34,
      Rr = w - 30;
    let y = 46;
    f(g, 19, 600);
    say(
      g,
      [
        'Betriebsbuch Teleskop',
        'Wartung Azimutantrieb',
        'Beobachtungsplan',
        'Messprotokoll 1420 MHz',
        'Wetterlage und Sturmstellung',
      ][s % 5],
      L,
      y,
      '#1d2024',
    );
    y += 12;
    g.fillRect(L, y, Rr - L, 1.4);
    y += 20;
    const words =
      'Antenne Achse Empfang Kanal Verstärker Rauschen Quelle Winkel Messung Pegel der die das und bei von mit nach auf im am für wird ist sind Grad Uhr Reihe Wert Tabelle Prüfung'.split(
        ' ',
      );
    const para = (n, x0, x1) => {
      f(g, 9.6, 400);
      for (let i = 0; i < n && y < h - 30; i++) {
        let x = x0;
        const end = i === n - 1 ? x0 + (x1 - x0) * (0.3 + 0.5 * rnd()) : x1;
        while (true) {
          const q = words[(rnd() * words.length) | 0] + ' ',
            l = g.measureText(q).width;
          if (x + l > end) break;
          say(g, q, x, y, '#2b2f34');
          x += l;
        }
        y += 12.4;
      }
      y += 9;
    };
    if (kind === 1) {
      para(4, L, Rr);
      box(g, L, y, Rr - L, 130, '#3a3e44');
      const y0 = y;
      line(
        g,
        70,
        i => [L + 8 + (i * (Rr - L - 16)) / 69, y0 + 100 - 70 * Math.exp(-(((i - 36) / 5) ** 2)) - 8 * rnd()],
        '#2a3a55',
        1.3,
      );
      for (let i = 1; i < 8; i++)
        line(g, 2, k => [L + (i * (Rr - L)) / 8, y0 + (k ? 130 : 122)], '#3a3e44', 1);
      y += 150;
      para(12, L, Rr);
    } else if (kind === 2) {
      f(g, 9.6, 400, true);
      for (let r = 0; r < 26; r++) {
        for (let c = 0; c < 5; c++) say(g, num(rnd() * 400, 2), L + 50 + c * 58, y, '#2b2f34', 'right');
        y += 14;
        if (r % 5 === 4) {
          g.fillStyle = '#8c8878';
          g.fillRect(L, y - 9, Rr - L, 0.8);
        }
      }
      g.strokeStyle = '#23406e';
      g.lineWidth = 1.6;
      g.beginPath();
      g.ellipse(L + 170, 190, 40, 11, -0.05, 0, 7);
      g.stroke();
    } else while (y < h - 40) para(4 + ((rnd() * 5) | 0), L, Rr);
    if (s % 2) {
      g.save();
      g.translate(w * 0.62, h * 0.72);
      g.rotate(-0.14);
      f(g, 22, 600);
      box(g, -62, -24, 124, 34, 'rgba(160,40,30,.55)', 2);
      say(g, 'GEPRÜFT', 0, 2, 'rgba(160,40,30,.6)', 'center');
      g.restore();
    }
    // a ring left by a cup
    if (s % 3 === 0) {
      g.strokeStyle = 'rgba(90,60,30,.20)';
      g.lineWidth = 5;
      g.beginPath();
      g.arc(w * 0.72, h * 0.3, 44, 0.4, 6.1);
      g.stroke();
    }
  };
  // amber line pictures of the console wall
  const plan = (g, w, h, s) => {
    seed(s);
    wipe(g, w, h, '#070502');
    g.lineCap = 'square';
    const c = '#ffc45a';
    box(g, 10, 10, w - 20, h - 20, 'rgba(255,190,80,.55)', 2);
    const n = 9 + ((rnd() * 5) | 0),
      st = (h - 56) / n;
    for (let i = 0; i < n; i++) {
      const y = 28 + i * st,
        a = 24 + ((rnd() * 5) | 0) * 14,
        b = w - 24 - ((rnd() * 5) | 0) * 14,
        m = a + (b - a) * (0.2 + 0.6 * rnd());
      line(g, 4, k => [[a, m, m, b][k], [y, y, y + (rnd() < 0.5 ? st : 0), y + st][k]], c, 2.2);
      if (rnd() < 0.5) box(g, m - 9, y - 5, 18, 11, c, 2);
      if (rnd() < 0.4) {
        g.fillStyle = c;
        g.fillRect(b - 5, y + st - 4, 9, 8);
      }
    }
  };
  const bars = (g, w, h, s) => {
    seed(s);
    wipe(g, w, h, '#070502');
    for (let i = 0; i < 13; i++) {
      const y = 22 + (i * (h - 40)) / 13;
      g.fillStyle = `rgba(255,190,80,${0.35 + 0.6 * rnd()})`;
      g.fillRect(22, y, (w - 44) * (0.25 + 0.75 * rnd()), 5);
    }
    box(g, 10, 10, w - 20, h - 20, 'rgba(255,190,80,.5)', 2);
  };
  const dial = (g, w, h, v, max, unit, title) => {
    wipe(g, w, h, '#0a0c0c');
    g.save();
    g.translate(w / 2, h / 2);
    g.fillStyle = '#d6d2c2';
    g.beginPath();
    g.arc(0, 0, 92, 0, 7);
    g.fill();
    for (let i = 0; i <= 40; i++) {
      const a = (-225 + (i * 270) / 40) * RAD,
        l = i % 10 ? (i % 5 ? 74 : 70) : 64;
      line(g, 2, k => [Math.cos(a) * (k ? 82 : l), Math.sin(a) * (k ? 82 : l)], '#22262a', i % 10 ? 1.4 : 3);
      if (i % 10 === 0) {
        f(g, 16, 600);
        say(
          g,
          String(Math.round((max * i) / 40)),
          Math.cos(a) * 49,
          Math.sin(a) * 49 + 6,
          '#22262a',
          'center',
        );
      }
    }
    f(g, 15, 500);
    say(g, title, 0, 36, '#22262a', 'center');
    say(g, unit, 0, 56, '#55595c', 'center');
    const a = (-225 + 270 * Math.max(0, Math.min(1, v / max))) * RAD;
    line(g, 2, k => [Math.cos(a) * (k ? 76 : -18), Math.sin(a) * (k ? 76 : -18)], '#a2261a', 4);
    g.fillStyle = '#22262a';
    g.beginPath();
    g.arc(0, 0, 8, 0, 7);
    g.fill();
    g.restore();
  };
  const face = {
    // left monitor: four cameras, a list, a strip of small pictures
    0(g, w, h) {
      wipe(g, w, h, '#20261a');
      g.fillStyle = '#b9c08a';
      g.fillRect(0, 0, w, 22);
      f(g, 15, 600);
      say(g, 'AUSSENKAMERAS', 10, 16, '#1c2212');
      say(g, hms().slice(0, 5), w - 10, 16, '#1c2212', 'right');
      g.fillStyle = '#d8d58c';
      g.fillRect(0, 22, 38, h - 60);
      seed(3);
      for (let i = 0; i < 9; i++) {
        g.fillStyle = ['#3f4a2c', '#8c3a22', '#4c6a2c', '#24303a'][i % 4];
        g.fillRect(7, 34 + i * 38, 24, 22);
      }
      f(g, 13, 600);
      const row = (x, y, l, a, b) => {
        g.fillStyle = '#2c3424';
        g.fillRect(x, y, l, 16);
        say(g, a, x + 5, y + 12, '#cfd6a4');
        if (b) say(g, b, x + l - 5, y + 12, '#e8c860', 'right');
      };
      row(56, 356, 250, 'K1  TELESKOP', scope?.moving ? 'DREHT' : 'STEHT');
      row(336, 28, 140, 'K2  TURM');
      row(336, 138, 140, 'K3  NADEL');
      row(484, 88, 146, 'K4  TAL');
      const wv = `${Math.round(wind.v * 3.6)} km/h`;
      [
        ['Wind', wv],
        ['Wolken', `${Math.round(env.cloud * 100)} %`],
        ['Regen', env.rain > 0.05 ? 'ja' : 'nein'],
        ['Sonne', `${Math.round(env.alt)}°`.replace('-', '−')],
      ].forEach((q, i) => row(484, 262 + i * 20, 146, ...q));
      for (let i = 0; i < 3; i++)
        row(336, 262 + i * 20, 140, ['Archiv', 'Aufnahme', 'Speicher'][i], ['312', 'läuft', '68 %'][i]);
      g.fillStyle = '#d8d58c';
      g.fillRect(0, h - 38, w, 38);
      for (let i = 0; i < 20; i++) {
        g.fillStyle = ['#50682f', '#87a048', '#2e4a3c', '#a3542a', '#6b8a8a'][(rnd() * 5) | 0];
        g.fillRect(46 + i * 29, h - 31, 24, 22);
      }
      box(g, 484, 28, 146, 52, '#8a9560');
      g.fillStyle = '#c99a2c';
      for (let i = 0; i < 28; i++)
        g.fillRect(490 + i * 5, 76 - 40 * spec(i * 3, 84, time * 0.2), 3, 40 * spec(i * 3, 84, time * 0.2));
    },
    // signal: green trace, amber history of the power
    1(g, w, h) {
      wipe(g, w, h);
      const s = src(),
        t = time;
      f(g, 17, 600);
      say(g, 'EMPFANG', 14, 24, G);
      say(
        g,
        scope?.on > 0.5 ? 'SIGNAL' : scope?.moving ? 'SCHWENKT' : 'SUCHT',
        w - 14,
        24,
        scope?.on > 0.5 ? G : A,
        'right',
      );
      g.globalAlpha = 0.35;
      for (let i = 0; i < 11; i++) line(g, 2, k => [14 + i * ((w - 28) / 10), k ? 236 : 40], '#1f7a55', 1);
      for (let i = 0; i < 8; i++) line(g, 2, k => [k ? w - 14 : 14, 40 + i * 28], '#1f7a55', 1);
      g.globalAlpha = 1;
      box(g, w * 0.43, 48, w * 0.36, 66, A, 2);
      line(g, 2, k => [14 + (w - 28) * 0.52, k ? 236 : 40], '#d6ffe8', 1);
      line(g, 180, i => [14 + ((w - 28) * i) / 179, 232 - 176 * spec(i, 180, t)], G, 2);
      g.fillStyle = A;
      f(g, 14, 500);
      say(g, '1420,41 MHz', w * 0.43 + 6, 64, A);
      say(g, s ? s[0] : 'keine Quelle', 14, 258, G);
      for (let i = 0; i < 70; i++) {
        const x = i / 70,
          v =
            0.14 +
            0.5 * (0.5 + 0.5 * Math.sin(x * 9 + t * 0.05)) * (0.5 + 0.5 * Math.sin(i * 7.1 + Math.floor(t))) +
            0.3 * (scope?.on ?? 0) * x;
        g.fillStyle = `rgba(255,${150 + 50 * v},60,.9)`;
        g.fillRect(14 + i * 3.5, 366 - 92 * v, 2.6, 92 * v);
      }
      box(g, 14, 268, 246, 100, 'rgba(255,170,70,.6)');
      [
        ['Azimut', num(north()) + '°'],
        ['Höhe', num(scope?.el ?? 0) + '°'],
        ['Abweichung', num(Math.min(99, scope?.off ?? 0), 2) + '°'],
        ['Pegel', num(-92 + 21 * (scope?.on ?? 0) * (s?.[4] ?? 0) + 0.4 * Math.sin(t), 1) + ' dBm'],
      ].forEach(([a, b], i) => {
        g.fillStyle = i & 1 ? '#0a1f1a' : '#0d2a22';
        g.fillRect(272, 268 + i * 25, w - 286, 22);
        say(g, a, 280, 284 + i * 25, T);
        say(g, b, w - 20, 284 + i * 25, Y, 'right');
      });
      seed(9);
      for (let r = 0; r < 5; r++) {
        for (let c = 0; c < 9; c++) {
          g.fillStyle = rnd() < 0.16 ? A : rnd() < 0.4 ? '#1d6a58' : '#0f2f2a';
          g.fillRect(14 + c * 46, 384 + r * 17, 40, 12);
        }
      }
    },
    // history of the spectrum, falling, and a list of what is above the horizon
    2(g, w, h) {
      wipe(g, w, h);
      const n = 96,
        rows = 60;
      falls.unshift(Array.from({ length: n }, (_, i) => spec(i, n, time)));
      while (falls.length < rows)
        falls.push(Array.from({ length: n }, (_, i) => spec(i, n, falls.length * 1.7)));
      falls.length = rows;
      falls.forEach((r, j) =>
        r.forEach((v, i) => {
          const k =
            Math.min(1, Math.max(0, (v - 0.1) * 2.6)) *
            (0.55 + 0.45 * (Math.abs(Math.sin(i * 12.9898 + j * 78.233) * 43758.5) % 1));
          g.fillStyle = `rgb(${(255 * Math.max(0, k * 2 - 1)) | 0},${(18 + 225 * k) | 0},${(34 + 110 * k) | 0})`;
          g.fillRect(16 + i * 3.05, 40 + j * 5.2, 3.2, 5.4);
        }),
      );
      box(g, 14, 38, 296, 316, T);
      f(g, 17, 600);
      say(g, 'VERLAUF', 16, 26, T);
      say(g, hms(), w - 16, 26, T, 'right');
      f(g, 14, 500);
      say(g, 'ÜBER DEM HORIZONT', 324, 54, A);
      const ms = moment(),
        up = SKYLIST.map((s, i) => ({ s, i, p: starPos(ms, s[2], s[3]) })).sort((a, b) => b.p.alt - a.p.alt);
      up.slice(0, 11).forEach((q, i) => {
        const on = scope && q.i === scope.k,
          y = 76 + i * 19;
        if (on) {
          g.fillStyle = '#0f4a3c';
          g.fillRect(320, y - 13, w - 334, 18);
        }
        say(g, q.s[0], 324, y, on ? Y : q.p.alt > 0 ? G : '#27614b');
        say(
          g,
          `${Math.round(q.p.alt)}°`.replace('-', '−'),
          w - 18,
          y,
          on ? Y : q.p.alt > 0 ? G : '#27614b',
          'right',
        );
      });
      // where the bowl looks
      const cx = w - 74,
        cy = 346,
        a = (north() - 90) * RAD,
        r = 48 * (1 - (scope?.el ?? 0) / 90);
      for (const q of [52, 34, 17]) {
        g.beginPath();
        g.arc(cx, cy, q, 0, 7);
        g.strokeStyle = 'rgba(180,220,230,.7)';
        g.lineWidth = 1.2;
        g.stroke();
      }
      line(g, 2, k => [cx, cy], '#fff', 1);
      line(g, 2, k => [cx + Math.cos(a) * (k ? r : 0), cy + Math.sin(a) * (k ? r : 0)], '#ffffff', 3);
      say(g, 'N', cx, cy - 56, '#cfe', 'center');
      f(g, 19, 700);
      say(g, src() ? src()[1] : 'Bereitschaft', 16, 382, A);
      f(g, 14, 500);
      say(g, scope?.moving ? 'Antrieb läuft' : 'Nachführung', 16, 404, T);
    },
    3(g, w, h) {
      wipe(g, w, h, '#10201f');
      f(g, 14, 500, true);
      [
        '> antrieb az   ok',
        '> antrieb el   ok',
        '> kühlung   15 K',
        '> verstärker  ok',
        '',
        `  az ${num(north())}`,
        `  el ${num(scope?.el ?? 0)}`,
        '',
        scope?.moving ? '  schwenk' : '  folgt',
      ].forEach((q, i) => say(g, q, 12, 112 + i * 14, '#8fd6cc'));
      g.strokeStyle = '#8fd6cc';
      g.lineWidth = 2;
      g.beginPath();
      g.arc(w / 2, 52, 22, Math.PI * 0.95, Math.PI * 1.75);
      g.stroke();
      line(g, 2, k => [w / 2 + (k ? 16 : 0), 52 - (k ? 16 : 0)], '#8fd6cc', 2);
    },
    4(g, w, h) {
      wipe(g, w, h, '#0a0201');
      f(g, 70, 600, true);
      say(g, hms().slice(0, 5), w / 2, 72, '#ff4a2a', 'center');
    },
    5(g, w, h) {
      wipe(g, w, h, '#0a0602');
      f(g, 14, 500, true);
      const t = Math.floor(time / 2.5);
      for (let i = 0; i < 11; i++) {
        seed(((t + i) * 7919) % 99991);
        rnd();
        say(
          g,
          `${two((t + i) % 100)} ${['AZ', 'EL', 'HF', 'ZF', 'REF'][(rnd() * 5) | 0].padEnd(4)}${num(rnd() * 400, 2).padStart(7)}  ${['OK', 'OK', 'OK', '--', 'TEST'][(rnd() * 5) | 0]}`,
          10,
          22 + i * 16.5,
          i === 10 ? '#ffe0a0' : '#ffae3c',
        );
      }
    },
    6(g, w, h) {
      wipe(g, w, h, '#0a0602');
      f(g, 14, 500, true);
      [
        place?.name ?? 'Station',
        met ? `${num(met.temp, 0)} °C` : '',
        `Wind ${Math.round(wind.v * 3.6)}`,
        `Wolken ${Math.round(env.cloud * 100)}`,
        '',
        'Quelle',
        (src()?.[0] ?? '---').slice(0, 20),
        '',
        scope?.on > 0.5 ? 'EMPFANG GUT' : 'WARTET',
      ].forEach((q, i) => say(g, q, 10, 26 + i * 19, i > 5 ? '#ffe0a0' : '#ffb95a'));
    },
    7(g, w, h) {
      wipe(g, w, h, '#02060c');
      f(g, 66, 500, true);
      say(g, '1420,4', w / 2, 70, '#7fc4ff', 'center');
    },
    // height profile of the wind
    8(g, w, h) {
      wipe(g, w, h);
      f(g, 15, 600);
      say(g, 'WINDPROFIL', 12, 22, T);
      for (let i = 0; i < 12; i++) {
        const v = wind.v * (0.6 + i * 0.09) * (0.9 + 0.12 * Math.sin(i * 2.3 + time * 0.05)),
          y = 222 - i * 16;
        g.fillStyle = `hsl(${170 - Math.min(150, v * 7)} 80% 55%)`;
        g.fillRect(54, y - 9, Math.min(240, 12 + v * 9), 10);
        say(g, String(i * 200), 46, y, '#6fb7aa', 'right');
      }
    },
    // clouds and rain round the station
    9(g, w, h) {
      wipe(g, w, h, '#03100f');
      const cx = w / 2,
        cy = h / 2 + 6;
      seed(12);
      for (let i = 0; i < 26; i++) {
        const a = rnd() * 7 + time * 0.0006,
          r = rnd() * 105,
          x = (((cx + Math.cos(a) * r + wind.sx * 0.02) % w) + w) % w;
        g.fillStyle = `rgba(${rnd() < env.rain ? '90,220,120' : '70,120,130'},${0.1 + 0.25 * env.cloud})`;
        g.beginPath();
        g.ellipse(x, cy + Math.sin(a) * r, 14 + 26 * rnd(), 8 + 14 * rnd(), rnd() * 3, 0, 7);
        g.fill();
      }
      for (const r of [32, 64, 96]) {
        g.beginPath();
        g.arc(cx, cy, r, 0, 7);
        g.strokeStyle = 'rgba(90,230,200,.5)';
        g.lineWidth = 1;
        g.stroke();
      }
      f(g, 15, 600);
      say(g, 'NIEDERSCHLAG', 10, 20, T);
      say(g, env.rain > 0.05 ? 'Regen' : env.snow > 0.05 ? 'Schnee' : 'trocken', w - 10, 20, Y, 'right');
    },
    10: (g, w, h) => plan(g, w, h, 100 + (Math.floor(time / 7) % 5)),
    11: (g, w, h) => bars(g, w, h, 21),
    12(g, w, h) {
      wipe(g, w, h, '#070502');
      const c = '#ffc45a';
      g.strokeStyle = 'rgba(255,190,80,.35)';
      for (let i = 0; i < 9; i++) {
        line(g, 2, k => [k ? w - 16 : 16, 16 + i * 28], 'rgba(255,190,80,.28)', 1);
        line(g, 2, k => [16 + i * 28, k ? h - 16 : 16], 'rgba(255,190,80,.28)', 1);
      }
      for (const [a, b, q] of [
        [1, 2, 0],
        [2, 3, 1.3],
      ])
        line(
          g,
          90,
          i => [
            w / 2 + 96 * Math.sin((a * i * 6.283) / 89 + time * 0.05 + q),
            h / 2 + 88 * Math.sin((b * i * 6.283) / 89),
          ],
          c,
          2,
        );
    },
    13: (g, w, h) => plan(g, w, h, 300 + (Math.floor(time / 9) % 7)),
    14(g, w, h) {
      plan(g, w, h, 512);
      f(g, 18, 600);
      g.fillStyle = '#070502';
      g.fillRect(16, h - 40, w - 32, 26);
      say(g, 'VERTEILER 2', w / 2, h - 20, '#ffd98a', 'center');
    },
    15(g, w, h) {
      wipe(g, w, h, '#070502');
      f(g, 17, 600);
      ['STROM', 'KÜHLUNG', 'ANTRIEB', 'HEIZUNG', 'FUNK', 'LAGER', 'WASSER'].forEach((q, i) => {
        say(g, q, 20, 40 + i * 31, '#ffc45a');
        box(g, 130, 26 + i * 31, 130, 16, 'rgba(255,190,80,.6)', 1.5);
        g.fillStyle = '#ffc45a';
        g.fillRect(133, 29 + i * 31, [104, 88, 60, 74, 112, 40, 92][i], 11);
      });
    },
    16: (g, w, h) => page(g, w, h, 16, 0),
    17: (g, w, h) => page(g, w, h, 23, 1),
    18: (g, w, h) => page(g, w, h, 33, 2),
    19: (g, w, h) => page(g, w, h, 47, 0),
    20: (g, w, h) => page(g, w, h, 5, 1),
    // flights over the station
    21(g, w, h) {
      wipe(g, w, h, '#020b10');
      const cx = 150,
        cy = h / 2 + 8;
      for (const r of [38, 76, 114]) {
        g.beginPath();
        g.arc(cx, cy, r, 0, 7);
        g.strokeStyle = 'rgba(90,190,230,.45)';
        g.lineWidth = 1;
        g.stroke();
      }
      const a = time * 0.5;
      g.fillStyle = 'rgba(90,220,255,.10)';
      g.beginPath();
      g.moveTo(cx, cy);
      g.arc(cx, cy, 114, a - 0.5, a);
      g.fill();
      f(g, 15, 600);
      say(g, 'LUFTRAUM', 12, 22, '#7fd6ff');
      const l = [...aloft].sort((p, q) => p.s.far - q.s.far);
      f(g, 13, 500);
      l.slice(0, 14).forEach(q => {
        const r = Math.min(112, (q.s.far / 90) * 114),
          b = (q.s.brg - 90) * RAD;
        g.fillStyle = Y;
        g.fillRect(cx + Math.cos(b) * r - 2.5, cy + Math.sin(b) * r - 2.5, 5, 5);
      });
      if (!l.length) say(g, 'kein Verkehr', 284, 56, '#4f8aa0');
      l.slice(0, 9).forEach((q, i) => {
        say(g, q.a.flight || q.a.hex, 284, 52 + i * 25, Y);
        say(g, `${Math.round(q.s.far)} km`, w - 12, 52 + i * 25, '#7fd6ff', 'right');
      });
    },
    22(g, w, h) {
      wipe(g, w, h, '#020b10');
      f(g, 15, 600);
      say(g, 'BEOBACHTUNGSBUCH', 12, 22, '#7fd6ff');
      say(g, hms().slice(0, 5), w - 12, 22, '#7fd6ff', 'right');
      f(g, 14, 500);
      const s = src();
      [
        ['Quelle', s?.[0] ?? 'keine'],
        ['Art', s?.[1] ?? '–'],
        ['Rektaszension', s ? `${num(s[2], 2)} h` : '–'],
        ['Deklination', s ? `${num(s[3], 1)}°` : '–'],
        ['Zustand', scope?.moving ? 'Schwenk' : scope?.on > 0.5 ? 'Aufnahme' : 'Suche'],
        ['Nächste Quelle in', scope ? `${Math.max(1, Math.round((scope.until - time) / 60))} min` : '–'],
        ['Ort', place?.name ?? '–'],
      ].forEach(([a, b], i) => {
        g.fillStyle = i & 1 ? '#05161d' : '#08202a';
        g.fillRect(10, 38 + i * 33, w - 20, 29);
        say(g, a, 20, 58 + i * 33, '#6fb4cc');
        say(g, b, w - 20, 58 + i * 33, '#ffe6a6', 'right');
      });
    },
    // time signal: pulses of the pulsar, or the hum of the receiver
    23(g, w, h) {
      wipe(g, w, h, '#070502');
      const p = src()?.[5],
        c = '#ffd070';
      for (let j = 0; j < 9; j++)
        line(
          g,
          110,
          i => {
            const x = i / 109,
              q =
                p && p > 0.1
                  ? Math.exp(-(((x - 0.5 - 0.004 * Math.sin(j * 5)) / 0.022) ** 2)) *
                    (0.5 + 0.5 * Math.sin(j * 9.1 + Math.floor(time))) *
                    (scope?.on ?? 0)
                  : 0;
            return [
              16 + x * (w - 32),
              40 + j * 24 - 34 * q - 4 * Math.sin(i * 1.9 + j * 3 + time) * Math.sin(i * 0.7 + j),
            ];
          },
          c,
          1.8,
        );
      box(g, 8, 8, w - 16, h - 16, 'rgba(255,190,80,.5)', 2);
    },
    24: (g, w, h) => dial(g, w, h, wind.v * 3.6, 120, 'km/h', 'WIND'),
    26: (g, w, h) => dial(g, w, h, scope?.el ?? 0, 90, 'Grad', 'HÖHE'),
    25: (g, w, h) =>
      dial(g, w, h, 40 + 6 * Math.sin(time * 0.01) + 12 * Math.min(1, cur.lamp), 100, 'Ampere', 'NETZ'),
  };
  return face;
})();
const BOARD_ALL = () => board && Object.values(board.cells).forEach(c => drawCell(c));
function drawCell(c) {
  c.g.save();
  ink[c.id](c.g, c.w, c.h0);
  c.g.restore();
  gl.activeTexture(gl.TEXTURE0 + 17);
  gl.bindTexture(gl.TEXTURE_2D, board.t);
  gl.texSubImage2D(gl.TEXTURE_2D, 0, c.x * board.Q, c.y * board.Q, gl.RGBA, gl.UNSIGNED_BYTE, c.c);
  c.due = c.dt ? time + c.dt * (LITE ? 2 : 1) : 1e12;
  board.fresh = true;
}
// one picture at a time, so that no frame has to carry them all; now0: seconds
function boardStep() {
  if (!board || (!inside(S.cam) && board.started)) return;
  if (!board.started) {
    board.started = true;
    BOARD_ALL();
  } else if (time >= board.next && !val('stop')) {
    let late = null;
    for (const c of Object.values(board.cells)) if (c.due < time && (!late || c.due < late.due)) late = c;
    if (late) drawCell(late);
    board.next = time + (LITE ? 0.3 : 0.09);
  }
  if (board.fresh) {
    gl.activeTexture(gl.TEXTURE0 + 17);
    gl.bindTexture(gl.TEXTURE_2D, board.t);
    gl.generateMipmap(gl.TEXTURE_2D);
    board.fresh = false;
  }
}
// ----- cameras outside: every few seconds one of them takes a new small picture of the real scene
const CAMS = [
  { at: [-66, 9, 20], to: [-117, 12, 56], f: 0.52 },
  { at: [-355, 122, 610], to: [-491, 92, 783], f: 0.42 },
  { at: [38, -14, 76], to: [89, -44, 157], f: 0.4 },
  { at: [60, 40, -120], to: [560, -60, -400], f: 0.62 },
];
function takeShot(com) {
  if (!board || !land) return;
  board.feed ??= target(board.F[0] * 2, board.F[1] * 2, true);
  const all = !board.shot;
  if (!all && (time < board.shotAt || !inside(S.cam) || LITE)) return;
  board.shotAt = time + 2.5;
  gl.bindFramebuffer(gl.FRAMEBUFFER, board.feed.f);
  gl.enable(gl.DEPTH_TEST);
  gl.disable(gl.BLEND);
  gl.depthMask(true);
  gl.enable(gl.SCISSOR_TEST);
  gl.clearColor(0, 0, 0, 1);
  for (let i = all ? 0 : board.shot % 4; i < (all ? 4 : (board.shot % 4) + 1); i++) {
    const c = CAMS[i],
      [w, h] = board.F,
      n = V3.unit(V3.sub(c.to, c.at)),
      r = V3.unit([n[2], 0, -n[0]]),
      u = [n[1] * r[2] - n[2] * r[1], n[2] * r[0] - n[0] * r[2], n[0] * r[1] - n[1] * r[0]],
      ty = c.f,
      tx = (ty * w) / h,
      N0 = 1,
      F0 = SCENE.far,
      M = [],
      dt = v => -dot(v, c.at);
    for (let k = 0; k < 4; k++) {
      const g = v => (k < 3 ? v[k] : dt(v));
      M.push(
        g(r) / tx,
        g(u) / ty,
        ((F0 + N0) / (F0 - N0)) * g(n) + (k === 3 ? (-2 * F0 * N0) / (F0 - N0) : 0),
        g(n),
      );
    }
    const X = (i & 1) * w,
      Y = (i >> 1) * h,
      own = U => {
        com(U);
        U.M && gl.uniformMatrix4fv(U.M, false, M);
        U.eye && gl.uniform3fv(U.eye, c.at);
      };
    gl.viewport(X, Y, w, h);
    gl.scissor(X, Y, w, h);
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
    gl.useProgram(PP.p);
    own(PP.u);
    gl.uniform1f(PP.u.ssr, 0);
    drawScope(PP.u);
    gl.vertexAttrib4f(4, 0, 8, 0, 1);
    gl.bindVertexArray(meshes.a);
    for (const q of meshes.list) if (Math.hypot(...q.c) > 30) gl.drawArrays(gl.TRIANGLES, q.first, q.n);
    drawLand(own, true);
    gl.depthFunc(gl.LEQUAL);
    gl.depthRange(1, 1);
    gl.depthMask(false);
    gl.useProgram(PK.p);
    own(PK.u);
    gl.uniform3fv(PK.u.rt, r);
    gl.uniform3fv(PK.u.up, u);
    gl.uniform3fv(PK.u.fw, n);
    gl.uniform2f(PK.u.tn, tx, ty);
    gl.uniform1f(PK.u.px, (2 * ty) / h);
    gl.bindVertexArray(nil);
    gl.drawArrays(gl.TRIANGLES, 0, 3);
    gl.depthFunc(gl.LESS);
    gl.depthRange(0, 1);
    gl.depthMask(true);
    board.shot++;
  }
  gl.disable(gl.SCISSOR_TEST);
}
function drawBoard(com) {
  if (!board) return;
  gl.useProgram(PH.p);
  com(PH.u);
  gl.uniform1i(PH.u.AT, 17);
  gl.uniform1i(PH.u.FD, 18);
  bind(17, board.t);
  bind(18, board.feed.t);
  // the cameras open up at night
  gl.uniform1f(PH.u.gain, 0.55 / (0.05 + 0.5 * cur.flood));
  gl.bindVertexArray(board.a);
  gl.drawArrays(gl.TRIANGLES, 0, board.n);
  gl.bindVertexArray(null);
}
