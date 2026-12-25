layout(location = 0) in vec4 v;
uniform vec4 st[4];
uniform mat4 M;
uniform float px;
uniform vec2 wnd;
out float al;
out vec3 P;
out float se;
void main() {
  int k = int(v.x * 4.);
  vec3 s = st[k].xyz;
  float a = fract(v.y + T * (.07 + .03 * v.z));
  se = v.w;
  P = s + vec3((v.z - .5) * .5, 0, (v.w - .5) * .5) +
      vec3(sin(T * .2 + v.z * 6.) * a * 1.6, a * 7., st[k].w * a + cos(T * .17 + v.w * 6.) * a);
  P.xz += wnd * a * (.35 + .5 * a) * min(1., 12. / (length(wnd) + .01));
  gl_Position = M * vec4(P, 1);
  float w = gl_Position.w;
  gl_PointSize = min(220., px * (.5 + 3.4 * a) / w);
  al = smoothstep(0., .15, a) * pow(1. - a, 1.6) * .16 * smoothstep(1.5, 5., w);
}
