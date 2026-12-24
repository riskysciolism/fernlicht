in vec3 P, Nn;
flat in float tone;
in float up;
uniform vec3 sCol;
uniform vec4 sPos;
out vec4 o;
void main() {
  vec3 u = uvw(P + vec3(0, .6, 0));
  vec4 A = texture(L1, u);
  vec3 fc = FL * mix(dec(texture(L2, u).a) * SKYF, OPENF, step(1., max(abs(u.x - .5), abs(u.z - .5)) * 2.)) *
            uLight.y;
  vec3 al = mix(vec3(.010, .014, .013), vec3(.030, .040, .030), up * (.4 + .6 * tone));
  float sn = step(.86, tone + uW.z * .5) * smoothstep(.35, .9, up);
  al = mix(al, vec3(.55, .60, .66), sn * .8);
  vec3 E = fc * .42 + lampCol(dec(A.rgb), P) * .5 + sunC * sun(P + vec3(0, .3, 0)) * max(.12, dot(Nn, sunD));
  o = vec4(al * E * .318, 0);
}
