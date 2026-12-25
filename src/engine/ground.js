// ----- open country: ground, sea and bushes for scenes that have them
let floorAt = () => -1e9,
  groundAt = () => -1e9,
  trackMap = null,
  landDraw = null,
  groundUniforms = null;
if (SCENE.ground) {
  const g = sceneData.g,
    raw = atob(g.d),
    n = raw.length / 2,
    H = new Float32Array(n);
  for (let i = 0; i < n; i++) H[i] = (raw.charCodeAt(i * 2) | (raw.charCodeAt(i * 2 + 1) << 8)) * g.q + g.o;
  const at = (x, z) => {
    const u = Math.max(0, Math.min(g.w - 1.001, (x - g.x) / g.s)),
      v = Math.max(0, Math.min(g.h - 1.001, (z - g.z) / g.s)),
      i = u | 0,
      j = v | 0,
      a = u - i,
      b = v - j,
      k = j * g.w + i;
    return (H[k] * (1 - a) + H[k + 1] * a) * (1 - b) + (H[k + g.w] * (1 - a) + H[k + g.w + 1] * a) * b;
  };
  groundAt = at;
  floorAt = (x, z) => Math.max(at(x, z) + 0.5, tideNow + 0.6);
  const ht = tex(gl.TEXTURE_2D, 14);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.R32F, g.w, g.h, 0, gl.RED, gl.FLOAT, H);
  for (const p of [gl.TEXTURE_MIN_FILTER, gl.TEXTURE_MAG_FILTER])
    gl.texParameteri(gl.TEXTURE_2D, p, gl.NEAREST);
  for (const p of [gl.TEXTURE_WRAP_S, gl.TEXTURE_WRAP_T])
    gl.texParameteri(gl.TEXTURE_2D, p, gl.CLAMP_TO_EDGE);
  const ax = ([lo, hi, c, a]) => {
      const l = Math.asinh((lo - c) / a),
        h = Math.asinh((hi - c) / a);
      return [c, a, -l / (h - l), h - l];
    },
    X = ax(SCENE.ground.gx),
    Z = ax(SCENE.ground.gz),
    m = LITE ? SCENE.ground.n >> 1 : SCENE.ground.n,
    v = new Float32Array((m + 1) ** 2 * 2),
    ix = new Uint32Array(m * m * 6);
  for (let j = 0, o = 0; j <= m; j++)
    for (let i = 0; i <= m; i++) {
      v[o++] = i / m;
      v[o++] = j / m;
    }
  for (let j = 0, o = 0; j < m; j++)
    for (let i = 0; i < m; i++) {
      const k = j * (m + 1) + i;
      ix.set([k, k + 1, k + m + 2, k, k + m + 2, k + m + 1], o);
      o += 6;
    }
  const va = gl.createVertexArray();
  gl.bindVertexArray(va);
  buf(v);
  gl.enableVertexAttribArray(0);
  gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);
  buf(ix, gl.ELEMENT_ARRAY_BUFFER);
  // ----- a map of everything that has driven and walked here: red = churned to slush, green = pressed snow, blue = meltwater
  const track =
    SCENE.tracks &&
    (() => {
      const T = SCENE.tracks,
        [X0, Z0, X1, Z1] = T.box,
        W = 1024,
        H = 3072,
        cx = W / (X1 - X0),
        cz = H / (Z1 - Z0),
        k = document.createElement('canvas');
      k.width = W;
      k.height = H;
      const c = k.getContext('2d');
      c.fillStyle = '#000';
      c.fillRect(0, 0, W, H);
      c.globalCompositeOperation = 'lighter';
      c.setTransform(cx, 0, 0, cz, -X0 * cx, -Z0 * cz);
      let sd = 4711;
      const rnd = () => (sd = (sd * 16807) % 2147483647) / 2147483647;
      const curve = p => {
        const o = [];
        for (let i = 0; i < p.length - 1; i++) {
          const a = p[Math.max(0, i - 1)],
            b = p[i],
            d = p[i + 1],
            e = p[Math.min(p.length - 1, i + 2)],
            n = Math.max(2, Math.ceil(Math.hypot(d[0] - b[0], d[1] - b[1]) / 0.6));
          for (let j = 0; j < n; j++) {
            const t = j / n,
              h = q =>
                0.5 *
                (2 * b[q] +
                  (d[q] - a[q]) * t +
                  (2 * a[q] - 5 * b[q] + 4 * d[q] - e[q]) * t * t +
                  (3 * b[q] - a[q] - 3 * d[q] + e[q]) * t * t * t);
            o.push([h(0), h(1)]);
          }
        }
        o.push(p[p.length - 1]);
        return o;
      };
      const side = (p, s, wob = 0) =>
        p.map((q, i) => {
          const a = p[Math.max(0, i - 1)],
            b = p[Math.min(p.length - 1, i + 1)],
            l = Math.hypot(b[0] - a[0], b[1] - a[1]) || 1,
            w = s + wob * Math.sin(i * 0.11 + s * 3);
          return [q[0] + ((b[1] - a[1]) / l) * w, q[1] - ((b[0] - a[0]) / l) * w];
        });
      const line = (p, w, col, dash) => {
        c.strokeStyle = col;
        c.lineWidth = w;
        c.lineCap = dash ? 'butt' : 'round';
        c.lineJoin = 'round';
        c.setLineDash(dash || []);
        c.beginPath();
        p.forEach((q, i) => (i ? c.lineTo(...q) : c.moveTo(...q)));
        c.stroke();
      };
      // a lorry: twin tyres on both sides, tread, a brushed strip between them
      const lorry = (p, shift, a, dark) => {
        const q = side(curve(p), shift, 0.12);
        for (const s of [-1, 1]) {
          const r = side(q, s * 1.02, 0.03),
            d = s < 0 ? dark : dark * 0.55;
          line(r, 0.62, `rgba(${(255 * d) | 0},0,0,${a})`);
          for (const t of [-0.15, 0.15]) {
            const e = side(r, t);
            line(e, 0.25, `rgba(0,150,0,${a})`);
            line(e, 0.23, `rgba(0,90,0,${a})`, [0.11, 0.13]);
          }
          line(side(r, 0.36), 0.1, `rgba(0,38,0,${a})`);
          line(side(r, -0.36), 0.1, `rgba(0,38,0,${a})`);
        }
        line(q, 1.1, `rgba(26,30,0,${a * 0.8})`);
      };
      const belts = (p, a) => {
        const q = curve(p);
        for (const s of [-1, 1]) {
          const r = side(q, s * 1.79);
          // two rows of cleats with a ridge between them, loose snow pushed out at the sides
          line(r, 1.2, `rgba(34,60,0,${a})`);
          for (const t of [-0.31, 0.31]) line(side(r, t), 0.5, `rgba(26,170,0,${a})`, [0.12, 0.135]);
          for (const t of [-0.64, 0.64])
            line(side(r, t, 0.03), 0.09, `rgba(0,120,0,${a * 0.7})`, [0.22, 0.05]);
        }
      };
      const walk = (p, a) => {
        let l = 0,
          n = 0;
        const q = curve(p);
        for (let i = 1; i < q.length; i++) {
          const d = [q[i][0] - q[i - 1][0], q[i][1] - q[i - 1][1]],
            m = Math.hypot(...d);
          l += m;
          if (l < 0.74) continue;
          l = 0;
          n++;
          const s = (n & 1 ? 1 : -1) * 0.13,
            x = q[i][0] + (d[1] / m) * s + rnd() * 0.04,
            z = q[i][1] - (d[0] / m) * s,
            t = Math.atan2(d[1], d[0]);
          c.fillStyle = `rgba(110,190,0,${a})`;
          c.beginPath();
          c.ellipse(x + (d[0] / m) * 0.09, z + (d[1] / m) * 0.09, 0.13, 0.058, t, 0, 7);
          c.ellipse(x - (d[0] / m) * 0.09, z - (d[1] / m) * 0.09, 0.07, 0.045, t, 0, 7);
          c.fill();
        }
      };
      for (const [p, s, a, d] of T.lorry) lorry(p, s, a, d);
      for (const [p, a] of T.belts) belts(p, a);
      for (const [p, a] of T.steps) walk(p, a);
      for (const [x, z, r, col, n] of T.blots)
        for (let i = 0; i < n; i++) {
          const a = rnd() * 7,
            q = Math.sqrt(rnd()) * r;
          c.fillStyle = col;
          c.beginPath();
          c.ellipse(
            x + Math.cos(a) * q,
            z + Math.sin(a) * q,
            0.15 + rnd() * r * 0.32,
            0.12 + rnd() * r * 0.2,
            rnd() * 3,
            0,
            7,
          );
          c.fill();
        }
      const t = tex(gl.TEXTURE_2D, 16);
      gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, gl.RGBA, gl.UNSIGNED_BYTE, k);
      gl.generateMipmap(gl.TEXTURE_2D);
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
      for (const q of [gl.TEXTURE_WRAP_S, gl.TEXTURE_WRAP_T])
        gl.texParameteri(gl.TEXTURE_2D, q, gl.CLAMP_TO_EDGE);
      const an = gl.getExtension('EXT_texture_filter_anisotropic');
      if (an)
        gl.texParameterf(
          gl.TEXTURE_2D,
          an.TEXTURE_MAX_ANISOTROPY_EXT,
          Math.min(LITE ? 2 : 8, gl.getParameter(an.MAX_TEXTURE_MAX_ANISOTROPY_EXT)),
        );
      gl.activeTexture(gl.TEXTURE0);
      return (trackMap = { o: [X0, Z0], s: [X1 - X0, Z1 - Z0], t, w: W, h: H, image: k });
    })();
  // bushes: thick along the crest of the dune, single ones in front
  let sd = 77;
  const rnd = () => (sd = (sd * 16807) % 2147483647) / 2147483647,
    b = [];
  for (let i = 0; i < 120000 && b.length < 9000 * 6; i++) {
    const x = 14 + rnd() * 214,
      z = -55 + rnd() * 205,
      y = at(x, z);
    if (y < 2.3 || x - 14 < (z - 120) * 0.2) continue;
    const e = Math.max(0, Math.min(1, (y - 2.9) / 2.6 + (z > 82 ? 0.45 : 0))),
      p = (e * e * 0.95 + 0.013) * Math.min(1, (228 - x) / 70, (150 - z) / 30, (z + 55) / 45);
    if (rnd() > p) continue;
    if (x > 24 && x < 46 && z > 104) continue;
    const s = (0.5 + 0.8 * rnd()) * (0.5 + 1.9 * e);
    b.push(x, y, z, s, b.length * 0.13, rnd());
  }
  const nb = LITE ? (b.length / 15) | 0 : b.length / 6,
    bv = gl.createVertexArray();
  gl.bindVertexArray(bv);
  buf(new Float32Array(b));
  for (const [i, s, o] of [
    [0, 4, 0],
    [1, 2, 16],
  ]) {
    gl.enableVertexAttribArray(i);
    gl.vertexAttribPointer(i, s, gl.FLOAT, false, 24, o);
    gl.vertexAttribDivisor(i, 1);
  }
  gl.bindVertexArray(null);
  groundUniforms = U => {
    gl.uniform1i(U.HM, 14);
    gl.uniform4f(U.hmR, g.x, g.z, g.s, g.s);
    gl.uniform2f(U.hmS, g.w, g.h);
    U.tide && gl.uniform1f(U.tide, tideNow);
  };
  landDraw = (com, old, Mp, what) => {
    if (what === 'bush') {
      gl.useProgram(PB.p);
      com(PB.u);
      {
        // twigs bend, they do not lie down
        const k = Math.min(1, 11 / (Math.hypot(wind.x, wind.z) + 0.01));
        gl.uniform2f(PB.u.wind, wind.x * k, wind.z * k);
      }
      gl.bindVertexArray(bv);
      gl.drawArraysInstanced(gl.TRIANGLES, 0, 72, nb);
      return;
    }
    gl.useProgram(PG.p);
    com(PG.u);
    gl.uniform1i(PG.u.TK, 16);
    if (track) {
      gl.uniform2f(PG.u.tkO, ...track.o);
      gl.uniform2f(PG.u.tkS, ...track.s);
    }
    groundUniforms(PG.u);
    gl.uniform4f(PG.u.gx, ...X);
    gl.uniform4f(PG.u.gz, ...Z);
    gl.uniformMatrix4fv(PG.u.Mp, false, Mp);
    gl.uniform1f(PG.u.ssr, tg.Mp ? 1 : 0);
    gl.bindVertexArray(va);
    for (const s of [0, 1]) {
      gl.uniform1f(PG.u.sea, s);
      gl.drawElements(gl.TRIANGLES, ix.length, gl.UNSIGNED_INT, 0);
    }
  };
}
