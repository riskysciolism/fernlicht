#version 300 es
// stamps the belts of the driving vehicle onto the map of tracks; every pass adds to what is there
layout(location = 0) in vec4 v;  // place on the map 0..1, across the belt and along the way in metres
layout(location = 1) in float w;
out vec2 q;
out float k;
void main() {
  q = v.zw;
  k = w;
  gl_Position = vec4(v.xy * 2. - 1., 0, 1);
}
