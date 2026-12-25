layout(location = 0) in vec3 v;
layout(location = 1) in vec4 c;
uniform mat4 M;
uniform float px, k;
out vec3 col;
void main() {
  gl_Position = M * vec4(v, 1);
  float d = gl_Position.w, s = px * 2.1 * c.w / d;
  gl_PointSize = clamp(s, 1.6, 26.) * 2.;
  // smaller than a pixel: fainter, never flickering
  col = c.rgb * k * min(1., s / 1.6 + .12) * 4.2;
}
