uniform sampler2D Z;
float lz(vec2 u) {
  return NEAR * FAR / (FAR - textureLod(Z, u, 0.).r * (FAR - NEAR));
}
void main() {
  vec4 c = texture(A, uv);
  float d = lz(uv), ws = 0., ao = 0.;
  vec4 f = vec4(0);
  vec2 g = floor(uv / px - .5);
  for (int x = LITE - 1; x < 3 - LITE; x++)
    for (int y = LITE - 1; y < 3 - LITE; y++) {
      vec2 q = (g + vec2(x, y) + .5) * px, e = q / px - uv / px;
      float w = max(0., 1.9 - length(e)) * (1. / (1. + pow(abs(lz(q) - d) / (d * .02 + .12), 2.)) + .0004);
      f += textureLod(B, q, 0.) * w;
#if !LITE
      ao += textureLod(C, q, 0.).r * w;
#endif
      ws += w;
    }
  f /= ws;
  ao = mix(1., ao / ws, k);
  float l = max(c.r, max(c.g, c.b));
  ao = mix(pow(ao, 1.35), 1., max(c.a, smoothstep(1.2, 5., l)));
  o = vec4(c.rgb * ao * f.a + f.rgb, c.a * f.a);
}
