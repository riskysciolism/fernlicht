// light in a furnished room: baked lamps and window light, the sun through the panes, soft gloss
// indoors a mirrored point behind the wall must not bring in the bright sky
float seenIn(vec3 p, float ins) {
  return ins > .5 && indoor(p) < .5 ? .10 : 1.;
}
vec3 roomLight(vec3 P, vec3 g, vec3 n, vec3 V, float sh, float gloss, float met, vec3 al, float sv) {
  float ins = indoor(P);
  vec3 u = uvw(P + g * .11);
  vec4 a = texture(L1, u), b = texture(L2, u);
  vec3 fd = texture(L3, u).rgb * 2. - 1., ld = b.rgb * 2. - 1.;
  float l1 = length(ld) + 1e-4, f1 = length(fd) + 1e-4;
  vec3 lc = lampCol(dec(a.rgb), P), fc = FL * dec(b.a) * SKYF * uLight.y * mix(1., mix(.62, 1.45, smoothstep(.15, .85, g.y)), ins), sc = sunC * sv;
#define RL(c, d, l) (c) * ((1. - l) * .40 + max(0., dot(n, d)) + .12 * l)
  vec3 E = RL(lc, ld, l1) + RL(fc, fd, f1) + sc * max(0., dot(n, sunD));
  float fre = .04 + .96 * pow(1. - max(0., dot(n, V)), 5.), nk = (sh + 8.) * .04;
#define RS(c, d, l) (c) * l * pow(max(0., dot(n, normalize(normalize(d) + V))), sh)
  vec3 r = reflect(-V, n);
  // what a surface mirrors: the room a step further on
  vec3 S = (RS(lc, ld, l1) + RS(fc, fd, f1) + RS(sc, sunD, 1.)) * nk * gloss * .22 +
           (fluence(P + r * .55) * seenIn(P + r * .55, ins) + fluence(P + r * 1.5) * seenIn(P + r * 1.5, ins)) * .024 * gloss * (fre * 2.2 + .16);
  return al * E * .318 * (1. - .5 * met) + min(S, vec3(6)) * mix(vec3(1), al * 5., met * .5) + al * .003 * (1. + ins);
}
