in vec2 uv;
out vec4 o;
uniform sampler2D Z;
uniform vec2 tn, px;
float lz(vec2 u) {
  return NEAR * FAR / (FAR - textureLod(Z, u, 0.).r * (FAR - NEAR));
}
vec3 vp(vec2 u) {
  // depth is read without blending, so the place has to be the middle of that very pixel; else flat ground shows stripes
  u = (floor(u / px) + .5) * px;
  float w = lz(u);
  return vec3((u * 2. - 1.) * tn * w, w);
}
void main() {
  // one of the four full-size pixels under this half-size one, hit in its middle
  vec2 c0 = (floor(gl_FragCoord.xy) * 2. + .5) * px;
  vec3 p = vp(c0);
  if (p.z > 190.) {
    o = vec4(1);
    return;
  }
  vec3 a = vp(c0 + vec2(px.x, 0)) - p, b = p - vp(c0 - vec2(px.x, 0)), c = vp(c0 + vec2(0, px.y)) - p,
       d = p - vp(c0 - vec2(0, px.y));
  vec3 n = normalize(cross(abs(a.z) < abs(b.z) ? a : b, abs(c.z) < abs(d.z) ? c : d));
  if (dot(n, p) > 0.) n = -n;
  float an = 6.283 * fract(52.9829 * fract(dot(gl_FragCoord.xy, vec2(.06711, .00584))) + fr * .618), s = 0.;
  for (int i = 0; i < 10; i++) {
    float big = float(i & 1), R = mix(.55, 3.2, big), r = (float(i >> 1) + .6) / 5.,
          t = an + float(i) * 2.39996;
    vec2 q = c0 + vec2(cos(t), sin(t)) * r * R / (tn * p.z) * .5;
    if (q.x < 0. || q.y < 0. || q.x > 1. || q.y > 1.) continue;
    vec3 v = vp(q) - p;
    float l = length(v);
    s += max(0., dot(n, v) / (l + .001) - .10) * smoothstep(R * 1.5, R * .3, l);
  }
  o = vec4(clamp(1. - s * .19, 0., 1.));
}
