layout(location = 0) in vec4 v;   // place, number of the pane
layout(location = 1) in vec4 t;   // metres across and down, distance to the frame, whether it leans
layout(location = 2) in vec3 n0;
uniform mat4 M;
out vec3 P, Nn;
out vec3 q;
out float w0;
flat out int id;
void main() {
  P = v.xyz;
  Nn = n0;
  q = t.xyz;
  id = int(v.w + .5);
  gl_Position = M * vec4(P, 1);
  w0 = gl_Position.w;
}
