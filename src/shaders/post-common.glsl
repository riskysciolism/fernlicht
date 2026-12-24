#version 300 es
#define FAR ${SCENE.far.toFixed(1)}
#define NEAR ${SCENE.near.toFixed(2)}
#define SKYF ${SCENE.sky.k.toFixed(3)}
#define OPENF ${SCENE.sky.open.toFixed(2)}
#define CRUST ${SCENE.crust.toFixed(2)}
precision highp float;
in vec2 uv;
out vec4 o;
uniform sampler2D A, B, C;
uniform vec2 px;
uniform float k;
