in vec3 q;
in float al;
out vec4 o;
void main() {
  float n = texture(N, vec2(q.y * .013 + q.z, q.x * .02 + q.z * .3)).r, e = 1. - q.x * q.x;
  float v = al * e * e * (.55 + .9 * n);
  vec3 l = FL * (.05 + .62 * uLight.y) + sunC * .016;
  o = vec4(l * v, v);
}
