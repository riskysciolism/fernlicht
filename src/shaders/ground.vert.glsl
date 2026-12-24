layout(location = 0) in vec2 v;
uniform mat4 M;
uniform vec4 gx, gz;
uniform float sea;
out vec3 P, Q;
out vec2 gh;
void main() {
  vec2 p = vec2(gx.x + gx.y * sinh(gx.w * (v.x - gx.z)), gz.x + gz.y * sinh(gz.w * (v.y - gz.z)));
  float h = hm(p), e = .9;
  gh = vec2(hm(p + vec2(e, 0)) - hm(p - vec2(e, 0)), hm(p + vec2(0, e)) - hm(p - vec2(0, e))) / (2. * e);
  Q = vec3(h, 0, 0);
  float y = h;
  if (sea > .5) {
    vec3 w = wav(p, h);
    y = tide + w.x;
    Q.yz = w.yz;
  }
  P = vec3(p.x, y, p.y);
  gl_Position = M * vec4(P, 1);
}
