in vec2 q;
in vec3 P;
uniform vec4 y0, y1;
out vec4 o;
void main() {
  float d = q.y,
        n = texture(N, vec2(q.x * .10 + y0.x, d * .018 - T * .34)).r * .6 +
            texture(N, vec2(q.x * .24, d * .055 - T * .95)).g * .4,
        k = d / y0.w;
  float a = smoothstep(1., .35, abs(q.x)) * smoothstep(.30 + .18 * k, .62 + .10 * k, n) * mix(.9, .55, k);
  if (a < .01) discard;
  vec3 c = (fluence(P) * .10 + sunC * sun(P) * .03 + .004) * vec3(.80, .92, 1.);
  o = vec4(c * a, a * .8);
}
