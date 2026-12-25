#version 300 es
#define LITE ${LITE ? 1 : 0}
#define FAR ${SCENE.far.toFixed(1)}
#define NEAR ${SCENE.near.toFixed(2)}
#define SKYF ${SCENE.sky.k.toFixed(3)}
#define OPENF ${SCENE.sky.open.toFixed(2)}
#define CRUST ${SCENE.crust.toFixed(2)}
#define BANKS ${SCENE.clouds?.banks ? 1 : 0}
#define RIM ${(SCENE.sky.rim ?? 0).toFixed(2)}
precision highp float;
// phones read textures at half precision unless told otherwise; depth then rounds to 1 and the sky divides by zero
precision highp sampler2D;
precision highp sampler3D;
uniform sampler3D L1, L2, L3;
uniform sampler2D N;
uniform vec4 uLight;  // lamps, floods, emergency, deep glow
uniform float T, fr;
uniform vec3 eye;
vec3 dec(vec3 v) {
  return (exp2(v * 13.) - 1.) / 64.;
}
float dec(float v) {
  return (exp2(v * 13.) - 1.) / 64.;
}
vec3 uvw(vec3 p){${mapToVolume}} vec3 lampCol(vec3 c, vec3 p) {
  float l = dot(c, vec3(.3, .6, .1));
  float s = .55 + .45 * sin(T * 2.6 + p.z * .05 + p.y * .03);
  return mix(c * uLight.x, l * vec3(1.5, .05, .025) * s, uLight.z);
}
precision highp sampler2DShadow;
uniform sampler2DShadow SM;
uniform mat4 Ms;
uniform vec3 sunD, sunC;
uniform vec3 FL;
uniform vec4 uW;  // sky light colour; cloud, rain, snow, low sun
const vec3 GL = vec3(1, .42, .16);
// 1 where the sun reaches p, 0 in shadow
float sun(vec3 p) {
  vec3 q = (Ms * vec4(p, 1)).xyz * .5 + .5;
  if (any(lessThan(q, vec3(0))) || any(greaterThan(q, vec3(1)))) return 1.;
  return texture(SM, vec3(q.xy, q.z - .0004));
}
// the vehicle on errands: headlamps, and a box that stands in for it when it takes away light
uniform vec4 hPos, hBox;  // place and strength of the lamps; middle on the ground, w = 1 while it is out
uniform vec3 hDir;
uniform vec2 hTurn;
vec3 beam(vec3 P, vec3 n) {
  if (hPos.w <= 0.) return vec3(0);
  vec3 q = hPos.xyz - P;
  float q2 = dot(q, q), l = sqrt(q2);
  return vec3(1, .90, .74) * hPos.w * smoothstep(.60, .985, dot(-q, hDir) / l) / (q2 + 70.) *
         max(0., dot(n, q) / l * .85 + .15);
}
// torches people carry
uniform vec4 tPos[4];
uniform vec3 tDir[4];
uniform highp int torches;
uniform vec4 weldAt;  // the welding arc: place, strength
vec3 torchLight(vec3 P, vec3 n) {
  float s = 0.;
  for (int i = 0; i < torches; i++) {
    vec3 q = tPos[i].xyz - P;
    float q2 = dot(q, q);
    if (q2 > 900.) continue;
    float l = sqrt(q2), c = dot(-q, tDir[i]) / l;
    s += tPos[i].w * (smoothstep(.90, .985, c) + .10 * smoothstep(.55, .95, c)) / (q2 + 6.) * max(0., dot(n, q) / l * .8 + .2);
  }
  vec3 w = vec3(0);
  if (weldAt.w > 0.) {
    vec3 q = weldAt.xyz - P;
    float q2 = dot(q, q);
    if (q2 < 3600.) w = vec3(.62, .80, 1.) * weldAt.w / (q2 + .25) * max(0., dot(n, q) / sqrt(q2) * .85 + .15) * smoothstep(3600., 900., q2);
  }
  return vec3(1, .93, .80) * s + w;
}
// people as upright shapes that take away light: place of the feet, height
uniform vec4 folk[8];
uniform highp int folks;
vec2 behind(vec3 P) {
  vec2 r = vec2(1);
  float dd = max(dot(sunD.xz, sunD.xz), 1e-3);
  for (int i = 0; i < folks; i++) {
    vec2 q = folk[i].xz - P.xz;
    float q2 = dot(q, q);
    if (q2 > 700.) continue;
    float t = max(0., dot(q, sunD.xz) / dd), y = (P.y + t * sunD.y - folk[i].y) / folk[i].w,
          h = length(q - sunD.xz * t), w = mix(.235, .15, smoothstep(.80, .88, y)) * folk[i].w * .56, e = .03 + t * .012;
    r.x = min(r.x, 1. - .88 * smoothstep(w + e, w - e, h) * smoothstep(1.02, .99, y) * step(.02, t));
    r.y = min(r.y, 1. - .68 * exp(-q2 * 4.5) * smoothstep(.9, .1, P.y - folk[i].y));
  }
  r.y *= 1. - .34 * (1. - r.x) * min(1., sunC.r * .04);
  return r;
}
vec3 inBox(vec3 v) {
  return vec3(v.x * hTurn.y - v.z * hTurn.x, v.y, v.x * hTurn.x + v.z * hTurn.y);
}
// x: how much sun gets past it, y: how much sky the ground beneath still sees
vec2 besides(vec3 P) {
  vec2 r = behind(P);
  if (hBox.w < .5) return r;
  vec3 p = inBox(P - hBox.xyz);
  if (dot(p.xz, p.xz) > 900.) return r;
  // two boxes: the tall cab in front, the load behind it
  vec3 iv = 1. / (inBox(sunD) + vec3(1e-4));
  float lit = 1.;
  for (int i = 0; i < 2; i++) {
    vec3 h = i == 0 ? vec3(1.42, 1.32, 1.72) : vec3(1.42, .82, 2.15),
         c = p - (i == 0 ? vec3(0, 2.80, 2.32) : vec3(0, 1.95, -1.55)), a = (-h - c) * iv, b = (h - c) * iv,
         lo = min(a, b), hi = max(a, b);
    float t0 = max(lo.x, max(lo.y, lo.z)), t1 = min(hi.x, min(hi.y, hi.z));
    lit = min(lit, 1. - .92 * smoothstep(0., .45, t1 - max(t0, 0.)));
  }
  vec2 o = max(abs(p.xz) - vec2(1.75, 3.9), 0.);
  return r * vec2(lit, 1. - .78 * exp(-dot(o, o) * 1.6) * smoothstep(1.6, .1, p.y));
}
vec3 fluence(vec3 p) {
  vec3 u = uvw(p);
  if (p.y > ${SCENE.sky.above.toFixed(1)} && (any(lessThan(u, vec3(0))) || any(greaterThan(u, vec3(1)))))
    return FL * OPENF * uLight.y;
  vec4 a = texture(L1, u);
  float f = texture(L2, u).a;
  return lampCol(dec(a.rgb), p) + FL * dec(f) * SKYF * uLight.y + GL * dec(a.a) * uLight.w;
}
${SCENE.glsl}
