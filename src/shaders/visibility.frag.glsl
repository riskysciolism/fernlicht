uniform sampler2D A;
uniform vec2 px, at[40];
out vec4 o;
void main() {
  vec2 u = at[int(gl_FragCoord.x)];
  float m = 0.;
  if (u.x > 0. && u.y > 0. && u.x < 1. && u.y < 1.)
    for (int x = -3; x < 4; x++)
      for (int y = -3; y < 4; y++) m = max(m, textureLod(A, u + vec2(x, y) * px, 0.).a);
  o = vec4(smoothstep(1.1, 1.3, m));
}
