in vec3 P, Nn;
in float ao;
uniform vec4 lp[2];  // lamps close to the rock
uniform vec3 lq[2];
uniform float plain;
out vec4 o;
// the noise seen from the three sides; k.x: wide, k.y: high
vec3 tri(vec3 p, vec3 w, vec2 k) {
  return texture(N, p.zy * k).rgb * w.x + texture(N, p.xz * k.x).rgb * w.y + texture(N, p.xy * k).rgb * w.z;
}
void main() {
  vec3 n = normalize(Nn), g = n;
  float ds = length(P - eye), near = smoothstep(420., 60., ds) * (1. - plain), close = smoothstep(60., 8., ds);
  vec3 w = pow(abs(n), vec3(3));
  w /= w.x + w.y + w.z;
  // cracks run down, beds run across
  vec3 a = tri(P, w, vec2(.021, .0062)), b = tri(P + 7.3, w, vec2(.0085, .043)), c = tri(P, w, vec2(.13, .075));
  vec3 rel = vec3(0);
  {
    // relief from the slope of the noise on each side
    float e = .012;
    vec2 k1 = vec2(.034, .012), k2 = vec2(.15, .09), k3 = vec2(.62, .47);
    for (int i = 0; i < (LITE == 1 ? 1 : 3); i++) {
      vec2 k = i == 0 ? k1 : i == 1 ? k2 : k3;
      float s = i == 0 ? 1.5 : i == 1 ? 1.25 * near : .9 * close * (1. - plain);
      if (s < .02) continue;
      vec2 x = P.zy * k, y = P.xz * k.x, z = P.xy * k;
      float x0 = texture(N, x).r, y0 = texture(N, y).r, z0 = texture(N, z).r;
      rel += s * vec3((y0 - texture(N, y + vec2(e, 0)).r) * w.y + (z0 - texture(N, z + vec2(e, 0)).r) * w.z,
                      (x0 - texture(N, x + vec2(0, e)).r) * w.x + (z0 - texture(N, z + vec2(0, e)).r) * w.z,
                      (x0 - texture(N, x + vec2(e, 0)).r) * w.x + (y0 - texture(N, y + vec2(0, e)).r) * w.y);
    }
    n = normalize(n + rel * 2.6);
  }
  // deep joints: thin dark lines, upright ones long, level ones short; crumbled stone between them
  vec3 j1 = tri(P + 31., w, vec2(.052, .0095)), j2 = tri(P + 57., w, vec2(.017, .11)), fi = tri(P + 3., w, vec2(.47, .36));
  float crack = min(smoothstep(.0, .055, abs(j1.r - .5)), .35 + .65 * smoothstep(.0, .05, abs(j2.g - .5)));
  crack = mix(1., crack, 1. - smoothstep(500., 1200., ds) * .7);
  float cr = smoothstep(.34, .52, a.r * .6 + c.g * .4) * mix(.36, 1., crack) * mix(1., .55 + .9 * fi.r, near), bed = b.g * .6 + a.b * .4;
  vec3 rock = mix(vec3(.022, .026, .028), vec3(.118, .120, .112), smoothstep(.32, .70, bed * .45 + c.r * .30 + fi.g * .25));
  rock = mix(rock, vec3(.200, .115, .058), smoothstep(.60, .74, b.r * .55 + a.g * .45) * .62);   // iron in the stone
  rock = mix(rock, vec3(.215, .215, .195), smoothstep(.62, .74, c.b * .5 + a.r * .5) * .45);     // lichen
  rock *= mix(.22, 1.08, cr);
  // grass where it can hold: flat ground and the ledges
  float flat1 = g.y + (c.r - .5) * .34 + (a.g - .5) * .40, gr = smoothstep(.50, .74, flat1),
        moss = smoothstep(.24, .56, flat1) * smoothstep(.40, .62, a.b);
  vec3 gras = mix(vec3(.022, .036, .017), vec3(.066, .084, .034), smoothstep(.28, .74, c.g * .4 + a.r * .3 + fi.b * .3));
  gras = mix(gras, vec3(.112, .100, .052), smoothstep(.55, .74, a.b * .5 + c.b * .5) * .6);
  // stones and bare places in it
  gras = mix(gras, rock * 1.1, smoothstep(.62, .70, fi.r * .5 + c.r * .5) * .8);
  gras *= .70 + .60 * tri(P, w, vec2(1.7, 1.7)).g;
  // dark woods on the far slopes
  float woods = smoothstep(300., 600., ds) * smoothstep(-90., -30., P.y) * smoothstep(260., 150., P.y) * smoothstep(.38, .60, a.r * .5 + b.b * .5);
  vec3 al = mix(mix(rock, gras * .8, moss * .75), gras, gr);
  al = mix(al, vec3(.016, .030, .024), woods * .8 * smoothstep(.25, .6, g.y));
  n = normalize(mix(n, g, gr * .35));
  // rain darkens it, snow lies where it is level
  float wet = clamp(uW.y * 1.4 + ${SCENE.damp.toFixed(2)}, 0., 1.);
  al *= 1. - .42 * wet;
  float snow = uW.z * smoothstep(.42, .74, g.y + (c.r - .5) * .5 + (a.r - .5) * .4);
  al = mix(al, vec3(.60, .66, .70), snow);
  float op = ao * mix(1., .55 + .45 * cr, near);
  vec3 sky = FL * OPENF * uLight.y;
  float up = .42 + .58 * n.y, sv = sunC.r > .001 ? sun(P + g * .3) : 0.;
  // a wall sees half of the sky and more of its bright rim towards the light
  vec3 E = sky * op * max(.10, up * .72 + .16 * dot(n, normalize(vec3(sunD.x, .3, sunD.z)))) +
           sunC * sv * max(0., dot(n, sunD)) * mix(.35, 1., ao);
  for (int i = 0; i < 2; i++) {
    vec3 q = lp[i].xyz - P;
    float q2 = dot(q, q);
    E += lq[i] * lp[i].w / (q2 + 3.) * max(0., dot(n, q) / sqrt(q2) * .8 + .2);
  }
  vec3 V = normalize(eye - P), h = normalize(V + normalize(vec3(sunD.x, .5, sunD.z)));
  float sp = pow(max(0., dot(n, h)), 34.) * wet * (1. - snow);
  o = vec4(al * E * .318 + sky * .016 * sp * op + al * .004, 0);
}
