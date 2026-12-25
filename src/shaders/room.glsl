  // ----- furniture and instruments
  if (m >= 17 && m <= 27) {
    vec3 al = vc.rgb, g = n;
    vec2 s = Lp.xy;
    float ed = Ln.x, ds = length(P - eye), px = max(length(dFdx(P)), length(dFdy(P))), nf = smoothstep(9., 2., ds),
          sh = 26., gloss = .35, met = 0., thin = 0.;
    if (ds > 60.) nf = 0.;
    // two directions on the surface
    vec3 r1 = cross(dFdy(P), n), r2 = cross(n, dFdx(P));
    float sg = dot(cross(dFdx(P), dFdy(P)), n) < 0. ? -1. : 1.;
    vec3 T0 = normalize((r1 * dFdx(s.x) + r2 * dFdy(s.x)) * sg + 1e-7), T1 = normalize((r1 * dFdx(s.y) + r2 * dFdy(s.y)) * sg + 1e-7);
#define BUMP(q, e, k) { vec2 q0 = q; float h0 = texture(N, q0).r; n = normalize(n + (T0 * (h0 - texture(N, q0 + vec2(e, 0)).r) + T1 * (h0 - texture(N, q0 + vec2(0, e)).r)) * (k)); }
    float n1 = texture(N, s * .83).r, n2 = texture(N, s * 3.1 + .3).g, n3 = texture(N, s * 11.).b;
    if (m == 17) {
      // painted steel, used for years: hazy grime, bright edges, fine scratches
      bool cool = al.b > al.r * 1.25;  // instruments and frames: cleaner, no rust
      al *= .82 + .36 * n1;
      al = mix(al, al * .55, smoothstep(.54, .76, n2 * .6 + n1 * .4) * (cool ? .45 : .7));
      float wear = smoothstep(.0045, .0, ed) * smoothstep(.40, .62, n2 * .5 + n3 * .5) * nf;
      al = mix(al, cool ? vec3(.15, .19, .20) : vec3(.22, .23, .22), wear * .75);
      al = mix(al, vec3(.11, .052, .024), smoothstep(.66, .78, n1 * .5 + n2 * .5) * (cool ? .10 : .5));
      float scr = smoothstep(.70, .74, texture(N, vec2(s.x * 1.3 + s.y * .4, s.y * 17.)).r) * nf;
      al += .018 * scr;
      al += vec3(.010, .013, .014) * smoothstep(.45, .8, n3 * .5 + n1 * .5) * smoothstep(.55, 1., g.y);  // dust lies on top
      BUMP(s * 5.3, .02, .35 * nf)
      sh = 30.; gloss = .46 + .4 * wear - .26 * n2; met = .45;
    } else if (m == 18) {
      // walnut: long grain, pores, oil
      bool lay = abs(g.y) > .7;
      vec2 q = lay ? (abs(P.x + 2.) < 1.5 && P.y < 1. || P.y > 2. || P.x > 0. ? s.yx : s) : s;
      float ring = texture(N, vec2(q.x * .16 + vc.r * 31., q.y * 2.6 + vc.g * 57.)).r, fib = texture(N, vec2(q.x * .55, q.y * 21.)).g,
            pore = smoothstep(.60, .72, texture(N, vec2(q.x * 1.6, q.y * 62.)).b);
      float bandy = .5 + .5 * sin((ring * 9. + q.y * 22.) * 2.2);
      al *= .62 + .55 * bandy * ring * 1.5 + .28 * fib;
      al *= 1. - .35 * pore * nf;
      al = mix(al, al * 1.5, smoothstep(.006, .0, ed) * .35 * nf);
      n = normalize(n + (T0 * (fib - .5) * .0 + T1 * (fib - .5)) * .05 * nf);
      sh = 48.; gloss = .62;
    } else if (m == 19) {
      // worn leather: grain, creases that darken, highlights where it is polished
      float gr = texture(N, s * 23.).r * .6 + texture(N, s * 41.).g * .4, wr = texture(N, s * 1.7).g * .5 + texture(N, vec2(s.x * 5., s.y * 3.7)).r * .5;
      al *= .68 + .60 * wr;
      al = mix(al, al * vec3(1.9, 1.75, 1.6) + .004, smoothstep(.56, .72, wr) * .45 * smoothstep(.0, .9, g.y));
      BUMP(s * 19., .02, .30 * nf)
      BUMP(s * 2.3, .012, .55)
      al *= .86 + .24 * gr;
      sh = 22.; gloss = .75;
    } else if (m == 20) {
      // hand-knotted rug: borders, a field of small flowers, a medallion
      float c0 = cos(.06), s0 = sin(.06);
      vec2 p = P.xz - vec2(.55, -3.2);
      p = vec2(p.x * c0 - p.y * s0, p.x * s0 + p.y * c0);
      vec2 b = vec2(1.55, 1.95) - abs(p);
      float e = min(b.x, b.y);
      vec2 kn = floor(p * 130.) / 130.;
      vec3 red = vec3(.115, .030, .022), nav = vec3(.020, .032, .050), crm = vec3(.26, .205, .135), tea = vec3(.035, .070, .068), gol = vec3(.20, .115, .035);
      vec2 q = kn * 6.5, id = floor(q), f = fract(q) - .5;
      f = abs(f);
      float star = f.x + f.y, ro = length(f);
      al = red;
      al = mix(al, mod(id.x + id.y, 2.) < .5 ? tea : nav, step(star, .34));
      al = mix(al, crm, step(abs(star - .36), .035) + step(ro, .07));
      al = mix(al, gol, step(abs(max(f.x, f.y) - .46), .022));
      float md = abs(kn.x) / .82 + abs(kn.y) / 1.25, wob = .05 * cos(atan(kn.y, kn.x) * 12.);
      if (md + wob < 1.) {
        al = nav;
        vec2 h = abs(fract(kn * 4.2 + .5) - .5);
        al = mix(al, red, step(h.x + h.y, .27));
        al = mix(al, crm, step(abs(h.x + h.y - .30), .03));
      }
      if (md + wob < .52) al = mix(tea, crm, step(fract((md + wob) * 9.), .32));
      if (abs(md + wob - 1.) < .035) al = crm;
      if (e < .34) {
        float along = b.x < b.y ? kn.y : kn.x;
        vec2 h = vec2(abs(fract(along * 4.6) - .5), abs(e - .185) * 4.6);
        al = nav;
        al = mix(al, red, step(h.x + h.y, .40));
        al = mix(al, crm, step(abs(h.x + h.y - .42), .045) + step(length(h), .10));
        if (e < .05 || abs(e - .315) < .016) al = red;
        if (abs(e - .065) < .010 || abs(e - .292) < .008) al = crm;
      }
      float fade = texture(N, P.xz * .31).r, tuft = texture(N, P.xz * vec2(47., 31.)).r;
      al *= (.62 + .55 * fade) * mix(1., .60 + .75 * tuft, smoothstep(.004, .0012, px));
      BUMP(P.xz * 29., .02, .6 * nf)
      gloss = .02; sh = 6.;
      if (g.y < .5) al = crm * .6;
    } else if (m == 21) {
      al *= .84 + .26 * n2;
      if (abs(g.y) < .5) al *= .55 + .5 * step(.4, fract(P.y * 900.)) * nf;
      gloss = .06; sh = 10.;
    } else if (m == 22) {
      // moulded plastic, rubber, glaze
      al *= .82 + .32 * n1;
      float lum = min(1., max(al.r, max(al.g, al.b)) * 22.);  // black stays black
      al += .018 * lum * lum * smoothstep(.004, .0, ed) * nf;
      al += .010 * lum * smoothstep(.55, .75, n2) * smoothstep(.5, 1., g.y);  // dust on top
      sh = 26.; gloss = .30 * (.6 + .8 * n1);
    } else if (m == 23) {
      vec3 w = pow(abs(g), vec3(3));
      w /= w.x + w.y + w.z;
#define TR3(k) (texture(N, P.zy * (k)).rgb * w.x + texture(N, P.xz * (k)).rgb * w.y + texture(N, P.xy * (k)).rgb * w.z)
      vec3 a = TR3(.37), b = TR3(1.9), c = TR3(7.3);
      al *= (.50 + .95 * a.r) * (.62 + .72 * b.g) * (.78 + .44 * c.b);
      al = mix(al, vec3(.030, .055, .022), smoothstep(.55, .72, a.b * .5 + b.r * .5) * smoothstep(.0, .7, g.y) * .75);
      vec3 rl = vec3(0);
      for (int i = 0; i < 2; i++) {
        float k = i == 0 ? 1.3 : 6.1, e = .02;
        vec2 x = P.zy * k, y = P.xz * k, z = P.xy * k;
        float x0 = texture(N, x).r, y0 = texture(N, y).r, z0 = texture(N, z).r;
        rl += vec3((y0 - texture(N, y + vec2(e, 0)).r) * w.y + (z0 - texture(N, z + vec2(e, 0)).r) * w.z,
                   (x0 - texture(N, x + vec2(0, e)).r) * w.x + (z0 - texture(N, z + vec2(0, e)).r) * w.z,
                   (x0 - texture(N, x + vec2(e, 0)).r) * w.x + (y0 - texture(N, y + vec2(0, e)).r) * w.y);
      }
      n = normalize(n + rl * 1.7 * smoothstep(40., 8., ds));
      gloss = .16; sh = 16.;
      if (indoor(P) < .5) {
        float wt = uW.y * .9 + .1;
        al *= 1. - .4 * wt;
        gloss += .4 * wt;
        al = mix(al, vec3(.58, .64, .68), uW.z * smoothstep(.45, .8, g.y + (a.r - .5) * .4));
      }
    } else if (m == 24) {
      if (dot(n, V) < 0.) n = -n;
      g = n;
      al *= .75 + .5 * n2;
      thin = 1.; gloss = .38; sh = 26.;
    } else if (m == 25) {
      // polished screed: cloudy, joints, mirrors the lamps
      float c = texture(N, P.xz * .23).r * .6 + texture(N, P.xz * .9 + .4).g * .4;
      al *= (.55 + .85 * c) * mix(.12, 1., smoothstep(1.7, .7, P.z));  // hardly any light reaches under the desk
      vec2 j = abs(fract(P.xz / vec2(1.55, 1.85) + vec2(.12, .3)) - .5) * vec2(1.55, 1.85);
      float jt = smoothstep(.004 + px, .002, .5 * 1.55 - j.x) + smoothstep(.004 + px, .002, .5 * 1.85 - j.y);
      al *= 1. - .6 * min(1., jt);
      BUMP(P.xz * 1.1, .02, .035)
      sh = 90.; gloss = .55 * smoothstep(1.6, .8, P.z);
    } else if (m == 27) {
      // the desk top: dark laminate rubbed brown at the edge, crumbs, rings, thousands of fine scratches
      vec2 q = P.xz;
      float d1 = texture(N, q * .9).r, d2 = texture(N, q * 4.3 + .2).g, d3 = texture(N, q * 19.).b, sc = 0.;
      for (int i = 0; i < 3; i++) {
        float a0 = float(i) * 1.1 + .4;
        vec2 e = mat2(cos(a0), sin(a0), -sin(a0), cos(a0)) * q;
        sc += smoothstep(.70, .80, texture(N, vec2(e.x * 2.3, e.y * 61.) + float(i) * .37).r) * smoothstep(.50, .66, texture(N, q * 1.9 + float(i) * .31).g);
      }
      al *= .70 + .60 * d1;
      al = mix(al, vec3(.080, .050, .032), smoothstep(.42, .68, d1 * .45 + d2 * .55) * .60);
      al = mix(al, vec3(.13, .115, .095), smoothstep(.006, .0, ed) * smoothstep(.40, .60, d2) * .6 * nf);
      al += vec3(.040, .042, .040) * min(sc, 1.) * nf * .30;
      al = mix(al, vec3(.16, .15, .13), smoothstep(.735, .76, d3) * .5 * nf * step(.5, g.y));
      BUMP(q * 3.7, .02, .05 * nf)
      sh = 20.; gloss = (.66 - .30 * d2 - .12 * d3);
    } else {
      float we = sin(s.x * 2400.) * sin(s.y * 2400.);
      al *= (.80 + .34 * n1) * (1. + .16 * we * smoothstep(.0009, .0002, px));
      BUMP(s * 3., .015, .5)
      gloss = .04; sh = 8.;
    }
    float sv = sunC.r > .001 && dot(g, sunD) > -.05 ? sunSoft(P + g * .02) : 0.;
    vec3 c = roomLight(P, g, n, V, sh, gloss, met, al, sv);
    if (thin > .5) c += al * sunC * sv * .10 + al * fluence(P - g * .1) * .05;
    if (m == 25 && ssr > .5) {
      vec4 h = mirror(P + g * .02, reflect(-V, n), fract(52.98 * fract(dot(gl_FragCoord.xy, vec2(.0671, .00584))) + fr * .618));
      float fre = .05 + .95 * pow(1. - max(0., dot(n, V)), 5.);
      c += h.rgb * h.a * (.08 + fre) * .5 * smoothstep(1.2, .8, P.z);  // not under the desk, the picture has nothing to mirror there
    }
    o = vec4(c, 0);
    return;
  }
