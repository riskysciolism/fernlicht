in vec3 P, Nn;
in vec3 q;
in float w0;
flat in int id;
uniform sampler2D Z, A;  // depth; the finished picture
uniform vec4 lens;
uniform vec4 wt[12];  // how wet each pane is, how far water has run, push by the wind, falling now
out vec4 o;
float h11(vec2 p) {
  p = fract(p * vec2(123.34, 456.21));
  p += dot(p, p + 45.32);
  return fract(p.x * p.y);
}
// drops that cling: height of the water at a place
float beads(vec2 p, float s, float dens, float t) {
  vec2 g = p / s, c = floor(g), f = fract(g) - .5;
  float h = h11(c), h2 = h11(c + 7.1), life = fract(t * (.05 + .06 * h2) + h * 9.);
  if (h2 > dens) return 0.;
  vec2 m = (vec2(h11(c + 3.3), h11(c + 5.7)) - .5) * .55;
  float r = (.10 + .24 * h * h) * smoothstep(0., .12, life) * smoothstep(1., .55, life);
  vec2 e = f - m;
  // not round: a little flatter on top
  float d = length(e * vec2(1., e.y < 0. ? .82 : 1.1));
  return max(0., 1. - d * d / (r * r + 1e-5)) * r * s;
}
// drops that run: they wait, let go, run on, leave a track of small ones
float runs(vec2 p, float w, float len, float dens, float t, out float track) {
  float cx = floor(p.x / w), h = h11(vec2(cx, 1.7)), h3 = h11(vec2(cx, 9.2));
  track = 0.;
  if (h3 > dens) return 0.;
  float y = p.y / len + h * 13., a = t * (.6 + .8 * h) + h * 31., st = floor(a), fr1 = a - st;
  // stop and go
  float go = (st + smoothstep(.15, .95, fr1) * .7 + fr1 * .3) * .37;
  float ry = y - go, row = floor(ry), f = 1. - fract(ry);  // f: 0 at the drop, 1 far above it
  float k = h11(vec2(cx, row + 21.));
  float yy = p.y, wob = sin(yy * 21. + h * 40.) * .16 + sin(yy * 47. + k * 20.) * .07 + (texture(N, vec2(h, yy * .6)).r - .5) * .5;
  float x = (fract(p.x / w) - .5 - wob * .72) * w, dy = (fract(ry) - .0) * len;
  float d1 = f * len;
  float r = w * (.085 + .075 * k);
  vec2 e = vec2(x, d1 - r * 1.6);
  float hd = max(0., 1. - dot(e * vec2(1., e.y > 0. ? .55 : 1.), e * vec2(1., e.y > 0. ? .55 : 1.)) / (r * r));
  float tail = exp(-f * 5.) * smoothstep(0., .02, f), tw = r * (.34 + .4 * tail);
  track = smoothstep(tw * 2.2, tw * .4, abs(x)) * smoothstep(1., .55, f) * step(r * 1.2, d1);
  // small drops along the track
  float bs = w * .16, by = d1 / bs, bi = floor(by), bh = h11(vec2(cx * 3. + row, bi));
  vec2 be = vec2(x - (bh - .5) * tw * .9, (fract(by) - .5) * bs);
  float br = bs * (.16 + .30 * bh) * smoothstep(.95, .25, f), sm2 = step(.30, bh) * max(0., 1. - dot(be, be) / (br * br + 1e-9)) * br * step(r * 2., d1);
  return max(hd * r * 1.25, max(sm2, tail * .30 * tw * max(0., 1. - x * x / (tw * tw))));
}
float water(vec2 p, vec4 w, out float tr) {
  float a = w.x, t = w.y, t1, t2, h = 0.;
  p.x += p.y * w.z;  // the wind pushes the tracks aside
  h = runs(p, .052, .74, a * .95, t, t1);
  tr = t1;
#if !LITE
  h = max(h, runs(p + vec2(.013, .3), .030, .46, a * .85, t * 1.25 + 5., t2));
  tr = max(tr, t2);
  h = max(h, beads(p + .37, .0085, a * .62, t * .6 + 3.) * (1. - tr));
#endif
  h = max(h, beads(p, .021, a * .72, t * .5) * (1. - tr));
  return h;
}
void main() {
  float z = texelFetch(Z, ivec2(gl_FragCoord.xy), 0).r, gap = NEAR * FAR / (FAR - z * (FAR - NEAR)) - w0;
  if (gap < -.002) discard;
  vec3 n = normalize(Nn), V = normalize(eye - P);
  float side = dot(n, V) < 0. ? 1. : -1.;  // 1: seen from inside
  float px = max(length(dFdx(q.xy)), length(dFdy(q.xy)));
  vec4 w = wt[id];
  vec2 uv = gl_FragCoord.xy / (lens.xy * 2.);
  vec3 c = vec3(0);
  float al = 0.;
  if (w.x > .01) {
    float tr, t0, e = max(.00035, px * .7), h = water(q.xy, w, tr);
    vec2 g = vec2(water(q.xy + vec2(e, 0), w, t0), water(q.xy + vec2(0, e), w, t0)) - h;
    g = g / e;
    // a thin sheet in heavy rain
    float s1 = texture(N, vec2(q.x * 3.1, q.y * .55 - w.y * .16)).r - .5, s2 = texture(N, vec2(q.x * 7.7 + .3, q.y * 1.3 - w.y * .23)).g - .5;
    vec2 sheet = vec2(s1 + s2, s2 * .6) * .10 * smoothstep(.55, 1., w.x) + vec2(0., tr * .05);
    float fade = smoothstep(.0080, .0022, px), body = smoothstep(.00005, .0005, h) * fade;
    // each drop is a lens: it shows the country upside down
    float gl = length(g);
    g *= min(1., 2.2 / max(gl, 1e-3));
    vec2 off = (vec2(g.x * side, -g.y) * .052 * body + sheet * .10 * fade) * vec2(lens.y / lens.x, 1.);
    vec3 b = min(textureLod(A, clamp(uv - off, vec2(.002), vec2(.998)), 0.).rgb, vec3(7));
    // dark towards the rim, a bright point where the sky comes in from above
    float rim = smoothstep(.9, 2.6, gl);
    b *= 1. - body * (.42 * rim);
    vec3 sky = FL * uLight.y * 1.0;
    b += body * sky * (.16 * smoothstep(.2, 1.4, g.y) + .04);
    al = clamp(max(body, (length(sheet) * 6. + tr * .75) * fade), 0., 1.);
    c = b * al;
  }
  // a trace of the lit room in the glass, dust near the frame
  vec3 r = reflect(-V, n * -side);
  float fre = .045 + .955 * pow(1. - abs(dot(n, V)), 5.);
  vec3 refl = side > 0. ? (fluence(P + r * .7) * .5 + fluence(P + r * 2.2) * .5) * .030 * fre * 2.2 : FL * uLight.y * .55 * fre;
  float dust = smoothstep(.12, .0, q.z) * (.35 + .65 * texture(N, q.xy * 2.3).r) * .055 + .012 * smoothstep(.5, .75, texture(N, q.xy * vec2(1.1, .35)).g);
  vec3 dl = fluence(P + n * side * .1) * .05;
  al = min(1., al + dust);
  o = vec4(c + refl + dl * dust, al);
}
