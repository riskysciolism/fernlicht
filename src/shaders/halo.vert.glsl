layout(location = 0) in vec4 v;
layout(location = 1) in vec4 c;
uniform mat4 M;
uniform float px;
out vec4 k;
flat out float st;
void main() {
  gl_Position = M * vec4(v.xyz, 1);
  st = v.w < 0. ? 1. : 0.;
  gl_PointSize = clamp(px * abs(v.w) * (st > .5 ? 3.2 : 1.) / gl_Position.w, 1.2, 260.);
  k = c;
}
