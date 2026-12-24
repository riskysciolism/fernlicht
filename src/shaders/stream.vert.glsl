uniform mat4 M;
uniform vec4 y0, y1;
out vec2 q;
out vec3 P;
void main() {
  int i = gl_VertexID / 6, c = gl_VertexID % 6;
  float u = c == 0 || c == 2 || c == 3 ? -1. : 1., k = float(i + (c == 0 || c == 1 || c == 4 ? 0 : 1)) / 16.;
  float t = k * sqrt(y0.w / 4.9);
  P = y0.xyz + vec3(y1.x * t, -4.9 * t * t, y1.y * t);
  vec3 s = normalize(cross(vec3(0, 1, 0), P - eye));
  P += s * u * y1.z * (.45 + .9 * k) * (1. + .25 * sin(t * 7. - T * 6.));
  q = vec2(u, 4.9 * t * t);
  gl_Position = M * vec4(P, 1);
}
