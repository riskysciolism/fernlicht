// Coast, part 2: the loading stations on the towers.
#pragma once
#include "kueste_towers.hpp"
// ===================== the loading stations =====================
// Why the steel is there: heavy loads came up from the beach, were set on rail wagons and rolled across the bridges.
// lift (people, tools) -> loading stage at rail height -> crane runway above it with trolley, ropes and hook over a hatch
// -> winch house at the wall -> pressure tank and pipe bridge that drive winches and lift -> cabins, walkways, risers to look after it all.
struct FR {
  const TW& T;
  bool front;  // o: metres out from the wall, s: along the wall, y: up
  V P(float o, float s, float y) const { return front ? T.at(s, -o, y) : T.at(-o, s, y); }
  void box(float o0, float o1, float s0, float s1, float y0, float y1, int m, V c, V e = V(0)) const {
    if (front)
      lb(T, s0, s1, -o1, -o0, y0, y1, m, c, e);
    else
      lb(T, -o1, -o0, s0, s1, y0, y1, m, c, e);
  }
};
const V ST = me * V(.44f), SD = me * V(.32f);
// distant stations are the same ones, only without the smallest parts; TH thickens all members
static bool LOD = false;
static float TH = 1.45f;
inline void rod(V a, V b, float r, V c = SD) {
  cap(a, b, r * TH, METAL, c);
}
inline void bar(V a, V b, float w, V c = ST) {
  V d = b - a;
  if (fabsf(d.y) > len(d) * .999f) {
    ob((a + b) * V(.5f), V(w * TH, fabsf(d.y) * .5f, w * TH), T1.yaw, 0, METAL, c);
    return;
  }
  beam(a, b, w * TH, w * TH, METAL, c);
}
// plane truss between two chords; n bays, zigzag web with posts
void truss(V a0, V a1, V b0, V b1, int n, float ch, float web, bool posts = true) {
  bar(a0, a1, ch);
  bar(b0, b1, ch);
  for (int i = 0; i <= n; i++) {
    float u = (float)i / n, v = (float)(i + 1) / n;
    V p = a0 + (a1 - a0) * V(u), q = b0 + (b1 - b0) * V(u);
    if (posts || i == 0 || i == n) rod(p, q, web);
    if (i < n) {
      V p2 = a0 + (a1 - a0) * V(v), q2 = b0 + (b1 - b0) * V(v);
      rod(i & 1 ? p : q, i & 1 ? q2 : p2, web);
    }
  }
}
void hrail(V p, V q, float r = .036f) {
  if (LOD) {
    cap(p + V(0, 1.1f, 0), q + V(0, 1.1f, 0), .09f, METAL, SD);
    return;
  }
  float L = len(q - p);
  int n = max(1, (int)(L / 2.1f));
  for (int i = 0; i <= n; i++) {
    V s = p + (q - p) * V((float)i / n);
    cap(s, s + V(0, 1.1f, 0), r, METAL, SD);
  }
  for (float h : {.55f, 1.1f}) cap(p + V(0, h, 0), q + V(0, h, 0), r, METAL, SD);
}
// lattice mast: four legs, rungs, crossed ties; tapers from h0 to h1 half width
void mast4(V a, V b, V x, V z, float w0, float w1, float step, float leg, float tie, bool cross = true) {
  float L = len(b - a);
  int n = max(1, (int)roundf(L / step));
  auto C = [&](int i, int k) {
    float u = (float)i / n, w = w0 + (w1 - w0) * u;
    V p = a + (b - a) * V(u);
    return p + x * V(k == 0 || k == 3 ? -w : w) + z * V(k < 2 ? -w : w);
  };
  for (int k = 0; k < 4; k++) bar(C(0, k), C(n, k), leg);
  for (int i = 0; i <= n; i++)
    for (int k = 0; k < 4; k++) {
      int m = (k + 1) & 3;
      rod(C(i, k), C(i, m), tie * 1.1f);
      if (i < n) {
        rod(C(i, (i + k) & 1 ? k : m), C(i + 1, (i + k) & 1 ? m : k), tie);
        if (cross && k % 2 == 0) rod(C(i, (i + k) & 1 ? m : k), C(i + 1, (i + k) & 1 ? k : m), tie * .8f);
      }
    }
}
// walkway on brackets
void walkway(const FR& F, float o0, float o1, float s0, float s1, float y, bool brk = true) {
  F.box(o0, o1, s0, s1, y - .07f, y, METAL, ST * V(1.2f));
  bar(F.P(o1, s0, y - .16f), F.P(o1, s1, y - .16f), .07f);
  hrail(F.P(o1 - .05f, s0, y), F.P(o1 - .05f, s1, y));
  if (brk) {
    int n = max(1, (int)(fabsf(s1 - s0) / 4.5f));
    for (int i = 0; i <= n; i++) {
      float s = s0 + (s1 - s0) * i / n;
      rod(F.P(.0f, s, y - .1f - (o1) * .85f), F.P(o1 - .1f, s, y - .12f), .06f);
      rod(F.P(0, s, y - .12f), F.P(o1, s, y - .12f), .07f);
    }
  }
}
// zigzag stair inside a frame
void zigzag(const FR& F, float o, float s0, float s1, float y0, float y1) {
  int n = max(1, (int)roundf((y1 - y0) / 3.1f));
  float r = (y1 - y0) / n;
  for (int i = 0; i < n; i++) {
    float a = i & 1 ? s1 : s0, b = i & 1 ? s0 : s1, oo = o + (i & 1 ? .9f : 0), y = y0 + i * r;
    for (float q : {0.f, .75f}) {
      bar(F.P(oo + q, a, y), F.P(oo + q, b, y + r), .05f);
    }
    rod(F.P(oo, a, y + 1), F.P(oo, b, y + r + 1), .03f);
    rod(F.P(oo + .75f, a, y + 1), F.P(oo + .75f, b, y + r + 1), .03f);
    if (!LOD)
      for (int k = 1; k < 10; k++) {
        float u = k / 10.f;
        F.box(oo, oo + .75f, a + (b - a) * u - .12f, a + (b - a) * u + .12f, y + r * u - .03f, y + r * u,
              METAL, ST);
      }
    F.box(o, o + 1.75f, b - (i & 1 ? .9f : 0), b + (i & 1 ? 0 : .9f), y + r - .05f, y + r, METAL, ST);
  }
}
void sheave(V c, V ax2, float r) {
  V u = fabsf(ax2.y) > .9f ? V(1, 0, 0) : V(0, 1, 0);
  turn(c, ax2, norm(cross(cross(ax2, u), ax2)),
       {{r, -.16f, .03f}, {r - .10f, 0, 0}, {r, .16f, .03f}, {r - .28f, .12f, 0}, {r - .28f, -.12f, 0}}, true,
       0, 2 * PI, 28, 1, METAL, ST, 0);
  for (int k = 0; k < 5; k++) {
    float a = k * 1.2566f;
    V v = norm(cross(ax2, u)), w = cross(v, ax2);
    rod(c, c + (v * V(cosf(a)) + w * V(sinf(a))) * V(r - .2f), .05f);
  }
  cyl(c - ax2 * V(.4f), c + ax2 * V(.4f), .16f, METAL, ST);
}
void cabin(const FR& F, float o0, float o1, float s0, float s1, float y0, float y1, float glow) {
  F.box(o0, o1, s0, s1, y0, y1, METAL, dk * V(.75f));
  F.box(o0 - .15f, o1 + .2f, s0 - .2f, s1 + .2f, y1, y1 + .14f, METAL, SD);
  float h = y0 + (y1 - y0) * .45f;
  F.box(o1 - .04f, o1 + .05f, s0 + .25f, s1 - .25f, h, y1 - .35f, WIN, V(0), OR * V(glow * .22f));
  S.back().li = -2;
  F.box(o0 + .4f, o1 - .3f, s0 - .05f, s0 + .04f, h, y1 - .35f, WIN, V(0), OR * V(glow * .22f));
  S.back().li = -2;
  for (float s = s0 + 1.1f; s < s1 - .4f; s += 1.1f)
    F.box(o1 - .02f, o1 + .09f, s - .04f, s + .04f, h, y1 - .35f, METAL, SD);
  F.box(o0, o1 + .08f, s0 - .08f, s1 + .08f, y0 - .2f, y0, METAL, SD);
}
// risers: pipes and cables clamped to the wall, all starting and ending somewhere
void riser(const FR& F, float s, float y0, float y1, int n, R& r) {
  for (int k = 0; k < n; k++) {
    float rr = k == 1 ? .20f : k % 3 == 0 ? .06f : .10f, o = .34f + rr;
    rod(F.P(o, s + k * .42f, y0), F.P(o, s + k * .42f, y1), rr, k == 1 ? ru * V(.55f) : ST);
  }
  for (float y = y0 + 2; y < y1; y += 5.2f)
    F.box(0, .42f, s - .2f, s + (n - 1) * .42f + .25f, y, y + .12f, METAL, SD);
}
// lift: lattice shaft from the ground, cage inside, landings, machine room on top
void lift(const FR& F, float o, float s, float y0, float y1, float cage, float w, R& r) {
  V x = F.P(1, 0, 0) - F.P(0, 0, 0), z = F.P(0, 1, 0) - F.P(0, 0, 0);
  float yk = y0 + (y1 - y0) * .34f;
  mast4(F.P(o, s, y0), F.P(o, s, yk), x, z, w * .72f, w * .72f, 3.0f, .13f, .045f);
  mast4(F.P(o, s, yk), F.P(o, s, y1), x, z, w, w, 3.4f, .24f, .10f);
  F.box(o - w - .9f, o + w + .9f, s - w - .9f, s + w + 1.6f, yk - .12f, yk, METAL, ST);
  hrail(F.P(o + w + .9f, s - w - .9f, yk), F.P(o + w + .9f, s + w + 1.6f, yk));
  hrail(F.P(o - w - .9f, s - w - .9f, yk), F.P(o + w + .9f, s - w - .9f, yk));
  for (float q : {-w, w}) rod(F.P(o + w + .8f, s + q, yk - .1f), F.P(0, s + q, yk - 5.5f), .09f);
  for (float q : {-.35f, .35f})
    rod(F.P(o + q, s - w * .62f, y0), F.P(o + q, s - w * .62f, y1), .05f, V(.04f));
  for (float q : {-.2f, .2f}) rod(F.P(o + q, s, cage + 2.7f), F.P(o + q, s, y1 + 1.5f), .022f, V(.05f));
  cabin(F, o - 1.15f, o + 1.15f, s - 1.1f, s + 1.1f, cage, cage + 2.6f, 3.2f);
  F.box(o - .5f, o + .5f, s - w * .6f - .2f, s - w * .6f + .2f, y0 + (y1 - cage) * .8f,
        y0 + (y1 - cage) * .8f + 2.6f, METAL, ru * V(.5f));
  for (float y = yk + 8; y < y1 - 3; y += 9.5f) {
    rod(F.P(o - w, s - w, y), F.P(0, s - w, y), .08f);
    rod(F.P(o - w, s + w, y), F.P(0, s + w, y), .08f);
    rod(F.P(o - w, s - w, y), F.P(0, s + w, y), .05f);
  }
  cabin(F, o - w - .3f, o + w + .4f, s - w - .4f, s + w + .4f, y1, y1 + 3.0f, 1.6f);
  sheave(F.P(o, s + .2f, y1 + 3.9f), z, .8f);
  for (float q : {-1.f, 1.f}) rod(F.P(o + q * .9f, s, y1 + 3.1f), F.P(o, s, y1 + 3.9f), .07f);
  // power cable that follows the cage
  sag(F.P(o + w * .7f, s + w * .5f, cage), F.P(o + w * .7f, s + w * .8f, (y0 + y1) * .55f), 8, .035f, 8);
}
// tank on legs with its own frame, stairs and the pipes that lead down
void tank(const FR& F, float o, float s, float y0, float y1, float r1, float hl, R& r) {
  V x = F.P(1, 0, 0) - F.P(0, 0, 0), z = F.P(0, 1, 0) - F.P(0, 0, 0);
  float w = 3.3f;
  mast4(F.P(o, s, y0), F.P(o, s, y1), x, z, w, w * .86f, 4.6f, .17f, .06f);
  for (float u : {.33f, .66f, 1.f}) {
    float y = y0 + (y1 - y0) * u, e = w + .55f;
    for (int g = 0; g < 9; g++) {
      float a = -e + 2 * e * g / 9;
      F.box(o + a, o + a + 2 * e / 9 - .32f, s - e, s + e, y - .06f, y, METAL, ST * V(1.1f));
    }
    hrail(F.P(o + e, s - e, y), F.P(o + e, s + e, y));
    hrail(F.P(o - e, s - e, y), F.P(o + e, s - e, y));
    hrail(F.P(o - e, s + e, y), F.P(o + e, s + e, y));
  }
  zigzag(F, o - w - .3f, s - 2.4f, s + 2.0f, y0, y0 + (y1 - y0) * .66f);
  V a = F.P(o, s - hl, y1 + r1 + .9f), b = F.P(o, s + hl, y1 + r1 + .9f);
  const V tc(.135f, .145f, .145f);
  cap(a + (b - a) * V(.12f), b - (b - a) * V(.12f), r1, METAL, tc);
  for (float q : {-hl * .70f, -hl * .23f, hl * .23f, hl * .70f}) {
    V c = F.P(o, s + q, y1 + r1 + .9f);
    turn(c, z, V(0, 1, 0),
         {{r1 * .985f, -.05f, 0}, {r1 + .045f, -.05f, .01f}, {r1 + .045f, .05f, .01f}, {r1 * .985f, .05f, 0}},
         false, 0, 2 * PI, 40, 1, METAL, tc * V(.8f), 0);
  }
  for (float q : {-hl * .62f, 0.f, hl * .62f}) {
    V c = F.P(o, s + q, y1 + r1 + .9f);
    turn(c, z, V(0, 1, 0), {{r1 + .10f, -.12f, .02f}, {r1 + .10f, .12f, .02f}}, false, 0, 2 * PI, 40, 1,
         METAL, ST, 0);
    for (float e : {-1.f, 1.f})
      bar(F.P(o + e * r1 * .62f, s + q, y1), F.P(o + e * r1 * .72f, s + q, y1 + r1 * .45f), .14f);
  }
  rod(F.P(o, s, y1 + 2 * r1 + .9f), F.P(o, s, y1 + 2 * r1 + 2.4f), .09f);
  hrail(F.P(o - .5f, s - hl * .7f, y1 + 2 * r1 + .85f), F.P(o - .5f, s + hl * .7f, y1 + 2 * r1 + .85f));
  // smaller expansion vessel one level down, valves, the two mains
  V d = F.P(o + .4f, s + .6f, y0 + (y1 - y0) * .66f);
  cap(d + V(0, 2.1f, 0), d + V(0, 3.6f, 0), 1.75f, METAL, tc);
  cyl(d, d + V(0, .6f, 0), 1.2f, METAL, ST);
  for (int k = 0; k < 3; k++) {
    float q = s - w - .5f - k * .45f, rr = k == 0 ? .22f : .11f;
    rod(F.P(o - 1.2f, q, y1 + r1 * .4f), F.P(o - 1.2f, q, y0 + 4), rr, k == 0 ? ru * V(.5f) : ST);
  }
  rod(F.P(o - 1.2f, s - w - .5f, y1 + r1 * .4f), F.P(o - .4f, s - hl * .5f, y1 + r1 * .5f), .2f, ru * V(.5f));
}
// crane runway: two trussed girders out from the wall, held up by stays, trolley, ropes, hook block
void runway(const FR& F, float s, float hw, float y, float O, float trol, float hook, float ystay, R& r,
            bool big) {
  V z = F.P(0, 1, 0) - F.P(0, 0, 0);
  for (float q : {-hw, hw}) {
    truss(F.P(-1, s + q, y), F.P(O, s + q, y), F.P(-1, s + q, y + 3.1f), F.P(O, s + q, y + 1.9f),
          (int)(O / 2.9f), .13f, .055f);
    bar(F.P(0, s + q, y - .22f), F.P(O, s + q, y - .22f), .10f, V(.10f, .09f, .08f));
    // stays from the wall down to the runway
    for (float u : {.45f, .72f, .98f})
      rod(F.P(.4f, s + q * 1.05f, ystay + (u - .7f) * 5), F.P(O * u, s + q, y + 3.1f - 1.2f * u), .055f);
    F.box(0, .7f, s + q * 1.05f - .5f, s + q * 1.05f + .5f, ystay - 2.2f, ystay + 2.4f, METAL, ST);
    // knee from below
    bar(F.P(0, s + q, y - 9), F.P(O * .30f, s + q, y - .2f), .15f);
  }
  for (float o = 2; o <= O; o += 5.8f)
    if (fabsf(o - trol) > 2.6f || 1) {
      rod(F.P(o, s - hw, y + 2.6f), F.P(o, s + hw, y + 2.6f), .08f);
      rod(F.P(o, s - hw, y + 2.6f), F.P(min(O, o + 5.8f), s + hw, y + 2.4f), .045f);
    }
  bar(F.P(O, s - hw, y + 1.9f), F.P(O, s + hw, y + 1.9f), .13f);
  bar(F.P(O, s - hw, y), F.P(O, s + hw, y), .13f);
  walkway(F, 0, 0.01f, s, s + .01f, y, false);
  {
    V a = F.P(1, s + hw + .75f, y + .1f), b = F.P(O, s + hw + .75f, y + .1f);
    beam(a, b, .45f, .03f, METAL, ST * V(1.1f));
    V g = z * V(.42f);
    hrail(a + g, b + g);
  }
  // trolley with its drum, and the block on four falls
  float t = trol;
  F.box(t - 1.7f, t + 1.7f, s - hw - .2f, s + hw + .2f, y + .0f, y + .34f, METAL, ru * V(.6f));
  for (float e : {-1.3f, 1.3f})
    for (float q : {-hw, hw})
      cyl(F.P(t + e, s + q - .15f, y + .1f), F.P(t + e, s + q + .15f, y + .1f), .34f, METAL, ST);
  cyl(F.P(t, s - hw * .62f, y + 1.05f), F.P(t, s + hw * .62f, y + 1.05f), .62f, METAL, ST);
  for (float q : {-hw * .62f, hw * .62f})
    cyl(F.P(t, s + q - .06f, y + 1.05f), F.P(t, s + q + .06f, y + 1.05f), .85f, METAL, SD);
  for (float e : {-.35f, .35f})
    for (float q : {-.5f, .5f})
      rod(F.P(t + e, s + q, y + .6f), F.P(t + e * .6f, s + q * .8f, hook + 1.8f), .06f, V(.04f));
  F.box(t - .6f, t + .6f, s - 1.0f, s + 1.0f, hook + .4f, hook + 2.8f, METAL, V(.14f, .095f, .035f));
  cyl(F.P(t, s - .5f, hook + 1.5f), F.P(t, s + .5f, hook + 1.5f), .62f, METAL, ST);
  {
    V a = F.P(t, s, hook + .4f);
    rod(a, a - V(0, .5f, 0), .13f, ST);
    V p = a - V(0, .5f, 0);
    for (int k = 1; k <= 7; k++) {
      float g = -.4f + k * .62f;
      V q = a + (F.P(1, 0, 0) - F.P(0, 0, 0)) * V(sinf(g) * .62f) - V(0, 1.12f - cosf(g) * .62f, 0);
      rod(p, q, .13f, ST);
      p = q;
    }
  }
  // sheaves at the tip and the rope back to the winch house
  for (float q : {-1.1f, 1.1f}) {
    sheave(F.P(O - .6f, s + q, y + 2.6f), z, big ? .85f : .6f);
    rod(F.P(O - .6f, s + q, y + 3.4f), F.P(4, s + q, y + 5.2f), .03f, V(.045f));
    rod(F.P(O - .6f, s + q, y + 1.8f), F.P(t, s + q * .5f, y + 1.3f), .03f, V(.045f));
  }
  V p = F.P(O, s, y + 2);
  cap(p, p + V(0, 2.2f, 0), .06f, METAL, ST);
  cap(p + V(0, 2.3f, 0), p + V(0, 2.45f, 0), .2f, GLOW, V(0), RD * V(34));
}
void winchhouse(const FR& F, float s0, float s1, float o1, float y, R& r) {
  cabin(F, .2f, o1, s0, s1, y, y + 4.6f, 2.6f);
  for (int k = 0; k < 2; k++) {
    float s = s0 + (s1 - s0) * (.3f + .4f * k);
    for (float e : {-1.3f, 1.3f}) F.box(o1, o1 + 1.5f, s + e - .12f, s + e + .12f, y, y + 1.6f, METAL, SD);
    cyl(F.P(o1 + .9f, s - 1.2f, y + 1.4f), F.P(o1 + .9f, s + 1.2f, y + 1.4f), .66f, METAL, ST * V(1.3f));
    for (float e : {-1.2f, 1.2f})
      cyl(F.P(o1 + .9f, s + e - .05f, y + 1.4f), F.P(o1 + .9f, s + e + .05f, y + 1.4f), 1.0f, METAL,
          ru * V(.55f));
  }
  F.box(0, o1 + 2, s0 - 1.2f, s1 + 1.2f, y - .35f, y - .2f, METAL, ST);
  hrail(F.P(o1 + 2, s0 - 1.2f, y - .2f), F.P(o1 + 2, s1 + 1.2f, y - .2f));
  for (float s : {s0, (s0 + s1) * .5f, s1}) bar(F.P(0, s, y - o1 - 1.5f), F.P(o1 + 1.6f, s, y - .4f), .14f);
  for (int k = 0; k < 3; k++) {
    V a = F.P(1.2f + k * .8f, s0 + 1 + k * .9f, y + 4.7f);
    cap(a, a + V(0, 1.8f + k * .5f, 0), .16f, METAL, ST);
  }
}
// loading stage: trussed brackets carry a deck with a hatch under the hook
void stage(const FR& F, float s0, float s1, float O, float y, float hatch, float hs, float hwid, R& r) {
  const float yd = y - .45f;
  float lines[] = {s0, (s0 * 2 + s1) / 3, (s0 + s1 * 2) / 3, s1};
  for (int k = 0; k < 4; k++) {
    float s = lines[k];
    bool outer = k == 0 || k == 3;
    float d = outer ? 7.6f : 6.4f;
    truss(F.P(0, s, yd - .3f), F.P(O, s, yd - .3f), F.P(0, s, yd - d), F.P(O, s, yd - 2.0f), (int)(O / 3.2f),
          .17f, .075f);
    bar(F.P(0, s, yd - d - 15), F.P(O * .52f, s, yd - d * .62f), .21f);
    F.box(0, .55f, s - .6f, s + .6f, yd - d - 16.4f, yd - d - 14, METAL, ST);
    F.box(0, .5f, s - .45f, s + .45f, yd - d - .8f, yd + .2f, METAL, ST);
    if (outer)
      for (float u : {.33f, .66f})
        rod(F.P(O * .52f * u, s, yd - d - 15 + (15 + d * .38f) * u),
            F.P(O * .52f * u, s, yd - d + (d - 2) * .52f * u), .07f);
  }
  for (int k = 0; k < 3; k++)
    rod(F.P(.3f + O * .17f, lines[k], yd - 14), F.P(.3f + O * .17f, lines[k + 1], yd - 14), .09f);
  int n = (int)(O / 3.2f);
  for (int i = 0; i <= n; i++) {
    float o = O * i / n;
    bar(F.P(o, s0, yd - .15f), F.P(o, s1, yd - .15f), .11f);
    if (i < n && i % 2 == 0) {
      rod(F.P(o, s0, yd - 2.2f - 5 * (1 - (float)i / n)),
          F.P(O * (i + 1) / n, s1, yd - 2.2f - 5 * (1 - (float)(i + 1) / n)), .06f);
    }
    if (i < n) {
      float o1 = O * (i + 1) / n;
      for (int k = 0; k < 3; k++) {
        float a = lines[k], b = lines[k + 1];
        bool hole = o1 > hatch - 3.2f && o < hatch + 3.2f && b > hs - hwid && a < hs + hwid;
        if (hole) continue;
        F.box(o + .05f, o1 - .05f, a + .05f, b - .05f, yd + .02f, yd + .12f, METAL,
              ST * V(1.0f + .35f * r()));
      }
    }
  }
  hrail(F.P(O, s0, yd + .1f), F.P(O, s0 + (s1 - s0) * .18f, yd + .1f));
  hrail(F.P(.5f, s0, yd + .1f), F.P(O, s0, yd + .1f));
  hrail(F.P(.5f, s1, yd + .1f), F.P(O, s1, yd + .1f));
  for (float e : {-3.2f, 3.2f})
    hrail(F.P(hatch + e, hs - hwid, yd + .1f), F.P(hatch + e, min(s1, hs + hwid), yd + .1f));
  // what lies about on a loading stage: slings on a rack, crates, bollards
  for (int i = 0; i < 7; i++) {
    float o = 3 + r() * (O - 6), s = (i & 1 ? s0 + 1.2f : s1 - 1.4f);
    if (fabsf(o - hatch) < 4.4f) continue;
    float w = .4f + r() * .5f;
    F.box(o - w, o + w, s - w * .7f, s + w * .7f, yd + .12f, yd + .12f + w * 1.3f, METAL,
          r() < .4f ? ru * V(.7f) : dk * V(.7f));
  }
  for (float o : {O * .3f, O * .75f}) {
    V p = F.P(o, s0 + .3f, yd);
    cap(p, p + V(0, 4.4f, 0), .06f, METAL, ST);
    F.box(o - .25f, o + .25f, s0 + .3f, s0 + .8f, yd + 4.3f, yd + 4.45f, GLOW, V(0), OR * V(11));
    lamp(F.P(o, s0 + 1.3f, yd + 3.7f), V(1, .40f, .13f), 16);
  }
}
// pipe bridge along the wall: five lines on brackets with a walkway beneath and valves on the way
void pipes(const FR& F, float s0, float s1, float o, float y, R& r) {
  int n = max(1, (int)(fabsf(s1 - s0) / 6.f));
  for (int k = 0; k < 5; k++) {
    float rr[] = {.24f, .13f, .13f, .09f, .17f};
    rod(F.P(o - k * .62f, s0, y + .25f + (k % 2) * .1f), F.P(o - k * .62f, s1, y + .25f + (k % 2) * .1f),
        rr[k],
        k == 0   ? ru * V(.55f)
        : k == 4 ? V(.12f, .125f, .12f)
                 : ST);
  }
  for (int i = 0; i <= n; i++) {
    float s = s0 + (s1 - s0) * i / n;
    bar(F.P(0, s, y), F.P(o + .6f, s, y), .10f);
    rod(F.P(0, s, y - o * .95f), F.P(o + .3f, s, y - .1f), .09f);
    rod(F.P(0, s, y + 3.4f), F.P(o + .4f, s, y + .1f), .045f);
  }
  truss(F.P(o + .6f, s0, y), F.P(o + .6f, s1, y), F.P(o + .6f, s0, y - 2.1f), F.P(o + .6f, s1, y - 2.1f),
        n * 3, .08f, .045f);
  F.box(o - 3.2f, o + .5f, min(s0, s1), max(s0, s1), y - 2.2f, y - 2.13f, METAL, ST);
  hrail(F.P(o + .55f, s0, y - 2.1f), F.P(o + .55f, s1, y - 2.1f));
  for (int i = 1; i < n; i += 2) {
    float s = s0 + (s1 - s0) * (i + .5f) / n;
    valve(F.P(o + .5f, s, y + .7f), F.P(1, 0, 0) - F.P(0, 0, 0), .38f);
    rod(F.P(o, s, y + .3f), F.P(o, s, y + 1.4f), .12f, ST);
  }
}
void windmast(V p, float h) {
  cap(p, p + V(0, h, 0), .05f, METAL, ST);
  for (float u : {.62f, .8f, .95f})
    for (float a : {0.f, 1.57f}) {
      V d(cosf(a + u * 4), 0, sinf(a + u * 4));
      cap(p + V(0, h * u, 0) - d * V(.7f), p + V(0, h * u, 0) + d * V(.7f), .022f, METAL, ST);
    }
}
// a pump deck: trussed floor on slender posts; pumps with motors, vessels, switch cabinets, all tied into one pipe rack overhead
void plant(const FR& F, float o0, float o1, float s0, float s1, float y, float post, R& r, int items) {
  int n = max(2, (int)((o1 - o0) / 3.4f));
  for (float s : {s0, s1})
    truss(F.P(o0, s, y - .15f), F.P(o1, s, y - .15f), F.P(o0, s, y - 1.7f), F.P(o1, s, y - 1.7f), n, .12f,
          .05f);
  for (int i = 0; i <= n; i++) {
    float o = o0 + (o1 - o0) * i / n;
    bar(F.P(o, s0, y - .15f), F.P(o, s1, y - .15f), .08f);
    if (i < n) {
      float e = o0 + (o1 - o0) * (i + 1) / n;
      rod(F.P(o, i & 1 ? s0 : s1, y - 1.7f), F.P(e, i & 1 ? s1 : s0, y - 1.7f), .05f);
      if (r() < .86f)
        for (int g = 0; g < 4; g++) {
          float a = o + (e - o) * g / 4;
          F.box(a + .06f, a + (e - o) / 4 - .1f, s0, s1, y - .06f, y, METAL, ST * V(1.0f + .3f * r()));
        }
    }
    if (post > 0 && i % 3 == 0)
      for (float s : {s0, s1}) {
        bar(F.P(o, s, y - post), F.P(o, s, y - .2f), .13f);
        if (i + 3 <= n) {
          float e = o0 + (o1 - o0) * (i + 3) / n;
          rod(F.P(o, s, y - post + .4f), F.P(e, s, y - 1.8f), .055f);
          rod(F.P(e, s, y - post + .4f), F.P(o, s, y - 1.8f), .055f);
        }
      }
  }
  hrail(F.P(o0, s0, y), F.P(o1, s0, y));
  hrail(F.P(o0, s1, y), F.P(o1, s1, y));
  hrail(F.P(o1, s0, y), F.P(o1, s1, y));
  float mid = (s0 + s1) * .5f;
  for (int k = 0; k < 4; k++) {
    float q = mid - .9f + k * .55f, h = y + 3.5f + (k & 1) * .16f;
    rod(F.P(o0 - 1.5f, q, h), F.P(o1 - .6f, q, h), k == 1 ? .16f : .08f, k == 1 ? ru * V(.5f) : ST);
  }
  for (int i = 0; i <= n; i += 2) {
    float o = o0 + (o1 - o0) * i / n;
    bar(F.P(o, mid - 1.5f, y), F.P(o, mid - 1.5f, y + 3.4f), .07f);
    bar(F.P(o, mid + 1.4f, y), F.P(o, mid + 1.4f, y + 3.4f), .07f);
    bar(F.P(o, mid - 1.5f, y + 3.35f), F.P(o, mid + 1.4f, y + 3.35f), .07f);
  }
  for (int i = 0; i < items; i++) {
    float o = o0 + 1.4f + (o1 - o0 - 2.8f) * (i + .5f) / items, sd = i & 1 ? 1 : -1,
          s = mid + sd * ((s1 - s0) * .5f - 1.5f);
    int kind = (int)(r() * 4);
    if (kind == 0) {
      F.box(o - 1.1f, o + 1.1f, s - .45f, s + .45f, y, y + .28f, METAL, SD);
      cap(F.P(o - .75f, s, y + .85f), F.P(o + .1f, s, y + .85f), .48f, METAL, V(.07f, .10f, .10f));
      cyl(F.P(o + .35f, s, y + .85f), F.P(o + .75f, s, y + .85f), .62f, METAL, ST * V(1.3f));
      rod(F.P(o + .55f, s, y + 1.3f), F.P(o + .55f, s, y + 3.5f), .10f, ST);
      rod(F.P(o + .55f, s, y + 3.5f), F.P(o + .55f, mid, y + 3.5f), .10f, ST);
    } else if (kind == 1) {
      float h = 2.1f + r() * 1.2f;
      V b = F.P(o, s, y);
      for (float a : {0.f, 2.1f, 4.2f}) {
        V d(cosf(a) * .65f, 0, sinf(a) * .65f);
        rod(b + d, b + d + V(0, .9f, 0), .05f);
      }
      cap(b + V(0, 1.5f, 0), b + V(0, h + .6f, 0), .78f, METAL, V(.125f, .135f, .13f));
      rod(b + V(0, h + 1.2f, 0), F.P(o, mid, y + 3.6f), .07f, ST);
    } else if (kind == 2) {
      for (int c = 0; c < 3; c++)
        F.box(o - 1.0f + c * .7f, o - .38f + c * .7f, s - .35f, s + .35f, y + .1f, y + 2.0f, METAL,
              dk * V(.75f + .15f * c));
      rod(F.P(o, s, y + 2), F.P(o, s, y + 3.5f), .05f, V(.04f));
    } else {
      cyl(F.P(o, s - .55f, y + .95f), F.P(o, s + .55f, y + .95f), .72f, METAL, ST * V(1.2f));
      for (float e : {-.6f, .6f})
        cyl(F.P(o, s + e - .04f, y + .95f), F.P(o, s + e + .04f, y + .95f), .95f, METAL, ru * V(.5f));
    }
  }
}
// an escape stair clamped to the wall
void escape(const FR& F, float s0, float s1, float y0, float y1) {
  zigzag(F, .5f, s0, s1, y0, y1);
  for (float s : {s0 - .95f, s1 + .95f})
    for (float o : {.35f, 2.35f}) rod(F.P(o, s, y0), F.P(o, s, y1), .07f);
  for (float y = y0; y < y1; y += 6.2f) {
    for (float s : {s0 - .95f, s1 + .95f}) rod(F.P(0, s, y), F.P(2.35f, s, y), .06f);
    rod(F.P(2.35f, s0 - .95f, y), F.P(2.35f, s1 + .95f, y), .05f);
    rod(F.P(2.35f, s0 - .95f, y), F.P(2.35f, s1 + .95f, min(y1, y + 6.2f)), .035f);
  }
}
// a clad engine room: ribbed sheet, louvres, a door with a lamp, pipes leaving through the roof; roof edge with rail
void engine(const FR& F, float o0, float o1, float s0, float s1, float y0, float y1, R& r, bool win = true) {
  V c = dk * V(.40f + .22f * r());
  F.box(o0, o1, s0, s1, y0, y1, METAL, c);
  F.box(o0 - .2f, o1 + .25f, s0 - .25f, s1 + .25f, y1, y1 + .22f, METAL, SD);
  F.box(o0 - .1f, o1 + .2f, s0 - .2f, s1 + .2f, y0 - .3f, y0, METAL, SD);
  if (!LOD) {
    for (float s = s0 + .7f; s < s1 - .2f; s += 1.45f)
      F.box(o1, o1 + .10f, s - .06f, s + .06f, y0, y1, METAL, c * V(.7f));
    for (float o = o0 + .8f; o < o1 - .2f; o += 1.6f)
      for (float s : {s0 - .1f, s1}) F.box(o - .06f, o + .06f, s, s + .1f, y0, y1, METAL, c * V(.7f));
  }
  float m = s0 + (s1 - s0) * (.2f + .5f * r());
  for (int j = 0; j < (LOD ? 2 : 6); j++)
    F.box(o1 + .05f, o1 + .22f, m, m + 2.0f, y0 + 1 + j * .3f, y0 + 1.12f + j * .3f, METAL, SD);
  if (win) {
    F.box(o1 + .02f, o1 + .13f, m + 2.6f, m + 3.5f, y1 - 1.7f, y1 - .9f, WIN, V(0), OR * V(1.1f));
    S.back().li = -2;
  }
  for (int j = 0; j < 3; j++) {
    V p = F.P(o0 + (o1 - o0) * (.2f + .6f * r()), s0 + (s1 - s0) * (.2f + .6f * r()), y1);
    float h = .9f + r() * 2.2f;
    cap(p, p + V(0, h, 0), .16f + .14f * r(), METAL, ST);
    if (r() < .5f) cyl(p + V(0, h, 0), p + V(0, h + .25f, 0), .42f, METAL, ST);
  }
  hrail(F.P(o1, s0, y1 + .2f), F.P(o1, s1, y1 + .2f));
}
// open steel frame of several floors
void frame(const FR& F, float o0, float o1, float s0, float s1, float y0, float y1, int no, int ns, int ny,
           float w, R& r, float skip = .0f) {
  auto P = [&](int i, int j, int k) {
    return F.P(o0 + (o1 - o0) * i / no, s0 + (s1 - s0) * j / ns, y0 + (y1 - y0) * k / ny);
  };
  for (int i = 0; i <= no; i++)
    for (int j = 0; j <= ns; j++) {
      if ((i % no) && (j % ns) && r() < .5f) continue;
      bar(P(i, j, 0), P(i, j, ny), w);
    }
  for (int k = 1; k <= ny; k++) {
    for (int j = 0; j <= ns; j++)
      for (int i = 0; i < no; i++)
        if (j == 0 || j == ns || r() < .4f) {
          bar(P(i, j, k), P(i + 1, j, k), w * .72f);
          if ((j == 0 || j == ns) && r() > skip) {
            rod(P(i, j, k - 1), P(i + 1, j, k), .06f);
            if (r() < .5f) rod(P(i + 1, j, k - 1), P(i, j, k), .05f);
          }
        }
    for (int i = 0; i <= no; i++)
      for (int j = 0; j < ns; j++)
        if (i == 0 || i == no || r() < .4f) {
          bar(P(i, j, k), P(i, j + 1, k), w * .72f);
          if ((i == 0 || i == no) && r() > skip) {
            rod(P(i, j + (k & 1), k - 1), P(i, j + !(k & 1), k), .06f);
            if (r() < .45f) rod(P(i, j + !(k & 1), k - 1), P(i, j + (k & 1), k), .05f);
          }
        }
  }
}
void deck(const FR& F, float o0, float o1, float s0, float s1, float y, R& r, float cover = .85f) {
  int n = max(1, (int)((o1 - o0) / 2.6f));
  for (int i = 0; i < n; i++)
    if (r() < cover)
      F.box(o0 + (o1 - o0) * i / n + .06f, o0 + (o1 - o0) * (i + 1) / n - .08f, s0, s1, y - .08f, y, METAL,
            ST * V(.9f + .4f * r()));
  hrail(F.P(o1, s0, y), F.P(o1, s1, y));
  hrail(F.P(o0, s0, y), F.P(o1, s0, y));
  hrail(F.P(o0, s1, y), F.P(o1, s1, y));
}
void hangpipes(const FR& F, float o, float s, float y, int n, R& r) {
  for (int i = 0; i < n; i++) {
    V p = F.P(o + r() * 3 - 1.5f, s + r() * 4 - 2, y);
    float l = 3 + r() * r() * 18;
    cap(p, p - V(0, l, 0), .05f + .07f * r(), METAL, V(.035f));
  }
}
void station(const TW& T, uint32_t seed, bool lod) {
  LOD = lod;
  TH = lod ? 2.1f : 1.5f;
  R r{seed};
  for (int i = 0; i < 9; i++) r();
  FR F{T, false};
  const float y = RY;
  // rails run along s = 58; everything keeps clear of the lane between 53 and 63 up to nine metres above them
  stage(F, 43, 73, 46, y, 24, 67.6f, 3.2f, r);
  runway(F, 67.6f, 2.7f, y + 16.5f, 53, 24, y - 33, y + 47, r, true);
  winchhouse(F, 61, 71, 5.6f, y + 24.5f, r);
  // ---- landing portal at the outer end: a deep trussed box round the rails
  for (float q : {52.6f, 63.4f}) {
    truss(F.P(31, q, y + 9), F.P(47.5f, q, y + 9), F.P(31, q, y - 3.2f), F.P(47.5f, q, y - 3.2f), 4, .20f,
          .10f);
    truss(F.P(31, q, y + 9), F.P(47.5f, q, y + 9), F.P(31, q, y + 6.6f), F.P(47.5f, q, y + 6.6f), 8, .10f,
          .05f);
  }
  for (float o : {31.f, 36.5f, 42.f, 47.5f}) {
    bar(F.P(o, 52.6f, y + 9), F.P(o, 63.4f, y + 9), .18f);
    rod(F.P(o, 52.6f, y + 6.6f), F.P(o, 55, y + 9), .09f);
    rod(F.P(o, 63.4f, y + 6.6f), F.P(o, 61, y + 9), .09f);
  }
  truss(F.P(47.5f, 43, y - .4f), F.P(47.5f, 74, y - .4f), F.P(47.5f, 43, y - 5.4f), F.P(47.5f, 74, y - 5.4f),
        8, .17f, .08f);
  // ---- the machine tower over the portal: pumps, vessels and switch rooms on three floors, the pressure tank on top
  frame(F, 31, 46.5f, 42.5f, 52, y, y + 10, 2, 1, 2, .20f, r);
  frame(F, 31, 46.5f, 64, 70.5f, y, y + 10, 2, 1, 2, .18f, r);
  frame(F, 31, 46.5f, 42.5f, 70.5f, y + 10, y + 27, 2, 4, 3, .20f, r, .12f);
  frame(F, 33, 45.5f, 44, 66, y + 27, y + 34, 2, 3, 1, .17f, r, .1f);
  deck(F, 30, 47.6f, 41.5f, 71.5f, y + 10, r, .94f);
  deck(F, 30, 47.6f, 41.5f, 71.5f, y + 15.7f, r, .8f);
  deck(F, 30.5f, 47.2f, 42, 71, y + 21.4f, r, .8f);
  deck(F, 31.5f, 46.8f, 43, 69, y + 27, r, .92f);
  deck(F, 32.5f, 46, 43.5f, 66.5f, y + 34, r, .95f);
  engine(F, 33, 44.5f, 59, 69.5f, y + 10.3f, y + 14.9f, r);
  engine(F, 38.5f, 46.2f, 43.5f, 51, y + 10.3f, y + 15, r);
  engine(F, 34, 45, 62.5f, 70, y + 15.9f, y + 20.6f, r);
  engine(F, 37, 46.3f, 44, 49.5f, y + 16, y + 20.4f, r);
  engine(F, 32, 38.5f, 52, 60, y + 21.7f, y + 26.2f, r, false);
  engine(F, 40, 46.2f, 60.5f, 68.5f, y + 21.7f, y + 26, r);
  engine(F, 33.5f, 40, 59, 65.5f, y + 27.3f, y + 31.5f, r);
  engine(F, 33.5f, 40, 43.4f, 51.5f, y + .4f, y + 4.6f, r);
  engine(F, 40.5f, 46, 64.6f, 70, y + .4f, y + 5, r);
  for (int k = 0; k < 5; k++) {
    float o = 33 + k * 2.9f, q = k & 1 ? 53.5f : 56.5f;
    V b = F.P(o, q, y + (k < 3 ? 15.9f : 21.6f));
    cap(b + V(0, 1.5f, 0), b + V(0, 3.7f, 0), 1.05f, METAL, V(.11f, .12f, .118f));
    for (float a : {.4f, 2.5f, 4.6f}) {
      V d(cosf(a) * .8f, 0, sinf(a) * .8f);
      rod(b + d, b + d + V(0, 1.1f, 0), .05f);
    }
    rod(b + V(0, 4.7f, 0), b + V(0, 6, 0), .08f, ST);
  }
  {
    V z = F.P(0, 1, 0) - F.P(0, 0, 0);
    const V tc(.118f, .128f, .128f);
    float R1 = 4.9f, Y = y + 34 + R1 + 1.6f, o = 39.5f;
    V a = F.P(o, 48.5f, Y), b = F.P(o, 60.5f, Y);
    cap(a, b, R1, METAL, tc);
    for (float q : {49.f, 52.6f, 56.4f, 60.f}) {
      turn(F.P(o, q, Y), z, V(0, 1, 0),
           {{R1 * .985f, -.09f, 0}, {R1 + .07f, -.09f, .02f}, {R1 + .07f, .09f, .02f}, {R1 * .985f, .09f, 0}},
           false, 0, 2 * PI, 40, 1, METAL, tc * V(.75f), 0);
    }
    for (float q : {49.f, 54.5f, 60.f})
      for (float e : {-1.f, 1.f}) {
        bar(F.P(o + e * 3.4f, q, y + 34), F.P(o + e * 3.9f, q, Y - 2.6f), .20f);
        rod(F.P(o + e * 3.4f, q, y + 34), F.P(o - e * 3.4f, q, Y - 4), .08f);
      }
    hrail(F.P(o - .6f, 48, Y + R1), F.P(o - .6f, 61, Y + R1));
    V d = F.P(38, 45.5f, y + 27.4f);
    cyl(d, d + V(0, 1.6f, 0), 2.2f, METAL, ST);
    cap(d + V(0, 2.4f, 0), d + V(0, 4.6f, 0), 2.8f, METAL, tc);
    V e = F.P(36, 66.5f, y + 34.2f);
    cyl(e, e + V(0, 5.2f, 0), 2.1f, METAL, tc * V(.8f));
    cap(e + V(0, 5.2f, 0), e + V(0, 5.6f, 0), 2.1f, METAL, tc * V(.8f));
    cyl(e + V(0, 1.7f, 0), e + V(0, 1.9f, 0), 2.25f, METAL, ST);
    for (int k = 0; k < 4; k++)
      rod(F.P(33.2f - k * .5f, 53.5f + k * .5f, Y - 3), F.P(33.2f - k * .5f, 53.5f + k * .5f, y + 10),
          k == 1 ? .24f : .12f, k == 1 ? ru * V(.45f) : ST);
  }
  zigzag(F, 29, 64.5f, 68.5f, y, y + 27);
  // ---- supply decks that tie the machine tower to the wall
  plant(F, 2, 31, 43, 52.6f, y + 10, 0, r, 9);
  plant(F, 2, 31, 44, 54, y + 19.5f, 8.2f, r, 9);
  plant(F, 6, 31.5f, 45, 55, y + 28.5f, 7.6f, r, 7);
  truss(F.P(0, 44, y + 39), F.P(32, 44, y + 34), F.P(0, 44, y + 35.6f), F.P(32, 44, y + 31.6f), 9, .15f,
        .07f);
  truss(F.P(0, 52, y + 39), F.P(32, 52, y + 34), F.P(0, 52, y + 35.6f), F.P(32, 52, y + 31.6f), 9, .15f,
        .07f);
  for (int k = 0; k < 4; k++)
    rod(F.P(0, 46 + k * 1.3f, y + 38), F.P(33, 46 + k * 1.3f, y + 33.2f), k == 2 ? .22f : .12f,
        k == 2 ? ru * V(.45f) : ST);
  engine(F, .5f, 9, 44.5f, 52, y + 10.3f, y + 15.5f, r);
  engine(F, 14, 22, 46, 51.8f, y + 19.8f, y + 24.4f, r);
  engine(F, .5f, 7.5f, 45, 54, y + 28.8f, y + 34, r);
  // ---- below the stage: engine rooms and a service level on brackets, stepped back towards the wall
  frame(F, .5f, 33, 36, 52, y - 10.4f, y - .8f, 4, 2, 1, .20f, r);
  engine(F, 1, 16, 37, 51.5f, y - 9.9f, y - 3.2f, r);
  engine(F, 18.5f, 30, 38, 51, y - 9.9f, y - 4.4f, r);
  deck(F, .5f, 34.5f, 35, 53, y - 10.2f, r, .95f);
  frame(F, .5f, 24, 34, 50, y - 19, y - 10.4f, 3, 2, 1, .18f, r);
  engine(F, 1, 13, 37, 48, y - 18.6f, y - 12.2f, r);
  engine(F, 14.5f, 22, 40, 49, y - 18.6f, y - 13.6f, r, false);
  deck(F, .5f, 25.5f, 33, 51, y - 18.8f, r, .95f);
  for (float s : {34.f, 42.f, 50.f}) {
    bar(F.P(0, s, y - 37), F.P(20, s, y - 19), .24f);
    bar(F.P(0, s, y - 28), F.P(11, s, y - 19), .16f);
    F.box(0, .8f, s - .7f, s + .7f, y - 38.5f, y - 35.5f, METAL, ST);
  }
  rod(F.P(9, 34, y - 28.8f), F.P(9, 50, y - 28.8f), .12f);
  plant(F, 8, 32, 52.5f, 63.5f, y - 10.5f, 0, r, 5);
  for (float o : {9.f, 20.f, 31.f})
    for (float s : {53.f, 63.f}) rod(F.P(o, s, y - 10.5f), F.P(o, s, y - .6f), .09f);
  // ---- lift: wide lattice shaft on the roof of the annex, landing platform, machine room
  lift(F, 10, 37, 7.6f, y - 19.5f, 38, 4.0f, r);
  frame(F, 3.5f, 16.5f, 29.5f, 45, 30.5f, 37, 2, 2, 1, .17f, r);
  deck(F, 2, 18.5f, 27.5f, 47.5f, 37, r, .94f);
  deck(F, 3, 17.5f, 28.5f, 46, 30.5f, r, .9f);
  engine(F, 12.5f, 17.8f, 28.2f, 33, 37.2f, 41, r);
  engine(F, .5f, 4.5f, 42, 46.8f, 37.2f, 41.4f, r);
  for (float s : {29.f, 45.f}) bar(F.P(0, s, 18), F.P(13, s, 30.2f), .20f);
  // small plant that steps down beside it
  plant(F, .3f, 7, 14, 27, y - 19, 0, r, 5);
  engine(F, .4f, 5, 16, 22.5f, y - 18.7f, y - 14, r);
  plant(F, .3f, 5.5f, 16, 28.5f, y - 31, 0, r, 4);
  engine(F, .4f, 4, 22.5f, 27.5f, y - 30.7f, y - 26.4f, r);
  for (float s : {15.f, 21.f, 27.f}) {
    bar(F.P(0, s, y - 26), F.P(6.4f, s, y - 19.4f), .15f);
    bar(F.P(0, s, y - 37), F.P(5, s, y - 31.4f), .13f);
  }
  escape(F, 23, 27, y - 31, y - 19);
  escape(F, 29.5f, 33.5f, y - 19, y);
  riser(F, 17.5f, .5f, y - 19, 4, r);
  riser(F, 26, .5f, y - 31, 3, r);
  // ---- the pipe bridge: from the valve cabin on the tower corner slantwise out to the machine tower
  {
    V a = F.P(4, 7, y + 3.4f), b = F.P(32, 41.5f, y + 3.4f), d = norm(b - a), n(d.z, 0, -d.x);
    float L = len(b - a);
    for (int k = 0; k < 6; k++) {
      float rr[] = {.30f, .16f, .16f, .11f, .22f, .09f};
      V q = n * V(-1.6f + k * .66f) + V(0, .45f + (k & 1) * .2f, 0);
      cap(a + q, b + q, rr[k], METAL, k == 0 ? ru * V(.45f) : k == 4 ? V(.13f, .135f, .13f) : ST);
    }
    for (float e : {-2.2f, 2.2f})
      truss(a + n * V(e), b + n * V(e), a + n * V(e) - V(0, 3.4f, 0), b + n * V(e) - V(0, 3.4f, 0), 13, .17f,
            .08f);
    for (int i = 0; i <= 13; i++) {
      V p = a + d * V(L * i / 13);
      bar(p - n * V(2.2f), p + n * V(2.2f), .10f);
      rod(p - n * V(2.2f) - V(0, 3.4f, 0), p + n * V(2.2f) - V(0, 3.4f, 0), .08f);
      if (i % 4 == 2) {
        V g = p + n * V(2.2f);
        rod(g, F.P(.4f, 7 + i * 2.2f, y + 16), .07f);
      }
    }
    for (int i = 0; i < 13; i++) {
      V p = a + d * V(L * (i + .5f) / 13) - V(0, 3.4f, 0);
      beam(p - d * V(L / 27), p + d * V(L / 27), 1.1f, .05f, METAL, ST);
    }
    hrail(a + n * V(2.3f), b + n * V(2.3f));
    if (!LOD)
      for (int i = 1; i < 13; i += 3) valve(a + d * V(L * i / 13) + n * V(1.9f) + V(0, 1.1f, 0), n, .45f);
    for (float u : {.28f, .62f}) {
      V p = a + (b - a) * V(u) - V(0, 3.5f, 0);
      V w = F.P(.2f, 7 + 34.5f * u - 3, y - 16);
      bar(w, p, .20f);
    }
  }
  engine(F, .6f, 8, 1.2f, 8.6f, y - 3, y + 3.6f, r);
  cabin(F, 1.2f, 7, 1.8f, 7.6f, y + 3.9f, y + 8.4f, 6);
  windmast(F.P(3, 4, y + 8.6f), 8);
  bar(F.P(0, 2.5f, y - 11), F.P(7, 2.5f, y - 3.3f), .18f);
  bar(F.P(0, 7.5f, y - 11), F.P(7, 7.5f, y - 3.3f), .18f);
  walkway(F, .1f, 2.4f, 8.6f, 43, y);
  engine(F, .3f, 5.5f, 30.5f, 42.5f, y + .3f, y + 6.4f, r);
  engine(F, .3f, 4.6f, 14, 24, y + .3f, y + 5, r);
  // ---- the wall above: exhausts of the engine rooms, transformers on consoles, risers between service landings
  for (int k = 0; k < 6; k++) {
    float s = 17 + k * 4.5f, h = y + 9 + (k * 37 % 5) * 3.f, H = y + (lod ? 70 : 78) + (k * 53 % 7) * 5.f,
          w = k % 3 == 1 ? 2.6f : 1.5f, d = k % 3 == 1 ? 3.0f : 1.9f;
    F.box(.3f, .3f + d, s, s + w, h, H, METAL, dk * V(.42f + .1f * (k % 3)));
    for (float q = h + 3; q < H - 2; q += lod ? 13.f : 6.2f)
      F.box(.2f, .45f + d, s - .14f, s + w + .14f, q, q + .26f, METAL, SD);
    F.box(.1f, 1.0f + d, s - .4f, s + w + .4f, h - 1.8f, h, METAL, SD);
  }
  for (int k = 0; k < 4; k++) {
    float s = k == 3 ? 31 : 5.5f + k * 5.2f, h = y + (k == 3 ? 26 : 12) + k % 3 * 5.5f, e = 5.6f + k % 2;
    F.box(.8f, e, s, s + 4.3f, h, h + 7.2f, METAL, dk * V(.55f));
    if (!lod)
      for (int j = 0; j < 9; j++)
        F.box(e, e + .35f, s + .3f + j * .44f, s + .4f + j * .44f, h + .7f, h + 6.4f, METAL, SD);
    F.box(0, e + .7f, s - .3f, s + 4.6f, h - .3f, h, METAL, ST);
    for (float q : {.2f, 4.1f}) rod(F.P(0, s + q, h - 5.6f), F.P(e + .3f, s + q, h - .3f), .12f);
    for (int j = 0; j < 3; j++) {
      V a = F.P(3, s + .9f + j * 1.2f, h + 7.2f);
      cap(a, a + V(0, 1.3f, 0), .13f, METAL, V(.15f, .11f, .09f));
    }
  }
  for (int k = 0; k < 4; k++) {
    float yy = y + 31 + k * 15;
    walkway(F, .1f, 3.6f, 12, 46, yy, !lod);
    if (k < 3) zigzag(F, 3.8f, 38 + k % 2 * 3, 43, yy, yy + 15);
  }
  mast4(F.P(5, 13, y + 31), F.P(5, 13, y + 92), T.u * V(-1), T.w, 1.5f, 1.5f, 4.2f, .13f, .05f);
  mast4(F.P(6, 49, y + 34), F.P(6, 49, y + 100), T.u * V(-1), T.w, 2.1f, 2.1f, 4.6f, .15f, .055f);
  for (int k = 0; k < 3; k++)
    rod(F.P(6 + k * .6f - .6f, 49, y + 34), F.P(6 + k * .6f - .6f, 49, y + 108), k == 1 ? .26f : .13f, ST);
  riser(F, 56, y + 17, y + 108, 4, r);
  riser(F, 69.2f, .5f, y - 9, 3, r);
  // ---- masts and what hangs into the open
  windmast(F.P(47, 70, y + 27), 11);
  windmast(F.P(47, 45, y + 27), 9);
  windmast(F.P(46, 52, y + 34), 12);
  windmast(F.P(33, 66, y + 39), 10);
  windmast(F.P(52, 67, y + 19), 6);
  {
    V p = F.P(35, 51, y - 10.6f);
    cap(p, p - V(0, 31, 0), .13f, METAL, V(.03f));
    sag(p - V(0, 2, 0), F.P(44, 70, y - 5), 13, .05f, 9);
    sag(p - V(0, 30, 0), F.P(20, 66, y - 13), 6, .04f, 8);
    V q = F.P(32, 37, y - 10.6f);
    for (int k = 0; k < 24; k++) {
      float yy = -k * 1.0f;
      ob(q + V(0, yy, 0), V(k & 1 ? .40f : .13f, .6f, k & 1 ? .13f : .40f), .4f, 0, METAL,
         V(.045f, .042f, .04f));
      if (k % 4 == 1) cap(q + V(-.9f, yy, 0), q + V(.9f, yy - .2f, 0), .06f, METAL, SD);
    }
    V g = F.P(31, 42, y - 10.6f);
    cap(g, g - V(0, 14, 0), .10f, METAL, V(.03f));
  }
  hangpipes(F, 20, 44, y - 19, 8, r);
  hangpipes(F, 30, 57, y - 10.6f, 7, r);
  hangpipes(F, 10, 44, 30.4f, 6, r);
  sag(F.P(25, 36, y - 19), F.P(12, 30, 41), 6, .05f, 8);
  sag(F.P(33, 42, y + 3), F.P(8, 30, y - 4), 5, .06f, 8);
  LOD = false;
  TH = 1;
}
void stations(R& r0) {
  station(T1, 31337, false);
  station(T2, 31337, true);
  station(T3, 31337, true);
  // a wagon with an empty cradle waits in the hall
  {
    FR F{T1, false};
    float y = RY + .25f;
    F.box(-24, -14.5f, 56.2f, 59.8f, y + .55f, y + .95f, METAL, ru * V(.6f));
    for (float o : {-22.5f, -20.5f, -18.f, -16.f})
      for (float s : {56.4f, 59.6f})
        cyl(F.P(o, s - .12f, y + .35f), F.P(o, s + .12f, y + .35f), .42f, METAL, ST);
    for (float o : {-22.f, -16.5f})
      for (int k = 0; k < 7; k++) {
        float a = PI * (1.13f + .74f * k / 6), b = PI * (1.13f + .74f * (k + 1) / 6);
        if (k == 6) break;
        V p = F.P(o, 58 + cosf(a) * 2.6f, y + 4.0f + sinf(a) * 2.6f),
          q = F.P(o, 58 + cosf(b) * 2.6f, y + 4.0f + sinf(b) * 2.6f);
        beam(p, q, .28f, .12f, METAL, ST * V(1.3f));
        rod((p + q) * V(.5f), F.P(o, 58 + (cosf(a) + cosf(b)) * .7f, y + .9f), .09f);
      }
    for (float s : {56.3f, 59.7f}) sag(F.P(-22, s, y + 1.2f), F.P(-16.5f, s, y + 1.2f), .25f, .04f, 5);
  }
}
