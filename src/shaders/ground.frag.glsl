in vec3 P, Q;
in vec2 gh;
uniform float sea, ssr;
uniform sampler2D Q0, Q1, TK;
uniform vec2 tkO, tkS;
uniform mat4 Mp;
uniform vec3 sCol;
uniform vec4 sPos;
out vec4 o;
// what the wet floor mirrors: follow the ray through the previous frame
vec4 mirror(vec3 p, vec3 r, float j) {
  float t = .30 + .10 * j, st = .42;
  for (int i = 0; i < (LITE == 1 ? 13 : 26); i++) {
    vec3 q = p + r * t;
    vec4 c = Mp * vec4(q, 1);
    if (c.w < .2) break;
    vec2 uv = c.xy / c.w * .5 + .5;
    if (uv.x < 0. || uv.x > 1. || uv.y < 0. || uv.y > 1.) break;
    float z = NEAR * FAR / (FAR - textureLod(Q1, uv, 0.).r * (FAR - NEAR)), d = c.w - z;
    if (d > .02 && d < st * 1.6 + .5) {
      vec2 e = smoothstep(vec2(0), vec2(.10), uv) * smoothstep(vec2(1), vec2(.90), uv);
      vec2 b = vec2(.0012, .0022) * min(5., 1. + t * .25);
      vec3 s = vec3(0);
      for (int k = 0; k < (LITE == 1 ? 1 : 4); k++)
        s += min(textureLod(Q0, uv + b * (vec2(k & 1, k >> 1) * 2. - 1.), 0.).rgb, vec3(14));
      return vec4(s * (LITE == 1 ? 1. : .25), e.x * e.y);
    }
    t += st;
    st *= LITE == 1 ? 1.42 : 1.17;
  }
  return vec4(0);
}
// rings of falling drops
vec2 rings(vec2 p) {
  vec2 s = vec2(0);
  for (int k = 0; k < 2; k++) {
    vec2 g = p * (1.5 + float(k) * .7) + float(k) * 7.3, c = floor(g);
    float h = fract(sin(dot(c, vec2(12.9, 78.2))) * 4375.5), t = fract(T * (.9 + .5 * h) + h * 7.);
    vec2 q = g - c - .5 - .25 * (vec2(h, fract(h * 17.)) - .5);
    float r = length(q), w = r - t * .5;
    s += q / (r + .01) * sin(w * 46.) * exp(-w * w * 260.) * (1. - t);
  }
  return s;
}
uniform float soft;
// shadow edge gets wider the more cloud veils the light
float sunSoft(vec3 p) {
  vec3 q = (Ms * vec4(p, 1)).xyz * .5 + .5;
  if (any(lessThan(q, vec3(0))) || any(greaterThan(q, vec3(1)))) return 1.;
  float ds0 = length(p - eye),
        a = 6.283 * fract(52.9829 * fract(dot(gl_FragCoord.xy, vec2(.06711, .00584))) + fr * .618), s = 0.,
        k = .0006 + .011 * soft;
  int cn = LITE == 1 ? 1 : ds0 > 45. ? 2 : 5;
  for (int i = 0; i < cn; i++) {
    float r = sqrt((float(i) + .5) / float(cn)) * k, t = a + float(i) * 2.39996;
    s += texture(SM, vec3(q.xy + r * vec2(cos(t), sin(t)), q.z - .0004 - r * .18));
  }
  return s / float(cn);
}

vec3 skyc(vec3 d) {
  float hz = pow(1. - max(0., d.y), 4.);
  vec3 b = mix(vec3(.085, .205, .42), vec3(.36, .56, .68), hz * .85 + .1),
       g = mix(vec3(.30, .375, .41), vec3(.50, .60, .64), hz);
  return mix(b, g, smoothstep(.1, .8, uW.x)) * FL / vec3(.47, .76, .84) * 1.55 * uLight.y;
}
void main() {
  vec3 V = normalize(eye - P);
  float ds = length(P - eye);
  vec3 Nn = normalize(vec3(-gh.x, 1, -gh.y)), n = Nn, al;
  float wet = 0., mir = 0., sh = 30., spk = 0.;
  float near = smoothstep(90., 8., ds);
  if (sea > .5) {
    float h = Q.x, d = P.y - h;
    if (d < .004) discard;
    float e = .35 + ds * .006;
    vec3 w = wav(P.xz, h), wx = wav(P.xz + vec2(e, 0), h + gh.x * e),
         wz = wav(P.xz + vec2(0, e), h + gh.y * e);
    vec2 g = vec2(wx.x - w.x, wz.x - w.x) / e;
    vec2 r = (texture(N, P.xz * .045 + vec2(T * .021, T * .012)).rg - .5) * .55 +
             (texture(N, P.xz * .13 - vec2(T * .03, -T * .05)).gb - .5) * .55 +
             (texture(N, P.xz * .41 + vec2(T * .07, -T * .06)).rb - .5) * .5 * near;
    float calmN = mix(.22, 1., smoothstep(.02, .7, d)) * (.35 + .65 * flow);
    n = normalize(vec3(-g.x - r.x * calmN, 1., -g.y - r.y * calmN));
    float f1 =
              texture(N, P.xz * .085 + vec2(-T * .02, 0)).g * .55 + texture(N, P.xz * .33 + w.x * .1).r * .45,
          edge = smoothstep(.34, .0, d) * smoothstep(.0, .03, d);
    float foam = smoothstep(.70 - .50 * w.y, .90 - .46 * w.y, f1 + .12 * w.z) * smoothstep(.02, .35, w.y);
    foam *= mix(1., .55 + .45 * smoothstep(.38, .58, f1), smoothstep(1.2, .3, d));
    foam = max(foam, edge * smoothstep(.46, .64, f1) * .7);
    foam = max(foam, w.z * .85 * smoothstep(.35, .6, f1 + .15));
    vec3 deep = mix(vec3(.012, .036, .046), vec3(.045, .095, .100), w.z * .8 + .25 * smoothstep(1.4, .2, d)),
         sand = vec3(.022, .026, .028);
    al = mix(sand, deep, 1. - exp(-d * 1.6));
    al = mix(al, vec3(.74, .80, .84), foam);
    mir = 1. - foam * .92;
    sh = 170.;
    n = normalize(mix(n, Nn, foam * .4));
    wet = 1. - foam * .8;
  } else {
    float h = P.y;
    vec4 a = texture(N, P.xz * .021), b = texture(N, P.xz * .083 + .3), c = texture(N, P.xz * .37);
    float hw = h + (a.r - .5) * .55 +
               (b.g - .5) * .22;  // above high water the snow lies, below it the sand is washed bare
    float sn = smoothstep(.20, .46, hw);
    vec2 tu = (P.xz - tkO) / tkS;
    vec3 tk = texture(TK, tu).rgb;
    tk *= step(0., min(tu.x, tu.y)) * step(max(tu.x, tu.y), 1.);
    vec2 gd = vec2(0);
    {
      vec2 q = P.xz * vec2(.11, .034) + .2;
      float q0 = texture(N, q).r;
      gd += vec2(q0 - texture(N, q + vec2(.012, 0)).r, q0 - texture(N, q + vec2(0, .012)).r) * vec2(1.4, .6) *
            (1. + 2.2 * smoothstep(8., 24., P.x) * smoothstep(120., 70., P.z));
      vec2 k = P.xz * .42;
      float k0 = texture(N, k).g;
      gd += vec2(k0 - texture(N, k + vec2(.01, 0)).g, k0 - texture(N, k + vec2(0, .01)).g) * 1.5 * near;
    }
    // bare spots blown free on the beach, grass and earth on the dune
    float bare = .8 * smoothstep(.63, .75, a.b * .55 + b.r * .45 + .05 * smoothstep(1.2, .5, h)) *
                 smoothstep(4., 2., h) * .9,
          steep = length(gh),
          grass = smoothstep(.50, .72, b.b * .5 + c.r * .3 + steep * .55 + .10 * smoothstep(3.5, 6.5, h)) *
                  smoothstep(2.2, 3.6, h);
    // what drove here: slush in the ruts, pressed snow with the print of tyres and belts, meltwater
    float rut = clamp(tk.r * 1.25 * smoothstep(.10, .52, c.g * .5 + b.g * .5 + tk.r * .42), 0., 1.);
    {
      float q = length(fwidth(P.xz)), e2 = max(.055, q * .7);
      vec2 w = vec2(e2) / tkS;
      float gx =
                dot(texture(TK, tu + vec2(w.x, 0)).rgb - texture(TK, tu - vec2(w.x, 0)).rgb, vec3(.8, 1., 0)),
            gz =
                dot(texture(TK, tu + vec2(0, w.y)).rgb - texture(TK, tu - vec2(0, w.y)).rgb, vec3(.8, 1., 0));
      gd += vec2(gx, gz) * .62 * smoothstep(110., 12., ds);
    }
    float house =
        smoothstep(26., 8., length(P.xz - vec2(11, 96))) * smoothstep(.40, .60, b.r * .6 + c.g * .4 + .06);
    sn *= 1. - max(max(bare * .85, rut), max(grass * .93, house * .75));
    vec3 snow = vec3(.80, .86, .92) * (.90 + .18 * (c.b - .5) + .12 * (a.g - .5)),
         sand = vec3(.050, .054, .058) * (.55 + .9 * b.r) * (.8 + .4 * c.g),
         soil = mix(vec3(.040, .043, .036), vec3(.075, .066, .045), c.r);
    vec3 grd = mix(sand, soil, smoothstep(2., 3.4, h));
    snow *= 1. - .30 * clamp(tk.g * 1.5 + tk.r * .6, 0., 1.);
    al = mix(grd, snow, sn);
    // the wrack line: weed and splinters the last high tide left behind
    {
      float wq = (h - .46 - (a.g - .5) * .28) / .085;  // no pow(): undefined for negative numbers
      float wl = exp(-wq * wq),
            k2 = texture(N, P.xz * vec2(.62, .21)).g * .55 + c.r * .45;
      al = mix(al, vec3(.030, .028, .018), wl * smoothstep(.50, .62, k2) * .9);
      sn *= 1. - wl * smoothstep(.50, .62, k2);
    }
    // sand: ripples left by the ebb, pools between them, a film that dries with height
    float zone = 1. - smoothstep(.08, .36, hw);
    wet = zone * (1. - sn) + .55 * rut * (1. - sn);
    float rip = sin(P.x * 7.5 + (b.r - .5) * 9. + sin(P.z * .8) * 1.1) * zone * smoothstep(30., 6., ds);
    float melt = smoothstep(.22, .55, tk.b + .35 * (b.g - .5) + .2 * (c.r - .5));
    zone = max(zone, melt);
    sn *= 1. - melt;
    al = mix(al, vec3(.035, .038, .040), melt);
    wet = max(wet, melt);
    float pool = max(melt, smoothstep(.47, .60, a.g * .6 + b.b * .4 + .20 * smoothstep(.35, .0, h - tide)));
    gd.x += rip * .20 * (1. - pool) * zone;
    gd *= mix(1., .08, max(pool, smoothstep(.30, .0, h - tide)) * zone);
    mir = zone * mix(.50, 1., pool) * (1. - sn);
    mir = max(mir, rut * .10 * (1. - sn));
    al *= 1. - .55 * wet;
    sh = mix(18., 180., mir);
    n = normalize(Nn + vec3(gd.x, 0, gd.y) * (sn > .5 ? 1.1 : 1.) * 2.2);
    spk = sn * near *
          step(.985, fract(sin(dot(floor(P.xz * 38.), vec2(12.9898, 78.233)) + floor(dot(V.xz, vec2(9.)))) *
                           43758.5));
    if (uW.z > .01) {
      al = mix(al, snow, uW.z * .8 * (1. - zone) * (1. - rut * .5));
    }
    if (uW.y > .03 && mir > .2 && ds < 38.)
      n = normalize(n + vec3(rings(P.xz).x, 0, rings(P.xz + 3.).y) * .18 * mir);
  }
  vec3 u = uvw(P + vec3(0, 1.1, 0));
  vec4 A = texture(L1, u), Bv = texture(L2, u);
  vec3 fd = texture(L3, u).rgb * 2. - 1., ld = Bv.rgb * 2. - 1.;
  bool outU = any(lessThan(u, vec3(0))) || any(greaterThan(u, vec3(1)));
  vec3 lc = outU ? vec3(0) : lampCol(dec(A.rgb), P),
       fc = outU ? FL * OPENF * uLight.y : FL * dec(Bv.a) * SKYF * uLight.y;
  if (outU) fd = vec3(0, .55, 0);
  float l1 = length(ld) + 1e-4, f1 = length(fd) + 1e-4;
#define SH(c, d, l) (c) * ((1. - l) * .32 + max(0., dot(n, d)))
  float sv = sunC.r > .0005 && dot(Nn, sunD) > -.05 ? sunSoft(P + Nn * .2) : 0.;
  vec2 by = besides(P);
  vec3 sc = sunC * sv * by.x, E = SH(lc, ld, l1) + SH(fc, fd, f1) + sc * max(0., dot(n, sunD));
  E = E * by.y + beam(P, n) + torchLight(P, n);
  if (sPos.w > 0.) {
    vec3 q = sPos.xyz - P;
    float q2 = dot(q, q);
    E += sCol * sPos.w / (q2 + 14.) * max(0., dot(n, q) / sqrt(q2) * .8 + .2);
  }
  float fre = .025 + .975 * pow(1. - max(0., dot(n, V)), 5.);
  vec3 R = reflect(-V, n);
  R.y = abs(R.y);
#define SP(c, d, l) (c) * l* pow(max(0., dot(n, normalize(normalize(d) + V))), sh)
  vec3 S = (SP(lc, ld, l1) * 1.6 + SP(sc, sunD, 1.) * 2.2) * min(sh + 8., 120.) * .04 * (.03 + .35 * mir);
  S += spk * (sc + fc * .25) * .10;
  if (mir > .04) {
    vec3 env = skyc(R) * mix(.55, 1., smoothstep(0., OPENF * .7, dec(Bv.a) * SKYF + (outU ? 99. : 0.)));
    if (ssr > .5 && ds < 420.) {
      vec4 h = mirror(P + vec3(0, .06, 0), normalize(vec3(R.x, max(R.y, .012), R.z)),
                      fract(52.98 * fract(dot(gl_FragCoord.xy, vec2(.0671, .00584))) + fr * .618));
      env = mix(env, h.rgb, h.a);
    }
    S += env * min(1., (sea > .5 ? fre : .10 + fre * 1.25)) * mir;
  }
  S = min(S, vec3(8));
  o = vec4(al * E * .318 + S, 0);
}
