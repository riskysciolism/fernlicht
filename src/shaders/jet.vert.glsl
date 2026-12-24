layout(location = 0) in vec4 a;
layout(location = 1) in vec4 b;
layout(location = 2) in vec4 c;
uniform mat4 M;
uniform vec2 vp;
uniform float px;
out vec3 q;
out float al;
void main() {
  int k = gl_VertexID;
  float x = (k == 0 || k == 2 || k == 3) ? -1. : 1., y = (k < 2 || k == 4) ? 0. : 1.;
  if (k == 3) y = 1.;
  vec4 A = M * vec4(a.xyz, 1), B = M * vec4(b.xyz, 1);
  if (A.w < 1. || B.w < 1.) {
    gl_Position = vec4(2, 2, 2, 1);
    return;
  }
  vec2 d = (B.xy / B.w - A.xy / A.w) * vp;
  d /= max(length(d), 1e-4);
  vec4 p = y < .5 ? A : B;
  float w = mix(a.w, b.w, y) * px * .5 / p.w, s = max(w, 1.15);
  al = mix(c.x, c.y, y) * min(1., w / 1.15 + .35);
  p.xy += vec2(-d.y, d.x) * x * s / vp * p.w;
  q = vec3(x, c.z + y, c.w);
  gl_Position = p;
}
