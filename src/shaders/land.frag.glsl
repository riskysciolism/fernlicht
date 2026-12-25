in vec3 P, Nn;
in float ao;
uniform vec4 lp[2];  // lamps close to the rock
uniform vec3 lq[2];
uniform float plain;
uniform sampler2D RK;  // broken stone, see rock.frag.glsl
out vec4 o;
vec3 w;
// a picture seen from the three sides; k.x: across, k.y: up
vec3 tri(vec3 p, vec2 k) {
  return texture(N, p.zy * k).rgb * w.x + texture(N, p.xz * k.x).rgb * w.y + texture(N, p.xy * k).rgb * w.z;
}
// stone from the three sides: adds to the slope, returns openness and tone
vec2 stone(vec3 p, vec2 k, float s, inout vec3 rel) {
  vec4 x = texture(RK, p.zy * k), y = texture(RK, p.xz * k.x), z = texture(RK, p.xy * k);
  vec2 a = x.xy - .5, b = y.xy - .5, c = z.xy - .5;
  rel += s * (vec3(0, a.y, a.x) * w.x + vec3(b.x, 0, b.y) * w.y + vec3(c, 0) * w.z);
  return x.zw * w.x + y.zw * w.y + z.zw * w.z;
}
void main() {
  vec3 n = normalize(Nn), g = n;
  float ds = length(P - eye), near = smoothstep(260., 40., ds) * (1. - plain), mid = smoothstep(1500., 300., ds);
  w = pow(abs(n), vec3(4));
  w /= w.x + w.y + w.z;
  vec3 a = tri(P, vec2(.0093, .0031)), b = tri(P + 7.3, vec2(.0041, .023)), c = tri(P, vec2(.061, .037));
  // large plates bend with the wall, small ones break it up
  vec3 q = P + (a - .5) * vec3(11., 7., 11.), rel = vec3(0);
  vec2 s1 = stone(q, vec2(.0120, .0047), mix(.45, 1., mid), rel), s2 = stone(q + 19., vec2(.049, .021), 1.0 * mid, rel), s3 = vec2(1, .5);
  if (near > .01) s3 = stone(P, vec2(.23, .19), .9 * near, rel);
  n = normalize(n - rel * 1.55);
  // beds of stone: level bands that wander, some hard and light, some soft and dark
  float y = P.y * .16 + a.r * 2.2 + c.g * .7, bd = abs(fract(y) - .5) * 2., bh = fract(sin(floor(y) * 91.7) * 437.5),
        op1 = mix(1., s1.x, mix(.35, .85, mid)) * mix(1., s2.x, .75 * mid + .1) * mix(1., s3.x, .7 * near),
        tone = mix(.5, s1.y, mix(.4, 1., mid)) * .45 + s2.y * .35 + s3.y * .10 + (bh - .5) * .12 + b.g * .16;
  vec3 rock = mix(vec3(.012, .015, .017), vec3(.088, .091, .086), smoothstep(.26, .82, tone));
  rock = mix(rock, vec3(.205, .108, .050), smoothstep(.50, .66, b.r * .62 + s2.y * .38) * smoothstep(.35, .6, a.b) * .72);  // iron
  rock = mix(rock, vec3(.200, .200, .180), smoothstep(.60, .78, c.b * .5 + s2.y * .5) * .5);                              // lichen
  rock *= mix(.12, 1.15, op1) * (.90 + .10 * smoothstep(.0, .22, bd));
  // water has run down for ages: dark streaks under the edge
  float run = tri(P + 40., vec2(.085, .0021)).r;
  rock *= 1. - .45 * smoothstep(.56, .70, run) * smoothstep(.6, .1, g.y);
  // grass where it can hold: flat ground, ledges, and over the edge in tongues
  float flat1 = g.y + (c.r - .5) * .30 + (a.g - .5) * .36 - (1. - s2.x) * .22 * mid, gr = smoothstep(.58, .70, flat1),
        moss = smoothstep(.34, .60, flat1 + (n.y - g.y) * .30) * smoothstep(.44, .62, a.b * .6 + c.b * .4);
  // the same pictures once more, turned: no grid shows from above
  vec2 r1 = mat2(.8, .6, -.6, .8) * P.xz;
  float f1 = texture(N, P.xz * .0073).g * .5 + texture(N, r1 * .017).r * .5, f2 = texture(N, P.xz * .17 + .3).r * .5 + texture(N, r1 * .071).g * .5,
        f3 = mix(.5, texture(N, r1 * .83).b, mid);
  vec3 gras = mix(vec3(.024, .034, .018), vec3(.055, .068, .031), smoothstep(.20, .80, f1 * .40 + f2 * .34 + f3 * .26));
  gras = mix(gras, vec3(.108, .094, .048), smoothstep(.50, .72, a.b * .55 + f2 * .45) * .62);   // dry grass
  gras *= mix(1., .45 + 1.1 * f3, mid);
  // heather and low bushes as dark specks, stones as light ones
  vec4 sp = mix(vec4(.5, .5, 1, .5), texture(RK, r1 * .113), mid);
  gras *= 1. - .45 * smoothstep(.62, .72, sp.w) * smoothstep(.42, .60, f1);
  gras = mix(gras, vec3(.095, .098, .092) * sp.z, smoothstep(.30, .22, sp.w) * smoothstep(.55, .40, f1) * .8);
  // dark woods on the far slopes, in patches
  float woods = smoothstep(420., 900., ds) * smoothstep(-150., -60., P.y) * smoothstep(420., 250., P.y) *
                smoothstep(.44, .56, texture(N, P.xz * .0031).r * .7 + texture(N, P.xz * .019).g * .3);
  vec3 al = mix(mix(rock, gras * .75, moss * .55), gras, gr);
  al = mix(al, vec3(.012, .023, .019) * (.6 + .8 * f2), woods * .85 * smoothstep(.25, .6, g.y));
  n = normalize(mix(n, normalize(g + vec3(f2 - .5, 0, f3 - .5) * .5), gr * .75));
  // rain darkens it, snow lies where it is level
  float wet = clamp(uW.y * 1.4 + ${SCENE.damp.toFixed(2)}, 0., 1.);
  al *= 1. - .42 * wet;
  float snow = uW.z * smoothstep(.42, .70, g.y + (n.y - g.y) * .6 + (c.r - .5) * .4 + (a.r - .5) * .4);
  al = mix(al, vec3(.60, .66, .70), snow);
  float op = ao * mix(op1 * .75 + .25, 1., gr);
  vec3 sky = FL * OPENF * uLight.y;
  float up = .42 + .58 * n.y, sv = sunC.r > .001 ? sun(P + g * .3) : 0.;
  // a wall sees half of the sky and more of its bright rim towards the light
  vec3 E = sky * op * max(.06, up * .74 + .34 * dot(n, normalize(vec3(sunD.x, .3, sunD.z)))) +
           sunC * sv * max(0., dot(n, sunD)) * mix(.35, 1., ao);
  for (int i = 0; i < 2; i++) {
    vec3 q = lp[i].xyz - P;
    float q2 = dot(q, q);
    E += lq[i] * lp[i].w / (q2 + 3.) * max(0., dot(n, q) / sqrt(q2) * .8 + .2);
  }
  vec3 V = normalize(eye - P), h = normalize(V + normalize(vec3(sunD.x, .5, sunD.z)));
  float sp2 = pow(max(0., dot(n, h)), 34.) * wet * (1. - snow) * (1. - .8 * gr);
  o = vec4(al * E * .318 + sky * .016 * sp2 * op + al * .004, 0);
}
