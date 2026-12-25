in vec3 col;
out vec4 o;
void main() {
  vec2 q = gl_PointCoord * 2. - 1.;
  float r = dot(q, q);
  o = vec4(col * (exp(-r * 9.) + .16 * exp(-r * 2.4) * (1. - r)) * step(r, 1.), 0);
}
