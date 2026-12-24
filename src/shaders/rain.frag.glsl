in float al, w0;
in vec2 q;
in vec3 P;
uniform float pt;
uniform vec2 vp;
uniform sampler2D Z;
out vec4 o;
void main() {
  float z = texelFetch(Z, ivec2(gl_FragCoord.xy), 0).r;
  if (w0 > NEAR * FAR / (FAR - z * (FAR - NEAR))) discard;
  float a = al * (pt > .5 ? smoothstep(1., .2, dot(q, q))
                          : (1. - q.x * q.x) * smoothstep(0., .35, q.y) * smoothstep(1., .8, q.y) * .62);
  vec3 l = fluence(P) + sunC * sun(P) * .6;
  o = vec4((l * (pt > .5 ? .085 : .075) + .03) * a, a * (pt > .5 ? .8 : .30));
}
