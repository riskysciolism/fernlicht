layout(location = 0) in vec4 v;
uniform mat4 M;
uniform vec2 wind, vp;
uniform float px;
out float al, w0;
out vec2 q;
out vec3 P;
void main() {
  bool sn = uW.z > uW.y;
  vec3 box = sn ? vec3(34, 26, 34) : vec3(40, 34, 40);
  vec3 vel = sn ? vec3(wind.x * .45, -1.7 - 1.2 * fract(v.x * 17.), wind.y * .45)
                : vec3(wind.x, -17. - 5. * fract(v.x * 13.), wind.y);
  vec3 r = vec3(v.x, v.y, v.z) * box + vel * T;
  if (sn) r += vec3(sin(T * .9 + v.x * 60.), 0, cos(T * .7 + v.z * 50.)) * .6;
  P = mod(r - eye, box) - box * .5 + eye;
  float dist = length(P - eye);
  float f = dec(textureLod(L2, uvw(P), 0.).a);
  al = smoothstep(3., 10., f) * smoothstep(17., 10., dist) * smoothstep(.6, 1.8, dist) * step(P.y, ${SCENE.sky.rain.toFixed(1)});
  int k = gl_VertexID;
  q = vec2(k == 0 || k == 2 || k == 3 ? -1. : 1., k < 2 || k == 4 ? 0. : 1.);
  if (k == 3) q = vec2(-1, 1);
  if (k == 4) q = vec2(1, 0);
  if (k == 5) q = vec2(1, 1);
  if (al < .004) {
    gl_Position = vec4(2, 2, 2, 1);
    return;
  }
  if (sn) {
    vec4 c = M * vec4(P, 1);
    float s = clamp(px * (.03 + .04 * fract(v.z * 7.)) / c.w, 1.4, 8.);
    c.xy += (q * vec2(1, 2) - vec2(0, 1)) * s / vp * c.w;
    q.y = q.y * 2. - 1.;
    w0 = c.w;
    gl_Position = c;
  } else {
    vec4 a = M * vec4(P, 1), b = M * vec4(P + normalize(vel) * (.75 + .7 * fract(v.z * 5.)), 1);
    if (a.w < .2 || b.w < .2) {
      gl_Position = vec4(2, 2, 2, 1);
      return;
    }
    vec2 d = (b.xy / b.w - a.xy / a.w) * vp;
    d /= max(length(d), 1e-4);
    vec4 c = q.y < .5 ? a : b;
    float wd = clamp(px * .011 / c.w, .95, 2.6);
    c.xy += vec2(-d.y, d.x) * q.x * wd * 1.5 / vp * c.w;
    w0 = c.w;
    gl_Position = c;
  }
}
