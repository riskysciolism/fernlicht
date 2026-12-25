in vec3 P, Nn;
in vec2 at, q;
flat in vec2 kd;  // 0 screen, 1 paper, 2 camera, 3 dial
uniform sampler2D AT, FD;
uniform float gain;
out vec4 o;
void main() {
  vec3 n = normalize(Nn), V = normalize(eye - P);
  int k = int(kd.x + .5);
  float back = dot(n, V);
  if (k == 1 && back < 0.) n = -n;
  vec3 c = k == 2 ? texture(FD, at).rgb : texture(AT, at).rgb;
  float sv = sunC.r > .001 && dot(n, sunD) > 0. ? sun(P + n * .02) : 0.;
  if (k == 1) {
    vec3 al = c * c * (.74 + .3 * texture(N, P.xz * 1.7).r);
    o = vec4(roomLight(P, n, n, V, 10., .05, 0., al * .62, sv), 0);
    return;
  }
  if (k == 2) {
    // picture of a camera: its own exposure, a tired sensor, a green cast
    c = c * gain;
    c = c / (c + .55);
    float y = dot(c, vec3(.3, .6, .1));
    c = mix(vec3(y), c, .8) * vec3(.62, 1.10, .84);
    c = c * c * 1.9 + c * .15;
    float gr = fract(sin(dot(floor(q * vec2(170., 110.)) + floor(T * 8.), vec2(12.9898, 78.233))) * 43758.5);
    c = max(vec3(0), c + (gr - .5) * .06) * (.94 + .06 * sin(q.y * 420.));
    c *= 1.7;
  } else
    c = pow(c, vec3(2.3)) * 3.4;
  vec3 room = roomLight(P, n, n, V, 60., .10, 0., k == 3 ? c * .26 : vec3(.006, .007, .008), sv);
  if (k == 3) c *= .16;
  // screens dim from the side, glass mirrors the room
  float px = length(fwidth(q)) * 200.;
  float mesh = mix(.90 + .20 * sin(q.x * kd.y * 9000.), 1., smoothstep(.15, .6, px * kd.y));
  o = vec4(c * max(0., mix(uLight.x, uLight.x * .5, uLight.z)) * mesh * (.35 + .65 * max(0., back)) + room, 0);
}
