in vec2 uv;
uniform sampler2D Z;
uniform vec3 rt, up, fw;
uniform vec2 tn;
uniform float flow, mist;
out vec4 o;
uniform highp sampler3D CN;
uniform vec4 cl, cOff;  // floor, ceiling, 1/size, density; drift, threshold
float puff(vec3 p, bool fine) {
  float h = (p.y - cl.x) / (cl.y - cl.x);
  if (h <= 0. || h >= 1.) return 0.;
#if BANKS
  // valleys fill unevenly: here a bank climbs up the wall, there one looks down into the dark
  float big = textureLod(N, (p.xz - cOff.xz) * .00037, 0.).r * .62 + textureLod(N, (p.xz - cOff.xz * 1.3) * .0011 + .4, 0.).g * .38;
  h /= mix(.42, 1.12, smoothstep(.34, .68, big));
  if (h >= 1.) return 0.;
#endif
  vec3 q = (p - cOff.xyz) * cl.z;
  float n = texture(CN, q * vec3(1, 1.9, 1)).r;
  float e = smoothstep(0., .30, h) * smoothstep(1., .50, h);
  float th = cOff.w + .16 * (1. - e);
  if (n < th - .12) return 0.;
  n += (texture(CN, q * vec3(3.1, 4.6, 3.1) + vec3(.37, .11, .7)).r - .5) * .34;
  if (fine) n += (texture(CN, q * vec3(8.7, 11., 8.7) - cOff.zxy * cl.z * .9).r - .5) * .24;
  return smoothstep(th, th + .115, n) * e * cl.w;
}
// rain and snow further out: slanting sheets, denser and thinner, that travel with the wind
uniform vec4 pour;  // slope of the fall (x, z), strength, 1 snow
uniform vec3 pw;  // way of the wind, way of the fall
// Two patterns, turned against each other and bent with height: a single one repeats in straight rows,
// and looking up one would see right along the lanes between them. The value even does away with the pattern.
float sheets(vec3 p, float even) {
  float open = smoothstep(2., 9., dec(textureLod(L2, uvw(p), 0.).a));
  if (open <= 0. || indoor(p) > .5) return 0.;
  vec2 q = p.xz + pour.xy * p.y - pw.xy + 7. * vec2(sin(p.y * .043 + p.z * .021), cos(p.y * .036 + p.x * .017));
  float y = p.y + pw.z, n = textureLod(CN, vec3(mat2(.6, .8, -.8, .6) * q / 38., y / 160.).xzy, 0.).r;
#if !LITE
  n = n * .64 + .36 * textureLod(CN, vec3(mat2(5., -12., 12., 5.) / 13. * q / 11., y / 60.).xzy, 0.).r;
#endif
  return pour.z * open * mix(mix(.12 + 2.6 * smoothstep(.40, .66, n), .30 + 1.8 * smoothstep(.38, .68, n), pour.w), 1.3, even);
}
void main() {
  float z = texture(Z, uv).r;
  float w = NEAR * FAR / (FAR - z * (FAR - NEAR));
  vec3 d = fw + rt * (uv.x * 2. - 1.) * tn.x + up * (uv.y * 2. - 1.) * tn.y;
  float l = length(d);
  d /= l;
  float far = min(w * l, ${SCENE.sky.reach.toFixed(1)});
  float clr = w > FAR * .8 ? mix(${SCENE.sky.clr.toFixed(2)}, .20, pow(1. - min(1., uLight.y), 3.)) : 1.;
  float j = fract(52.9829 * fract(dot(gl_FragCoord.xy, vec2(.06711, .00584))) + fr * .618);
  float mu = max(0., dot(d, sunD)), sph = .26 + 1.5 * mu * mu * mu * mu + 2.2 * pow(mu, 24.);
  bool so = sunC.r > .001;
  float tr = 1.;
  vec3 c = vec3(0);
  const int K = LITE == 1 ? 9 : 15;
  float pr = 0.;
  // along the way of the fall every curtain is seen end on and they blend into one
  float even = smoothstep(.35, .85, abs(dot(d, normalize(vec3(pour.x, -1, pour.y)))));
  for (int i = 0; i < K; i++) {
    float a = (float(i) + j) / float(K);
    float t = far * a * sqrt(a);
    float t1 = far * pow((float(i) + 1.) / float(K), 1.5);
    float st = t1 - pr;
    pr = t1;
    vec3 p = eye + d * t;
    float s = den(p, flow, mist) * st * clr;
    if (pour.z > 1e-5) s += sheets(p, even) * st * mix(1., clr, .5);
    float e = exp(-s);
    vec3 u = uvw(p);
    vec3 f = fluence(p);
#if BANKS
    f *= mix(.16, 1., smoothstep(-260., 10., p.y));  // the valleys lie in their own shadow
#endif
    vec3 fd = texture(L3, u).rgb * 2. - 1.;
    float ph = .6 + 1.1 * max(0., dot(fd, d));
    if (so) c += tr * (1. - e) * sunC * sun(p) * .085 * sph;
    c += tr * (1. - e) * (f * ${SCENE.sky.fog.toFixed(3)} * ph + vec3(.004, .007, .008) * uLight.y * smoothstep(-150., 10., p.y));
    tr *= e;
  }
  if (cl.w > 1e-5) {
    float ta = 0., tb = min(w * l, ${(SCENE.clouds?.reach||500).toFixed(1)});
    if (abs(d.y) > 1e-4) {
      float a = (cl.x - eye.y) / d.y, b = (cl.y - eye.y) / d.y;
      ta = max(ta, min(a, b));
      tb = min(tb, max(a, b));
    } else if (eye.y < cl.x || eye.y > cl.y)
      tb = 0.;
    if (tb > ta) {
      const int M = LITE == 1 ? 10 : BANKS == 1 ? 24 : 18;
      float tc = 1., sw = 0., st2 = 0.;
      vec3 cc = vec3(0);
      vec3 ld = normalize(sunD + vec3(0, .55, 0));
      float L = tb - ta;
      for (int i = 0; i < M; i++) {
        float a0 = float(i) / float(M), a1 = float(i + 1) / float(M);
        a0 = a0 * mix(.45, 1., a0);
        a1 = a1 * mix(.45, 1., a1);
        float dt = (a1 - a0) * L, t = ta + (a0 + (a1 - a0) * fract(j + float(i) * .618)) * L;
        vec3 p = eye + d * t;
        float q = puff(p, LITE == 0);
        if (q <= 0. || indoor(p) > .5) continue;
        q *= smoothstep(3., .16 / cl.z, t);
        // a second look towards the light tells the bright rim from the grey belly
#if LITE
        float li = mix(.35, .95, (p.y - cl.x) / (cl.y - cl.x)), e = 1. - exp(-q * dt);
#else
        float s2 = puff(p + ld * .045 / cl.z, false), li = exp(-s2 * .075 / cl.z), e = 1. - exp(-q * dt);
#endif
        vec3 f = fluence(p);
        vec3 x = f * ${(SCENE.sky.fog*1.12).toFixed(4)} * mix(.50, 1.10, li);
#if BANKS
        x *= mix(.12, 1.15, smoothstep(cl.x + .30 * (cl.y - cl.x), cl.y, p.y));  // little light gets down there
#endif
        if (so) x += sunC * sun(p) * (.016 + .045 * min(sph, 1.6)) * li;
        cc += tc * e * x;
        st2 += tc * e * t;
        sw += tc * e;
        tc *= 1. - e;
        if (tc < .02) break;
      }
      // the haze in front of the cloud stays in front, what lies behind is dimmed by it
      if (sw > .002) {
        float k = -log(clamp(tr, 1e-4, .9999)) / max(far, 1.), T0 = exp(-k * st2 / sw),
              fr1 = (1. - T0) / max(1e-4, 1. - tr);
        vec3 F = c * min(1., fr1);
        c = F + T0 * cc + tc * (c - F);
        tr *= tc;
      }
    }
  }
  o = vec4(c, tr);
}
