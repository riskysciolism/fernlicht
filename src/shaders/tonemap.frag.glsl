uniform float T, sh;
void main() {
  vec2 r = uv - .5;
  vec3 c = texture(A, uv).rgb, nb = texture(A, uv + vec2(px.x, 0)).rgb + texture(A, uv - vec2(px.x, 0)).rgb +
                                    texture(A, uv + vec2(0, px.y)).rgb + texture(A, uv - vec2(0, px.y)).rgb;
  c = sh < 0. ? mix(c, (c * 4. + nb) * .125, -sh)
              : max(c * .5, min(c * 1.6 + .02, c + (c * 4. - nb) * sh * .25));
  c += texture(B, uv).rgb;
  c *= k * (1. - 1.0 * dot(r, r));
  c = c * (2.51 * c + .03) / (c * (2.43 * c + .59) + .14);
  c = pow(clamp(c, 0., 1.), vec3(1. / 2.2));
  c *= 1. - .46 * (1. - c) * (1. - c);
  float g = fract(sin(dot(floor(gl_FragCoord.xy) + fract(T) * 61., vec2(12.9898, 78.233))) * 43758.5);
  o = vec4(c + (g - .5) * .015, 1);
}
