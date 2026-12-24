void main() {
  vec3 c = vec3(0);
  for (int x = -1; x < 2; x++)
    for (int y = -1; y < 2; y++)
      c += texture(A, uv + vec2(x, y) * px).rgb * float((2 - abs(x)) * (2 - abs(y)));
  o = vec4(c / 16. * k, 1);
}
