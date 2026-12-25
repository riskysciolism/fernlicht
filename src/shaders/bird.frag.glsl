in float w0, near;
uniform sampler2D Z;
out vec4 o;
void main() {
  float z = texelFetch(Z, ivec2(gl_FragCoord.xy), 0).r;
  if (NEAR * FAR / (FAR - z * (FAR - NEAR)) < w0) discard;
  float a = .82 * near;
  o = vec4(FL * uLight.y * .10 * a, a);
}
