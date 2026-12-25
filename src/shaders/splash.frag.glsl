flat in vec3 lit;
flat in vec2 form;
in vec2 q;
out vec4 o;
void main() {
  float t = form.y, a = .55 * (1. - t) * smoothstep(.16, .0, abs(length(q * vec2(1, 3.2)) - .85 * sqrt(t)));
  for (int i = 0; i < 4; i++) {
    float x = float(i) * .42 - .63;
    a = max(a, (1. - t * t) * smoothstep(.15, .05, length(q - vec2(x * (.3 + t), 3.4 * t * (1. - t) * (1.1 - abs(x) * .5)))));
  }
  a *= form.x;
  o = vec4(lit * a, a * .5);
}
