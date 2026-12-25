in vec2 uv;
uniform vec3 rt, up, fw;
uniform vec2 tn;
uniform float px, moon, nite;
out vec4 o;
float h1(vec3 p) {
  return fract(sin(dot(p, vec3(127.1, 311.7, 74.7))) * 43758.5);
}
float stars(vec3 d, float k, float dens) {
  vec3 a = abs(d);
  float m = max(a.x, max(a.y, a.z));
  vec3 f = a.x == m   ? vec3(d.yz / d.x, sign(d.x))
           : a.y == m ? vec3(d.xz / d.y, sign(d.y) * 2.)
                      : vec3(d.xy / d.z, sign(d.z) * 3.);
  vec2 g = f.xy * k, c = floor(g);
  float s = 0.;
  for (int x = -1; x < 2; x++)
    for (int y = -1; y < 2; y++) {
      vec3 id = vec3(c + vec2(x, y), f.z);
      float h = h1(id);
      if (h > dens) continue;
      vec2 q = c + vec2(x, y) + .2 + .6 * vec2(h1(id + 3.1), h1(id + 7.7));
      float r = max(px * k * .8, .012);
      float b = pow(h1(id + 1.7), 5.) * 3.5 + .22;
      s += b * exp(-dot(g - q, g - q) / (r * r)) * (.8 + .2 * sin(T * (1. + 3. * h1(id + 5.)) + h * 90.));
    }
  return s;
}
void main() {
  vec3 d = normalize(fw + rt * (uv.x * 2. - 1.) * tn.x + up * (uv.y * 2. - 1.) * tn.y);
  float day = uLight.y, ni = nite;
  float c = texture(N, d.xz / (abs(d.y) + .25) * .10 + T * .0012).r;
  float c2 = texture(N, d.xz / (abs(d.y) + .25) * .23 - T * .002).g,
        cov = smoothstep(.78 - .62 * uW.x, 1.02 - .55 * uW.x, c * .62 + c2 * .38 + .12 * uW.x);
  // where it rains or snows there is no gap in the clouds, and no star
  float shut = smoothstep(.02, .30, max(uW.y, uW.z));
  cov = mix(cov, 1., shut);
  vec3 tint = FL / vec3(.47, .76, .84);
  float hz = pow(1. - max(0., d.y), 4.);
  vec3 blue = mix(vec3(.085, .205, .42), vec3(.36, .56, .68), hz * .85 + .10),
       gry = mix(vec3(.30, .375, .41), vec3(.50, .60, .64), hz) * (.78 + .75 * (c - .5) + .35 * (c2 - .5));
  // broken clouds: lit side towards the sun, soft grey underneath
  float c3 = texture(N, (d.xz / (abs(d.y) + .25) + normalize(sunD.xz + 1e-4) * .10) * .10 + T * .0012).r;
  vec3 puff = mix(gry, vec3(.62, .70, .73), (1. - uW.x) * .55) *
                  (1. + clamp((c - c3) * 2.6, -.35, .5) * (1. - .6 * uW.x)) +
              sunC * .0045 * clamp(.5 + (c - c3) * 4., 0., 1.);
  vec3 col = mix(blue, puff, cov * (.35 + .65 * smoothstep(.02, .16, d.y))) * tint * 1.55 * day;
  // far country: the sky glows above the horizon, most of all towards the sun
  col *= 1. + RIM * exp(-abs(d.y) * 5.) * (.72 + .28 * dot(normalize(d.xz + 1e-5), normalize(sunD.xz + 1e-5)));
  float al2 = max(0., dot(normalize(d.xz + 1e-5), normalize(sunD.xz + 1e-5))), mu = max(0., dot(d, sunD));
  col += uW.w * vec3(1.5, .52, .20) * exp(-max(0., d.y) * 3.2) * (.12 + .88 * al2 * al2) * (.35 + .65 * cov) *
         (.3 + day);
  col += sunC * (.028 * pow(mu, 8.) + .09 * pow(mu, 90.)) * (1. - .6 * cov) +
         sunC * mix(3., 7., moon) * smoothstep(mix(.99985, .99968, moon), mix(.99993, .99978, moon), mu) *
             (1. - cov);
  ni *= (1. - .96 * cov) * (1. - shut);
  if (ni > .002) {
    float bq = dot(d, normalize(vec3(.62, .35, -.70))) * 3.2;  // no pow(): undefined for negative numbers
    float band =
        exp(-bq * bq) * texture(N, d.xy * .35 + d.z * .2).g;
    vec3 st = vec3(.85, .93, 1.05) * (stars(d, 22., .16) * 2.2 + stars(d, 58., .13) * .9 +
                                      stars(d.zxy, 120., .05 + .45 * band) * .45);
    col += ni * (st * smoothstep(-.02, .12, d.y) * 2.3 + vec3(.010, .019, .028) +
                 vec3(.05, .065, .085) * band * band * 1.6);
  }
  o = vec4(col, 1);
}
