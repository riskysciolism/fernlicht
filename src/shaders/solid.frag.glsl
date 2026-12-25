in vec3 P, Nn, Lp, Ln;
flat in vec4 vc;
flat in vec3 ce, ha, X, Y, Z;
flat in vec3 ex;
uniform sampler2D G, Q0, Q1, SG;
uniform mat4 Mp;
uniform float flow, ssr, ship, car;
uniform vec2 crew;  // who sits in the parked and in the driving vehicle, one bit a seat
uniform vec3 acc, sCol;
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
${SCENE.room ? ROOM_LIGHT : ''}
float gr(float v, float m) {
  return abs(v / m - floor(v / m + .5)) * m;
}
void main() {
  vec3 n = normalize(Nn);
  int m = int(ex.x + .5);
  if (m == 6) m = 1;
  // 12: painted metal, cleaner than bare steel
  bool paint = m == 12;
  if (paint) m = 1;
  vec3 V = normalize(eye - P);
  if (m == 9 || m == 10) {
    o = vec4(vc.rgb * (m == 9 ? 1. : step(.90, fract(T * .75)) + .02), 1.6);
    return;
  }
  if (m == 3 || m == 7) {
    float k = (m == 7 ? .75 + .45 * sin(T * 1.1 + ce.x * .013) : 1.) * max(uLight.x, m == 7 ? uLight.z : 0.);
    vec3 c = vc.rgb * k;
    if (m == 3) c = mix(c, vec3(9, .3, .12) * (.5 + .5 * sin(T * 2.6 + P.z * .05 + P.y * .03)), uLight.z);
    o = vec4(c * vc.a + fluence(P + n * .8) * .012, 0);
    return;
  }
  if (m == 2) {
    float u = Lp.x + ha.x, v = Lp.y / ha.y * .5 + .5, wd = ha.x * 2.;
    vec3 d = -V;
    float dn = max(.2, abs(dot(d, n)));
    vec3 q = d * (1.3 / dn);
    float iu = u + dot(q, X), iv = v + q.y / (ha.y * 2.);
    float sd = floor(ce.x * 3.1 + ce.z * 7.7 + ce.y);
    float h = fract(sin(floor(iu / .55) * 12.9 + sd) * 4375.5),
          g = fract(sin(floor(iu / 1.3) * 5.1 + sd) * 937.3);
    float k = .45 + .9 * smoothstep(.0, 1., iv);
    if (iv < .10 + .45 * h) k *= .18;
    if (iv > .52 && iv < .72 && g > .45) k *= .35;
    if (iv > .88) k = 2.6;
    k *= .65 + .7 * g;
    float e = min(min(u, wd - u), min(v, 1. - v) * ha.y * 2.);
    k *= smoothstep(.05, .09, e);
    if (wd > 1.6 && gr(u + .35, .85) < .05) k *= .06;
    float on = ship > .5 ? 1. : vc.a * mix(uLight.x, .14, uLight.z);
    float fre = .04 + .8 * pow(max(0., 1. - dn), 4.);
    o = vec4(vc.rgb * vec3(.95, .50, .32) * k * on + fluence(P + n * 2.) * fre * .03, ship * 1.6);
    return;
  }
  // 13: cab glass. The look inside is worked out in the vehicle's own coordinates, the sky mirrors on top
  if (m == 13) {
    vec3 L = Lp, d = vec3(-V.x * vc.g + V.z * vc.r, -V.y, -V.x * vc.r - V.z * vc.g);
    vec3 b0 = vec3(-1.46, 2.2, 2.0), b1 = vec3(1.46, 4.12, 5.05), iv = 1. / (d + vec3(1e-5)),
         t1 = max((b0 - L) * iv, (b1 - L) * iv);
    float te = min(t1.x, min(t1.y, t1.z));
    vec3 q = L + d * te, c = vec3(.030, .032, .035);
    if (te == t1.z) {
      // back wall with its window, or straight out through the panes in front
      vec2 w = abs(q.xy - vec2(0, 3.45)) - vec2(.62, .27);
      c = d.z < 0. ? mix(vec3(.028), vec3(.20, .23, .25) * uLight.y, smoothstep(.03, -.01, max(w.x, w.y)))
                   : vec3(.16, .19, .21) * uLight.y;
    } else if (te == t1.x)
      c = q.z > 3.02 && q.z < 4.2 && q.y > 2.95 ? vec3(.15, .18, .20) * uLight.y : vec3(.034);
    if (te == t1.y && d.y > 0.)
      c = abs(abs(q.x) - .62) < .05 && abs(q.z - 4.2) < .22 ? vec3(1.6, 1.5, 1.35) * uLight.x : vec3(.040);
    c += vec3(.20, .062, .010) * uLight.x * mix(1., .38, min(1., uLight.y)) * (.35 + .65 * smoothstep(2.2, 4.1, q.y)) * smoothstep(1.8, 5., q.z);
    // dashboard, wheel and two seats stand in the way
    float td = (2.93 - L.y) * iv.y;
    vec3 k = L + d * td;
    if (td > 0. && td < te && k.z > 4.35 && abs(k.x) < 1.4)
      c = vec3(.018, .019, .021) + vec3(.05, .017, .003) * uLight.x * smoothstep(4.4, 5., k.z);
    float ts = (3.35 - L.z) * iv.z;
    k = L + d * ts;
    float near = te;
    if (ts > 0. && ts < te) {
      vec2 s1 = vec2(abs(k.x) - .72, k.y - 3.02);
      float back = length(max(abs(s1) - vec2(.17, .42), 0.)) - .09,
            head = length(max(abs(s1 - vec2(0, .68)) - vec2(.08, .05), 0.)) - .06, sm = min(back, head);
      if (sm < 0.) {
        c = vec3(.016, .017, .019) + vec3(.045, .016, .003) * uLight.x * smoothstep(-.12, 0., sm);
        near = ts;
      }
    }
    if (td > 0. && td < near && (L + d * td).z > 4.35) near = td;
    // those on the seats: helmet and shoulders, two in front, two behind
    int who = int((car > .5 ? crew.y : crew.x) + .5);
    for (int i = 0; i < 4; i++) {
      if ((who >> i & 1) == 0) continue;
      vec3 h = vec3((i & 1) == 0 ? .72 : -.72, 3.70, i < 2 ? 3.62 : 2.72);
      for (int j = 0; j < 2; j++) {
        vec3 rr = j == 0 ? vec3(.30, .37, .21) : vec3(.175, .19, .195), cc = h - vec3(0, j == 0 ? .52 : 0., 0), a = (L - cc) / rr, b = d / rr;
        float A = dot(b, b), Bh = dot(a, b), D = Bh * Bh - A * (dot(a, a) - 1.);
        if (D < 0.) continue;
        float t = (-Bh - sqrt(D)) / A;
        if (t < 0. || t > near) continue;
        near = t;
        vec3 u = a + b * t, nn = normalize(u / rr);
        vec3 al = j == 0 ? vec3(.10, .092, .075) * (abs(abs(u.x) - .35) < .07 ? .25 : 1.) : vec3(.50, .52, .54);
        if (j == 1 && u.z > .42 && abs(u.y + .05) < .52) al = vec3(.012, .014, .016) + vec3(.03, .012, .002) * uLight.x * smoothstep(.0, .4, u.y);
        c = al * (vec3(.42, .46, .50) * uLight.y * (.45 + .55 * max(0., nn.z * .8 + nn.y * .5)) +
                  vec3(1., .52, .24) * uLight.x * mix(1., .4, min(1., uLight.y)) * (.10 + .32 * max(0., nn.y * .7 + nn.z * .5)));
      }
    }
    float tw = (4.22 - L.z) * iv.z;
    k = L + d * tw;
    if (tw > 0. && tw < te && abs(length(k.xy - vec2(.66, 3.10)) - .20) < .022) c = vec3(.012);
    vec3 r = reflect(-V, n);
    float f = .05 + .95 * pow(1. - max(0., dot(n, V)), 5.), up = smoothstep(-.12, .30, r.y);
    float cl2 = texture(N, r.xz / (abs(r.y) + .35) * .11).r;
    vec3 sk = FL * uLight.y * mix(vec3(.55, .52, .50), vec3(1.2, 1.1, 1.05) * (.62 + 1.1 * (cl2 - .3)), up) +
              fluence(P + n * 1.5) * .05;
    o = vec4(c * (1. - f) * .85 + sk * min(1., f * 1.3 + .07) +
                 sunC * pow(max(0., dot(r, sunD)), 420.) * 2.,
             0);
    return;
  }
#define pow2(x) ((x) * (x))
${ROOM}
  // people: cloth, hard shell and visor
  if (car > 2.5) {
    bool cloth = m == 15;
    vec3 al = vc.rgb;
    int tag = int(ex.y + .5), bn = tag & 31;
    float ds = length(P - eye), nf = smoothstep(24., 5., ds), px = max(length(dFdx(Lp)), length(dFdy(Lp)));
    // directions on the surface: up the upright figure and across
    vec3 r1 = cross(dFdy(P), n), r2 = cross(n, dFdx(P));
    float sg = dot(cross(dFdx(P), dFdy(P)), n) < 0. ? -1. : 1.;
    vec3 T1 = normalize((r1 * dFdx(Lp.y) + r2 * dFdy(Lp.y)) * sg + 1e-7), T0 = normalize(cross(T1, n) + 1e-7);
    vec2 s = abs(Ln.x) > .7 ? Lp.zy : abs(Ln.y) > .75 ? Lp.xz : Lp.xy;
    float f = texture(N, s * .9 + .3).r * .6 + texture(N, s * 2.7).g * .4, fine = texture(N, s * 7.3).g;
    if (cloth && tag > 31) {
      float sx = Lp.x < 0. ? -1. : 1., arm = float(bn == 4 || bn == 6), leg = float(bn == 8 || bn == 11), y = Lp.y,
            lx = arm * .228 + leg * .1, dx = (Lp.x * (arm + leg > .5 ? sx : 1.)) - lx, an = atan(Lp.z, dx), rad = arm > .5 ? .07 : leg > .5 ? .095 : .165,
            soft = px * .8 + .0004;
#define LINE(d, w) smoothstep(w + soft, w - soft * .4, abs(d))
      // seams: down both sides, yoke, zip with its flap, stitches beside them
      float sd = arm + leg > .5 ? abs(an) * rad : min(abs(abs(an) - .16), abs(abs(an) - 2.98)) * rad, inn = arm + leg > .5 ? (3.1416 - abs(an)) * rad : 1.;
      float seam = max(LINE(sd, .0016), LINE(inn, .0016)), st = 0.;
      if (arm + leg < .5) {
        float zip = LINE(Lp.x, .0035) * step(0., Lp.z) * step(.86, y);
        seam = max(seam, max(zip, LINE(abs(Lp.x) - .030, .0012) * step(0., Lp.z)));
        seam = max(seam, max(LINE(y - 1.335 - abs(Lp.x) * .12, .0016), LINE(y - .90 + abs(Lp.x) * .35, .0016) * step(0., Lp.z)));
        al = mix(al, vec3(.05), zip * step(.4, fract(y * 140.)) * nf);
      } else {
        for (int i = 0; i < 3; i++) {
          float h = arm > .5 ? (i == 0 ? 1.262 : i == 1 ? 1.085 : 1.44) : (i == 0 ? .885 : i == 1 ? .62 : .43);
          seam = max(seam, LINE(y - h - .012 * sin(an * 2.), .0015));
        }
      }
      st = LINE(sd - .0065, .0009) * step(.45, fract(y * 170.));
      // ribbed panels where it has to stretch: elbow, back of the knee, flanks, inside of the thigh
      float bay = arm > .5 ? smoothstep(1.095, 1.115, y) * smoothstep(1.250, 1.230, y) * smoothstep(-.2, .1, -cos(an) + .55)
                  : leg > .5 ? max(smoothstep(.43, .45, y) * smoothstep(.60, .58, y) * smoothstep(.1, -.15, Lp.z / rad),
                                   smoothstep(.63, .66, y) * smoothstep(2.35, 2.5, abs(an)))
                             : smoothstep(1.02, 1.05, y) * smoothstep(1.32, 1.29, y) * smoothstep(.80, .86, abs(cos(an)));
      al = mix(al, vec3(.045, .048, .052) + al * .12, bay * .92);
      float rib = sin(y * 6.2832 / .0125);
      n = normalize(n + T1 * rib * .42 * bay * smoothstep(.006, .0015, px));
      al *= 1. - .30 * bay * smoothstep(.2, 1., -rib) * smoothstep(.006, .0015, px);
      // creases gather at the joints and run across, long soft folds elsewhere
      float jn = arm > .5 ? exp(-pow2((y - 1.17) / .07)) + .6 * exp(-pow2((y - 1.42) / .06))
                 : leg > .5 ? exp(-pow2((y - .505) / .08)) + .9 * exp(-pow2((y - .90) / .05)) + .9 * exp(-pow2((y - .24) / .05))
                            : exp(-pow2((y - 1.06) / .07));
      vec2 q = vec2(an * rad * 1.1, y * 3.1) + vec2(0, sx * .37);
      vec2 e = texture(N, q).r - vec2(texture(N, q + vec2(.014, 0)).r, texture(N, q + vec2(0, .014)).r);
      vec2 q2 = vec2(an * rad * 3.1, y * 8.3);
      e += .5 * (texture(N, q2).g - vec2(texture(N, q2 + vec2(.014, 0)).g, texture(N, q2 + vec2(0, .014)).g));
      n = normalize(n + (T0 * e.x + T1 * e.y) * (.75 + 2.3 * jn) * (1. - bay * .7) * smoothstep(40., 9., ds));
      // seams pull the cloth in, weave close by, wear and dirt on knees, seat and cuffs
      al *= (1. - .55 * seam * nf) * (1. + .5 * st * smoothstep(8., 3., ds)) * (.80 + .40 * f) * (.90 + .20 * fine);
      al *= 1. - .16 * jn * smoothstep(.45, .65, f);
      al *= 1. + .10 * sin(Lp.x * 2600.) * sin(Lp.y * 2600.) * smoothstep(.0009, .0003, px);
    } else {
      al *= (.84 + .32 * f) * (.95 + .10 * fine);
      // scuffs down to brighter material
      float sc = texture(N, s * 3.1).r * .55 + texture(N, s * 11.).b * .45;
      al = mix(al, al * 1.5 + .03, smoothstep(.62, .70, sc) * .5 * nf * float(m != 14));
      vec2 q = s * 5.;
      vec2 e = texture(N, q).g - vec2(texture(N, q + vec2(.02, 0)).g, texture(N, q + vec2(0, .02)).g);
      if (m != 14) n = normalize(n + (T0 * e.x + T1 * e.y) * .30 * nf);
    }
    // snow on the boots, dust further up; tools stay clean
    float dust = step(float(bn), 13.5) * smoothstep(.50, .03, Lp.y) * smoothstep(.50, .74, f + .08 * smoothstep(.3, .0, Lp.y));
    al = mix(al, vec3(.50, .55, .60), dust * mix(.30, .16, step(float(bn), 13.5) * float(!cloth)));
    // folds and undersides see less of the sky
    float ao = mix(1., .62, smoothstep(.0, -.8, Nn.y) * .6) * (tag > 31 && cloth && bn > 7 ? mix(.72, 1., smoothstep(.0, .035, abs(Lp.x) - .028 + max(0., .5 - Lp.y))) : 1.);
    vec3 u = uvw(P + Nn * .3);
    vec4 a = texture(L1, u), b = texture(L2, u);
    vec3 fd = texture(L3, u).rgb * 2. - 1., ld = b.rgb * 2. - 1.;
    float ins = indoor(P), l1 = length(ld) + 1e-4, f1 = length(fd) + 1e-4;
    vec3 lc = lampCol(dec(a.rgb), P), fc = FL * dec(b.a) * SKYF * uLight.y;
#define SK(c, d, l) (c) * ((1. - l) * .32 + max(0., dot(n, d) * .85 + .15 * l))
    float sv = sunC.r > .001 && dot(Nn, sunD) > -.05 ? sunSoft(P + Nn * .06) : 0.;
    if (hBox.w > .5) sv *= besides(P).x;
    vec3 E = SK(lc, ld, l1) + SK(fc, fd, f1) + sunC * sv * max(0., dot(n, sunD));
    E *= ao;
    // light thrown back by the snow
    E += fc * .22 * max(0., -n.y * .7 + .3) * (1. - ins) + beam(P, n) + torchLight(P, n);
    if (sPos.w > 0.) {
      vec3 q = sPos.xyz - P;
      float q2 = dot(q, q);
      E += sCol * sPos.w / (q2 + 14.) * max(0., dot(n, q) / sqrt(q2) * .8 + .2);
    }
    vec3 r = reflect(-V, n), S = vec3(0);
    float fre = .04 + .96 * pow(1. - max(0., dot(n, V)), 5.), gl2 = m == 14 ? 1. : cloth ? .0 : .20;
    if (gl2 > 0.) {
      float up = smoothstep(-.10, .25, r.y);
      vec3 sk = FL * uLight.y * mix(vec3(.60, .60, .62), vec3(1.15, 1.1, 1.05), up) * .9 * (1. - ins) + fluence(P + r * 1.6) * .045;
      S = sk * min(1., fre * 1.2 + .06) * gl2 + (sunC * sv * pow(max(0., dot(r, sunD)), m == 14 ? 260. : 40.) * (m == 14 ? 1.6 : .12));
      S += lc * pow(max(0., dot(r, normalize(ld + 1e-4))), 30.) * l1 * .05 * gl2;
    }
    o = vec4(al * E * .318 + min(S, vec3(6)) + al * (vec3(.05, .075, .085) * uLight.y * (1. - .85 * ins) * mix(.45, 1., smoothstep(10., 70., ds)) + .006), 0);
    return;
  }
  vec3 al = vc.rgb;
  float wet = 0., sh = 30.;
  vec3 B0, B1;
  vec2 s;
  float R = -ex.y * 62.;
  float fp = max(length(dFdx(P)), length(dFdy(P)));
  vec2 ux = dFdx(Lp.xy), uy = dFdy(Lp.xy);
  if (ex.z == 8.) {
    if (abs(Nn.y) > .92) {
      B0 = vec3(1, 0, 0);
      B1 = vec3(0, 0, 1);
      s = P.xz;
    } else {
      vec3 r1 = cross(dFdy(P), n), r2 = cross(n, dFdx(P));
      float sg = dot(cross(dFdx(P), dFdy(P)), n) < 0. ? -1. : 1.;
      B0 = normalize((r1 * ux.x + r2 * uy.x) * sg + 1e-7);
      B1 = normalize((r1 * ux.y + r2 * uy.y) * sg + 1e-7);
      s = Lp.xy;
    }
  } else if (ex.z == 9.) {
    if (abs(dot(n, Y)) > .8) {
      B0 = X;
      B1 = Z;
      s = vec2(dot(P - ce, X), dot(P - ce, Z));
    } else {
      B0 = normalize(cross(Y, n) + 1e-5);
      B1 = Y;
      s = vec2(atan(Ln.z, Ln.x) * Lp.x, Lp.y + ce.y);
    }
  } else if (abs(Ln.z) > .5) {
    B0 = X;
    B1 = Y;
    s = vec2(Lp.x + ${SCENE.crust ? 'dot(ce,X)' : 'R'}, Lp.y + ce.y + ${SCENE.crust ? '0.' : 'ex.z*7.'});
  } else if (abs(Ln.x) > .5) {
    B0 = Z;
    B1 = Y;
    s = vec2(Lp.z + ${SCENE.crust ? 'dot(ce,Z)' : 'R'}, Lp.y + ce.y);
  } else {
    B0 = X;
    B1 = Z;
    s = vec2(Lp.x + R, Lp.z + ex.z * 7. + (ex.z == 0. ? -length(ce.xz) : 0.));
  }
  float ds = length(P - eye);
  if (ship > .5) s *= 2.4;
  if (m == 11) al = acc;
  if (m == 5 && Nn.y > .5) {
    vec2 q = P.xz * vec2(.05, .016) + vec2(0, T * .09);
    float a = texture(N, q).r - .5, b = texture(N, q * 1.7 + .4).g - .5;
    n = normalize(vec3(a * .7, 1, b * .6));
    al = vec3(.06, .10, .11) + .20 * smoothstep(-.02, .45, a + b) * vec3(.7, .8, .85);
    wet = 1.;
    sh = 90.;
    al *= .4;
  } else {
    vec3 g1 = texture(G, s / 34.).rgb, g2 = texture(G, s.yx / 9.3 + .37).rgb;
    float nr = smoothstep(120., 30., ds);
    vec2 nn = vec2((g1.r - .5) * .9 + (g2.g - .5) * .6 * nr, (g1.g - .5) * .9 + (g2.r - .5) * .6 * nr);
    float big = (m == 1) ? .35 : 1.;
    n = normalize(n + (B0 * nn.x + B1 * nn.y) * big);
    float tone = mix(1., g1.b * 2., .85 * big) * mix(1., g2.b * 2., .6);
    if (paint) {
      tone = mix(1., tone, .30);
      n = normalize(mix(n, normalize(Nn), .72));
    }
    al *= tone;
    if (ds < (LITE == 1 ? 16. : 34.)) {
      float nf = 1. - ds / (LITE == 1 ? 16. : 34.);
      vec2 q = s * .55;
      vec2 e = texture(N, q).r - vec2(texture(N, q + vec2(.006, 0)).r, texture(N, q + vec2(0, .006)).r);
      vec2 q2 = s * .17;
      e += texture(N, q2).g - vec2(texture(N, q2 + vec2(.006, 0)).g, texture(N, q2 + vec2(0, .006)).g);
      n = normalize(n + (B0 * e.x + B1 * e.y) * 1.15 * nf);
      al *= 1. + (texture(N, s * .83).b - .5) * (paint ? .22 : .7) * nf;
    }
    float f = texture(N, s * .012 + .2).r, st = texture(N, vec2(s.x * .045, s.y * .0032 + .3)).g,
          st2 = texture(N, vec2(s.x * .16, s.y * .008)).r, fi = texture(N, s * .11).b;
    bool side = abs(Nn.y) < .75;
    al *= paint ? .86 + .28 * f : .55 + .9 * f;
    if (side && !paint) {
      al *= ${SCENE.crust ? '.66+.48' : '.42+.9'} * smoothstep(.30, .68, st);
      al = mix(al, al * ${SCENE.crust ? '1.25+.01' : '1.7+.02'}, smoothstep(.60, .78, st2) * .6);
    }
    float rs =
        smoothstep(.57, .72, (side ? st2 : fi) * .55 + f * .45) * (ship > .5 ? .22
                                                                   : paint   ? .16
 : m == 1  ? .9
                                                                             : ${SCENE.rust.toFixed(2)});
    al = mix(al, vec3(.20, .085, .035) * (.5 + fi), rs);
    if (ship < .5)
      al *= mix(vec3(.80, 1., 1.06), vec3(${SCENE.rust < .3 ? '1.0,1.,.98' : '1.07,1.,.90'}),
                smoothstep(.35, .65, texture(N, s * .006 + .6).g));
    // seams, rivets and formwork: cut into the surface where you are close enough to see them
    {
      float big2 = ex.z == 9.   ? step(.6, Lp.x) * 9.
                   : ex.z == 8. ? 9.
                                : max(ha.x, max(ha.y, ha.z)),
            nr2 = smoothstep(60., 18., ds) * smoothstep(.05, .012, fp) * step(1.3, big2);
      if (nr2 > .01 && ship < .5 && m != 8 && m != 4 && !paint) {
        bool mt = m == 1;
        vec2 cell = mt ? vec2(1.9, 1.15) : vec2(3.1, 1.55), g = s / cell + .13;
        g.x += .5 * mod(floor(g.y), 2.);
        vec2 id2 = floor(g), q = (g - id2 - .5) * cell, d = cell * .5 - abs(q);
        float hs = fract(sin(dot(id2, vec2(12.9898, 78.233)) + floor(ex.y * 9.)) * 43758.5);
        al *= 1. + (hs - .5) * .34 * nr2;
        float w = mt ? .012 : .018, md = min(d.x, d.y), cutt = 1. - smoothstep(w, w + fp * 1.3 + .008, md);
        al *= 1. - .62 * cutt * nr2 * w / (w + fp * .5);
        vec2 sl = smoothstep(w + .05 + fp, w, d) * sign(q);
        n = normalize(n + (B0 * sl.x + B1 * sl.y) * .55 * nr2);
        vec2 rv = d.x < d.y ? vec2(d.x, q.y) : vec2(d.y, q.x);
        float sp = mt ? .23 : 1.03;
        vec2 c = vec2(rv.x - (mt ? .075 : .36), (fract(rv.y / sp + .5) - .5) * sp);
        float rr = mt ? .020 : .045, rl = length(c), bump = 1. - smoothstep(rr * .7, rr + fp, rl),
              fr2 = nr2 * smoothstep(rr * 1.2, rr * .35, fp);
        if (mt)
          al *= 1. + .45 * bump * fr2 - .35 * fr2 * smoothstep(rr * 2.2, rr, rl) * (1. - bump);
        else
          al *= 1. - .55 * bump * fr2;
      }
    }
    // darkened edges give each block its weight
    if (ex.z != 9.) {
      vec2 e = abs(Ln.z) > .5 ? ha.xy - abs(Lp.xy) : abs(Ln.x) > .5 ? ha.zy - abs(Lp.zy) : ha.xz - abs(Lp.xz);
      float ed = min(e.x, e.y);
      if (ex.z == 8.) ed = min(min(Ln.x, Ln.y - Ln.x), min(Ln.z, Lp.z - Ln.z));
      al *= ${SCENE.crust ? '.86+.14' : '.55+.45'} * smoothstep(0., .35, ed);
      al *=
          1. + .5 * (1. - smoothstep(.03, .03 + max(.07, fwidth(ed) * 1.5), ed)) * smoothstep(110., 25., ds);
    }
    wet = Nn.y > .6 && ex.z < 8.5 && (ex.z == 0. || ex.z == 8.) ? smoothstep(.40, .58, f * .6 + fi * .4) * .95
                                                                : .10 * (1. - rs) * smoothstep(.7, .3, st);
    sh = m == 1 ? 40. : 24.;
    if (Nn.y > .6 && ex.z < 8.5 && (ex.z == 0. || ex.z == 8.)) sh = 70.;
  }
  if (m == 8 && Ln.z > .5) {
    vec2 q = vec2(.5 - Lp.x / ha.x * .5, .5 + Lp.y / ha.y * .5);
    float ce2 = floor(vc.a + .5);
    vec4 pa = texture(SG, (vec2(mod(ce2, 4.), 3. - floor(ce2 / 4.)) + q) / 4.);
    float wr = smoothstep(.36, .52, texture(N, s * .09).r * .6 + texture(N, s * .31).g * .4);
    al = mix(al, pa.rgb * .62, pa.a * wr);
  }
  if (paint) {
    // faded blocks of the old camouflage on light paint, scuffed edges, road dirt and snow dust from below
    float lt = smoothstep(.30, .46, vc.g);
    vec2 g = floor(s * vec2(2.6, 3.4) + .5);
    float bl = texture(N, g * .0371 + .13).r * .6 + texture(N, g * .091).g * .4;
    al *= 1. - lt * .20 * smoothstep(.575, .60, bl);
    float sc = texture(N, s * .37).g * .6 + texture(N, s * 1.7).b * .4, low2 = smoothstep(3.4, 1.0, P.y);
    al = mix(al, mix(al * 1.6 + .012, vec3(.30, .32, .34), lt), .35 * smoothstep(.60, .70, sc) * (1. - lt * .6));
    al = mix(al, al * vec3(.62, .59, .55),
             lt * smoothstep(.50, .75, texture(N, vec2(s.x * .33, s.y * .05)).r) * .5);
    al = mix(al, vec3(.62, .67, .72), low2 * smoothstep(.46, .72, sc) * mix(.13, .5, lt));
    wet = max(wet * .5, .10);
  } else if (ship < .5)
    special(P, Nn, flow, al, wet);
  float ins = indoor(P);
  vec3 u = uvw(P + Nn * mix(1.5, 1.05, ins));
  vec4 a = texture(L1, u), b = texture(L2, u);
  float open = smoothstep(2., 9., dec(b.a)) * (1. - ins), film = 0., pud = 0.;
  bool room = dryRoom(P);
  if (room) {
    wet = 0.;
  } else if (m != 5) {
    // spray: everything close to the fall is soaked, fading out along bridge and walls; rain reaches whatever sees the sky
    float spray = sprayAt(P, flow) * (1. - ins),
          rain = uW.y * max(open, .9 * smoothstep(.1, 1.2, dec(b.a)) * (1. - ins));
    float flat1 = smoothstep(.55, .85, Nn.y),
          low = texture(N, P.xz * .031).r * .6 + texture(N, P.xz * .10 + .4).g * .4;
    float soak = max(max(spray, min(1., rain * 1.6)), ${SCENE.damp.toFixed(2)});
    film = max(soak, flat1 * wet * .55);
    pud = flat1 * max(smoothstep(.60 - .24 * soak, .64 - .20 * soak, low), soak * .55);
    // rivulets on upright faces
    float run =
        smoothstep(.50, .74, texture(N, vec2((abs(Nn.x) > .6 ? P.z : P.x) * .16, P.y * .022 + T * .05)).r) *
        (1. - flat1);
    wet = max(max(film * .6, pud), film * run);
    vec3 dk = al * al * 2.2;
    al = mix(al, min(al * .55, dk + al * .25), film * .85);
    al *= 1. - .55 * pud;
    n = normalize(mix(n, Nn, max(pud * .97, film * .55)));
    sh = mix(sh, mix(60., 260., pud), film);
    if (pud > .02 && ds < (LITE == 1 ? 30. : 60.)) {
      vec2 w = (texture(N, P.xz * .21 + T * .035).rg - texture(N, P.xz * .17 - T * .03 + .5).rg) * .05 *
               (.3 + spray);
      if (rain > .03 && ds < 38.) w += rings(P.xz) * .22 * min(1., rain * 1.6);
      if (spray > .3 && ds < 38. && rain <= .03) w += rings(P.xz * .8) * .12 * spray;
      n = normalize(n + vec3(w.x, 0, w.y) * pud);
    }
  }
  {
    float pack = max(uW.z, CRUST * (1. - sprayAt(P, 1.))) *
                 (paint ? mix(.30, .62, smoothstep(.10, .4, vc.g)) : CRUST > 0. && m == 1 ? step(.55, min(ha.x, ha.z)) * .8 : 1.);
    if (pack > .01 && m != 5) {
      float pile =
          smoothstep(.45, .85,
                     Nn.y + (texture(N, P.xz * .06).r - .5) * .5 + (texture(N, P.xy * .21).g - .5) * .3) *
          open * pack;
      al = mix(al, vec3(.62, .68, .72), pile * .92);
      wet *= 1. - pile;
      n = normalize(mix(n, Nn, pile * .7));
    }
  }
  vec3 fd = texture(L3, u).rgb * 2. - 1., ld = b.rgb * 2. - 1.;
  vec3 lc = lampCol(dec(a.rgb), P), fc = FL * dec(b.a) * SKYF * uLight.y, gc = GL * dec(a.a) * uLight.w;
  if (ship > .5) {
    float far2 = smoothstep(.2, .4, length(P - eye) / FAR);
    lc *= 1. - far2;
    fc = mix(fc, FL * ${(SCENE.sky.k < 1 ? 14 : 26).toFixed(1)} * max(uLight.y, .10), far2);
    fd = mix(fd, vec3(0, .55, 0), far2);
    ld = mix(ld, vec3(0, .02, 0), far2);
    gc *= 1. - far2;
  }
  vec3 gd = normalize(vec3(0, -125, -25) - P);
  float l1 = length(ld) + 1e-4, f1 = length(fd) + 1e-4;
#define SH(c, d, l) (c) * ((1. - l) * .32 + max(0., dot(n, d)))
  float sv = sunC.r > .001 && dot(Nn, sunD) > -.05 ? sunSoft(P + Nn * .14) : 0.;
  if (car < .5 || car > 1.5) sv *= besides(P).x;
  vec3 sc = sunC * sv;
  vec3 E = SH(lc, ld, l1) + SH(fc, fd, f1) + gc * max(0., dot(n, gd)) + sc * max(0., dot(n, sunD));
  if (car < .5) E += beam(P, n);
  E += torchLight(P, n);
  if (sPos.w > 0.) {
    vec3 q = sPos.xyz - P;
    float q2 = dot(q, q);
    E += sCol * sPos.w / (q2 + 14.) * max(0., dot(n, q) / sqrt(q2) * .8 + .2);
  }
  float fre = .04 + .96 * pow(1. - max(0., dot(n, V)), 5.);
#define SP(c, d, l) (c) * l* pow(max(0., dot(n, normalize(normalize(d) + V))), sh)
  vec3 S = (SP(lc, ld, l1) + SP(fc, fd, f1) + SP(gc, gd, 1.) + SP(sc, sunD, 1.)) * min(sh + 8., 90.) * .04 *
           (.02 + wet * .26 + (paint ? .03 : m == 1 ? .07 : .012) * (1. - smoothstep(.2, .7, al.r - al.b + .25)));
  vec3 Rf = reflect(-V, n);
  {
    float mir = max(pud, film * .35);
    if (m == 5) mir = 1.;
    vec3 env0 = fluence(P + Rf * 7.) * .05;
    if (ssr > .5 && mir > .05 && Nn.y > .5 && ds < (LITE == 1 ? 60. : 150.)) {
      vec4 h = mirror(P + Nn * .05, Rf,
                      fract(52.98 * fract(dot(gl_FragCoord.xy, vec2(.0671, .00584))) + fr * .618));
      env0 = mix(env0, h.rgb, h.a);
    }
    S += env0 * min(1., (m == 5 ? fre : .20 + fre * 1.5)) *
         max(mir, max(wet * .4, paint ? .11 : m == 1 ? .30 * float(ship < .5) : .05));
    S = min(S, vec3(7));
  }
  o = vec4(
      al * E * .318 + S +
          al *
              (vec3(.05, .075, .085) * uLight.y * (1. - .85 * ins) * mix(.45, 1., smoothstep(10., 70., ds)) +
               .006) *
              smoothstep(-150., 20., P.y),
      ship * 1.6);
}
