vec2 inT(vec3 p) {
  vec2 q = p.xz - vec2(55, 94);
  return vec2(q.x * .789084 + q.y * .614285, -q.x * .614285 + q.y * .789084);
}
float indoor(vec3 p) {
  vec2 q = inT(p);
  bool s = q.x > 8.3 && q.x < 25.6 && q.y > 26.3 && q.y < 43.7 && p.y<97.5, g = q.x> - .4 && q.x < 9. &&
           q.y > 33.4 && q.y < 36.6 && p.y < 5.3,
       r = q.x > 1. && q.x < 9. && q.y > 37.4 && q.y < 44. && p.y > 14.3 && p.y < 17.7,
       h = q.x > 4. && q.x < 41. && q.y > 43.5 && q.y < 68.4 && p.y > 77.6 && p.y < 93.4;
  return s || g || r || h ? 1. : 0.;
}
bool dryRoom(vec3 P) {
  return indoor(P) > .5;
}
float sprayAt(vec3 P, float flow) {
  float x = P.x + 11.5 + .065 * P.z + max(0., P.z - 150.) * .45;
  return smoothstep(10., -14., x) * smoothstep(7., 1., P.y);
}
void special(vec3 P, vec3 Nn, float flow, inout vec3 al, inout float wet) {
  float x = P.x + 11.5 + .065 * P.z + max(0., P.z - 150.) * .45;
  al *= 1. - .62 * smoothstep(4., -6., x) * smoothstep(3.6, .4, P.y + (texture(N, P.xz * .04).r - .5) * 2.5);
  if (abs(Nn.y) < .4 && indoor(P) < .5) {
    vec2 tg = normalize(vec2(-Nn.z, Nn.x) + 1e-4);
    float t = dot(P.xz, tg) + Nn.x * 7.3, ps = length(P - eye) * .0011,
          n1 = texture(N, vec2(t * .05, P.y * .021)).r, n2 = texture(N, vec2(t * .31, P.y * .012)).g;
    // pour joints: upright every six metres, level every three
    float j1 = abs(fract(t / 5.9 + .5) - .5) * 5.9, j2 = abs(fract(P.y / 2.95 + .5) - .5) * 2.95;
    al *= 1. -
          .42 * (1. - smoothstep(.028, .028 + ps * 1.5, j1)) * min(1., .075 / (ps + .045)) *
              smoothstep(.30, .5, n1 + .15) -
          .20 * (1. - smoothstep(.022, .022 + ps * 1.5, j2)) * min(1., .06 / (ps + .05));
    // what runs down: dark noses below joints and openings, some of it rust
    for (int k = 0; k < 2; k++) {
      float w = k == 0 ? 1.55 : .66, c = t / w + float(k) * .37, id = floor(c),
            h = fract(sin(id * 12.9898 + float(k) * 4.1) * 43758.5), sg = floor(P.y / 34. + h * 5.),
            h2 = fract(sin(id * 7.13 + sg * 31.7 + float(k)) * 24634.6),
            top = (sg + .35 + .6 * h2 - h * 5.) * 34., d = top - P.y, L = 5. + 25. * h2 * h2;
      if (d < 0. || d > L || h2 < .42) continue;
      float e = abs(fract(c) - .5 + (n2 - .5) * .35), v = smoothstep(.40, .08, e + .16 * d / L) *
                                                          (1. - d / L) * smoothstep(0., .5, d) *
                                                          (.55 + .9 * (n2 - .2));
      v = clamp(v, 0., 1.);
      al *= 1. - .46 * v * smoothstep(420., 60., ps * 909.);
      if (h2 > .86) al = mix(al, vec3(.17, .075, .032), v * .55);
      wet = max(wet, v * .5);
    }
    // splash and growth above the ground, soot high up
    float g = smoothstep(10., 1.5, P.y + (n1 - .5) * 9.);
    al = mix(al * (1. - .42 * g), vec3(.035, .045, .034), g * smoothstep(.48, .66, n2) * .5);
  }
}
float den(vec3 p, float flow, float mist) {
  if (indoor(p) > .5) return .0022;
  float r = length(p.xz - vec2(20, 40));
  float n = texture(N, p.xz * .0011 + vec2(T * .0009, p.y * .0012)).r * .62 +
            texture(N, vec2(p.x * .0040 - T * .0022, p.y * .0052 + p.z * .0021)).g * .38;
  float d = .0010 + .0026 * exp(-max(p.y, 0.) / 18.) * smoothstep(60., 260., r) +
            .00045 * smoothstep(150., 420., r);
  return d * (.55 + .9 * n) * mist * mix(1., .12, smoothstep(170., 420., p.y));
}
