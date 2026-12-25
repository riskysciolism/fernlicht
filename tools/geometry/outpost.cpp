// Scene "outpost": a cabin on the edge of a cliff from which a radio telescope is run.
#include "outpost_living.hpp"
#define HAS_MESHES
#define HAS_ROOM
#define PRIM_STEP 1000
int DISH_AZ = -1, DISH_EL = -1;
// ---- outside: parts too large for the 32 m a part may measure are built at half size and placed with a factor of two
void frustum(Part& P, V c, vector<V> a, float ha, vector<V> b, float hb, int m, V col, float bev = .05f) {
  vector<V> q;
  for (V p : a) q.push_back(c + V(p.x, ha, p.z));
  for (V p : b) q.push_back(c + V(p.x, hb, p.z));
  hull(P, q, m, col, bev);
}
vector<V> ngon(int n, float r, float a0 = 0, float sx = 1, float sz = 1) {
  vector<V> q;
  for (int i = 0; i < n; i++) q.push_back(V(cosf(a0 + i * 6.2831853f / n) * r * sx, 0, sinf(a0 + i * 6.2831853f / n) * r * sz));
  return q;
}
// the bunker on the needle: eight sides, deep openings, a shallow basin on the roof with its hub
void bunker() {
  Part P;
  V con(.235f, .245f, .235f), dkc(.13f, .14f, .14f);
  const float A = .3927f;
  auto o = [&](float r) { return ngon(8, r, A, 1.f, .86f); };
  frustum(P, V(0), o(11.6f), -1.5f, o(11.3f), .35f, CONC, dkc, .08f);
  // walls: a solid pier at every corner, recessed fields between, a heavy band on top
  auto q = o(10.2f);
  for (int i = 0; i < 8; i++) {
    V a = q[i], b = q[(i + 1) % 8], d = norm(b - a), n = norm(V(a.x + b.x, 0, a.z + b.z));
    float l = len(b - a);
    n = norm(cross(d, V(0, 1, 0)));
    if (dot(n, a) < 0) n = n * V(-1);
    auto blk = [&](float u0, float u1, float y0, float y1, float e0, float e1, int m, V c, float bev = .05f) {
      vector<V> k;
      for (float u : {u0, u1})
        for (float y : {y0, y1})
          for (float e : {e0, e1}) k.push_back(a + d * V(u) + n * V(e) + V(0, y, 0));
      hull(P, k, m, c, bev);
    };
    blk(-.35f, 1.5f, .3f, 8.2f, -1.6f, .15f, CONC, con);
    blk(l - 1.5f, l + .35f, .3f, 8.2f, -1.6f, .15f, CONC, con * V(.94f));
    blk(0, l, .3f, 8, -2.6f, -1.5f, CONC, con * V(.55f));
    if (i != 5) blk(1.4f, l - 1.4f, .3f, i % 2 ? 2.9f : 1.5f, -1.6f, -.15f, CONC, con * V(.86f));
    for (int k = 1; k < 3; k++) blk(l * k / 3 - .22f, l * k / 3 + .22f, .3f, 6.2f, -1.55f, -.35f, CONC, con * V(.8f));
    blk(1.3f, l - 1.3f, 6.1f, 6.5f, -1.5f, -.05f, CONC, dkc);
    blk(-.45f, l + .45f, 6.6f, 9.0f, -1.7f, .45f, CONC, con * V(1.04f), .08f);
    blk(-.2f, l + .2f, 8.98f, 9.25f, -.9f, .3f, CONC, con * V(1.12f));
    if (i == 5 || i == 6) blk(l * .5f - .55f, l * .5f + .55f, .35f, 3.0f, -1.49f, -1.42f, GLOW, V(1.f, .36f, .06f) * V(i == 5 ? 7.f : 2.2f), 0);
    if (i == 5) {
      blk(l * .5f - 1.0f, l * .5f + 1.0f, 3.1f, 3.35f, -1.5f, .5f, METAL, V(.08f));
      blk(l * .3f, l * .7f, -.2f, .5f, 0, 3.4f, CONC, dkc);
      for (int s = 0; s < 6; s++) blk(l * .36f, l * .64f, -.3f - s * .32f, .3f - s * .32f, 3.3f + s * .5f, 3.9f + s * .5f, CONC, dkc);
    }
  }
  frustum(P, V(0), o(9.9f), 8.1f, o(9.9f), 8.55f, CONC, con * V(.5f), .05f);
  lathe(P, V(0, 8.5f, 0), V(0, 1, 0), {{6.4f, 0}, {6.4f, .5f}, {6.1f, .6f}, {5.8f, .5f}, {5.8f, .1f}}, 40, CONC, con);
  frustum(P, V(0), ngon(8, 2.3f, A), 8.4f, ngon(8, 1.9f, A), 10.0f, CONC, con, .06f);
  frustum(P, V(.2f, 0, 0), ngon(6, 1.1f, 0), 10.0f, ngon(6, .9f, 0), 10.7f, METAL, V(.10f), .04f);
  for (int i = 0; i < 8; i++) {
    V d(cosf(i * .7854f), 0, sinf(i * .7854f));
    tube(P, {V(0, 9.1f, 0) + d * V(2.f), V(0, 8.95f, 0) + d * V(5.9f)}, .12f, 6, METAL, V(.09f));
  }
  tube(P, {V(-6, 9, -3), V(-6, 15.5f, -3)}, .07f, 6, METAL, V(.12f));
  tube(P, {V(-6.6f, 14, -3), V(-5.4f, 14, -3)}, .04f, 5, METAL, V(.12f));
  tube(P, {V(5, 9, 4), V(5, 13, 4)}, .05f, 6, METAL, V(.12f));
  lathe(P, V(-6, 15.5f, -3), V(0, 1, 0), {{0, 0}, {.16f, 0}, {.16f, .3f}, {0, .4f}}, 8, GLOW, V(1, .05f, .03f) * V(9));
  // debris of the building time at its foot: blocks, a rail
  R r{5501};
  for (int i = 0; i < 16; i++) {
    float a = 3.6f + 1.9f * r(), d = 10.8f + 1.6f * r(), s = .3f + .6f * r();
    V c(cosf(a) * d, .2f, sinf(a) * d * .88f);
    hull(P, {c + V(-s, -s, -s * .6f), c + V(s, -s, -s * .7f), c + V(-s, -s, s * .7f), c + V(s * .9f, -s, s * .6f), c + V(-s * .9f, s * .4f, -s * .5f), c + V(s, s * .3f, s * .6f), c + V(-s * .7f, s * .5f, s * .5f)}, CONC, dkc * V(.8f + .5f * r()), .03f);
  }
  PARTS.push_back(P);
  INST.push_back({(int)PARTS.size() - 1, V(cosf(.25f), 0, -sinf(.25f)), V(0, 1, 0), V(sinf(.25f), 0, cosf(.25f)), V(49.5f, -27.6f, 87)});
}
// lattice between two points: four posts with diagonals
void truss(Part& P, V a, V b, V x, V z, float w0, float w1, int n, float r, int m, V col) {
  auto c = [&](int k, float t) {
    float w = w0 + (w1 - w0) * t;
    return a + (b - a) * V(t) + x * V((k == 0 || k == 3 ? -1 : 1) * w) + z * V((k < 2 ? -1 : 1) * w);
  };
  for (int k = 0; k < 4; k++) {
    tube(P, {c(k, 0), c(k, 1)}, r, 6, m, col);
    for (int i = 0; i < n; i++) {
      float t = i / (float)n, u = (i + 1) / (float)n;
      tube(P, {c(k, t), c((k + 1) & 3, u)}, r * .5f, 4, m, col);
      tube(P, {c(k, u), c((k + 1) & 3, u)}, r * .55f, 4, m, col);
    }
  }
}
// the radio telescope, half size: foot, a head that turns, a bowl that tips
void dish() {
  V wh(.50f, .53f, .52f), st(.16f, .18f, .185f), con(.21f, .22f, .21f);
  {
    Part P;
    lathe(P, V(0), V(0, 1, 0), {{3.9f, -2.f}, {3.6f, 0}, {2.6f, 1.0f}, {2.35f, 3.2f}, {2.9f, 3.9f}, {5.0f, 4.35f}, {5.0f, 4.65f}, {0, 4.65f}}, 28, CONC, con);
    // gallery with a rail
    for (int i = 0; i < 36; i++) {
      float a = i * .1745329f, b = (i + 1) * .1745329f;
      V p(cosf(a) * 4.9f, 4.65f, sinf(a) * 4.9f), q(cosf(b) * 4.9f, 4.65f, sinf(b) * 4.9f);
      tube(P, {p, p + V(0, .55f, 0)}, .022f, 4, METAL, st);
      for (float h : {.28f, .55f}) tube(P, {p + V(0, h, 0), q + V(0, h, 0)}, .018f, 4, METAL, st);
      if (i % 6 == 0) lathe(P, V(cosf(a) * 5.02f, 4.5f, sinf(a) * 5.02f), V(0, 1, 0), {{0, -.06f}, {.07f, -.05f}, {.07f, .05f}, {0, .06f}}, 8, GLOW, V(1.f, .52f, .2f) * V(6));
    }
    for (int i = 0; i < 12; i++) {
      float a = i * .5236f;
      V d(cosf(a), 0, sinf(a));
      hull(P, {d * V(2.4f) + V(0, 3.0f, 0) + V(-d.z, 0, d.x) * V(.1f), d * V(2.4f) + V(0, 3.0f, 0) - V(-d.z, 0, d.x) * V(.1f), d * V(4.7f) + V(0, 4.3f, 0) + V(-d.z, 0, d.x) * V(.1f), d * V(4.7f) + V(0, 4.3f, 0) - V(-d.z, 0, d.x) * V(.1f), d * V(2.4f) + V(0, 4.3f, 0)}, CONC, con * V(.8f), .02f);
    }
    // stairs, service houses, tanks, cable duct to the edge
    for (int i = 0; i < 14; i++) hull(P, {V(3.4f, .32f * i, 1.2f + .2f * i), V(4.6f, .32f * i, 1.2f + .2f * i), V(3.4f, .32f * i, 1.5f + .2f * i), V(4.6f, .32f * i, 1.5f + .2f * i), V(3.4f, .32f * i + .08f, 1.2f + .2f * i), V(4.6f, .32f * i + .08f, 1.2f + .2f * i), V(3.4f, .32f * i + .08f, 1.5f + .2f * i), V(4.6f, .32f * i + .08f, 1.5f + .2f * i)}, METAL, st, 0);
    auto hut = [&](V o, V h, bool lit) {
      block(P, o - V(h.x, 1, h.z), o + V(h.x, h.y, h.z), CONC, con * V(.9f), .03f);
      block(P, o + V(-h.x - .12f, h.y, -h.z - .12f), o + V(h.x + .12f, h.y + .14f, h.z + .12f), METAL, st, .02f);
      if (lit)
        for (float x : {-.5f, .1f, .6f}) block(P, o + V(x * h.x, h.y * .45f, -h.z - .02f), o + V((x + .3f) * h.x, h.y * .75f, -h.z + .1f), GLOW, V(1.f, .50f, .18f) * V(4), 0);
    };
    hut(V(-7.5f, 0, -2.5f), V(1.9f, 1.5f, 1.2f), true);
    hut(V(-10.6f, 0, .8f), V(1.0f, 1.2f, 1.6f), false);
    hut(V(6.8f, 0, -4.2f), V(1.3f, 1.3f, .9f), true);
    for (int i = 0; i < 3; i++) lathe(P, V(8.8f + i * 1.3f, 0, -2.0f + i * .3f), V(0, 1, 0), {{.5f, -.5f}, {.5f, 1.5f}, {.35f, 1.7f}, {0, 1.75f}}, 16, METAL, V(.24f, .26f, .25f));
    tube(P, {V(-7.5f, 1.5f, -3), V(-7.5f, 5.4f, -3)}, .03f, 5, METAL, st);
    PARTS.push_back(P);
  }
  {
    // head: turntable, two arms, machine room, counterweight housing
    Part P;
    lathe(P, V(0), V(0, 1, 0), {{3.4f, 0}, {3.4f, .35f}, {2.8f, .5f}, {2.7f, 1.0f}, {0, 1.0f}}, 32, METAL, st);
    for (float s : {-1.f, 1.f}) {
      hull(P, {V(s * 1.7f, .9f, -1.7f), V(s * 2.5f, .9f, -1.7f), V(s * 1.7f, .9f, 1.7f), V(s * 2.5f, .9f, 1.7f), V(s * 1.8f, 4.3f, -.55f), V(s * 2.4f, 4.3f, -.55f), V(s * 1.8f, 4.3f, .55f), V(s * 2.4f, 4.3f, .55f)}, METAL, wh * V(.62f), .05f);
      lathe(P, V(s * 1.72f, 4.1f, 0), V(s, 0, 0), {{0, 0}, {.62f, 0}, {.62f, .84f}, {.4f, .95f}, {0, .95f}}, 22, METAL, st);
    }
    block(P, V(-1.6f, .9f, -1.4f), V(1.6f, 2.3f, 1.4f), METAL, wh * V(.5f), .05f);
    block(P, V(-.9f, 1.3f, -1.43f), V(-.2f, 1.9f, -1.38f), GLOW, V(1.f, .5f, .18f) * V(3), 0);
    DISH_AZ = PARTS.size();
    PARTS.push_back(P);
  }
  {
    // bowl, opening towards +z, turning about the x axis through the origin
    Part P;
    const float RR = 9.2f, F0 = 6.4f, B0 = 1.5f;
    auto y = [&](float r) { return B0 + r * r / (4 * F0); };
    const int SG = 48, RG = 7;
    R r{31337};
    for (int i = 0; i < SG; i++)
      for (int j = 0; j < RG; j++) {
        float a0 = i * 6.2831853f / SG, a1 = (i + 1) * 6.2831853f / SG, r0 = .7f + (RR - .7f) * j / RG, r1 = .7f + (RR - .7f) * (j + 1) / RG;
        V k = wh * V(.90f + .16f * r());
        auto pt = [&](float a, float q, float off) { return V(cosf(a) * q, sinf(a) * q, y(q) - off); };
        auto nn = [&](float a, float q) { return norm(V(-cosf(a) * q / (2 * F0), -sinf(a) * q / (2 * F0), 1)); };
        for (float off : {0.f, .16f}) {
          V c = off > 0 ? st * V(1.5f) : k;
          auto mv = [&](float a, float q) { V n = nn(a, q); return MV{pt(a, q, off), off > 0 ? n * V(-1) : n, .02f}; };
          MV A = mv(a0, r0), Bv = mv(a1, r0), C = mv(a1, r1), D2 = mv(a0, r1);
          P.push_back({A, Bv, C, METAL == 1 ? 12 : 12, c});
          P.push_back({A, C, D2, 12, c});
        }
      }
    // rim, ribs and rings of the back frame
    for (int i = 0; i < SG; i++) {
      float a0 = i * 6.2831853f / SG, a1 = (i + 1) * 6.2831853f / SG;
      V a(cosf(a0) * RR, sinf(a0) * RR, y(RR) - .08f), b(cosf(a1) * RR, sinf(a1) * RR, y(RR) - .08f);
      tube(P, {a, b}, .13f, 6, 12, wh);
      if (i % 2 == 0) {
        vector<V> up, lo;
        for (int j = 0; j <= 5; j++) {
          float q = 1.6f + (RR - 1.6f) * j / 5;
          V d(cosf(a0), sinf(a0), 0);
          up.push_back(d * V(q) + V(0, 0, y(q) - .2f));
          lo.push_back(d * V(q * .97f) + V(0, 0, y(q) - .35f - 1.5f * (1 - j / 5.f)));
        }
        for (int j = 0; j < 5; j++) {
          tube(P, {lo[j], lo[j + 1]}, .045f, 4, METAL, st * V(1.4f));
          tube(P, {lo[j], up[j + 1]}, .03f, 4, METAL, st * V(1.4f));
          tube(P, {lo[j], up[j]}, .03f, 4, METAL, st * V(1.4f));
        }
      }
      for (int j : {1, 3}) {
        float q = 1.6f + (RR - 1.6f) * j / 5, zz = y(q) - .35f - 1.5f * (1 - j / 5.f);
        tube(P, {V(cosf(a0) * q * .97f, sinf(a0) * q * .97f, zz), V(cosf(a1) * q * .97f, sinf(a1) * q * .97f, zz)}, .04f, 4, METAL, st * V(1.4f));
      }
    }
    lathe(P, V(0, 0, -.9f), V(0, 0, 1), {{0, 0}, {1.4f, 0}, {1.75f, .5f}, {1.75f, 1.7f}, {1.2f, 2.3f}, {.7f, 2.45f}}, 24, METAL, st * V(1.2f));
    block(P, V(-1.75f, -.5f, -.5f), V(1.75f, .5f, .5f), METAL, st, .05f);
    // feed: horn in the middle, tripod with the sub reflector
    lathe(P, V(0, 0, B0), V(0, 0, 1), {{.75f, 0}, {.75f, .3f}, {.42f, .8f}, {.34f, 2.0f}, {.42f, 2.1f}, {.30f, 2.1f}, {.2f, 1.6f}, {0, 1.6f}}, 20, 12, wh);
    V top(0, 0, B0 + F0 - .3f);
    for (int i = 0; i < 4; i++) {
      float a = .7854f + i * 1.5708f, q = RR * .60f;
      V b(cosf(a) * q, sinf(a) * q, y(q)), t = top + V(cosf(a) * .7f, sinf(a) * .7f, 0);
      V s(-sinf(a) * .13f, cosf(a) * .13f, 0);
      tube(P, {b + s, t + s * V(.6f)}, .05f, 5, 12, wh);
      tube(P, {b - s, t - s * V(.6f)}, .05f, 5, 12, wh);
      for (int j = 0; j < 9; j++) {
        V u = b + (t - b) * V(j / 9.f), v = b + (t - b) * V((j + 1) / 9.f);
        tube(P, {u + s * V(j & 1 ? 1 : -1), v - s * V(j & 1 ? 1 : -1)}, .025f, 4, 12, wh);
      }
    }
    lathe(P, top, V(0, 0, 1), {{0, -.10f}, {.6f, -.02f}, {1.05f, .16f}, {1.05f, .30f}, {.7f, .8f}, {.5f, 1.3f}, {0, 1.35f}}, 26, 12, wh);
    lathe(P, top + V(0, 0, 1.35f), V(0, 0, 1), {{0, 0}, {.07f, 0}, {.07f, .12f}, {0, .16f}}, 8, GLOW, V(1, .05f, .03f) * V(9));
    DISH_EL = PARTS.size();
    PARTS.push_back(P);
  }
  // foot stands still
  INST.push_back({DISH_AZ - 1, V(2, 0, 0), V(0, 2, 0), V(0, 0, 2), V(-117, -6.2f, 56)});
}
// the tower on the ridge, half size: a wide disc of windows on a bundled shaft, a bridge into the hill, masts, a red light
void farTower() {
  Part P;
  V con(.17f, .20f, .20f), st(.085f, .10f, .105f), roof(.20f, .235f, .24f);
  R r{919};
  const int N = 28;
  auto ring = [&](float r0, float y0, float r1, float y1, int m, V c, float vary) {
    for (int i = 0; i < N; i++) {
      float a = i * 6.2831853f / N, b = (i + 1) * 6.2831853f / N;
      V A(cosf(a) * r0, y0, sinf(a) * r0), B2(cosf(b) * r0, y0, sinf(b) * r0), C(cosf(b) * r1, y1, sinf(b) * r1), D2(cosf(a) * r1, y1, sinf(a) * r1);
      V n = cross(C - A, B2 - A);
      n = norm(n);
      V mid = (A + C) * V(.5f) - V(0, (y0 + y1) / 2, 0);
      if (dot(n, mid) < 0 && fabsf(y1 - y0) > .05f) n = n * V(-1);
      V k = c * V(1 - vary + 2 * vary * r());
      P.push_back({{A, n, 0}, {B2, n, 0}, {C, n, .4f}, m, k});
      P.push_back({{A, n, .4f}, {C, n, 0}, {D2, n, 0}, m, k});
    }
  };
  const float Y = 21;
  ring(2.6f, Y - 3.4f, 5.2f, Y - 1.6f, METAL, con, .1f);
  ring(5.2f, Y - 1.6f, 7.6f, Y - .6f, METAL, con * V(.8f), .1f);
  ring(7.6f, Y - .6f, 10.6f, Y + .4f, METAL, con, .12f);
  ring(10.6f, Y + .4f, 11.0f, Y + 1.3f, METAL, con * V(1.1f), .08f);
  ring(11.0f, Y + 1.3f, 11.3f, Y + 1.45f, METAL, st, .1f);
  // lit windows leaning outwards, mullions between
  for (int i = 0; i < N * 2; i++) {
    float a = i * 3.14159265f / N, b = (i + 1) * 3.14159265f / N;
    V A(cosf(a) * 10.7f, Y + 1.45f, sinf(a) * 10.7f), B2(cosf(b) * 10.7f, Y + 1.45f, sinf(b) * 10.7f), C(cosf(b) * 11.0f, Y + 2.75f, sinf(b) * 11.0f), D2(cosf(a) * 11.0f, Y + 2.75f, sinf(a) * 11.0f), n = norm(V(cosf(a), -.2f, sinf(a)));
    V k = V(1.f, .56f, .24f) * V(r() < .16f ? .5f : 2.0f + 2.6f * r());
    P.push_back({{A, n, .1f}, {B2, n, .1f}, {C, n, .1f}, GLOW, k});
    P.push_back({{A, n, .1f}, {C, n, .1f}, {D2, n, .1f}, GLOW, k * V(.8f)});
    tube(P, {A * V(1.006f, 1, 1.006f), D2 * V(1.006f, 1, 1.006f)}, .05f, 4, METAL, st);
  }
  ring(11.3f, Y + 2.75f, 11.45f, Y + 3.05f, METAL, st, .1f);
  ring(11.45f, Y + 3.05f, 8.4f, Y + 4.7f, METAL, roof, .12f);
  ring(8.4f, Y + 4.7f, 4.2f, Y + 5.9f, METAL, roof, .12f);
  ring(4.2f, Y + 5.9f, .1f, Y + 6.3f, METAL, roof, .1f);
  for (int i = 0; i < 9; i++) {
    float a = r() * 6.28f, q = 2 + 5 * r(), h = .5f + .5f * r();
    V c(cosf(a) * q, Y + 5.2f, sinf(a) * q);
    block(P, c - V(.8f + r() * .6f, .6f, .6f), c + V(.7f, h, .6f + .4f * r()), METAL, st * V(1.4f), .04f);
  }
  float mh[] = {7, 5, 4.2f, 6.2f, 3.2f, 4.8f, 3.6f};
  for (int i = 0; i < 7; i++) {
    float a = i * 2.1f, q = i ? 1.2f + i * .55f : 0;
    V b(cosf(a) * q, Y + 5.4f, sinf(a) * q);
    tube(P, {b, b + V(0, mh[i] * .55f, 0)}, .07f, 5, METAL, st);
    tube(P, {b + V(0, mh[i] * .5f, 0), b + V(0, mh[i], 0)}, .03f, 4, METAL, st);
    for (int k = 0; k < 3; k++) tube(P, {b + V(-.4f, mh[i] * (.4f + .12f * k), 0), b + V(.4f, mh[i] * (.4f + .12f * k), 0)}, .02f, 4, METAL, st);
  }
  lathe(P, V(.9f, Y + 7.6f, .4f), V(0, 1, 0), {{0, 0}, {.34f, 0}, {.34f, .6f}, {0, .8f}}, 10, GLOW, V(1, .05f, .03f) * V(14));
  lathe(P, V(-1.8f, Y + 6.0f, .3f), V(0, 1, 0), {{.35f, 0}, {.5f, .8f}, {.2f, 1.5f}, {0, 1.6f}}, 10, METAL, V(.26f, .03f, .02f));
  // lower deck where the bridge arrives
  for (int i = 0; i < 6; i++) block(P, V(-4.6f + i * 1.1f, Y - 3.0f, -4.4f), V(-3.7f + i * 1.1f, Y - 1.9f, -4.2f), GLOW, V(1.f, .55f, .22f) * V(2.4f), 0);
  frustum(P, V(0), ngon(8, 5.0f, .39f), Y - 3.3f, ngon(8, 5.6f, .39f), Y - 1.6f, METAL, con * V(.85f), .05f);
  // shaft: core with lift windows, four legs that spread below the disc, bracing
  block(P, V(-1.9f, -8, -1.9f), V(1.9f, Y - 3, 1.9f), CONC, con * V(.9f), .08f);
  for (int k = 0; k < 4; k++) {
    float sx = k & 1 ? 1 : -1, sz = k & 2 ? 1 : -1;
    bool first = true;
    V p(0);
    for (auto q : {V(sx * 2.7f, -8, sz * 2.7f), V(sx * 2.5f, Y - 9, sz * 2.5f), V(sx * 4.4f, Y - 3.2f, sz * 4.4f)}) {
      if (!first) {
        V d = norm(q - p), s = norm(cross(d, V(0, 0, 1))), t = cross(s, d);
        vector<V> h;
        for (V e : {p, q})
          for (float i : {-.38f, .38f})
            for (float j : {-.38f, .38f}) h.push_back(e + s * V(i) + t * V(j));
        hull(P, h, METAL, st * V(1.3f), .03f);
      }
      p = q;
      first = false;
    }
  }
  for (int i = 0; i < 9; i++) {
    float y0 = -6 + i * 2.1f, y1 = y0 + 2.1f;
    if (y1 > Y - 8.5f) break;
    for (float s : {-1.f, 1.f}) {
      tube(P, {V(-2.6f, y0, s * 2.6f), V(2.6f, y1, s * 2.6f)}, .09f, 5, METAL, st);
      tube(P, {V(s * 2.6f, y0, -2.6f), V(s * 2.6f, y1, 2.6f)}, .09f, 5, METAL, st);
      tube(P, {V(-2.6f, y1, s * 2.6f), V(2.6f, y1, s * 2.6f)}, .10f, 5, METAL, st);
    }
  }
  for (float y : {4.f, 10.f, 14.5f}) block(P, V(-.4f, y, -1.95f), V(.4f, y + 1.1f, -1.88f), GLOW, V(1.f, .5f, .18f) * V(3), 0);
  // bridge to the hill
  for (float s : {-1.f, 1.f}) {
    for (float h : {0.f, .7f}) tube(P, {V(-5, Y - 3.2f + h, s * .9f - 1), V(-26, Y - 5.0f + h, s * .9f - 1)}, h > 0 ? .05f : .14f, 5, METAL, st);
    for (int i = 0; i < 16; i++) {
      float t = i / 15.f;
      V p(-5 - 21 * t, Y - 3.2f - 1.8f * t, s * .9f - 1);
      tube(P, {p, p + V(0, .7f, 0)}, .04f, 4, METAL, st);
      if (s > 0) tube(P, {p, p - V(0, 0, 1.8f)}, .08f, 4, METAL, st);
    }
  }
  PARTS.push_back(P);
  V x(cosf(.5f), 0, -sinf(.5f)), z(sinf(.5f), 0, cosf(.5f));
  INST.push_back({(int)PARTS.size() - 1, x * V(1.9f), V(0, 1.9f, 0), z * V(1.9f), V(-273, 13, 435)});
}
// struts and hull of the cabin as seen from outside
void cabinOutside() {
  auto s = [&](V a, V b, float w) { bar(a, b, V(0, 0, 1), w, w, GEAR, V(.05f, .056f, .058f), .015f); };
  for (float x : {-2.3f, -.6f, 1.1f, 2.9f}) {
    s(V(x, -.2f, 1.7f), V(x, -3.6f, -2.4f), .09f);
    s(V(x, -.22f, 1.75f), V(x, -.22f, ZB), .11f);
    s(V(x, -.2f, -1.4f), V(x, -2.8f, -2.8f), .08f);
  }
  Fm f = fm(V(0), 0);
  fb(f, V(WL - .2f, 2.8f, ZB - .2f), V(2.3f, 2.92f, .5f), GEAR, V(.045f, .05f, .052f), .03f);
  hull(RM, {V(WL - .15f, 2.30f, 1.95f), V(2.05f, 2.30f, 1.8f), V(WL - .15f, 2.92f, .45f), V(2.05f, 2.92f, .45f), V(WL - .15f, 2.24f, 1.95f), V(2.05f, 2.24f, 1.8f), V(WL - .15f, 2.74f, .1f), V(2.05f, 2.74f, .1f)}, GEAR, V(.045f, .05f, .052f), .02f);
  for (int i = 0; i < 5; i++) fb(f, V(-2.2f + i * .95f, 2.92f, -4.6f + (i % 3) * 1.1f), V(-1.6f + i * .95f, 3.25f + .2f * (i & 1), -3.7f + (i % 3) * 1.1f), GEAR, V(.06f, .065f, .066f), .03f);
  tube(RM, {V(-2.2f, 2.9f, -1.2f), V(-2.2f, 6.2f, -1.2f)}, .025f, 6, GEAR, V(.1f));
  tube(RM, {V(-1.8f, 2.9f, -1.0f), V(-1.8f, 5.0f, -1.0f)}, .015f, 6, GEAR, V(.1f));
}
void scene() {
  shell();
  deskRun();
  living();
  cabinOutside();
  // the light of the monitors on desk and frames; no emitter of their own, they go out with all others
  lamp(V(-1.02f, 1.12f, 1.22f), V(.24f, .74f, .56f), .060f, 0);
  lamp(V(-.74f, 1.12f, 1.48f), V(.12f, .80f, .42f), .050f, 0);
  lamp(V(-.34f, 1.20f, 1.44f), V(.08f, .85f, .60f), .060f, 0);
  lamp(V(-.42f, 1.02f, 1.22f), V(1.f, .50f, .12f), .045f, 0);
  lamp(V(1.42f, 1.72f, 1.18f), V(.45f, .75f, .95f), .035f, 0);
  // one small lamp under the lid over the right end of the desk
  bx3(V(1.50f, 2.10f, .90f), V(1.68f, 2.112f, .96f), GLOW, V(0), WARM * V(3.0f));
  lamp(V(1.59f, 2.0f, .92f), WLT, .10f);
  PARTS.push_back(RM);
  INST.push_back({(int)PARTS.size() - 1, V(1, 0, 0), V(0, 1, 0), V(0, 0, 1), V(0)});
  bunker();
  dish();
  farTower();
  // glowing colours are stored as a sixteenth
  for (auto& Q : PARTS)
    for (auto& t : Q)
      if (t.m == GLOW) t.col = t.col * V(1 / 16.f);
  printf("P1 n %.4f %.4f %.4f d %.4f\nP2 n %.4f %.4f %.4f d %.4f\n", P1.n.x, P1.n.y, P1.n.z, dot(P1.n, P1.p), P2.n.x, P2.n.y, P2.n.z, dot(P2.n, P2.p));
}
// ===================== light volume (see bake.cpp) =====================
// only the cabin; everything outside takes the open sky. Must match SCENES.outpost.volume in src/scenes/outpost.js
const int NX = 64, NY = 36, NZ = 88;
const V VLO(-4.4f, -1.2f, -8.7f), VSZ(9.0f, 5.04f, 12.32f);
V toWorld(float x, float y, float z) {
  return VLO + V(x / NX, y / NY, z / NZ) * VSZ;
}
V toGrid(V p) {
  return (p - VLO) / VSZ * V(NX, NY, NZ);
}
const int SKY_RAYS = 260, BOUNCE_RAYS = 72;
const float SKY_DIST = 60, LAMP_SOFT = .02f;
float albedo(int m) {
  return m == METAL ? .10f : .24f;
}
void bakeOnly() {
}
