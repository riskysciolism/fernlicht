float sunIn(vec3 p) {
  if (sunC.r < .001) return 0.;
  float j = fract(52.9829 * fract(dot(gl_FragCoord.xy, vec2(.06711, .00584))) + fr * .618), s = 0.;
  for (int i = 0; i < 3; i++) {
    float t = (float(i) + j) / 3.;
    s += sun(p + vec3((fract(t * 7.3 + j) - .5) * 9., (t - .5) * 24., -2.5 * t));
  }
  return s / 3.;
}
in vec3 P, q;
uniform vec4 F0, F1;
uniform float dz, flow, rim;
out vec4 o;
// rounded heads with dark creases between them, carried down more slowly than the sheet
float rd(float x) {
  return sqrt(x * x + .0022);
}
float bil(vec2 p) {
  p += (textureLod(N, p / 120., 3.).rg - .5) * 7.;
  float a = rd(textureLod(N, p / 50., 2.4).r - .5), b = rd(textureLod(N, p / 22. + .3, 1.9).g - .5),
        c = rd(textureLod(N, p / 9. + .6, 1.3).b - .5);
  return min(a * 2.6, .8) + b * 1.3 + c * .55;
}
float bmask(float u, float D) {
  float k = textureLod(N, vec2(u * .011 + .2, T * .006), 2.).r * .7 +
            textureLod(N, vec2(u * .03, D * .008 - T * .05), 1.).g * .3;
  return smoothstep(22., 66., D + (k - .5) * 70.);
}
float H(float u, float a, float br, float s) {
  float n1 = texture(N, vec2(u * .013 + s, a * .035)).r,
        n2 = texture(N, vec2(u * .052 + s * 2., a * .075 + n1 * .05)).g,
        n3 = texture(N, vec2(u * .036 + s, a * .36 + n1 * .35)).b,
        n4 = texture(N, vec2(u * .21, a * .13 + s)).r;
  return n1 * .38 + n2 * .30 + n3 * mix(.04, .60, br) + n4 * mix(.28, .10, br);
}
void main() {
  if (abs(P.x) < 2.5 && P.z > -9.4 && P.y < -.55 && P.y > -5.) discard;
  if (rim < .5) {
    float r = length(P.xz - vec2(0, -15));
    if (P.y < 0. && P.y > -15.2 && r < 8.0 || P.y < 3.7 && P.y > -4. && r < 5.9 ||
        P.y < .1 && P.y > -5. && r < 7.5)
      discard;
  }
  float u = q.x, a = q.y - T, D = q.z;
  float s = dz * 3.7 + F0.x * .1, br = smoothstep(14., 72., D);
  float v = H(u, a, br, s), vx = H(u + .35, a, br, s), va = H(u, a + .05, br, s);
  float e = F0.y - abs(u) + (texture(N, vec2(a * .11, s + sign(u) * .3)).r - .6) * min(2. + 4. * br, F0.y);
  float th = mix(.70, .22, flow);
  float fl = .10 + .62 * flow * flow * step(35., F0.y);
  float d = (fl + (1. - fl) * smoothstep(th, th + .24, v)) * smoothstep(0., min(1.0, F0.y * .6), e) *
            smoothstep(0., .03, flow);
  d *= mix(.97, .60, br) * F1.w;
  float shd =
      clamp(.62 + (v - vx) * mix(3.4, 3.4, br) + (va - v) * mix(.6, 5., br) + (v - .5) * 1.5, .10, 1.6);
  if (F0.y > 30.) {
    float bm = bmask(u, D);
    if (bm > .01) {
      vec2 p = vec2(u + dz * 2., (D - T * 15.) * .48);
      float h0 = bil(p), hu = bil(p - vec2(0, .7)), hr = bil(p + vec2(.9, 0));
      float s2 =
          (.74 + (h0 - hu) * 1.8 + (h0 - hr) * .9 + (h0 - .5) * .45) * mix(.66, 1., smoothstep(.14, .55, h0));
      shd = mix(shd, clamp(s2 * (.72 + .42 * shd), .14, 1.5), bm * .80);
      d = mix(d, max(d, .55 + .42 * smoothstep(.12, .5, h0)), bm * .8 * smoothstep(0., .4, flow));
    }
  }
  vec3 f = fluence(P + vec3(0, 0, -3.));
  {
    vec3 vd = normalize(P - eye);
    float fw = pow(max(0., dot(vd, sunD)), 3.);
    f += sunC * sunIn(P + vec3(0, 0, -.6)) * (.50 + .35 * max(0., -sunD.z) + 1.0 * fw);
  }
  vec3 c = f * .066 * (F0.y > 30. ? mix(1.75, .52, smoothstep(-6., 36., P.x)) : 1.) *
           mix(vec3(.62, .86, 1.02), vec3(1.34, 1.10, 1.20), clamp(shd, 0., 1.)) * shd;
  c += f * .02 * smoothstep(.62, .80, v);
  c *= mix(vec3(1), vec3(1.0, 1.07, .86),
           .7 * smoothstep(.52, .72, textureLod(N, vec2(u * .018 + .7, D * .006 - T * .02), 1.).r));
  float nr = smoothstep(.2, 2.5, length(P - eye));
  o = vec4(c * d * nr, d * nr);
}
