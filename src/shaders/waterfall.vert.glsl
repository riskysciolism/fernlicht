// rounded heads with dark creases between them, carried down more slowly than the sheet
float rd(float x) {
  return sqrt(x * x + .0022);
}
float bil(vec2 p) {
  p += (textureLod(N, p / 120., 3.).rg - .5) * 7.;
  float a = rd(textureLod(N, p / 50., 2.4).r - .5), b = rd(textureLod(N, p / 22. + .3, 1.9).g - .5),
        c = rd(textureLod(N, p / 9. + .6, 1.3).b - .5);
  return min(a * 2.6, .8) + b * 1.3 + c * .55;
}
float bmask(float u, float D) {
  float k = textureLod(N, vec2(u * .011 + .2, T * .006), 2.).r * .7 +
            textureLod(N, vec2(u * .03, D * .008 - T * .05), 1.).g * .3;
  return smoothstep(22., 66., D + (k - .5) * 70.);
}
float arc(float t, float vz) {
  return vz < -3.5 ? -9.7 * (1. - exp(-t * 1.7)) - .55 * t : vz * t;
}
layout(location = 0) in vec2 v;
uniform mat4 M;
uniform vec4 F0, F1;
uniform float dz, flow, rim;
out vec3 P;
out vec3 q;
void main() {
  float t = v.y * 6.9, D = 4.9 * t * t;
  float g = (1. + D * .0022) * (.70 + .35 * flow);
  float u = v.x * F0.y * 1.06;
  float vz = F1.y, kf = .45 + .55 * flow, vx = F1.x * (.45 + .55 * flow);
  float wob = (textureLod(N, vec2(u * .018 + dz, t * .05 - T * .05), 2.).r - .5);
  float th = F1.z * (1. + D * .028);
  if (rim > .5) {
    t = v.y * 1.02;
    D = 4.9 * t * t;
    float an = v.x * F1.x + F1.y, rr = 7.45 + (1.35 + dz * .3) * t + wob * .5 * t;
    P = vec3(cos(an) * rr, -.15 - D * .98, -15. + sin(an) * rr);
    q = vec3(v.x * F0.y, t * 2.2 + dz, D + 18.);
    gl_Position = M * vec4(P, 1);
    return;
  }
  P = vec3(F0.x + vx * t + u * g, F0.z - D, F0.w + arc(t, vz) * kf + (dz + wob * 2.4) * th);
  q = vec3(u, t, D);
  if (F0.y > 30.) {
    float bm = bmask(u, D);
    P.z -= bm * (bil(vec2(u, (D - T * 15.) * .48)) - .45) * 1.5 * smoothstep(0., .5, flow);
  }
  gl_Position = M * vec4(P, 1);
}
