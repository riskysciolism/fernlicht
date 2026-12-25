layout(location = 0) in vec3 v;
layout(location = 1) in vec2 w;  // across the bough (-1..1), along it; the stem has -1, 0 on every point
layout(location = 2) in vec4 at;  // foot, height
layout(location = 3) in vec2 tn;  // turn, tone
uniform mat4 M;
uniform vec2 wind;
uniform float fineT;
out vec3 P, Nn, Q;
flat out float tone;
void main() {
  float c = cos(tn.x), s = sin(tn.x), h = at.w;
  vec3 q = vec3(v.x * c - v.z * s, v.y, v.x * s + v.z * c), p = q * h;
  // the whole tree leans a little, boughs nod by themselves
  float ph = at.x * .31 + at.z * .23, g = sin(T * .9 + ph) * .5 + sin(T * 1.7 + ph * 1.7) * .3 + .6;
  p.xz += wind * g * v.y * v.y * h * .0016;
  p.y += fineT * sin(T * 1.9 + v.x * 21. + v.z * 17. + ph) * length(v.xz) * h * .010 * min(2., length(wind) * .25);
  P = at.xyz + p;
  Q = vec3(w, v.y);
  Nn = normalize(vec3(q.x, .10 + .5 * length(q.xz), q.z));
  tone = tn.y;
  gl_Position = M * vec4(P, 1);
}
