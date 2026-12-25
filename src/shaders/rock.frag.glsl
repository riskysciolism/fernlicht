in vec2 uv;
out vec4 o;  // slope of the surface (x, y), how open it lies, tone
// broken stone that repeats without a seam: tilted plates with sharp joints, in four sizes
vec2 h22(vec2 p) {
  vec3 q = fract(p.xyx * vec3(.1031, .1030, .0973));
  q += dot(q, q.yzx + 33.33);
  return fract((q.xx + q.yz) * q.zy);
}
vec3 plates(vec2 p, vec2 n, float sd) {
  vec2 c = floor(p), f = p - c;
  float a = 9., b = 9.;
  vec2 id = vec2(0), at = vec2(0);
  for (int y = -1; y < 2; y++)
    for (int x = -1; x < 2; x++) {
      vec2 g = vec2(x, y), k = mod(c + g, n), r = g + h22(k + sd) - f;
      // measured with corners: the plates get straight edges
      float d = mix(length(r), abs(r.x) + abs(r.y) * .8, .55);
      if (d < a) b = a, a = d, id = k, at = r;
      else if (d < b) b = d;
    }
  vec2 t = h22(id + sd + 17.) - .5;
  return vec3(dot(at, t) * 1.7 + (h22(id + sd + 41.).x - .5) * 1.1, b - a, h22(id + sd + 71.).y);
}
vec3 stone(vec2 u) {
  vec4 n1 = texture(N, u), n2 = texture(N, u * 3.);
  float h = 0., op = 1., tn = 0., am = 1.;
  vec2 n = vec2(4, 3);
  for (int i = 0; i < 5; i++) {
    vec3 q = plates(u * n + (n1.rg - .5) * .75 + (n2.gb - .5) * .30, n, float(i) * 13.);
    float j = smoothstep(.0, .10, q.y);
    h += am * (q.x - .55 * (1. - j));
    op *= mix(1. - .50 * sqrt(am), 1., j);
    tn += (q.z - .5) * am;
    n *= i == 0 ? vec2(2, 3) : vec2(2);
    am *= .56;
  }
  h += (texture(N, u * 9.).r - .5) * .20 + (texture(N, u * 23.).g - .5) * .10;
  return vec3(h, op, tn);
}
void main() {
  const float e = 1. / 1024.;
  vec3 s = stone(uv);
  vec2 g = vec2(stone(uv + vec2(e, 0)).x, stone(uv + vec2(0, e)).x) - s.x;
  o = vec4(clamp(g * 7. + .5, 0., 1.), s.y, clamp(s.z * .5 + .5 + (texture(N, uv * 5.).b - .5) * .5, 0., 1.));
}
