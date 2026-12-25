// Rain and snow as things in space. Three nested boxes round the eye, each about three times the size of the one before:
// real drops close by, small groups further out. What is thinner than a pixel gets fainter instead of wider.
layout(location = 0) in vec4 v;
uniform mat4 M;
uniform vec4 cas;   // edge of the box, where it fades in and out, how much one streak stands for
uniform vec4 fall;  // wind now (x, z), way of the wind so far (x, z) within this box
uniform vec4 lens;  // half the screen, pixels per metre at 1 m, distance in focus
uniform vec2 kind;  // 1 snow; how much the air swallows per metre
flat out vec3 lit;
flat out vec4 form;  // strength, half width, half length, a random number
flat out vec2 dir;
out vec2 q;
out float w0;
void main() {
  bool sn = kind.x > .5;
  float h = fract(v.w * 17.3), h2 = fract(v.w * 71.9), box = cas.x, wv = length(fall.xy);
  // big drops fall faster than small ones, flakes hardly fall at all
  float vy = sn ? .7 + .9 * h : 7.5 + 4. * h;
  vec3 P = mod(v.xyz * box + vec3(fall.z, -vy * T, fall.w) - eye, box) - box * .5 + eye, vel = vec3(fall.x, -vy, fall.y);
  if (sn) {
    // eddies: neighbours swirl together, each one flutters a little by itself
    vec3 a = P * .21 + vec3(T * .33, T * .12, -T * .27);
    float k = .30 + .055 * wv;
    P += k * vec3(sin(a.y * 1.7 + a.z) + .5 * sin(a.z * 2.3 - a.y), .55 * sin(a.x * 1.3 + a.z * .9), sin(a.x * 1.5 - a.y) + .5 * cos(a.y * 2.1 + a.x));
    P += .035 * vec3(sin(T * 2.7 + v.w * 90.), 0, cos(T * 2.3 + v.w * 70.));
  }
  vec3 vd = P - eye;
  float dist = length(vd);
  vd /= dist;
  vec3 u = uvw(P);
  float open = dec(textureLod(L2, u, 0.).a);
  float al = smoothstep(3., 10., open) * smoothstep(cas.y * .55, cas.y, dist) * smoothstep(box * .5, cas.z, dist) *
             step(P.y, ${SCENE.sky.rain.toFixed(1)}) * exp(-kind.y * dist);
  // the way during one exposure
  vec3 way = vel * (sn ? .0042 : .017 * (.6 + .4 * cas.w));
  vec4 a = M * vec4(P, 1), b = M * vec4(P + way, 1);
  gl_Position = vec4(2, 2, 2, 1);
  ${SCENE.room ? 'if (indoor(P) > .5) return;' : ''}
  if (al < .004 || a.w < .25 || b.w < .25) return;
  vec2 A2 = a.xy / a.w * lens.xy, d = b.xy / b.w * lens.xy - A2;
  float l = length(d), size = (sn ? .0058 + .0076 * h2 * h2 : .0021 + .0021 * h2 * h2) * cas.w * lens.z / a.w,
        blur = lens.z * (sn ? .0065 : .0045) * abs(1. / a.w - 1. / lens.w), W = max(1.15, sqrt(size * size + blur * blur));
  if (W > 90.) return;
  dir = l > .01 ? d / l : vec2(0, 1);
  // thin or blurred: the same light on more pixels
  al *= sn ? min(.86, 1.35 * size / W) : min(.56, 1.35 * size / W);
  form = vec4(al, W * .5 + .5, l * .5, h2);
  int k = gl_VertexID;
  vec2 c = vec2(k == 0 || k == 2 || k == 3 ? -1. : 1., k == 0 || k == 1 || k == 4 ? -1. : 1.);
  q = c * vec2(form.y, form.z + form.y);
  vec2 s = A2 + d * .5 + vec2(-dir.y, dir.x) * q.x + dir * q.y;
  w0 = a.w;
  gl_Position = vec4(s / lens.xy, 0, 1);
  // light: the sky, lamps and sun mostly from behind, headlamps, torches
  vec3 fd = textureLod(L3, u, 0.).rgb * 2. - 1., lc = lampCol(dec(textureLod(L1, u, 0.).rgb), P);
  float ph = max(0., dot(normalize(fd + 1e-4), vd));
  ph = .35 + 2.2 * ph * ph * ph * ph;
  vec3 sky = FL * open * SKYF * uLight.y;
  float mu = max(0., dot(vd, sunD)), sv = sunC.r > .001 ? sun(P) : 0.;
  vec3 near = hPos.w > 0. ? beam(P, normalize(hPos.xyz - P)) : vec3(0);
  if (torches > 0) near += torchLight(P, normalize(tPos[0].xyz - P));
  else if (weldAt.w > 0.) near += torchLight(P, normalize(weldAt.xyz - P));
  lit = sn ? sky * .145 + lc * ph * .22 + near * .16 + sunC * sv * (.07 + .25 * pow(mu, 6.))
           : sky * .085 + lc * ph * .26 + near * .12 + sunC * sv * (.02 + .5 * pow(mu, 10.));
}
