#version 300 es
precision highp float;
in vec2 q;
in float k;
out vec4 o;
void main() {
  if (q.x > 5.) {
    // a boot: sole and heel
    vec2 f = vec2(q.x - 10., q.y);
    float s = max(smoothstep(1., .55, length((f - vec2(0, .28)) / vec2(.80, .72))), smoothstep(1., .5, length((f + vec2(0, .62)) / vec2(.62, .36))));
    o = vec4(vec2(.03, .72) * s * k, 0, 0);
    return;
  }
  float a = abs(q.x), body = smoothstep(.52, .46, a), half1 = smoothstep(.02, .06, a),
        cleat = smoothstep(.10, .30, abs(fract(q.y / .32) - .5)) * half1 * body,
        rim = smoothstep(.13, .02, abs(a - .57)) * (.55 + .45 * sin(q.y * 5.3 + sin(q.y * 1.7) * 2.));
  // red: churned to slush, green: pressed snow
  o = vec4(vec2(.022 * body + .012 * cleat, .085 * body + .20 * cleat + .07 * rim) * k, 0, 0);
}
