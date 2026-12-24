uniform sampler2D Z;
uniform mat4 Mp;
uniform vec3 eye, rt, up, fw;
uniform vec2 tn, jt;
vec3 tm(vec3 c) {
  return c / (1. + max(c.r, max(c.g, c.b)));
}
void main() {
  vec4 c0 = texture(A, uv);
  vec3 m1 = vec3(0), m2 = m1, c = m1;
  float ws = 0., z = 1.;
  vec2 bz = vec2(0);
  for (int x = -1; x < 2; x++)
    for (int y = -1; y < 2; y++) {
      if (LITE == 1 && x * y != 0) continue;
      vec2 o1 = vec2(x, y), o2 = o1 * px;
      float q = textureLod(Z, uv + o2, 0.).r;
      if (q < z) {
        z = q;
        bz = o2;
      }
      vec3 v = tm(textureLod(A, uv + o2, 0.).rgb);
      m1 += v;
      m2 += v * v;
      // every sample counts by its true distance from the pixel centre: a soft reconstruction filter
      vec2 dd = o1 - jt;
      float w = exp(-2.7 * dot(dd, dd));
      c += v * w;
      ws += w;
    }
  c /= ws;
  m1 /= LITE == 1 ? 5. : 9.;
  vec2 u = uv + bz;
  float w = NEAR * FAR / (FAR - z * (FAR - NEAR));
  vec3 P = eye + (fw + rt * (u.x * 2. - 1.) * tn.x + up * (u.y * 2. - 1.) * tn.y) * w;
  vec4 q = Mp * vec4(P, 1);
  vec2 h = q.xy / q.w * .5 + .5 - bz;
  float mv = length((h - uv) / px);
  vec3 sg = sqrt(max(vec3(0), m2 / (LITE == 1 ? 5. : 9.) - m1 * m1)) * mix(1.7, 1.15, min(1., mv * 2. + c0.a));
  float a = k;
  if (q.w <= 0. || h.x < 0. || h.y < 0. || h.x > 1. || h.y > 1.) a = 1.;
  vec3 b = clamp(tm(texture(B, h).rgb), m1 - sg, m1 + sg);
  a = max(a, min(.45, c0.a * .22));
  a = min(1., a + .10 * min(1., mv * .1));
  vec3 r = mix(b, c, a);
  o = vec4(r / max(.02, 1. - max(r.r, max(r.g, r.b))), c0.a);
}
