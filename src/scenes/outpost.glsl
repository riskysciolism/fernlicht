float indoor(vec3 p) {
  if (p.y < -.05 || p.y > 2.75 || p.x < -2.93) return 0.;
  if (p.z <= .1) return p.z > -7.45 && p.x < 3.35 && (p.x - 1.95) * 1.57 + p.y - 2.62 < .05 ? 1. : 0.;
  return p.x < 1.98 && dot(p, vec3(.1635, .1564, .9741)) < 1.96 && dot(p, vec3(-.5123, .6746, .5315)) < 2.55 ? 1. : 0.;
}
bool dryRoom(vec3 P) {
  return indoor(P) > .5;
}
float sprayAt(vec3 P, float flow) {
  return 0.;
}
void special(vec3 P, vec3 Nn, float flow, inout vec3 al, inout float wet) {
}
float den(vec3 p, float flow, float mist) {
  if (indoor(p) > .5) return 0.;
  float n = texture(N, p.xz * .00071 + vec2(T * .0008, p.y * .0008)).r * .62 +
            texture(N, vec2(p.x * .0023 - T * .0016, p.y * .0031 + p.z * .0013)).g * .38;
  // thin air at the height of the cabin, milk down in the valleys, a veil before each range of mountains
  float d = .00042 + .00100 * smoothstep(-60., -270., p.y) + .00028 * smoothstep(600., 2600., length(p.xz));
  return d * (.45 + 1.1 * n) * mist * mix(1., .12, smoothstep(90., 620., p.y));
}
