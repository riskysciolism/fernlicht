// gulls that circle far out: two wings each, worked out from the number of the corner alone
uniform mat4 M;
uniform vec4 flock[2];  // middle, radius
uniform float awake;
out float w0, near;
float h1(float n) {
  return fract(sin(n * 91.345) * 47453.5453);
}
void main() {
  int b = gl_VertexID / 6, k = gl_VertexID % 6;
  float i = float(b), a = h1(i + 1.), c = h1(i + 7.), d = h1(i + 13.);
  vec4 f = flock[b % 2];
  float r = f.w * (.35 + .75 * a), v = (.10 + .05 * c) * (b % 4 < 3 ? 1. : -1.), t = T * v + a * 6.2832 + .3 * sin(T * .13 + c * 9.);
  vec3 o = f.xyz + vec3(cos(t) * r, (d - .5) * 22. + 5. * sin(T * .21 + a * 9.), sin(t) * r * (.6 + .4 * c)),
       dir = normalize(vec3(-sin(t), .12 * cos(T * .21 + a * 9.), cos(t) * (.6 + .4 * c)) * sign(v)),
       sd = normalize(vec3(-dir.z, .35 * sign(v), dir.x));
  // mostly they glide, now and then a few beats
  float beat = smoothstep(.35, .7, sin(T * .37 + c * 20.)), fl = sin(T * (7.5 + 2. * d) + a * 9.) * beat, s = k < 3 ? 1. : -1.;
  vec3 p = o;
  if (k % 3 == 0) p += dir * .42;
  if (k % 3 == 1) p -= dir * .30;
  if (k % 3 == 2) p += sd * s * .95 + vec3(0, .22 + .55 * fl, 0) - dir * .12;
  gl_Position = M * vec4(p, 1);
  w0 = gl_Position.w;
  near = exp(-length(p - eye) * .0021);
  if (h1(i + 21.) > awake) gl_Position = vec4(2, 2, 2, 1);
}
