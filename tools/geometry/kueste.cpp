// Scene "kueste": three concrete towers on a winter coast.
#include "kueste_wear.hpp"
#define HAS_GROUND
void scene() {
  R r{24121224};
  for (int i = 0; i < 9; i++) r();
  // ---- towers
  vector<HO> a1{{33.6f, 36.4f, 2, 5.1f},
                {40, 41.8f, 2 + 3 * SH.rise + 1.05f, 2 + 3 * SH.rise + 2.25f},
                {48, 68, RY - .2f, RY + 15}};
  tower(T1, a1, 771133, 0, 0);
  tower(T2, {{48, 68, RY - .2f, RY + 15}}, 552211, 1.2f, 58);
  tower(T3, {{48, 68, RY - .2f, RY + 15}}, 990017, 1.2f, 58);
  for (int k = 0; k < 2; k++) {
    const TW& T = k ? T3 : T2;
    lb(T, 3, 30, 47, 48, RY - .2f, RY + 15, CONC, dk);
    lb(T, 3, 30, 68, 69, RY - .2f, RY + 15, CONC, dk);
    lb(T, 3, 30, 48, 68, RY + 15, RY + 16, CONC, dk);
    lb(T, -1, 30, 48, 68, RY - 1.4f, RY - .17f, CONC, dk);
    lb(T, 30, 31, 48, 68, RY - .2f, RY + 15, CONC, dk);
    lb(T, 12, 13, 54, 62, RY + 13.4f, RY + 13.7f, GLOW, V(0), OR * V(9));
    lamp(T.at(11, 58, RY + 11.5f), OR, k ? 260 : 150);
  }
  // the second tower stands on a wider foot on its landward side
  lb(T2, 118, 128, -1.5f, 70, -6, 96, CONC, co * V(1.45f));
  lb(T2, 117, 128.6f, -2, 70.5f, 95.4f, 96.4f, CONC, co);
  inside1(r);
  // a buttress on the seaward right edge, as wide as a house
  lb(T1, 112, 121.6f, -1.3f, 4, -6, 78, CONC, co * V(1.45f));
  lb(T1, 113.5f, 122.6f, -2.1f, 2, 50, 76, CONC, co * V(1.2f));
  lb(T1, 42, 106, -.9f, .5f, 57.4f, 58.2f, CONC, co);
  lb(T1, 48, 105, -.75f, .5f, 50, 54.6f, CONC, V(.10f, .115f, .12f));
  lb(T1, 78, 106, -1.2f, .5f, 51.4f, 53.2f, METAL, dk);
  lb(T1, 107, 112, -1.9f, .5f, 48, 57, METAL, V(.05f));
  lb(T1, 44, 45.4f, -1.0f, .5f, 30, 58, CONC, co * V(1.1f));
  for (int k = 0; k < 5; k++)
    cap(T1.at(46 + k * 13.f, -.9f, 18 + k * 6), T1.at(46 + k * 13.f, -.9f, 57), .16f, METAL, me);
  // ---- steel on the towers
  stations(r);
  // ---- bridges and rails
  {
    V d = norm(path[2] - path[1]);
    bridge(path[1] + d * V(9), path[2] - d * V(9));
    d = norm(path[3] - path[2]);
    bridge(path[2] + d * V(9), path[3] - d * V(9), 13);
    rails();
    // long spans hang on stays from the towers; between the second and third three lattice piers stand in the sea
    for (int k = 0; k < 2; k++) {
      V A = path[1 + k], B = path[2 + k], D = B - A;
      const TW &Ta = k ? T2 : T1, &Tb = k ? T3 : T2;
      float hi = k ? 230 : 168;
      for (int e = 0; e < 2; e++)
        for (int j = 1; j <= (k ? 5 : 3); j++) {
          float u = (k ? .055f : .095f) * j + .06f;
          V p = e ? B - D * V(u) : A + D * V(u);
          const TW& T = e ? Tb : Ta;
          V w = T.at(-.3f, e ? 14 + j * 5 : 62 - j * 2, min(T.H - 8, hi + (e && !k ? 70 : 0) - j * 9));
          for (float q : {-1.f, 1.f}) {
            V sd = norm(V(D.z, 0, -D.x));
            cap(w, p + sd * V(q * 4.3f) + V(0, 8, 0), k ? .16f : .09f, METAL, SD);
          }
        }
    }
    {
      V D = path[3] - path[2];
      for (float u : {.33f, .5f, .67f}) {
        V p = path[2] + D * V(u);
        V x = norm(D), z(x.z, 0, -x.x);
        TH = 2.2f;
        mast4(V(p.x, -9, p.z), V(p.x, RY - 1.4f, p.z), x, z, 7, 3.6f, 11, .26f, .12f);
        TH = 1;
        cyl(V(p.x, -12, p.z), V(p.x, 1.5f, p.z), 10, CONC, dk);
      }
    }
  }
  // ---- the machine house on the beach
  {
    float g = 1.7f;
    TW H{V(1.5f, 0, 101), V(cosf(.16f), 0, sinf(.16f)), V(-sinf(.16f), 0, cosf(.16f)), -.16f, 19, 18, 21};
    wall(H, 0, 0, 18, -1, 21, {}, r, 0, 2, .62f);
    wall(H, 1, 0, 19, -1, 21, {{13.4f, 15.2f, g, g + 2.6f}}, r, 0, 2, .62f);
    wall(H, 2, 0, 18, -1, 21, {}, r, 0, 2, .62f);
    wall(H, 3, 0, 19, -1, 21, {}, r, 0, 2, .62f);
    lb(H, -.6f, 19.6f, -.6f, 18.6f, 20.6f, 21.2f, CONC, dk);
    lb(H, -1, 20, -1, 19, 12.6f, 13.5f, CONC, co * V(.8f));
    lb(H, -.7f, 19.7f, -.7f, 18.7f, 5.2f, 5.6f, CONC, dk);
    for (float q : {-.4f, 18.4f}) lrail(H.at(-.4f, q, 21.2f), H.at(19.4f, q, 21.2f));
    for (float q : {-.4f, 19.4f}) lrail(H.at(q, -.4f, 21.2f), H.at(q, 18.4f, 21.2f));
    for (int i = 0; i < 9; i++) {
      float a = 1 + r() * 14, b = 1 + r() * 13;
      lb(H, a, a + 1 + r() * 3, b, b + 1 + r() * 3, 21, 22 + r() * 2, METAL, me);
    }
    for (float a : {3.f, 9.f}) {
      lb(H, a - .6f, a + .6f, -1.7f, -1.2f, 7.4f, 7.7f, GLOW, V(0), V(1, .42f, .13f) * V(26));
      lamp(H.at(a, -3.4f, 6.6f), V(1, .215f, .032f), a < 5 ? 64 : 40);
      cap(H.at(a, -1.5f, 7.7f), H.at(a, 0, 8.2f), .06f, METAL, me);
    }
    lb(H, 13.4f, 15.2f, 1.2f, 1.5f, g, g + 2.6f, WIN, V(0), OR * V(4));
    lb(H, 13.2f, 15.4f, -.9f, .2f, g + 2.6f, g + 3, METAL, ru);
    lamp(H.at(14.3f, -1.6f, g + 2.2f), OR, 40);
    for (int i = 0; i < 5; i++)
      lb(H, 16.6f + i * .3f, 16.8f + i * .3f, -.7f, 0, g + 1, g + 9, METAL, i & 1 ? ru : me);
    // a low annex towards the tower with a lit gate
    TW Q{V(20.4f, 0, 111.6f), H.u, H.w, H.yaw, 9, 8, 6};
    lb(Q, 0, 3.2f, 0, 8, -1, 7, CONC, co);
    lb(Q, 5.2f, 9, 0, 8, -1, 7, CONC, co * V(.9f));
    lb(Q, 3.2f, 5.2f, 0, 8, 5.6f, 7, CONC, co);
    lb(Q, 3.2f, 5.2f, 6, 6.2f, g, 5.6f, WIN, V(0), OR * V(7));
    lb(Q, -.4f, 9.4f, -.4f, 8.4f, 7, 7.5f, CONC, dk);
    lamp(Q.at(4.2f, -1.4f, 3.6f), V(1, .215f, .032f), 50);
    lb(Q, 3.9f, 4.5f, -.5f, -.2f, 5.8f, 6, GLOW, V(0), OR * V(18));
    // crawler left beside the wall
    TW C{V(-4.9f, 0, 89.5f), H.w, H.u * V(-1), 0, 7, 3, 3};
    C.yaw = atan2f(-C.u.z, C.u.x);
    float y = ground(-6.4f, 92.5f) + .03f;
    lb(C, 0, 6.4f, 0, .7f, y, y + 1.1f, METAL, V(.04f));
    lb(C, 0, 6.4f, 2.5f, 3.2f, y, y + 1.1f, METAL, V(.04f));
    for (int i = 0; i < 6; i++)
      for (float b : {-.05f, 3.0f})
        cyl(C.at(.6f + i * 1.05f, b, y + .45f), C.at(.6f + i * 1.05f, b + .25f, y + .45f), .42f, METAL, me);
    lb(C, .2f, 6.2f, .5f, 2.7f, y + .8f, y + 1.7f, METAL, ru);
    lb(C, .6f, 2.7f, .6f, 2.6f, y + 1.7f, y + 3.3f, METAL, V(.14f, .10f, .05f));
    lb(C, .55f, .62f, .8f, 2.4f, y + 2.3f, y + 3.1f, WIN, V(0), OR * V(.8f));
    lb(C, 3.2f, 6, .7f, 2.5f, y + 1.7f, y + 2.5f, METAL, me);
    cap(C.at(3, 2.3f, y + 2), C.at(3, 2.3f, y + 4), .07f, METAL, me);
    for (float b : {.9f, 2.3f}) {
      cap(C.at(-.05f, b, y + 1.3f), C.at(.02f, b, y + 1.3f), .14f, GLOW, V(0), V(1, .7f, .4f) * V(20));
    }
    lamp(C.at(-1.2f, 1.6f, y + 1.3f), V(1, .62f, .3f), 20, 2);
    for (int i = 0; i < 16; i++) {
      float a = -9 + r() * 30, b = -6 + r() * 4.5f, w = .3f + r() * .7f;
      V p = H.at(a, b, 0);
      float gy = ground(p.x, p.z);
      if (a > 11 && a < 17 || p.x > 17 || p.x < -2.4f) continue;
      if (r() < .4f)
        barrel(V(p.x, gy - .1f, p.z), .36f, 1.0f, r() < .5f ? ru : V(.09f, .13f, .14f));
      else
        ob(V(p.x, gy + w * .5f, p.z), V(w, w * .6f, w * .8f), r() * 3, 0, r() < .5f ? METAL : CONC,
           r() < .4f ? ru : me);
    }
  }
  // ---- lamp masts, landing stage, the causeway to the second tower
  auto mast = [&](float x, float z, float base, float h, float k, V c, float e) {
    V p(x, base, z);
    float w = h / 12;
    cyl(p - V(0, 3, 0), p + V(0, .45f, 0), .55f + .2f * w, CONC, dk);
    cap(p, p + V(0, h, 0), .07f + .05f * w, METAL, me);
    V q = p + V(-.35f * w, h, -.45f * w);
    cap(p + V(0, h - .3f, 0), q + V(0, .25f * w, 0), .05f * w + .02f, METAL, me);
    cyl(q + V(0, .16f * w, 0), q + V(0, .34f * w, 0), .52f * w, METAL, dk);
    cap(q - V(0, .05f * w, 0), q + V(0, .05f * w, 0), .26f * w, GLOW, V(0), c * V(e));
    lamp(q - V(0, .9f, .5f), c, k);
    for (float a : {0.f, 2.1f, 4.2f})
      if (h > 7)
        rod(p + V(0, h * .8f, 0), p + V(cosf(a) * h * .28f, -1, sinf(a) * h * .28f), .012f * w + .008f);
    bx3(p + V(.1f, 1.1f, -.14f), p + V(.4f, 1.7f, .14f), METAL, ru);
  };
  mast(-31, 171, .3f, 12, 150, V(1, .36f, .12f), 40);
  mast(-5, 149, 1.6f, 7, 70, V(1, .30f, .10f), 26);
  mast(-146, 318, .4f, 13, 230, V(1, .17f, .06f), 44);
  mast(-91, 322, .6f, 10, 130, V(1, .17f, .06f), 34);
  mast(-478, 738, .4f, 18, 520, V(1, .16f, .05f), 60);
  mast(-60, 268, .6f, 9, 90, V(1, .2f, .07f), 28);
  mast(26, 84, 2.2f, 6.5f, 34, V(1, .42f, .15f), 16);
  for (int i = 0; i < 22; i++) {
    float u = i / 22.f, v = (i + 1) / 22.f;
    V A(-6, 1.1f, 124), B(-88, 1.1f, 322), a = A + (B - A) * V(u), c = A + (B - A) * V(v);
    beam(a - V(0, .6f, 0), c + V(0, -.6f, 0) + (c - a) * V(.02f), 2.2f, .7f, CONC, co * V(1.0f + .3f * r()));
    if (i & 1) cyl(a - V(0, 9, 0), a - V(0, .8f, 0), 1.0f, CONC, dk);
  }
  for (int i = 0; i < 34; i++) {
    float t = r() * PI * 2;
    const TW& T = i < 20 ? T2 : T3;
    float a = -9 + r() * (T.A + 14), b = -12 - r() * 7;
    V p = T.at(a, b, -1);
    if (r() < .4f) p = T.at(-9 - r() * 8, r() * T.B, -1);
    float w = 1.2f + r() * 2.2f;
    ob(p, V(w, 1.6f + r() * 1.6f, w * (.6f + .6f * r())), r() * 3, (r() - .5f) * .7f, CONC,
       dk * V(.6f + .6f * r()));
  }
  // old groynes: rows of posts that the low tide lays bare
  for (int g = 0; g < 3; g++) {
    float z = 26 + g * 37;
    for (int i = 0; i < 22; i++) {
      float x = shoreX(z) - 3 - i * 3.1f + r() * .5f, h = ground(x, z);
      float t = min(.35f + r() * r() * 1.1f, -.25f - h - r() * .4f);
      if (t < .1f || r() < .25f) continue;
      cap(V(x, h - 1.5f, z + r() * .9f), V(x + r() * .6f - .3f, h + t, z + r() * .9f), .07f + .08f * r(),
          CONC, V(.055f, .05f, .045f));
    }
  }
  // black stones, thinned out along the track
  for (int i = 0; i < 1500; i++) {
    float z = 2 + powf(r(), 1.6f) * 110, x = shoreX(z) - 14 * r() * r() + r() * 52;
    float q = r();
    if (polyD(TRK, x, z) < 2.4f || polyD(CRW, x, z) < 2.2f) continue;
    if (x > 0 && x < 22 && z > 97) continue;
    float g = ground(x, z);
    float s = .03f + .17f * q * q * q * q * q * q;
    if (z > 45) s *= 1.6f;
    if (fbm(V(x * .09f, 2, z * .09f), 2) < .50f) continue;
    float a = r() * 6.28f, l = s * (.6f + 1.2f * r());
    V p(x, g - s * .15f, z);
    S.push_back({1, CONC, p - V(cosf(a) * l * .5f, 0, sinf(a) * l * .5f),
                 p + V(cosf(a) * l * .5f, r() * s * .3f, sinf(a) * l * .5f), s,
                 V(.035f, .038f, .042f) * V(.7f + r()), V(0)});
  }
  grit();
}

// ===================== light volume (see bake.cpp) =====================
// the grid is fine around the machine house and the first tower and opens out towards the distance;
// must match SCENES.kueste.volume in src/scenes/kueste.js
const int NX = 104, NY = 96, NZ = 112;
struct AX {
  float c, a, u0, k;
  float P(float u) const { return c + a * sinhf(k * (u - u0)); }
  float U(float p) const { return u0 + asinhf((p - c) / a) / k; }
};
AX mk(float c, float a, float lo, float hi) {
  float l = asinhf((lo - c) / a), h = asinhf((hi - c) / a);
  return {c, a, -l / (h - l), h - l};
}
const AX GX = mk(24, 36, -545, 205), GY = mk(5, 16, -9, 770), GZ = mk(120, 38, -34, 860);
V toWorld(float x, float y, float z) {
  return V(GX.P(x / NX), GY.P(y / NY), GZ.P(z / NZ));
}
V toGrid(V p) {
  return V(GX.U(p.x) * NX, GY.U(p.y) * NY, GZ.U(p.z) * NZ);
}
const int SKY_RAYS = 110, BOUNCE_RAYS = 36;
const float SKY_DIST = 950, LAMP_SOFT = .6f;
enum { SNOW = 30, SEA = 31, SAND = 32 };  // only for the bake
float albedo(int m) {
  return m == METAL ? .10f : m == SNOW ? .72f : m == SEA ? .05f : m == SAND ? .12f : .26f;
}
// the ground takes part as coarse steps of snow, sand and water
void bakeOnly() {
  const float sx = 5, sz = 5;
  for (float z = -34; z < 862; z += sz)
    for (float x = -550; x < 206; x += sx) {
      float h = ground(x + sx / 2, z + sz / 2);
      bool sea = h < -.2f;
      if (sea) h = -.1f;
      S.push_back({0,
                   sea       ? SEA
                   : h < .4f ? SAND
                             : SNOW,
                   V(x, h - 9, z), V(x + sx, h - .15f, z + sz), 0, V(.5f), V(0)});
    }
}
