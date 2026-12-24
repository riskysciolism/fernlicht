float arc(float t, float vz) {
  return vz < -3.5 ? -9.7 * (1. - exp(-t * 1.7)) - .55 * t : vz * t;
}
layout(location = 0) in vec4 v;
uniform mat4 M;
uniform vec4 F0, F1;
uniform float flow, px, rim;
out float al, br;
out vec3 P;
void main() {
  br = rim > .5 ? 2.6 : 1.;
  if (rim > .5) {
    float L = .75 + .8 * v.z, t = mod(v.y * 9. + T, L);
    float n = floor((v.y * 9. + T) / L);
    vec2 h = fract(vec2(v.x, v.w) * vec2(37.7, 91.3) + n * vec2(.618, .381));
    vec2 b = vec2((h.x - .5) * 13., -1.2 + 7.5 * h.y);
    bool top = length(b) < 5.4;
    vec2 d = normalize(b + vec2(.01, -1.) + (h - .5) * 3.);
    P = vec3(b.x + d.x * t * (1.5 + 3.5 * v.w), (top ? 3.8 : 0.) + t * (2. + 4.5 * v.x) - 4.9 * t * t,
             -15. + b.y + d.y * t * (1.5 + 3.5 * v.w));
    gl_Position = M * vec4(P, 1);
    float w = gl_Position.w;
    gl_PointSize = clamp(px * (.06 + .20 * v.z * v.z) * (1. + 1.5 * t) / w, 1.2, 14.);
    al = (1. - t / L) * step(v.w * .98 + .01, flow) * smoothstep(.6, 3., w) * step(length(b), 7.2);
    return;
  }
  float L = 6.6, t = mod(v.y * L + T, L);
  float D = 4.9 * t * t * .92;
  float u = (v.x * 2. - 1.) * F0.y * 1.05;
  float s = sqrt(t);
  P = vec3(F0.x + F1.x * t * (.45 + .55 * flow) + u * (1. + D * .008) + (v.z - .5) * s * 1.8 * F1.z,
           F0.z - D + (v.w - .5) * s * 2.,
           F0.w + arc(t, F1.y) * (.45 + .55 * flow) - (v.w * v.w) * s * 3.4 * F1.z);
  gl_Position = M * vec4(P, 1);
  float w = gl_Position.w;
  gl_PointSize = clamp(px * (.05 + .09 * v.z) * (1. + t * .5) / w, 1., 6.);
  al = smoothstep(0., .5, t) * (1. - smoothstep(5.6, 6.6, t)) *
       step(.5, step(-.2, P.y) + step(8.8, length(P.xz - vec2(0, -15)))) * step(v.w * .98 + .01, flow) *
       smoothstep(.6, 3., w);
}
