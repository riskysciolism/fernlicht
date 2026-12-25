layout(location = 0) in vec4 v;   // place, kind
layout(location = 1) in vec4 t;   // place in the atlas, place on the picture
layout(location = 2) in vec4 nq;  // way it faces, half width
uniform mat4 M;
out vec3 P, Nn;
out vec2 at, q;
flat out vec2 kd;
void main() {
  P = v.xyz;
  Nn = nq.xyz;
  at = t.xy;
  q = t.zw;
  kd = vec2(v.w, nq.w);
  gl_Position = M * vec4(P, 1);
}
