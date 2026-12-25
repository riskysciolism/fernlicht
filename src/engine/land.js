// ----- high country: mesas with real walls, mountains all round, pines and the lights of a town.
// Nothing of it is stored: outlines and heights come from SCENE.land, the rest is noise that gives the same rock every time.
const land = (() => {
  const L = SCENE.land;
  if (!L) return null;
  let sd = 20261;
  const rnd = () => (sd = (sd * 16807) % 2147483647) / 2147483647;
  // value noise in space, table driven
  const TB = Float32Array.from({ length: 4096 }, rnd),
    cell = (x, y, z) => TB[(Math.imul(x, 73856093) ^ Math.imul(y, 19349663) ^ Math.imul(z, 83492791)) & 4095],
    ns = (x, y, z) => {
      const X = Math.floor(x),
        Y = Math.floor(y),
        Z = Math.floor(z);
      let a = x - X,
        b = y - Y,
        c = z - Z;
      a = a * a * (3 - 2 * a);
      b = b * b * (3 - 2 * b);
      c = c * c * (3 - 2 * c);
      const p = (Y, Z) => cell(X, Y, Z) * (1 - a) + cell(X + 1, Y, Z) * a;
      return (
        (p(Y, Z) * (1 - b) + p(Y + 1, Z) * b) * (1 - c) + (p(Y, Z + 1) * (1 - b) + p(Y + 1, Z + 1) * b) * c
      );
    },
    fbm = (x, y, z, o) => {
      let s = 0,
        a = 0.5,
        n = 0;
      for (let i = 0; i < o; i++) {
        s += a * ns(x, y, z);
        n += a;
        x = x * 2.03 + 17.1;
        y = y * 2.03 + 3.7;
        z = z * 2.03 + 9.2;
        a *= 0.5;
      }
      return s / n;
    },
    ridge = (x, y, z, o) => {
      let s = 0,
        a = 0.5,
        n = 0;
      for (let i = 0; i < o; i++) {
        s += a * (1 - Math.abs(2 * ns(x, y, z) - 1));
        n += a;
        x = x * 2.1 + 5.3;
        y = y * 2.1 + 1.9;
        z = z * 2.1 + 8.8;
        a *= 0.5;
      }
      return s / n;
    };
  const VS = [],
    XS = [];
  let nv = 0;
  // a grid of points becomes triangles with normals from its neighbours; wrap: the rows close on themselves
  const grid = (P, ao, m, k, wrap, out) => {
    const first = nv,
      V = new Float32Array(m * k * 8),
      X = new Uint32Array((k - 1) * (wrap ? m : m - 1) * 6),
      at = (i, j) => (j * m + (wrap ? (i + m) % m : Math.max(0, Math.min(m - 1, i)))) * 3;
    for (let j = 0; j < k; j++)
      for (let i = 0; i < m; i++) {
        const a = at(i - 1, j),
          b = at(i + 1, j),
          c = at(i, Math.max(0, j - 1)),
          d = at(i, Math.min(k - 1, j + 1)),
          u = [P[b] - P[a], P[b + 1] - P[a + 1], P[b + 2] - P[a + 2]],
          v = [P[d] - P[c], P[d + 1] - P[c + 1], P[d + 2] - P[c + 2]];
        const n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]],
          o = at(i, j),
          e = (o / 3) * 8,
          l = Math.sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]),
          s = (out(n, i, j) < 0 ? -1 : 1) / (l || 1);
        V[e] = P[o];
        V[e + 1] = P[o + 1];
        V[e + 2] = P[o + 2];
        V[e + 3] = ao[o / 3];
        V[e + 4] = n[0] * s;
        V[e + 5] = l > 1e-9 ? n[1] * s : 1;
        V[e + 6] = n[2] * s;
      }
    for (let j = 0, x = 0; j < k - 1; j++)
      for (let i = 0; i < (wrap ? m : m - 1); i++) {
        const a = first + j * m + i,
          b = first + j * m + ((i + 1) % m);
        for (const q of [a, b, b + m, a, b + m, a + m]) X[x++] = q;
      }
    nv += m * k;
    VS.push(V);
    XS.push(X);
  };
  const lite = LITE ? 0.5 : 1,
    tops = [];
  for (const q of L.mesas) {
    const m = Math.round(q.n * lite),
      n = q.out.length,
      E = [];
    // smooth outline, evenly spaced
    const dense = [];
    for (let i = 0; i < n; i++)
      for (let k = 0; k < 24; k++) {
        const [a, b, c, d] = [-1, 0, 1, 2].map(o => q.out[(i + o + n) % n]),
          t = k / 24,
          h = x =>
            0.5 *
            (2 * b[x] +
              (c[x] - a[x]) * t +
              (2 * a[x] - 5 * b[x] + 4 * c[x] - d[x]) * t * t +
              (3 * b[x] - a[x] - 3 * c[x] + d[x]) * t ** 3);
        dense.push([h(0), h(1)]);
      }
    let len = [0];
    dense.forEach((p, i) => {
      const r = dense[(i + 1) % dense.length];
      len.push(len[i] + Math.hypot(r[0] - p[0], r[1] - p[1]));
    });
    const all = len.at(-1);
    for (let i = 0, j = 0; i < m; i++) {
      const s = (all * i) / m;
      while (len[j + 1] < s) j++;
      const t = (s - len[j]) / (len[j + 1] - len[j]),
        a = dense[j],
        b = dense[(j + 1) % dense.length];
      E.push([a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t]);
    }
    const c = [0, 1].map(x => E.reduce((s, p) => s + p[x], 0) / m);
    const N = E.map((_, i) => {
      const w = Math.max(2, Math.round(m / 60)),
        a = E[(i - w + m) % m],
        b = E[(i + w) % m];
      let x = b[1] - a[1],
        z = a[0] - b[0];
      const l = Math.hypot(x, z) || 1;
      if (x * (E[i][0] - c[0]) + z * (E[i][1] - c[1]) < 0) ((x = -x), (z = -z));
      return [x / l, z / l];
    });
    const R = q.rough,
      kt = Math.round(Math.max(26, q.rows * 0.36) * lite),
      kw = Math.round(q.rows * lite),
      K = kt + kw,
      P = new Float32Array(m * K * 3),
      ao = new Float32Array(m * K),
      topAt = (x, z, f) => {
        // f: 0 in the middle, 1 at the edge
        const g = 18 * R ** 0.6;
        return (
          q.top +
          (fbm(x / g, 3, z / g, 4) - 0.5) * 3.4 * R +
          // long swells, so that no top is a table
          (fbm(x / (62 * R), 8, z / (62 * R), 2) - 0.5) * 7 * R * Math.min(1, (1.02 - f) * 3) +
          q.rise[0] * Math.max(0, Math.hypot(x - E[0][0], z - E[0][1]) - q.rise[1]) * 0.6 -
          0.9 * R * Math.max(0, f - 0.9) ** 2 * 60
        );
      };
    for (let i = 0; i < m; i++) {
      // bays and noses in two sizes; in places the grass rolls over the edge before the wall begins
      const jag =
          (fbm(E[i][0] / (7 * R), 1, E[i][1] / (7 * R), 5) - 0.5) * 7 * R +
          (ridge(E[i][0] / (26 * R), 4, E[i][1] / (26 * R), 3) - 0.6) * 9 * R,
        roll = q.roll * Math.max(0, fbm(E[i][0] / (15 * R), 6, E[i][1] / (15 * R), 3) - 0.42) * 2.6,
        ex = E[i][0] + N[i][0] * jag,
        ez = E[i][1] + N[i][1] * jag;
      for (let j = 0; j < K; j++) {
        const o = (j * m + i) * 3;
        if (j < kt) {
          const f = 1 - (1 - j / (kt - 1)) ** 1.7,
            x = c[0] + (ex - c[0]) * f,
            z = c[1] + (ez - c[1]) * f;
          P[o] = x;
          P[o + 1] = topAt(x, z, f);
          P[o + 2] = z;
          ao[o / 3] = 1;
        } else {
          const u = (j - kt + 1) / kw,
            t = q.deep * u ** 1.55,
            y0 = topAt(ex, ez, 1),
            y = y0 - t;
          // the wall steps back in ledges, breaks into pillars, spreads towards its foot
          const px = ex,
            pz = ez,
            g = 1 / R,
            on = Math.min(1, t / (3 * R)),
            // joints lean a little, as if the whole block had been tilted once
            pil = ridge((px * g + y * 0.16 * g) / 13, (y * g) / 40, (pz * g) / 13, 5),
            big = fbm((px * g) / 34, (y * g) / 40, (pz * g) / 34, 3) - 0.5,
            wy = y / (5.2 * q.step) + 1.6 * fbm((px * g) / 30, 7, (pz * g) / 30, 2),
            led = wy - Math.floor(wy),
            stp = led < 0.75 ? 0 : (led - 0.75) * 4,
            rub = fbm((px * g) / 3.1, (y * g) / 3.6, (pz * g) / 3.1, 3) - 0.5;
          let d =
            on * (R * (9 * big + 5.2 * (pil - 0.55) + 2.0 * rub) - 1.1 * q.step * stp * (0.5 + pil)) +
            t * q.wide +
            roll * (1 - Math.exp(-t / (roll * 0.9 + 0.5))) +
            Math.max(0, t - q.deep * 0.42) * 0.42;
          P[o] = ex + N[i][0] * d;
          P[o + 1] = y + on * R * 1.4 * (rub + big);
          P[o + 2] = ez + N[i][1] * d;
          ao[o / 3] =
            (0.34 + 0.66 * Math.min(1, Math.max(0, pil * 1.5 - 0.35))) *
            (0.42 + 0.58 * Math.exp(-t / (75 * Math.max(1, R * 0.6))));
        }
      }
    }
    grid(P, ao, m, K, true, (nn, i, j) =>
      j < kt - 1 ? nn[1] : nn[0] * N[i][0] + nn[2] * N[i][1] + 0.35 * nn[1],
    );
    tops.push({ E, topAt, c, q });
  }
  // ----- the mountains: a fan of rings round the cabin
  const mix = (a, b, t) => a + (b - a) * t,
    crest = yaw => {
      const C = L.crest;
      let i = 1;
      while (i < C.length - 1 && C[i][0] < yaw) i++;
      const t = Math.max(0, Math.min(1, (yaw - C[i - 1][0]) / (C[i][0] - C[i - 1][0]))),
        s = t * t * (3 - 2 * t);
      return [1, 2, 3].map(k => mix(C[i - 1][k], C[i][k], s));
    };
  const hill = (x, z) => {
    const r = Math.hypot(x, z),
      [h, a, b] = crest(Math.atan2(x, z) / RAD),
      w = 0.5 * (fbm(x / 640, 11, z / 640, 3) - 0.5),
      t = Math.max(0, Math.min(1.3, (r - a) / (b - a) + w)),
      s = t < 1 ? t * t * (3 - 2 * t) : 1 - (t - 1) * 0.4,
      rg = ridge(x / 760, 5, z / 760, 7);
    let y = L.floor + 130 * fbm(x / 260, 2, z / 260, 5) ** 1.5 + (h - L.floor) * s * (0.62 + 0.62 * rg);
    for (const [hx, hz, hh, hw] of L.hills) {
      const d = Math.hypot(x - hx, z - hz) / hw,
        k = Math.exp(-d * d * 1.2);
      y = mix(
        y,
        hh + (rg - 0.5) * 44 * Math.min(1, d * 2),
        k * (d < 0.35 ? 1 : Math.min(1, 1.25 - d * 0.35)),
      );
    }
    return y;
  };
  {
    const m = Math.round(760 * lite),
      k = Math.round(230 * lite),
      P = new Float32Array(m * k * 3),
      ao = new Float32Array(m * k);
    for (let j = 0; j < k; j++) {
      const r = 60 * Math.exp((j / (k - 1)) * Math.log(6900 / 60));
      for (let i = 0; i < m; i++) {
        const a = (i / m) * 2 * Math.PI,
          x = Math.sin(a) * r,
          z = Math.cos(a) * r,
          o = (j * m + i) * 3,
          y = hill(x, z);
        P[o] = x;
        P[o + 1] = y;
        P[o + 2] = z;
        ao[o / 3] = 0.55 + 0.45 * Math.min(1, Math.max(0, (y - L.floor) / 220));
      }
    }
    grid(P, ao, m, k, true, n => n[1]);
  }
  const inPoly = (E, x, z) => {
    let c = false;
    for (let i = 0, j = E.length - 1; i < E.length; j = i++)
      if (
        E[i][1] > z !== E[j][1] > z &&
        x < ((E[j][0] - E[i][0]) * (z - E[i][1])) / (E[j][1] - E[i][1]) + E[i][0]
      )
        c = !c;
    return c;
  };
  const surface = (x, z) => {
    let y = hill(x, z);
    for (const t of tops) if (inPoly(t.E, x, z)) y = Math.max(y, t.topAt(x, z, 0));
    return y;
  };
  const vao = gl.createVertexArray(),
    count = XS.reduce((s, x) => s + x.length, 0),
    join = (T, l) => {
      const o = new T(l.reduce((s, x) => s + x.length, 0));
      let at = 0;
      for (const x of l) (o.set(x, at), (at += x.length));
      return o;
    };
  gl.bindVertexArray(vao);
  buf(join(Float32Array, VS));
  for (const i of [0, 1]) {
    gl.enableVertexAttribArray(i);
    gl.vertexAttribPointer(i, 4, gl.FLOAT, false, 32, i * 16);
  }
  buf(join(Uint32Array, XS), gl.ELEMENT_ARRAY_BUFFER);
  gl.bindVertexArray(null);
  // ----- pines: whorls of drooping boughs round a stem; needles are cut out by the shader
  const pine = (rows, arms, cut) => {
    const v = [],
      tri = (...p) => p.forEach(q => v.push(...q));
    // stem: three sided, kind -1
    for (let i = 0; i < 5; i++) {
      const p = (k, y) => [
        Math.cos(k * 1.2566) * 0.016 * (1 - y),
        y,
        Math.sin(k * 1.2566) * 0.016 * (1 - y),
        -1,
        0,
      ];
      tri(p(i, 0), p(i + 1, 0), p(i + 1, 0.98), p(i, 0), p(i + 1, 0.98), p(i, 0.98));
    }
    for (let j = 0; j < rows; j++) {
      const t = (j + 0.5) / rows,
        y = 0.13 + 0.85 * t ** 0.92,
        l0 = 0.225 * (1 - t) ** 0.8 + 0.016;
      for (let i = 0; i < arms; i++) {
        const a = ((i + (j % 2) * 0.5) / arms) * 6.2832 + rnd() * 0.7,
          l = l0 * (0.72 + 0.5 * rnd()),
          dr = 0.22 + 0.34 * (1 - t) + 0.12 * rnd(),
          w = l * (0.3 + 0.12 * rnd()) + 0.004,
          d = [Math.cos(a), Math.sin(a)],
          b = y + (rnd() - 0.5) * (0.5 / rows),
          // along the bough, across it; the tip lifts again
          p = (u, s) => [
            d[0] * l * u - d[1] * w * s * (1 - 0.72 * u),
            b - l * (dr * u - 0.3 * u * u) - Math.abs(s) * l * 0.1,
            d[1] * l * u + d[0] * w * s * (1 - 0.72 * u),
            s,
            u,
          ];
        for (let k = 0; k < cut; k++) {
          const u0 = k / cut,
            u1 = (k + 1) / cut;
          for (const s of [-1, 1]) tri(p(u0, 0), p(u1, 0), p(u1, s), p(u0, 0), p(u1, s), p(u0, s));
        }
      }
    }
    return new Float32Array(v);
  };
  const near = [],
    far = [];
  for (const f of L.pines)
    for (let i = 0; i < f.n * (f.near ? 1 : lite); i++) {
      const a = rnd() * 6.2832,
        r = Math.sqrt(rnd()) * f.r,
        x = f.at[0] + Math.cos(a) * r,
        z = f.at[1] + Math.sin(a) * r,
        y = surface(x, z),
        far2 = Math.hypot(x, z) > 300;
      if (y < -130 || (far2 && fbm(x / 60, 4, z / 60, 2) < 0.4)) continue;
      // no tree stands on a wall, none in front of the tower
      if (Math.abs(surface(x + 1.5, z) - y) > 2.4 || Math.abs(surface(x, z + 1.5) - y) > 2.4) continue;
      if (Math.hypot(x + 491, z - 783) < 20) continue;
      (f.near ? near : far).push(x, y - 0.25, z, mix(f.h[0], f.h[1], rnd()), rnd() * 6.28, rnd());
    }
  const wood = [
    [pine(LITE ? 22 : 34, LITE ? 7 : 9, LITE ? 2 : 3), near],
    [pine(LITE ? 7 : 11, 5, 1), far],
  ].map(([mesh, at]) => {
    const a = gl.createVertexArray();
    gl.bindVertexArray(a);
    buf(mesh);
    for (const [i, s, o] of [
      [0, 3, 0],
      [1, 2, 12],
    ]) {
      gl.enableVertexAttribArray(i);
      gl.vertexAttribPointer(i, s, gl.FLOAT, false, 20, o);
    }
    buf(new Float32Array(at));
    for (const [i, s, o] of [
      [2, 4, 0],
      [3, 2, 16],
    ]) {
      gl.enableVertexAttribArray(i);
      gl.vertexAttribPointer(i, s, gl.FLOAT, false, 24, o);
      gl.vertexAttribDivisor(i, 1);
    }
    gl.bindVertexArray(null);
    return { a, n: mesh.length / 5, c: at.length / 6 };
  });
  // ----- lights of the town and of the yard under the tower: place, colour, size
  const li = [];
  if (L.town)
    for (let i = 0; i < 9000 && li.length < L.town.n * 7; i++) {
      const T = L.town,
        a = mix(...T.yaw, rnd()) * RAD,
        r = mix(...T.far, Math.sqrt(rnd())),
        x = Math.sin(a) * r,
        z = Math.cos(a) * r,
        y = hill(x, z);
      // houses line up along the slope: roads follow the height
      const road = Math.abs(((y / 34 + fbm(x / 160, 9, z / 160, 2) * 1.5) % 1) - 0.5) < 0.13;
      if (y < T.up[0] || y > T.up[1] || fbm(x / 170, 6, z / 170, 2) < 0.43 || (!road && rnd() > 0.1))
        continue;
      const w = rnd();
      li.push(
        x,
        y + 3,
        z,
        ...(w < 0.62 ? [1, 0.56, 0.22] : w < 0.92 ? [1, 0.8, 0.55] : [0.7, 0.88, 1]),
        0.5 + 1.3 * rnd() ** 3,
      );
    }
  if (L.lot)
    for (let i = 0; i < L.lot[2]; i++) {
      const x = L.lot[0][0] + (rnd() - 0.5) * 2 * L.lot[1],
        z = L.lot[0][1] + (rnd() - 0.5) * 2 * L.lot[1];
      li.push(x, hill(x, z) + 6, z, 1, 0.6, 0.26, 0.45 + 0.35 * rnd());
    }
  const lights = gl.createVertexArray();
  gl.bindVertexArray(lights);
  buf(new Float32Array(li));
  for (const [i, s, o] of [
    [0, 3, 0],
    [1, 4, 12],
  ]) {
    gl.enableVertexAttribArray(i);
    gl.vertexAttribPointer(i, s, gl.FLOAT, false, 28, o);
  }
  gl.bindVertexArray(null);
  // the stone is drawn once
  const S0 = LITE ? 512 : 1024,
    rock = tex(gl.TEXTURE_2D, 19),
    fb = gl.createFramebuffer();
  gl.texStorage2D(gl.TEXTURE_2D, Math.log2(S0) + 1, gl.RGBA8, S0, S0);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
  const an = gl.getExtension('EXT_texture_filter_anisotropic');
  if (an) gl.texParameterf(gl.TEXTURE_2D, an.TEXTURE_MAX_ANISOTROPY_EXT, LITE ? 2 : 8);
  gl.bindFramebuffer(gl.FRAMEBUFFER, fb);
  gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, rock, 0);
  gl.viewport(0, 0, S0, S0);
  gl.disable(gl.DEPTH_TEST);
  gl.disable(gl.BLEND);
  gl.useProgram(PRK.p);
  gl.bindVertexArray(nil);
  gl.drawArrays(gl.TRIANGLES, 0, 3);
  gl.bindFramebuffer(gl.FRAMEBUFFER, null);
  gl.deleteFramebuffer(fb);
  gl.activeTexture(gl.TEXTURE0 + 19);
  gl.bindTexture(gl.TEXTURE_2D, rock);
  gl.generateMipmap(gl.TEXTURE_2D);
  floorAt = surface;
  return { vao, count, wood, lights, nl: li.length / 7, surface, hill };
})();
// rock and trees; plain: for the camera pictures on the screens, without the costly close look
function drawLand(com, plain) {
  if (!land) return;
  gl.useProgram(PO.p);
  com(PO.u);
  gl.uniform4fv(
    PO.u['lp[0]'],
    SCENE.land.lamps.flatMap(q => [...q.slice(0, 3), q[6] * cur.lamp]),
  );
  gl.uniform3fv(
    PO.u['lq[0]'],
    SCENE.land.lamps.flatMap(q => q.slice(3, 6)),
  );
  gl.uniform1f(PO.u.plain, plain ? 1 : 0);
  gl.uniform1i(PO.u.RK, 19);
  gl.bindVertexArray(land.vao);
  gl.drawElements(gl.TRIANGLES, land.count, gl.UNSIGNED_INT, 0);
  gl.useProgram(PN.p);
  com(PN.u);
  gl.uniform1f(PN.u.plain, plain ? 1 : 0);
  {
    const k = Math.min(1, 9 / (Math.hypot(wind.x, wind.z) + 0.01));
    gl.uniform2f(PN.u.wind, wind.x * k, wind.z * k);
  }
  land.wood.forEach((q, i) => {
    if (!q.c || (plain && !i)) return;
    gl.uniform1f(PN.u.fineT, i ? 0 : 1);
    gl.bindVertexArray(q.a);
    gl.drawArraysInstanced(gl.TRIANGLES, 0, q.n, q.c);
  });
  gl.bindVertexArray(null);
}
// additive, after the sky
function drawTown(com, px) {
  if (!land || !land.nl || cur.flood > 0.6) return;
  gl.useProgram(PI2.p);
  com(PI2.u);
  gl.uniform1f(PI2.u.px, px);
  gl.uniform1f(PI2.u.k, (1 - ramp(0.12, 0.6, cur.flood)) * cur.lamp);
  gl.bindVertexArray(land.lights);
  gl.drawArrays(gl.POINTS, 0, land.nl);
}
// after the smoothing over time, which would swallow something so small and quick
function drawBirds(com, M, depth) {
  // they sleep at night and stay away in heavy weather
  const n = ramp(0.12, 0.3, cur.flood) * (1 - ramp(0.25, 0.8, Math.max(env.rain, env.snow)));
  if (!SCENE.land?.birds || n < 0.02) return;
  bind(13, depth);
  gl.enable(gl.BLEND);
  gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
  gl.disable(gl.DEPTH_TEST);
  gl.useProgram(PBI.p);
  com(PBI.u);
  gl.uniformMatrix4fv(PBI.u.M, false, M);
  gl.uniform1i(PBI.u.Z, 13);
  gl.uniform4fv(PBI.u['flock[0]'], SCENE.land.birds.flat());
  gl.uniform1f(PBI.u.awake, n);
  gl.bindVertexArray(nil);
  gl.drawArrays(gl.TRIANGLES, 0, 6 * 26);
  gl.bindVertexArray(null);
  gl.disable(gl.BLEND);
}
