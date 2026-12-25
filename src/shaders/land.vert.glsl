layout(location = 0) in vec4 v;  // place, how open it lies
layout(location = 1) in vec4 n0;
uniform mat4 M;
out vec3 P, Nn;
out float ao;
void main() {
  P = v.xyz;
  Nn = n0.xyz;
  ao = v.w;
  gl_Position = M * vec4(P, 1);
}
