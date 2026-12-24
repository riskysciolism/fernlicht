float indoor(vec3 P) {
  float i = step(length(P.xz - vec2(0, -15)), 6.6) * step(-4.5, P.y) * step(P.y, -.45);
  return max(i, step(3.8, P.z) * step(P.y, 1.3) * step(-4.4, P.y));
}
bool dryRoom(vec3 P) {
  return length(P.xz - vec2(0, -15)) < 6.6 && P.y > -4.5 && P.y < -.45;
}
float sprayAt(vec3 P, float flow) {
  float dx = max(0., abs(P.x - 14.) - 36.), dz = max(0., -12. - P.z);
  return smoothstep(26., 5., length(vec2(dx, dz))) * smoothstep(30., 8., P.y) * smoothstep(0., .35, flow);
}
void special(vec3 P, vec3 Nn, float flow, inout vec3 al, inout float wet) {
  vec2 h = P.xz - vec2(0, -15);
  float r = length(h);
  if (r < 8.9 && Nn.y > .5 && P.y > -4.4) {
    float hit = smoothstep(-3., 2.5, h.y + (texture(N, P.xz * .05 + T * .2).r - .5) * 5.) *
                smoothstep(0., .25, flow) * (P.y > -1.2 ? 1. : .55 * smoothstep(6.6, 7.2, r));
    float w = texture(N, h * .10 / (1. + r * .1) - normalize(h + .01) * T * .22).g * .6 +
              texture(N, h * .31 - normalize(h + .01) * T * .5).b * .4;
    al = mix(al, vec3(.55, .66, .70), hit * smoothstep(.36, .62, w));
    wet = max(wet, hit);
  }
}
float den(vec3 p, float flow, float mist) {
  float dn = -p.y;
  float n = texture(N, p.xz * .013 + vec2(p.y * .007 + T * .004, T * .006)).r * .6 +
            texture(N, vec2(p.x * .03 - T * .004, p.y * .021 + T * .035 + p.z * .01)).g * .4;
  float d = .0042 + .010 * smoothstep(0., 70., dn) + .03 * smoothstep(70., 150., dn);
  float w = exp(-((p.x - 14.) * (p.x - 14.) / 1700. + (p.z + 11.) * (p.z + 11.) / 200.));
  d += w * flow * (.006 + .055 * smoothstep(-10., 90., dn)) * smoothstep(70., 0., p.y) *
       smoothstep(.34, .68, n) * 1.5;
  vec3 h = p - vec3(0, 1.3, -12.5);
  d += .20 * flow * exp(-(h.x * h.x + h.z * h.z) / 40. - h.y * h.y / 8.) * step(-.2, p.y) *
       smoothstep(.3, .6, n);
  if (p.z > 3.5 && p.y < 1.8 || length(p.xz - vec2(0, -15)) < 6.4 && p.y > -4.7 && p.y < -.4) d = .006;
  return d * (.5 + 1.0 * n) * mist * mix(1., .10, smoothstep(46., 112., p.y));
}
