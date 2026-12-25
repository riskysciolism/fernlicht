// drops that burst on the ground: a ring and a few beads, for a quarter of a second each
layout(location = 0) in vec4 v;
uniform mat4 M;
uniform vec4 lens;
uniform highp sampler2D Z;
flat out vec3 lit;
flat out vec2 form;  // strength, age
out vec2 q;
float hs(vec2 p) {
  return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}
void main() {
  float t = T * 2.2 + v.w, id = floor(mod(t, 997.)), age = fract(t) / .55;
  gl_Position = vec4(2, 2, 2, 1);
  if (age > 1.) return;
  const float R = 20.;
  vec2 r = vec2(hs(v.xy + id * .37), hs(v.zy - id * .53)) * R;
  vec2 p = mod(r - eye.xz, R) - R * .5 + eye.xz;
  vec3 P = vec3(p.x, max(hm(p), tide), p.y);
  float dist = length(P - eye), al = smoothstep(R * .5, R * .3, dist) * smoothstep(3., 10., dec(textureLod(L2, uvw(P + vec3(0, .6, 0)), 0.).a));
  vec4 a = M * vec4(P, 1);
  if (al < .01 || a.w < .4) return;
  vec2 n = a.xy / a.w;
  if (any(greaterThan(abs(n), vec2(1)))) return;
  // only where the ground is really what one sees there
  float z = texelFetch(Z, ivec2((n * .5 + .5) * lens.xy * 2.), 0).r;
  if (abs(NEAR * FAR / (FAR - z * (FAR - NEAR)) - a.w) > .10 + .03 * a.w) return;
  int k = gl_VertexID;
  vec2 c = vec2(k == 0 || k == 2 || k == 3 ? -1. : 1., k == 0 || k == 1 || k == 4 ? 0. : 1.);
  float w = (.035 + .04 * v.z) * lens.z / a.w;
  if (w < 1.2) return;
  q = vec2(c.x, c.y * 1.6 - .5);
  form = vec2(al * .5 * smoothstep(1.2, 3., w), age);
  gl_Position = vec4(n + vec2(c.x * w, (c.y * 1.6 - .5) * w) / lens.xy, 0, 1);
  vec3 u = uvw(P + vec3(0, .4, 0));
  lit = FL * dec(textureLod(L2, u, 0.).a) * SKYF * uLight.y * .15 + lampCol(dec(textureLod(L1, u, 0.).rgb), P) * .10;
}
