layout(location = 0) in vec4 v;
layout(location = 1) in vec4 A;
layout(location = 2) in vec4 B;
layout(location = 3) in vec4 C;
layout(location = 4) in vec2 D;
uniform mat4 M, Mm;
uniform float ship, car;    // car: 1 body, 2 track unit of the vehicle that drives and doors, 3 a person
uniform vec4 bone[45];     // three rows for each of 15 limbs
uniform vec3 tintA, tintB;  // suit; helmet and pack
uniform vec4 belt[36];     // places of the shoes: height, along, direction there
uniform vec3 wheel[10];    // height, along, radius
uniform vec3 roll;         // belt moved on by so many places, metres rolled, number of shoes
out vec3 P, Nn, Lp, Ln;
flat out vec4 vc;
flat out vec3 ce, ha, X, Y, Z;
flat out vec3 ex;
void main() {
  vc = C;
  ce = A.xyz;
  ha = B.xyz;
  float r = B.w;
  ex = vec3(A.w, D);
  if (D.y > 7.5 && D.y < 8.5) {
    r = -1.;
    P = v.xyz;
    Nn = A.xyz;
    Lp = vec3(A.w, B.xy);
    Ln = vec3(B.zw, C.w);
    ex = vec3(v.w, 0, 8);
    X = vec3(1, 0, 0);
    Y = vec3(0, 1, 0);
    Z = vec3(0, 0, 1);
    if (car > 2.5) {
      int tag = int(B.y - 1999.5), b = ((tag & 31) - 1) * 3;
      ex.y = P.y;
      if ((tag & 32) > 0) vc.rgb *= tintA;
      if ((tag & 64) > 0) vc.rgb *= tintB;
      vec4 p = vec4(P, 1);
      P = vec3(dot(bone[b], p), dot(bone[b + 1], p), dot(bone[b + 2], p));
      Nn = normalize(vec3(dot(bone[b].xyz, Nn), dot(bone[b + 1].xyz, Nn), dot(bone[b + 2].xyz, Nn)));
    } else if (car > .5) {
      float tag = B.y - 2000.;
      if (v.w > 12.5) {
        vc.rg = normalize(vec2(Mm[2].x, Mm[2].z));
      } else if (tag > 100.5) {
        vec3 w = wheel[int(tag + .5) - 101];
        float a = roll.y / w.z, c = cos(a), s = sin(a);
        vec2 q = P.yz - w.xy;
        P.yz = w.xy + vec2(q.x * c - q.y * s, q.x * s + q.y * c);
        Nn.yz = vec2(Nn.y * c - Nn.z * s, Nn.y * s + Nn.z * c);
      } else if (tag > .5) {
        // a shoe runs round with the belt, blended between its place and the next
        float f = mod(tag - 1. + roll.x, roll.z);
        int i = int(f), n = int(roll.z);
        vec4 q = mix(belt[i], belt[(i + 1) % n], f - float(i));
        vec2 t = normalize(q.zw), u = vec2(t.y, -t.x);
        P = vec3(P.x, q.xy + u * P.y + t * P.z);
        Nn = vec3(Nn.x, u * Nn.y + t * Nn.z);
      }
      P = (Mm * vec4(P, 1)).xyz;
      Nn = normalize(mat3(Mm) * Nn);
    }
  } else if (r < 0.) {
    float s = sin(D.x), c = cos(D.x), a = sin(D.y), b = cos(D.y);
    X = vec3(c, 0, -s);
    vec3 z = vec3(s, 0, c);
    Y = vec3(0, b, 0) + z * a;
    Z = vec3(0, -a, 0) + z * b;
    Lp = (v.xyz * 2. - 1.) * ha;
    P = ce + X * Lp.x + Y * Lp.y + Z * Lp.z;
    int k = int(v.w) & 7;
    if (v.w > 7.5 && (ex.x < 1.5 || ex.x == 4.)) {
      float mi = min(ha.x, min(ha.y, ha.z)),
            bv = min(min(.035 + .010 * max(ha.x, max(ha.y, ha.z)), .12), mi * .17) *
                 (1. - smoothstep(26., 42., length(P - eye)));
      vec3 q = vec3(bv);
      q[k >> 1] = 0.;
      Lp -= sign(v.xyz * 2. - 1.) * q;
      P = ce + X * Lp.x + Y * Lp.y + Z * Lp.z;
    }
    float g = (k & 1) == 0 ? -1. : 1.;
    Ln = k < 2 ? vec3(g, 0, 0) : k < 4 ? vec3(0, g, 0) : vec3(0, 0, g);
    Nn = X * Ln.x + Y * Ln.y + Z * Ln.z;
  } else {
    vec3 d = normalize(ha - ce), q = abs(d.y) < .9 ? vec3(0, 1, 0) : vec3(1, 0, 0),
         a = normalize(cross(d, q)), b = cross(d, a);
    if (D.x > .5) {
      float L = length(ha - ce), e = min(.09 * r, L * .3), t = v.w < 1.5 ? v.w : v.w - 2.;
      P = mix(ce, ha, t) + d * (v.w < 1.5 ? 0. : (t < .5 ? e : -e)) + (a * v.x + b * v.y) * r;
      Nn = (a * v.x + b * v.y) * step(abs(v.z), .5) + d * v.z;
    } else {
      Nn = a * v.x + b * v.y + d * v.z;
      P = mix(ce, ha, v.w) + Nn * r;
      if (ex.x > 5.5 && ex.x < 6.5 && ship < .5) {
        float l = min(length(ha - ce), 40.), ph = ce.x * 1.7 + ce.z * 2.3;
        P.xz += v.w * v.w * l *
                (vec2(sin(T * .62 + ph), cos(T * .47 + ph * 1.3)) * .020 +
                 vec2(sin(T * 1.9 + ph * 2.), 0) * .006);
      }
    }
    X = a;
    Y = d;
    Z = b;
    Ln = vec3(v.x, v.z, v.y);
    Lp = vec3(r, dot(P - ce, d), 0);
  }
  if (ship > .5) {
    P = (Mm * vec4(P, 1)).xyz;
    mat3 q3 = mat3(Mm);
    Nn = q3 * Nn;
    X = q3 * X;
    Y = q3 * Y;
    Z = q3 * Z;
  }
  gl_Position = M * vec4(P, 1);
  gl_Position.z -= max(0., -1. - r) * 3e-5;
}
