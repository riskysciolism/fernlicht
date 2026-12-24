in float al, br;
in vec3 P;
out vec4 o;
void main() {
  vec2 p = gl_PointCoord * 2. - 1.;
  float a = max(0., 1. - dot(p, p)) * al * .42;
  o = vec4((fluence(P) + sunC * sun(P) * (.5 + 1.6 * pow(max(0., dot(normalize(P - eye), sunD)), 4.))) *
               .115 * a * br,
           a * .6);
}
