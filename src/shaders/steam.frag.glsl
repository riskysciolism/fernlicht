in float al, se;
in vec3 P;
out vec4 o;
void main() {
  vec2 p = gl_PointCoord * 2. - 1.;
  float n = texture(N, gl_PointCoord * .12 + se + vec2(0, T * .01)).r;
  float a = al * smoothstep(1., .1, length(p)) * smoothstep(.28, .62, n);
  if (a < .003) discard;
  o = vec4((fluence(P) + sunC * sun(P) * .5) * .075 * a, a);
}
