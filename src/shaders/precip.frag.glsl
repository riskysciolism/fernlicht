flat in vec3 lit;
flat in vec4 form;
flat in vec2 dir;
in vec2 q;
in float w0;
uniform vec4 lens;
uniform vec2 kind;
uniform sampler2D Z, A;  // depth; the picture without rain
out vec4 o;
void main() {
  float z = texelFetch(Z, ivec2(gl_FragCoord.xy), 0).r, gap = NEAR * FAR / (FAR - z * (FAR - NEAR)) - w0;
  if (gap < 0.) discard;
  float W = form.y, y = max(0., abs(q.y) - form.z), s = q.x / W;
  if (kind.x > .5) {
    // a flake: round when it is far or out of focus, ragged when it is big and sharp
    float r = length(vec2(q.x, y)) / W;
    if (W > 2.5) {
      float t = atan(q.y, q.x) + form.w * 40.;
      r *= 1. + (.16 * sin(t * 3.) + .12 * sin(t * 5. + form.w * 9.)) * smoothstep(2.5, 6., W);
    }
    float a = form.x * smoothstep(1., W > 6. ? .35 : .0, r) * min(1., gap * 4.);
    o = vec4(lit * a, a * .82);
    return;
  }
  // a drop is a small lens: it shows what lies behind it, bent and from further up, and the sky along its rims
  float a = form.x * smoothstep(1., .35, abs(s)) * smoothstep(form.z + W, form.z * .35, abs(q.y)) * min(1., gap * 4.);
  vec2 bend = vec2(-dir.y, dir.x) * s * (7. + W * 1.6) + vec2(0, 11. + 9. * form.w);
  vec3 back = min(textureLod(A, (gl_FragCoord.xy + bend) / (lens.xy * 2.), 0.).rgb, vec3(6));
  vec3 c = back * (.62 - .22 * s * s) + lit * (.75 + .9 * s * s);
  o = vec4(c * a, a);
}
