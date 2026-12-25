in vec3 P, Nn, Q;
flat in float tone;
uniform float plain, fineT;
out vec4 o;
void main() {
  float ds = length(P - eye), px = max(length(dFdx(P)), length(dFdy(P)));
  bool stem = Q.x < -.99 && Q.y < .001 && abs(dFdx(Q.x)) + abs(dFdy(Q.x)) < 1e-6;
  vec3 al = vec3(.062, .046, .034);
  float lit = 1.;
  if (!stem) {
    float a = abs(Q.x), u = Q.y;
    if (fineT > .5) {
      // twigs leave the bough at a slant and carry the needles: gaps between them, ragged ends
      float t = u * 13. - a * 2.6, k = abs(fract(t) - .5) * 2., r = texture(N, vec2(floor(t) * .131 + tone, Q.z * 3.)).r;
      float tw = 1. - smoothstep(.55, .95, k + a * .35), nd = texture(N, vec2(u * 9., a * 5.) + tone).g;
      float cut = tw * smoothstep(1., .72, a + u * .25 + (r - .5) * .9) + (.5 - a) * .5 * (1. - u);
      if (cut < mix(.22 + .5 * nd * .5, .05, smoothstep(.004, .03, px))) discard;
      lit = .55 + .45 * k + .35 * a;
    } else if (texture(N, vec2(u * 1.7 + tone, a * 1.3 + Q.z * 5.)).r < .36 + .20 * a) discard;
    al = mix(vec3(.026, .050, .034), vec3(.062, .092, .048), tone * .5 + .5 * texture(N, P.xz * .4 + P.y * .3).r);
    al = mix(al, al * 1.5 + vec3(.006, .010, .0), smoothstep(.72, 1., u) * .7);
  }
  vec3 n = normalize(Nn);
  if (!stem) al = mix(al, vec3(.58, .64, .68), uW.z * .80 * smoothstep(.30, .62, .5 * texture(N, P.xz * .9 + P.y).g + .4 * n.y + .25));
  al *= 1. - .35 * uW.y;
  // dark inside, light at the tips and towards the top
  float in1 = stem ? .6 : mix(.36, 1., smoothstep(.1, .95, Q.y)) * mix(.55, 1., Q.z);
  float sv = sunC.r > .001 ? sun(P) : 0.;
  vec3 V = normalize(eye - P), E = FL * OPENF * uLight.y * (.30 + .42 * n.y) * in1 * lit +
                                    sunC * sv * (max(0., dot(n, sunD)) * .8 + .35 * pow(max(0., -dot(V, sunD)), 4.)) * in1;
  o = vec4(al * E * .318 + fluence(P) * 0. + al * .004, 0);
}
