layout(location = 0) in vec4 v;
layout(location = 1) in vec2 w;
uniform mat4 M;
uniform vec2 wind;
out vec3 P, Nn;
flat out float tone;
out float up;
float hh(float n) {
  return fract(sin(n) * 43758.5453);
}
void main() {
  int k = gl_VertexID / 3, c = gl_VertexID % 3;
  float s = w.y * 77. + float(k) * 3.17, a = 6.2832 * hh(s), r = sqrt(hh(s + 1.3)),
        hi = .35 + .65 * hh(s + 2.1);
  vec3 b = vec3(cos(a), 0, sin(a));
  vec3 q = v.xyz + b * r * v.w * .62 - vec3(0, .12, 0),
       t = q + vec3(0, v.w * hi * (1. - .35 * r), 0) + b * v.w * (.18 + .40 * r);
  float wv = sin(T * 1.7 + v.x * .35 + v.z * .21 + s) * .05 + .03;
  t.xz += wind * wv * v.w * .10 + vec2(wv * .12);
  vec3 sd = normalize(vec3(-b.z, 0, b.x) + b * (hh(s + 4.) - .5));
  float wd = v.w * (.075 + .08 * hh(s + 5.));
  vec3 p = c == 0 ? q - sd * wd : c == 1 ? q + sd * wd : t;
  up = c == 2 ? 1. : 0.;
  P = p;
  Nn = normalize(b * .55 + vec3(0, .85, 0));
  tone = hh(s + 6.);
  gl_Position = M * vec4(P, 1);
}
