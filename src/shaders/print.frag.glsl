#version 300 es
precision highp float;
in vec2 q;
in float k;
out vec4 o;
void main() {
  float a = abs(q.x), body = smoothstep(.52, .46, a), half1 = smoothstep(.02, .06, a),
        cleat = smoothstep(.10, .30, abs(fract(q.y / .32) - .5)) * half1 * body,
        rim = smoothstep(.13, .02, abs(a - .57)) * (.55 + .45 * sin(q.y * 5.3 + sin(q.y * 1.7) * 2.));
  // red: churned to slush, green: pressed snow
  o = vec4(vec2(.022 * body + .012 * cleat, .085 * body + .20 * cleat + .07 * rim) * k, 0, 0);
}
