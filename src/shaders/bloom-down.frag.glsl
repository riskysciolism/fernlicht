void main() {
  vec3 c = vec3(0);
  for (int i = 0; i < 4; i++) c += min(texture(A, uv + px * (vec2(i & 1, i >> 1) * 2. - 1.)).rgb, vec3(30));
  c *= .25;
  o = vec4(k > 0. ? max(c - k, 0.) : c, 1);
}
