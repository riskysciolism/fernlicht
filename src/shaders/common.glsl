#version 300 es
#define LITE ${LITE ? 1 : 0}
#define FAR ${SCENE.far.toFixed(1)}
#define NEAR ${SCENE.near.toFixed(2)}
#define SKYF ${SCENE.sky.k.toFixed(3)}
#define OPENF ${SCENE.sky.open.toFixed(2)}
#define CRUST ${SCENE.crust.toFixed(2)}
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
vec3 fluence(vec3 p) {
  vec3 u = uvw(p);
  if (p.y > ${SCENE.sky.above.toFixed(1)} && (any(lessThan(u, vec3(0))) || any(greaterThan(u, vec3(1)))))
    return FL * OPENF * uLight.y;
  vec4 a = texture(L1, u);
  float f = texture(L2, u).a;
  return lampCol(dec(a.rgb), p) + FL * dec(f) * SKYF * uLight.y + GL * dec(a.a) * uLight.w;
}
${SCENE.glsl}
