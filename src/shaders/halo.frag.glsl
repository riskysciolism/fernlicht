in vec4 k;
flat in float st;
out vec4 o;
void main() {
  vec2 p = gl_PointCoord * 2. - 1.;
  if (st > .5) {
    float r = length(p), a = atan(p.y, p.x),
          ray = pow(abs(cos(a * 3. + .26)), 26.) + .55 * pow(abs(cos(a * 3. + 1.83)), 34.);
    float g = k.a * (exp(-r * r * 42.) * .80 + exp(-r * r * 230.) * 2.6 +
                     ray * exp(-r * 5.2) * .34 * smoothstep(1., .5, r) +
                     exp(-r * 3.8) * .075 * smoothstep(1., .4, r));
    if (g < .003) discard;
    o = vec4(k.rgb * g * 1.7, min(1., g * .3));
    return;
  }
  float r = dot(p, p), a = k.a * (exp(-r * 4.5) * .75 + exp(-r * 22.) * 2.2) * smoothstep(1., .6, r);
  if (k.a > 0. && a < .003) discard;
  o = vec4(k.rgb * a * 1.7, min(1., a * .35));
  if (k.a < 0.) {
    float v = -k.a * exp(-r * 2.6) * smoothstep(1., .5, r);
    o = vec4(k.rgb * v, v);
  }
}
