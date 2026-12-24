// ----- camera basis and draw
let B;
function basis() {
  const c = S.cam,
    ap = Math.abs(c.pitch),
    shift = SCENE.upright
      ? (Math.sign(c.pitch) * (ap < 0.45 ? ap : 0.45 * (1 - ramp(0.45, 1.25, ap)))) / zoom
      : 0,
    ts = Math.tan(shift),
    pp = c.pitch - shift,
    cp = Math.cos(pp),
    sp = Math.sin(pp),
    sy = Math.sin(c.yaw),
    cy = Math.cos(c.yaw),
    f = [sy * cp, sp, cy * cp],
    r = [cy, 0, -sy],
    u = [f[1] * r[2] - f[2] * r[1], f[2] * r[0] - f[0] * r[2], f[0] * r[1] - f[1] * r[0]],
    a = tg.w / tg.h;
  const ty =
    (1 / zoom) *
    (a > 1.25 ? Math.tan((32.5 * Math.PI) / 180) : Math.tan(((a < 0.8 ? 38 : 33) * Math.PI) / 180));
  return {
    f,
    r,
    u,
    ts,
    fr: f.map((v, i) => v + u[i] * ts),
    uq: u.map((v, i) => v - f[i] * ts),
    tx: ty * a,
    ty,
  };
}
let time = 40,
  eyeE = 1;
function draw(sway) {
  resize();
  shadow();
  B = basis();
  const c = S.cam,
    e = [c.x + sway[0], c.y + sway[1], c.z],
    { f, r, u, uq, fr, tx, ty } = B,
    n = SCENE.near,
    F = SCENE.far,
    A = (F + n) / (F - n),
    D = (-2 * F * n) / (F - n),
    dt = v => -(v[0] * e[0] + v[1] * e[1] + v[2] * e[2]);
  const M = [];
  for (let i = 0; i < 4; i++) {
    const g = v => (i < 3 ? v[i] : dt(v));
    M.push(g(r) / tx, g(uq) / ty, A * g(f) + (i === 3 ? D : 0), g(f));
  }
  tg.i ^= 1;
  const now0 = tg.res[tg.i],
    old = tg.res[1 - tg.i],
    hNew = tg.his[tg.i],
    hOld = tg.his[1 - tg.i],
    frame = tg.n++ % 64,
    hal = (i, b) => {
      let f = 1,
        r = 0;
      while (i > 0) {
        f /= b;
        r += f * (i % b);
        i = (i / b) | 0;
      }
      return r;
    },
    jx = ((hal((frame % 16) + 1, 2) - 0.5) * 2) / tg.w,
    jy = ((hal((frame % 16) + 1, 3) - 0.5) * 2) / tg.h,
    MJ = M.slice();
  for (let i = 0; i < 4; i++) {
    MJ[i * 4] += jx * M[i * 4 + 3];
    MJ[i * 4 + 1] += jy * M[i * 4 + 3];
  }
  cull(e);
  // the glow below withdraws as you approach it
  const glow = !SCENE.glow
    ? 0
    : Math.max(0, Math.min(1, (c.y - SCENE.glow[0]) / SCENE.glow[1])) *
      (0.8 + 0.2 * Math.sin(time * 0.37) * Math.sin(time * 0.23));
  const com = U => {
    gl.uniform4f(
      U.uLight,
      cur.lamp * (SCENE.lampK || 1),
      (Math.max(U === PK.u ? 0 : 0.055, cur.flood) + env.flash) * (1 - 0.55 * cur.red),
      cur.red,
      glow,
    );
    gl.uniform1f(U.T, time % 3600);
    gl.uniform3fv(U.eye, e);
    U.FL &&
      gl.uniform3fv(
        U.FL,
        env.tint.map(
          (v, i) => v * (1 + (SCENE.tint[i] - 1) * (0.35 + 0.65 * Math.max(env.cloud, ramp(8, -4, env.alt)))),
        ),
      );
    U.sunC &&
      gl.uniform3fv(
        U.sunC,
        env.sc.map(v => v * (1 - 0.55 * cur.red) * SCENE.sky.sun),
      );
    U.sunD && gl.uniform3fv(U.sunD, env.sd);
    U.soft && gl.uniform1f(U.soft, env.soft);
    U.moon && gl.uniform1f(U.moon, env.moon ? 1 : 0);
    U.nite && gl.uniform1f(U.nite, ramp(-3, -13, env.alt));
    U.Ms && gl.uniformMatrix4fv(U.Ms, false, Ms);
    U.uW && gl.uniform4f(U.uW, env.cloud, env.rain, env.snow, env.warm);
    U.M && gl.uniformMatrix4fv(U.M, false, MJ);
    U.fr && gl.uniform1f(U.fr, frame);
    U.flow && gl.uniform1f(U.flow, cur.flow);
    U.sPos && gl.uniform4f(U.sPos, ...wisp.p, wisp.k);
    roverLight(U);
    folkLight(U);
    U.sCol && gl.uniform3f(U.sCol, 1, 0.62, 0.3);
  };
  gl.bindFramebuffer(gl.FRAMEBUFFER, now0.f);
  gl.viewport(0, 0, tg.w, tg.h);
  gl.clearColor(0, 0, 0, 1);
  gl.depthMask(true);
  gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
  gl.enable(gl.DEPTH_TEST);
  gl.disable(gl.BLEND);
  gl.useProgram(PP.p);
  com(PP.u);
  bind(10, old.t);
  bind(11, old.z);
  const Mp = tg.Mp || M;
  gl.uniformMatrix4fv(PP.u.Mp, false, Mp);
  gl.uniform1f(PP.u.ssr, tg.Mp ? 1 : 0);
  airOpaque(PP.u, e);
  drawRover(PP.u);
  drawFolk(PP.u);
  folkLight(PP.u);
  drawSolids(e);
  landDraw && landDraw(com, old, Mp, 'bush');
  gl.useProgram(PP.p);
  for (const s of sets) {
    if (s.m0) {
      gl.bindVertexArray(s.near);
      gl.drawArraysInstanced(gl.TRIANGLES, 0, s.nn, s.m0);
    }
    gl.bindVertexArray(s.va);
    gl.drawArraysInstanced(gl.TRIANGLES, 0, s.n, s.m - s.m0);
  }
  landDraw && landDraw(com, old, Mp, 'ground');
  // the sky comes last and at the very back: only pixels nothing else has covered are worked out
  gl.depthFunc(gl.LEQUAL);
  gl.depthRange(1, 1);
  gl.depthMask(false);
  gl.useProgram(PK.p);
  com(PK.u);
  gl.uniform3fv(PK.u.rt, r);
  gl.uniform3fv(PK.u.up, u);
  gl.uniform3fv(PK.u.fw, fr);
  gl.uniform2f(PK.u.tn, tx, ty);
  gl.uniform1f(PK.u.px, (2 * ty) / tg.h);
  gl.bindVertexArray(nil);
  gl.drawArrays(gl.TRIANGLES, 0, 3);
  gl.depthFunc(gl.LESS);
  gl.depthRange(0, 1);
  gl.enable(gl.BLEND);
  gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
  if (PY) {
    gl.useProgram(PY.p);
    com(PY.u);
    gl.bindVertexArray(nil);
    for (const [a, b] of SCENE.streams) {
      gl.uniform4fv(PY.u.y0, a);
      gl.uniform4fv(PY.u.y1, b);
      gl.drawArrays(gl.TRIANGLES, 0, 96);
    }
  }
  if (FALLS.length && cur.flow > 0.01) {
    for (const [a, b, ls, dn, rim = 0] of e[2] < -13 ? [FALLS[1], FALLS[0], FALLS[2], FALLS[3]] : FALLS) {
      gl.useProgram(PW.p);
      com(PW.u);
      gl.uniform4fv(PW.u.F0, a);
      gl.uniform4fv(PW.u.F1, b);
      gl.uniform1f(PW.u.rim, rim);
      gl.bindVertexArray(sheet.a);
      const l2 = ls.length > 2 && cur.flow > 0.6 ? [ls[1], ls[3]] : ls,
        o = e[2] < a[3] - 6 ? l2 : [...l2].reverse();
      for (const z of o) {
        gl.uniform1f(PW.u.dz, z);
        gl.drawArrays(gl.TRIANGLES, 0, sheet.n);
      }
      gl.useProgram(PS.p);
      com(PS.u);
      gl.uniform4fv(PS.u.F0, a);
      gl.uniform4fv(PS.u.F1, b);
      gl.uniform1f(PS.u.rim, rim);
      gl.uniform1f(PS.u.px, tg.h / ty / 2);
      gl.bindVertexArray(drops.a);
      gl.drawArrays(gl.POINTS, 0, LITE ? dn >> 1 : dn);
    }
  }
  {
    const n = airSparks(e);
    if (n) {
      gl.useProgram(PE.p);
      com(PE.u);
      gl.uniform1f(PE.u.px, tg.h / ty / 2);
      gl.bindVertexArray(spark.a);
      gl.drawArrays(gl.POINTS, 0, n);
    }
    if (trail.n) {
      gl.useProgram(PJ.p);
      com(PJ.u);
      gl.uniform2f(PJ.u.vp, tg.w / 2, tg.h / 2);
      gl.uniform1f(PJ.u.px, tg.h / ty / 2);
      gl.bindVertexArray(trail.a);
      gl.drawArraysInstanced(gl.TRIANGLES, 0, 6, trail.n);
    }
  }
  if (SCENE.steam) {
    gl.useProgram(PV.p);
    com(PV.u);
    gl.uniform4fv(PV.u['st[0]'], SCENE.steam.flat());
    gl.uniform1f(PV.u.px, tg.h / ty / 2);
    gl.bindVertexArray(drops.a);
    gl.drawArrays(gl.POINTS, 0, 110);
  }
  gl.disable(gl.BLEND);
  gl.disable(gl.DEPTH_TEST);
  bind(11, null);
  bind(10, null);
  gl.bindVertexArray(nil);
  bind(4, now0.z);
  if (PA && fine())
    quad(PA, tg.ao, U => {
      com(U);
      gl.uniform2f(U.tn, tx, ty);
      gl.uniform2f(U.px, 1 / tg.w, 1 / tg.h);
    });
  quad(PF, tg.fog, U => {
    com(U);
    gl.uniform3fv(U.rt, r);
    gl.uniform3fv(U.up, u);
    gl.uniform3fv(U.fw, fr);
    gl.uniform2f(U.tn, tx, ty);
    {
      const C = SCENE.clouds;
      gl.uniform4f(
        U.cl,
        C ? C.y[0] : 0,
        C ? C.y[1] : 1,
        C ? 1 / C.size : 1,
        C ? drift.k * (1 - 0.5 * glass.a) : 0,
      );
      gl.uniform4f(U.cOff, drift.x, drift.y, drift.z, drift.th);
    }
    gl.uniform1f(U.mist, cur.mist * (1 - 0.88 * glass.a * Math.min(1, Math.max(0, zoom - 3) / 6)));
  });
  quad(PC, tg.mix, U => {
    bind(13, now0.z);
    gl.uniform1i(U.Z, 13);
    bind(4, now0.t);
    bind(5, tg.fog.t);
    bind(6, tg.ao.t);
    gl.uniform2f(U.px, 1 / tg.fog.w, 1 / tg.fog.h);
    gl.uniform1f(U.k, PA && fine() ? 0.9 : 0);
  });
  quad(PX, hNew, U => {
    bind(5, hOld.t);
    bind(4, tg.mix.t);
    bind(13, now0.z);
    gl.uniform1i(U.Z, 13);
    gl.uniformMatrix4fv(U.Mp, false, Mp);
    gl.uniform3fv(U.eye, e);
    gl.uniform3fv(U.rt, r);
    gl.uniform3fv(U.up, u);
    gl.uniform3fv(U.fw, fr);
    gl.uniform2f(U.tn, tx, ty);
    gl.uniform2f(U.px, 1 / tg.w, 1 / tg.h);
    gl.uniform2f(U.jt, (jx * tg.w) / 2, (jy * tg.h) / 2);
    gl.uniform1f(U.k, tg.Mp ? 0.08 : 1);
  });
  tg.Mp = M;
  let shown = hNew;
  if (env.rain > 0.02 || env.snow > 0.02) {
    shown = tg.mix;
    gl.bindFramebuffer(gl.READ_FRAMEBUFFER, hNew.f);
    gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER, shown.f);
    gl.blitFramebuffer(0, 0, tg.w, tg.h, 0, 0, tg.w, tg.h, gl.COLOR_BUFFER_BIT, gl.NEAREST);
    gl.bindFramebuffer(gl.FRAMEBUFFER, shown.f);
    gl.viewport(0, 0, tg.w, tg.h);
    bind(4, null);
    const sn = env.snow > env.rain;
    gl.useProgram(PR.p);
    com(PR.u);
    gl.uniformMatrix4fv(PR.u.M, false, M);
    bind(13, now0.z);
    gl.uniform1i(PR.u.Z, 13);
    gl.uniform2f(PR.u.wind, env.wx, env.wz);
    gl.uniform2f(PR.u.vp, tg.w / 2, tg.h / 2);
    gl.uniform1f(PR.u.px, tg.h / ty / 2);
    gl.uniform1f(PR.u.pt, sn ? 1 : 0);
    gl.bindVertexArray(veil.a);
    gl.enable(gl.BLEND);
    gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
    gl.drawArraysInstanced(
      gl.TRIANGLES,
      0,
      6,
      (veil.n * (LITE ? 0.5 : 1) * Math.min(1, 0.25 + 0.75 * (sn ? env.snow : env.rain))) | 0,
    );
    gl.disable(gl.BLEND);
    gl.bindVertexArray(nil);
  }
  let src = shown;
  tg.dn.forEach((d, i) => {
    quad(PD, d, U => {
      bind(4, src.t);
      const e = i ? 0.5 : 0.5 + down * 0.5;
      gl.uniform2f(U.px, e / src.w, e / src.h);
      gl.uniform1f(U.k, i ? 0 : 2.2);
    });
    src = d;
  });
  gl.blendFunc(gl.ONE, gl.ONE);
  for (let i = 4; i >= 0; i--) {
    const d = tg.up[i],
      s = src;
    quad(PU, d, U => {
      bind(4, s.t);
      gl.uniform2f(U.px, 1 / s.w, 1 / s.h);
      gl.uniform1f(U.k, 0.62);
    });
    gl.enable(gl.BLEND);
    quad(PU, d, U => {
      bind(4, tg.dn[i].t);
      gl.uniform2f(U.px, 0.5 / d.w, 0.5 / d.h);
      gl.uniform1f(U.k, 0.16);
    });
    gl.disable(gl.BLEND);
    src = d;
  }
  quad(PT, null, U => {
    gl.uniform1f(U.sh, (+$('sharp').value - 40) / 60);
    gl.uniform2f(U.px, 1 / tg.w, 1 / tg.h);
    bind(4, shown.t);
    bind(5, tg.up[0].t);
    gl.uniform1f(U.k, 0.5 * eyeE * (1 - 0.25 * glass.a));
    gl.uniform1f(U.T, calm ? 0 : time);
  });
  airLook(e, now0);
}
