uniform highp sampler2D HM;
uniform vec4 hmR;
uniform vec2 hmS;
uniform float tide, flow;
float hm(vec2 p) {
  vec2 u = clamp((p - hmR.xy) / hmR.zw, vec2(0), hmS - 1.001);
  ivec2 i = ivec2(u);
  vec2 f = u - vec2(i);
  float h = mix(mix(texelFetch(HM, i, 0).r, texelFetch(HM, i + ivec2(1, 0), 0).r, f.x),
                mix(texelFetch(HM, i + ivec2(0, 1), 0).r, texelFetch(HM, i + ivec2(1, 1), 0).r, f.x), f.y);
  return h - max(0., hmR.x - p.x) * .04;
}
// returns height, foam, share of the crest. Crests travel towards shallower water and slow down there, so they turn parallel to the beach by themselves
vec3 wav(vec2 p, float h) {
  float d = tide - h, D = max(d, .02);
  float tau = 13.5 * sqrt(D);
  vec4 n = textureLod(N, p * vec2(.0016, .0034) + .31, 1.);
  float ph = .72 * (T + tau) + (n.r - .5) * 9. + (n.g - .5) * 4.;
  float grp = .35 + 1.1 * textureLod(N, vec2(p.y * .0021 + T * .0031, p.x * .0009 - T * .0042), 1.).b;
  float A = .98 * flow * grp * (1. + .9 * exp(-D * .55)), br = smoothstep(.30, .62, A / (D + .12)),
        a = min(A, .46 * D + .02);
  ph += .75 * br * sin(ph);
  float c = .5 + .5 * cos(ph), k = mix(1.5, 3.6, smoothstep(3., .8, D)), s = pow(c, k);
  float q = fract(ph * .15915494), trail = exp(-q * mix(12., 5.5, br));
  float ch = textureLod(N, p * .0135 + n.rg * .2 - vec2(T * .012, 0), 1.).g;
  float foam = br * max(smoothstep(.55, .92, s), trail * (.25 + .95 * ch));
  float l0 = .72 * (T + 1.) + (n.r - .5) * 9.;
  float sw = (.05 + .20 * flow * grp * (.5 + .5 * cos(l0 - 1.2))) * smoothstep(1.6, .0, D);
  float s2 =
      sin(p.x * .21 + p.y * .13 + T * 1.15 + n.b * 7.) * .5 + sin(p.x * -.09 + p.y * .24 - T * .93) * .5;
  return vec3(a * (s - .22) + sw + s2 * .07 * flow * smoothstep(.3, 4., D), foam, s * br);
}
