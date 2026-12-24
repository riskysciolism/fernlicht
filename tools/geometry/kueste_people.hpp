// Coast, part 5: people in protective suits, their equipment, the yard where they work and the doors that open for them.
// A person stands upright on y = 0, looks along +z and has +x on the left. Every triangle carries the number of the
// limb it hangs on; the page moves the limbs (src/engine/figure.js has the same joints). Cloth runs through from hip to
// boot and from chest to wrist, the vertex shader blends the limbs where it bends.
#pragma once
#include "kueste_crawler.hpp"
enum { VISOR = 14, CLOTH = 15 };
enum {
  B_HIP = 1,
  B_CHEST,
  B_HEAD,
  B_ARML,
  B_FOREL,
  B_ARMR,
  B_FORER,
  B_LEGL,
  B_SHINL,
  B_FOOTL,
  B_LEGR,
  B_SHINR,
  B_FOOTR,
  B_HANDL,
  B_HANDR,
  B_TOOLL,
  B_TOOLR,
  B_MASK,
  SUIT = 32,
  KIT = 64,
  MARK = 96  // what gets the colour of the suit, of the shell, of the marks
};
vector<int> CREW;  // body, 4 helmets, 4 kits, 4 packs, mask, 9 tools
int HATCH = -1, LEAF = -1, GATE = -1, LOBBY = -1, YARD = -1;
const V YARD_AT(4.2f, 0, 92.3f);
const float YARD_YAW = .16f;
struct Ring {
  V c;
  float rx, rz;
};
// cloth or shell around a row of rings; the rings lie across the axis x and a second one
void skin(Part& P, const vector<Ring>& q, int seg, int m, V col, V x = V(1, 0, 0), V z = V(0, 0, 1),
          float fold = 0, float a0 = 0, float a1 = 6.2831853f) {
  auto at = [&](int i, int k) {
    float a = a0 + (a1 - a0) * k / seg;
    float w = 1 + fold * sinf(a * 3 + i * 2.1f) * (i & 1 ? 1 : -.6f);
    return q[i].c + x * V(cosf(a) * q[i].rx * w) + z * V(sinf(a) * q[i].rz * w);
  };
  int n = q.size();
  V ax = q[n - 1].c - q[0].c;
  auto mv = [&](int i, int k) {
    V p = at(i, k), t = at(i, k + 1) - at(i, k - 1), s = at(min(i + 1, n - 1), k) - at(max(i - 1, 0), k);
    V u = cross(t, s);
    if (len(u) < 1e-9f) u = ax * V(i ? 1 : -1);
    u = norm(u);
    V o = p - q[i].c;
    if (len(o) > 1e-4f ? dot(u, o) < 0 : dot(u, ax) * (i ? 1 : -1) < 0) u = u * V(-1);
    return MV{p, u, .2f};
  };
  for (int i = 0; i + 1 < n; i++)
    for (int k = 0; k < seg; k++) {
      MV a = mv(i, k), b = mv(i, k + 1), c = mv(i + 1, k + 1), d = mv(i + 1, k);
      if (len(a.p - b.p) > 1e-4f) P.push_back({a, b, c, m, col});
      if (len(c.p - d.p) > 1e-4f) P.push_back({a, c, d, m, col});
    }
}
struct Tag {
  Part& P;
  size_t n;
  int t;
  Tag(Part& p, int tag) : P(p), n(p.size()), t(tag) {}
  ~Tag() {
    for (size_t i = n; i < P.size(); i++) P[i].tag = t;
  }
};
const V sCL(.52f), sDK(.020f, .021f, .023f), sBL(.016f), sGY(.10f, .105f, .11f), sST(.23f, .235f, .24f);
const V LED_O(1, .33f, .04f), LED_C(.10f, .62f, 1.f);

// a limb as its cross-sections from top to bottom
struct Limb {
  vector<Ring> q;
  Ring at(float y) const {
    for (size_t i = 0; i + 1 < q.size(); i++)
      if (y <= q[i].c.y && y >= q[i + 1].c.y) {
        float t = (q[i].c.y - y) / max(1e-5f, q[i].c.y - q[i + 1].c.y);
        return {q[i].c + (q[i + 1].c - q[i].c) * V(t), q[i].rx + (q[i + 1].rx - q[i].rx) * t,
                q[i].rz + (q[i + 1].rz - q[i].rz) * t};
      }
    return y > q[0].c.y ? q[0] : q.back();
  }
  // a point on it, e outside; the angle runs from +x over the front
  V on(float a, float y, float e) const {
    Ring r = at(y);
    return r.c + V(cosf(a) * (r.rx + e), 0, sinf(a) * (r.rz + e));
  }
};
Limb flipped(Limb l) {
  for (auto& r : l.q) r.c.x = -r.c.x;
  return l;
}
// a cushion-like plate over a surface f(u, v, height): swells from its rim, corners rounded
template <class F>
void pillow(Part& P, F f, float e, int nu, int nv, int m, V col, float rim = .16f, float base = .001f) {
  auto pt = [&](float u, float v) {
    float a = min(1.f, min(u, 1 - u) / rim), b = min(1.f, min(v, 1 - v) / rim);
    float h = sqrtf(max(0.f, 1 - (1 - a) * (1 - a))) * sqrtf(max(0.f, 1 - (1 - b) * (1 - b)));
    float ca = max(0.f, 1 - a) * max(0.f, 1 - b) * rim * .55f;  // cut corners
    u += (u < .5f ? 1 : -1) * ca;
    v += (v < .5f ? 1 : -1) * ca;
    return f(u, v, base + e * h);
  };
  auto mv = [&](int i, int j) {
    float u = (float)i / nu, v = (float)j / nv, d = .004f;
    // more rows near the rim, where it curves
    u = u + .5f * .30f * sinf(u * 2 * PI) / PI * -1;
    v = v + .5f * .30f * sinf(v * 2 * PI) / PI * -1;
    V p = pt(u, v), a = pt(min(1.f, u + d), v) - pt(max(0.f, u - d), v),
      b = pt(u, min(1.f, v + d)) - pt(u, max(0.f, v - d));
    V n = cross(a, b), o = f(u, v, .05f) - f(u, v, 0);
    n = len(n) < 1e-12f ? norm(o) : norm(n);
    if (dot(n, o) < 0) n = n * V(-1);
    return MV{p, n, .2f};
  };
  for (int i = 0; i < nu; i++)
    for (int j = 0; j < nv; j++) {
      MV a = mv(i, j), b = mv(i + 1, j), c = mv(i + 1, j + 1), d = mv(i, j + 1);
      P.push_back({a, b, c, m, col});
      P.push_back({a, c, d, m, col});
    }
}
void wrap(Part& P, const Limb& l, float a0, float a1, float y0, float y1, float e, int m, V col, int nu = 7,
          int nv = 7, float rim = .16f) {
  pillow(
      P, [&](float u, float v, float h) { return l.on(a0 + (a1 - a0) * u, y0 + (y1 - y0) * v, h); }, e, nu,
      nv, m, col, rim);
}
// a band all round
void cuff(Part& P, const Limb& l, float y0, float y1, float e, int m, V col, int seg = 16) {
  Ring a = l.at(y0), b = l.at(y1);
  float d = (y0 - y1) * .18f;
  skin(P, {a, {a.c - V(0, d, 0), a.rx + e, a.rz + e}, {b.c + V(0, d, 0), b.rx + e, b.rz + e}, b}, seg, m,
       col);
}
Ring R3(float x, float y, float z, float rx, float rz) {
  return Ring{V(x, y, z), rx, rz};
}
const Limb TORSO{
    {R3(0, 1.530f, -.010f, .088f, .088f), R3(0, 1.500f, -.010f, .130f, .108f),
     R3(0, 1.462f, -.008f, .168f, .124f), R3(0, 1.41f, -.004f, .188f, .136f),
     R3(0, 1.35f, .002f, .194f, .146f), R3(0, 1.28f, .004f, .190f, .148f), R3(0, 1.21f, .003f, .180f, .141f),
     R3(0, 1.14f, .001f, .168f, .132f), R3(0, 1.08f, -.001f, .162f, .127f),
     R3(0, 1.02f, -.004f, .166f, .131f), R3(0, .96f, -.008f, .176f, .142f), R3(0, .90f, -.010f, .180f, .146f),
     R3(0, .85f, -.006f, .168f, .134f), R3(0, .81f, 0, .126f, .108f), R3(0, .785f, 0, .05f, .05f)}};
const Limb ARM{{R3(.190f, 1.512f, -.004f, .02f, .03f), R3(.206f, 1.498f, -.004f, .058f, .066f),
                R3(.222f, 1.46f, -.002f, .078f, .084f), R3(.228f, 1.41f, 0, .080f, .087f),
                R3(.230f, 1.35f, .001f, .073f, .081f), R3(.230f, 1.29f, .002f, .068f, .075f),
                R3(.229f, 1.235f, 0, .066f, .071f), R3(.228f, 1.20f, -.003f, .067f, .073f),
                R3(.228f, 1.17f, -.004f, .066f, .073f), R3(.228f, 1.135f, -.002f, .066f, .071f),
                R3(.228f, 1.09f, .002f, .066f, .070f), R3(.228f, 1.03f, .003f, .060f, .064f),
                R3(.228f, .975f, .002f, .054f, .057f), R3(.228f, .935f, 0, .046f, .049f),
                R3(.228f, .925f, 0, .030f, .030f)}};
const Limb LEG{{R3(.092f, .985f, -.004f, .03f, .05f), R3(.098f, .95f, -.006f, .086f, .118f),
                R3(.102f, .90f, -.004f, .102f, .136f), R3(.103f, .84f, 0, .106f, .134f),
                R3(.103f, .77f, .004f, .100f, .122f), R3(.102f, .70f, .006f, .093f, .110f),
                R3(.101f, .63f, .006f, .086f, .100f), R3(.100f, .575f, .004f, .082f, .094f),
                R3(.100f, .54f, .002f, .081f, .093f), R3(.100f, .505f, 0, .081f, .092f),
                R3(.100f, .47f, -.004f, .080f, .091f), R3(.100f, .42f, -.012f, .082f, .096f),
                R3(.100f, .355f, -.014f, .081f, .096f), R3(.100f, .295f, -.010f, .078f, .090f),
                R3(.100f, .245f, -.004f, .082f, .092f), R3(.100f, .205f, 0, .084f, .094f),
                R3(.100f, .185f, 0, .074f, .084f), R3(.100f, .175f, 0, .05f, .06f)}};

void glove(Part& P, float s) {
  const float x = s * .228f;
  // cuff, palm, back plate, four bent fingers, thumb
  skin(P,
       {R3(x, .965f, 0, .050f, .053f), R3(x, .955f, 0, .061f, .064f), R3(x, .925f, 0, .058f, .061f),
        R3(x, .905f, 0, .046f, .050f), R3(x, .895f, .001f, .034f, .040f)},
       14, PAINT, sGY);
  cuff(P, Limb{{R3(x, .955f, 0, .061f, .064f), R3(x, .930f, 0, .059f, .062f)}}, .950f, .936f, .005f, PAINT,
       sST * V(.8f), 14);
  hull(P,
       {V(x - .019f, .905f, -.030f), V(x + .019f, .905f, -.030f), V(x - .019f, .905f, .032f),
        V(x + .019f, .905f, .032f), V(x - .021f, .86f, -.043f), V(x + .021f, .86f, -.043f),
        V(x - .021f, .86f, .045f), V(x + .021f, .86f, .045f), V(x - .015f, .806f, -.041f),
        V(x + .017f, .806f, -.041f), V(x - .015f, .806f, .041f), V(x + .017f, .806f, .041f)},
       PAINT, sGY * V(.8f), .012f);
  hull(P,
       {V(x + s * .018f, .893f, -.022f), V(x + s * .018f, .893f, .024f), V(x + s * .019f, .835f, -.034f),
        V(x + s * .019f, .835f, .036f), V(x + s * .032f, .885f, -.014f), V(x + s * .032f, .885f, .016f),
        V(x + s * .032f, .842f, -.024f), V(x + s * .032f, .842f, .026f)},
       PAINT, sST, .006f);
  for (int k = 0; k < 4; k++) {
    float z = -.031f + k * .0212f, l = k == 0 ? .80f : k == 3 ? .92f : 1.f;
    V a(x + s * .002f, .812f, z), b = a + V(-s * .006f, -.036f * l, .001f),
                                  c = b + V(-s * .024f, -.022f * l, 0), d = c + V(-s * .026f, .004f, 0);
    tube(P, {a, b}, .0125f, 7, PAINT, sGY * V(.8f));
    tube(P, {b, c}, .0118f, 7, PAINT, sGY * V(.7f));
    tube(P, {c, d}, .0108f, 7, PAINT, sGY * V(.8f));
    block(P, a + V(s * .004f, -.026f, -.009f), a + V(s * .016f, .010f, .009f), PAINT, sST * V(.8f), .003f);
  }
  tube(P, {V(x - s * .004f, .880f, .036f), V(x - s * .016f, .848f, .058f), V(x - s * .034f, .818f, .054f)},
       .0135f, 7, PAINT, sGY * V(.75f));
}
void boot(Part& P, float s) {
  const float x = s * .100f;
  auto q = [&](float a, float y, float z) { return V(x + a, y, z); };
  // shaft over the ankle, foot, toe cap, straps, ribbed sole
  hull(P,
       {q(-.047f, .032f, -.092f), q(.047f, .032f, -.092f), q(-.045f, .125f, -.088f), q(.045f, .125f, -.088f),
        q(-.046f, .148f, .02f), q(.046f, .148f, .02f), q(-.050f, .105f, .075f), q(.050f, .105f, .075f),
        q(-.055f, .032f, .11f), q(.055f, .032f, .11f), q(-.044f, .078f, .150f), q(.044f, .078f, .150f),
        q(-.034f, .032f, .185f), q(.034f, .032f, .185f)},
       PAINT, sDK * V(1.5f), .016f);
  hull(P,
       {q(-.056f, .030f, .105f), q(.056f, .030f, .105f), q(-.050f, .088f, .108f), q(.050f, .088f, .108f),
        q(-.044f, .080f, .158f), q(.044f, .080f, .158f), q(-.036f, .030f, .196f), q(.036f, .030f, .196f)},
       PAINT, sGY * V(1.2f), .012f);
  hull(P,
       {q(-.050f, .030f, -.100f), q(.050f, .030f, -.100f), q(-.048f, .105f, -.098f), q(.048f, .105f, -.098f),
        q(-.052f, .030f, -.045f), q(.052f, .030f, -.045f), q(-.050f, .085f, -.055f), q(.050f, .085f, -.055f)},
       PAINT, sGY, .010f);
  for (float z : {.012f, .062f}) {
    float h = z < .03f ? .152f : .120f;
    hull(P,
         {q(-.052f, .045f, z - .014f), q(.052f, .045f, z - .014f), q(-.052f, .045f, z + .014f),
          q(.052f, .045f, z + .014f), q(-.040f, h, z - .014f), q(.040f, h, z - .014f),
          q(-.040f, h - .010f, z + .014f), q(.040f, h - .010f, z + .014f)},
         PAINT, sBL, .006f);
    block(P, q(s * .046f - .008f, .075f, z - .011f), q(s * .046f + .012f, .100f, z + .011f), PAINT, sST,
          .003f);
  }
  hull(P,
       {q(-.052f, .012f, -.100f), q(.052f, .012f, -.100f), q(-.054f, .036f, -.108f), q(.054f, .036f, -.108f),
        q(-.062f, .012f, .10f), q(.062f, .012f, .10f), q(-.062f, .036f, .108f), q(.062f, .036f, .108f),
        q(-.038f, .016f, .190f), q(.038f, .016f, .190f), q(-.040f, .040f, .203f), q(.040f, .040f, .203f)},
       PAINT, sDK * V(.8f), .006f);
  for (int k = 0; k < 7; k++) {
    float z = -.088f + k * .043f, w = z > .12f ? .040f : .056f;
    block(P, q(-w, 0, z - .012f), q(w, .016f, z + .012f), PAINT, sBL, .003f);
  }
}
Part person() {
  Part P;
  {
    Tag t(P, B_CHEST | SUIT);
    skin(P, TORSO.q, 26, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .008f);
  }
  for (int e = 0; e < 2; e++) {
    const float s = e ? -1 : 1;
    const Limb arm = e ? flipped(ARM) : ARM, leg = e ? flipped(LEG) : LEG;
    auto out = [&](float a) { return s > 0 ? a : PI - a; };  // 0 always points outwards
    {
      Tag t(P, (e ? B_ARMR : B_ARML) | SUIT);
      skin(P, arm.q, 16, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .016f);
    }
    {
      Tag t(P, (e ? B_LEGR : B_LEGL) | SUIT);
      skin(P, leg.q, 18, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .014f);
    }
    {
      Tag t(P, e ? B_HANDR : B_HANDL);
      glove(P, s);
    }
    {
      Tag t(P, e ? B_FOOTR : B_FOOTL);
      boot(P, s);
    }
    {
      Tag t(P, e ? B_SHINR : B_SHINL);
      skin(P,
           {R3(s * .1f, .235f, 0, .060f, .070f), R3(s * .1f, .17f, -.004f, .066f, .078f),
            R3(s * .1f, .12f, -.006f, .058f, .072f), R3(s * .1f, .085f, -.004f, .045f, .056f)},
           14, PAINT, sDK * V(1.4f));
      cuff(P, leg, .232f, .204f, .006f, PAINT, sDK * V(1.6f), 18);
      // knee pad: frame, two ribbed cushions
      wrap(P, leg, PI / 2 - .85f, PI / 2 + .85f, .438f, .572f, .017f, PAINT, sDK * V(1.7f), 8, 7);
      for (int k = 0; k < 4; k++)
        wrap(P, leg, PI / 2 - .55f, PI / 2 + .55f, .455f + k * .026f, .477f + k * .026f, .026f, PAINT,
             sGY * V(1.2f), 6, 4, .3f);
      for (float a : {-.95f, .95f})
        wrap(P, leg, PI / 2 + a - .12f, PI / 2 + a + .12f, .490f, .520f, .012f, PAINT, sST, 3, 3, .3f);
    }
    {
      // thigh pocket with flap and strap
      Tag t(P, (e ? B_LEGR : B_LEGL) | KIT);
      wrap(P, leg, out(-.45f), out(.55f), .665f, .815f, .020f, PAINT, V(.72f), 6, 6, .12f);
      wrap(P, leg, out(-.50f), out(.60f), .790f, .835f, .028f, PAINT, V(.80f), 6, 4, .2f);
    }
    {
      Tag t(P, e ? B_LEGR : B_LEGL);
      wrap(P, leg, out(-.06f), out(.12f), .772f, .800f, .034f, PAINT, sST, 3, 3, .3f);
      cuff(P, leg, .752f, .730f, .023f, PAINT, sDK * V(1.4f), 18);
      wrap(P, leg, out(.55f), out(.75f), .727f, .757f, .031f, PAINT, sST, 3, 3, .3f);
    }
    {
      Tag t(P, e ? B_FORER : B_FOREL);
      // wrist device on the left, tool loops on the right
      cuff(P, arm, 1.012f, .985f, .006f, PAINT, sDK * V(1.6f), 16);
      if (!e) {
        wrap(P, arm, .15f, 1.45f, .985f, 1.065f, .024f, PAINT, sDK * V(1.4f), 6, 5);
        wrap(P, arm, .35f, 1.25f, 1.000f, 1.050f, .0285f, GLOW, V(.16f, .55f, .62f) * V(.35f / 16.f), 4, 3,
             .1f);
      } else
        for (int k = 0; k < 3; k++)
          wrap(P, arm, out(-.25f + k * .30f), out(-.05f + k * .30f), .990f, 1.075f, .014f, PAINT,
               k == 1 ? sST : sGY, 3, 5, .3f);
    }
    {
      Tag t(P, (e ? B_ARMR : B_ARML) | MARK);
      wrap(P, arm, out(-.42f), out(.42f), 1.325f, 1.395f, .007f, PAINT, V(1), 5, 5, .1f);
    }
  }
  {
    Tag t(P, B_HIP);
    // belt, buckle, pouches, small box with a lamp
    cuff(P, TORSO, 1.050f, 1.008f, .011f, PAINT, sDK * V(1.6f), 26);
    wrap(P, TORSO, PI / 2 - .22f, PI / 2 + .22f, 1.006f, 1.052f, .019f, PAINT, sST * V(1.3f), 5, 4, .25f);
    wrap(P, TORSO, PI / 2 - .10f, PI / 2 + .10f, 1.016f, 1.042f, .025f, PAINT, sDK, 3, 3, .3f);
    for (float a : {.55f, -.35f, PI + .35f, PI - .50f}) {
      wrap(P, TORSO, a - .26f, a + .26f, .925f, 1.030f, .040f, PAINT, sGY * V(.9f), 5, 5, .14f);
      wrap(P, TORSO, a - .28f, a + .28f, 1.000f, 1.036f, .046f, PAINT, sGY * V(1.2f), 5, 3, .2f);
    }
    wrap(P, TORSO, PI - 1.08f, PI - .66f, .915f, 1.045f, .044f, PAINT, sDK * V(1.5f), 5, 6, .12f);
    V l = TORSO.on(PI - .87f, 1.005f, .047f);
    lathe(P, l, V(-.64f, 0, .77f), {{.008f, 0}, {.006f, .004f}, {0, .005f}}, 8, GLOW,
          V(1, .06f, .03f) * V(2.4f / 16));
  }
  {
    // harness: broad straps over the shoulders with buckles, cross strap, collar ring
    Tag t(P, B_CHEST);
    for (float s : {-1.f, 1.f}) {
      vector<array<float, 2>> way{{.098f, 1.045f}, {.104f, 1.14f}, {.106f, 1.24f}, {.106f, 1.34f},
                                  {.106f, 1.42f},  {.108f, 1.47f}, {.110f, 1.497f}};
      auto z = [&](float x, float y, float f) {
        Ring r = TORSO.at(y);
        float c = min(.98f, x / r.rx);
        return r.c.z + f * r.rz * sqrtf(1 - c * c);
      };
      vector<V> q;
      for (auto& w : way) q.push_back(V(s * w[0], w[1], z(w[0], w[1], 1)));
      q.push_back(V(s * .112f, 1.512f, -.01f));
      for (int k = way.size() - 1; k >= 0; k--)
        q.push_back(V(s * way[k][0], way[k][1], z(way[k][0], way[k][1], -1)));
      for (size_t i = 0; i + 1 < q.size(); i++) {
        V d = norm(q[i + 1] - q[i]), n = norm(cross(d, V(1, 0, 0)));
        if (dot(n, q[i] - V(0, 1.30f, 0)) < 0) n = n * V(-1);
        V w(.021f, 0, 0), a = q[i] - d * V(.004f), b = q[i + 1] + d * V(.004f);
        hull(P,
             {a - w, a + w, b - w, b + w, a - w + n * V(.012f), a + w + n * V(.012f), b - w + n * V(.012f),
              b + w + n * V(.012f)},
             PAINT, sDK * V(1.5f), .003f);
      }
      for (float y : {1.17f, 1.385f})
        block(P, V(s * .105f - .027f, y - .020f, z(.105f, y, 1) + .006f),
              V(s * .105f + .027f, y + .020f, z(.105f, y, 1) + .022f), PAINT, sST, .005f);
    }
    wrap(P, TORSO, PI / 2 - .62f, PI / 2 + .62f, 1.268f, 1.296f, .010f, PAINT, sDK * V(1.5f), 8, 3, .2f);
    skin(P,
         {R3(0, 1.488f, -.004f, .122f, .114f), R3(0, 1.494f, -.004f, .141f, .134f),
          R3(0, 1.516f, -.003f, .146f, .139f), R3(0, 1.540f, -.002f, .143f, .137f),
          R3(0, 1.552f, 0, .126f, .122f)},
         24, PAINT, sDK * V(1.6f));
    skin(P,
         {R3(0, 1.512f, -.003f, .146f, .139f), R3(0, 1.516f, -.003f, .150f, .143f),
          R3(0, 1.526f, -.003f, .150f, .143f), R3(0, 1.530f, -.003f, .145f, .138f)},
         24, PAINT, sST);
    for (int k = 0; k < 6; k++) {
      float a = k * PI / 3 + .52f;
      block(P, V(cosf(a) * .146f - .010f, 1.505f, sinf(a) * .139f - .013f),
            V(cosf(a) * .146f + .010f, 1.537f, sinf(a) * .139f + .007f), PAINT, sGY, .004f);
    }
  }
  return P;
}
// ---- helmets; the head turns about the neck at 1.53
const V HC(0, 1.692f, .004f);
V dome(float a, float e, float r) {
  return HC + V(sinf(a) * cosf(e) * .150f, sinf(e) * .162f, cosf(a) * cosf(e) * .166f) * V(r);
}
void cap(Part& P, float a0, float a1, float e0, float e1, float r, float h, int m, V col, int nu, int nv,
         float rim = .16f) {
  pillow(
      P,
      [&](float u, float v, float d) { return dome(a0 + (a1 - a0) * u, e0 + (e1 - e0) * v, r + d / .16f); },
      h, nu, nv, m, col, rim, 0);
}
// a ridge from the brow over the top to the back, w wide to both sides
void crest(Part& P, float w, float t0, float t1, float r, float h, int m, V col, int nu, int nv,
           float rim = .1f) {
  pillow(
      P,
      [&](float u, float v, float d) {
        float t = t0 + (t1 - t0) * v;
        V n = norm(V((u * 2 - 1) * w, sinf(t), cosf(t)));
        return HC + V(n.x * .150f, n.y * .162f, n.z * .166f) * V(r + d / .16f);
      },
      h, nu, nv, m, col, rim, 0);
}
void ears(Part& P, float R, V c) {
  for (float s : {-1.f, 1.f}) {
    V o(s * .134f, 1.682f, -.010f), x(s, 0, 0);
    lathe(P, o, x,
          {{R * 1.18f, 0},
           {R * 1.16f, .014f},
           {R, .020f},
           {R, .030f},
           {R * .82f, .036f},
           {R * .76f, .028f},
           {R * .40f, .028f},
           {R * .34f, .038f},
           {R * .12f, .041f},
           {0, .041f}},
          18, PAINT, c);
    for (int k = 0; k < 6; k++) {
      float a = k * PI / 3 + .3f;
      V d(0, sinf(a), cosf(a));
      lathe(P, o + d * V(R * .58f) + x * V(.026f), x, {{R * .10f, 0}, {R * .10f, .006f}, {0, .007f}}, 6,
            PAINT, sST);
    }
  }
}
void nape(Part& P, V c) {
  skin(P,
       {R3(0, 1.540f, 0, .104f, .102f), R3(0, 1.562f, .001f, .116f, .116f),
        R3(0, 1.590f, .002f, .126f, .134f), R3(0, 1.612f, .003f, .130f, .142f)},
       22, PAINT, c);
  for (int k = 0; k < 2; k++)
    skin(P,
         {R3(0, 1.553f + k * .017f, .001f, .112f, .111f),
          R3(0, 1.557f + k * .017f, .001f, .124f + k * .005f, .123f + k * .008f),
          R3(0, 1.563f + k * .017f, .001f, .124f + k * .005f, .123f + k * .008f),
          R3(0, 1.567f + k * .017f, .001f, .116f, .116f)},
         22, PAINT, c * V(.7f));
}
Part helmet(int k) {
  Part P;
  auto shell = [&](float e0) {
    Tag t(P, B_HEAD | KIT);
    vector<Ring> q;
    for (int i = 0; i <= 13; i++) {
      float e = PI / 2 - (PI / 2 - e0) * i / 13;
      q.push_back(
          {HC + V(0, sinf(e) * .162f, 0), max(.0005f, cosf(e) * .150f), max(.0005f, cosf(e) * .166f)});
    }
    skin(P, q, 28, PAINT, V(1));
  };
  auto strip = [&](float a0, float a1, float e0, float e1, float r, float w, int m, V c) {
    vector<V> q;
    for (int i = 0; i <= 8; i++) q.push_back(dome(a0 + (a1 - a0) * i / 8, e0 + (e1 - e0) * i / 8, r));
    tube(P, q, w, 6, m, c);
  };
  if (k == 0) {
    // round shell, wide dark visor, brow lamp
    shell(-1.10f);
    {
      Tag t(P, B_HEAD | KIT);
      cap(P, -1.25f, 1.25f, .52f, .80f, 1.0f, .012f, PAINT, V(.95f), 12, 4);
      crest(P, .30f, .86f, 2.35f, 1.0f, .009f, PAINT, V(.95f), 4, 12, .1f);
    }
    {
      Tag t(P, B_HEAD | MARK);
      crest(P, .07f, .90f, 2.30f, 1.05f, .004f, PAINT, V(1), 2, 12, .1f);
    }
    Tag t(P, B_HEAD);
    cap(P, -1.20f, 1.20f, -.70f, .54f, 1.0f, .010f, PAINT, sDK, 14, 9, .10f);
    cap(P, -1.06f, 1.06f, -.58f, .44f, 1.03f, .012f, VISOR, V(.012f), 14, 9, .22f);
    cap(P, -.52f, .52f, -.98f, -.66f, 1.0f, .022f, PAINT, sGY * V(1.4f), 8, 4);
    for (int i = -2; i < 3; i++) strip(i * .13f, i * .13f, -.90f, -.74f, 1.14f, .005f, PAINT, sBL);
    ears(P, .046f, sGY * V(1.3f));
    nape(P, sDK * V(1.4f));
    block(P, V(.108f, 1.772f, .050f), V(.150f, 1.806f, .122f), PAINT, sGY, .008f);
    lathe(P, V(.129f, 1.789f, .118f), V(0, 0, 1), {{.016f, 0}, {.016f, .008f}, {.012f, .009f}}, 10, PAINT,
          sST);
    lathe(P, V(.129f, 1.789f, .119f), V(0, 0, 1), {{.012f, .004f}, {0, .006f}}, 10, GLOW,
          V(1, .94f, .82f) * V(1.2f / 16));
  } else if (k == 1) {
    // hood with a broad brim, cowl round the neck, large discs at the sides
    shell(-1.0f);
    {
      Tag t(P, B_HEAD | KIT);
      // brim: grows out of the brow and shades the visor
      pillow(
          P,
          [&](float u, float v, float d) {
            float a = -1.22f + 2.44f * u, c = cosf(a * 1.05f);
            return dome(a, .74f - .34f * v, 1.02f + v * v * .34f * max(0.f, c) + d / .16f);
          },
          .012f, 14, 7, PAINT, V(1), .12f, 0);
      cap(P, 1.75f, 4.53f, -.95f, .10f, 1.0f, .024f, PAINT, V(.92f), 14, 7);
      crest(P, .42f, .95f, 2.5f, 1.0f, .012f, PAINT, V(.96f), 5, 12, .1f);
    }
    {
      Tag t(P, B_HEAD | MARK);
      pillow(
          P,
          [&](float u, float v, float d) {
            float a = -1.14f + 2.28f * u, c = cosf(a * 1.05f);
            V p = dome(a, .70f - .32f * v, .985f + v * v * .34f * max(0.f, c));
            return p - V(0, d + .004f, 0);
          },
          .003f, 12, 5, PAINT, V(.8f), .10f, 0);
      cap(P, 1.0f, 1.16f, .30f, .95f, 1.03f, .005f, PAINT, V(1), 3, 7, .15f);
      cap(P, -1.16f, -1.0f, .30f, .95f, 1.03f, .005f, PAINT, V(1), 3, 7, .15f);
    }
    Tag t(P, B_HEAD);
    cap(P, -1.14f, 1.14f, -.72f, .46f, .99f, .008f, PAINT, sDK, 14, 9, .10f);
    cap(P, -1.0f, 1.0f, -.60f, .40f, 1.01f, .010f, VISOR, V(.016f, .013f, .010f), 14, 9, .22f);
    cap(P, -.80f, .80f, -1.0f, -.62f, 1.0f, .020f, PAINT, sGY * V(1.5f), 10, 4);
    ears(P, .058f, sGY * V(1.6f));
    skin(P,
         {R3(0, 1.535f, 0, .112f, .110f), R3(0, 1.545f, .003f, .142f, .142f),
          R3(0, 1.570f, .008f, .150f, .156f), R3(0, 1.598f, .010f, .142f, .152f),
          R3(0, 1.610f, .006f, .128f, .140f)},
         24, CLOTH, V(.30f, .29f, .26f), V(1, 0, 0), V(0, 0, 1), .03f);
  } else if (k == 2) {
    // steel mask: narrow amber slit, ribbed mouthpiece, brow band
    shell(-.95f);
    {
      Tag t(P, B_HEAD | KIT);
      cap(P, -1.45f, 1.45f, .26f, .56f, 1.0f, .018f, PAINT, V(.85f), 14, 4);
      cap(P, -.95f, .95f, -.92f, -.12f, 1.0f, .026f, PAINT, V(.8f), 12, 7);
      for (float s : {-1.f, 1.f})
        cap(P, s * 1.10f - .28f, s * 1.10f + .28f, -.75f, .12f, 1.0f, .020f, PAINT, V(.72f), 5, 6);
    }
    Tag t(P, B_HEAD);
    cap(P, -1.0f, 1.0f, -.20f, .34f, 1.0f, .012f, PAINT, sDK, 12, 5, .12f);
    cap(P, -.88f, .88f, -.10f, .24f, 1.03f, .010f, VISOR, V(.20f, .070f, .010f), 12, 5, .25f);
    for (int i = -3; i < 4; i++)
      strip(i * .15f, i * .12f, -.30f, -.80f, 1.165f - .012f * abs(i), .0075f, PAINT, sDK);
    ears(P, .042f, sST * V(.7f));
    nape(P, sDK * V(1.6f));
    for (int i = 0; i < 3; i++)
      strip(2.2f, 4.08f, .55f - i * .32f, .55f - i * .32f, 1.03f, .006f, PAINT, sGY);
  } else {
    // close dark helmet, a thin line of light round the visor, pods over the ears
    shell(-1.05f);
    {
      Tag t(P, B_HEAD | KIT);
      crest(P, .55f, .60f, 2.4f, 1.0f, .012f, PAINT, V(.9f), 6, 12, .1f);
      cap(P, -.75f, .75f, -.95f, -.34f, 1.0f, .018f, PAINT, V(.8f), 10, 5);
    }
    Tag t(P, B_HEAD);
    cap(P, -1.22f, 1.22f, -.34f, .50f, 1.0f, .016f, PAINT, sDK, 14, 7, .12f);
    cap(P, -1.08f, 1.08f, -.24f, .40f, 1.04f, .014f, VISOR, V(.010f, .013f, .018f), 14, 7, .25f);
    strip(-1.0f, 1.0f, .435f, .435f, 1.118f, .0042f, GLOW, LED_C * V(2.2f / 16));
    strip(-1.0f, 1.0f, -.285f, -.285f, 1.118f, .0042f, GLOW, LED_C * V(2.2f / 16));
    ears(P, .050f, sGY);
    for (float s : {-1.f, 1.f}) {
      block(P, V(s * .140f - .016f, 1.72f, -.045f), V(s * .140f + .022f, 1.775f, .040f), PAINT, sGY * V(1.2f),
            .010f);
      tube(P, {V(s * .15f, 1.77f, -.03f), V(s * .152f, 1.86f, -.045f)}, .004f, 5, PAINT, sBL);
      tube(P, {V(s * .150f, 1.65f, .03f), V(s * .128f, 1.60f, .105f), V(s * .060f, 1.585f, .150f)}, .009f, 6,
           PAINT, sDK);
    }
    nape(P, sDK * V(1.5f));
  }
  return P;
}
// the shield a welder folds down; it turns about the ears
Part mask() {
  Part P;
  Tag t(P, B_MASK);
  cap(P, -1.25f, 1.25f, -.95f, .52f, 1.17f, .012f, PAINT, sGY * V(1.1f), 14, 10, .12f);
  cap(P, -.50f, .50f, -.02f, .34f, 1.23f, .012f, PAINT, sDK, 8, 5, .12f);
  cap(P, -.40f, .40f, .04f, .28f, 1.29f, .006f, VISOR, V(.004f, .020f, .012f), 8, 4, .15f);
  cap(P, -.14f, .14f, -.62f, -.44f, 1.23f, .006f, PAINT, cOR * V(.8f), 3, 3, .2f);
  for (float s : {-1.f, 1.f})
    lathe(P, V(s * .168f, 1.700f, .0f), V(s, 0, 0), {{.030f, 0}, {.030f, .016f}, {.020f, .022f}, {0, .022f}},
          12, PAINT, sST);
  return P;
}
// ---- what they wear over the suit
Part kit(int k) {
  Part P;
  auto both = [&](auto f) {
    for (int e = 0; e < 2; e++) {
      const float s = e ? -1 : 1;
      auto out = [s](float a) { return s > 0 ? a : PI - a; };
      f(e, s, e ? flipped(ARM) : ARM, e ? flipped(LEG) : LEG, out);
    }
  };
  if (k == 0) {
    // field dress: chest box with hose, breast pockets, name tag
    {
      Tag t(P, B_CHEST | KIT);
      wrap(P, TORSO, PI / 2 - 1.02f, PI / 2 - .66f, 1.20f, 1.315f, .018f, PAINT, V(.75f), 6, 6);
      wrap(P, TORSO, PI / 2 + .66f, PI / 2 + 1.02f, 1.20f, 1.315f, .018f, PAINT, V(.75f), 6, 6);
    }
    Tag t(P, B_CHEST);
    wrap(P, TORSO, PI / 2 - .38f, PI / 2 + .38f, 1.150f, 1.262f, .052f, PAINT, sGY * V(1.3f), 7, 6, .12f);
    wrap(P, TORSO, PI / 2 - .30f, PI / 2 - .02f, 1.205f, 1.245f, .058f, GLOW,
         V(.45f, .60f, .50f) * V(.22f / 16), 4, 3, .1f);
    for (int i = 0; i < 3; i++) {
      V c = TORSO.on(PI / 2 + .10f + i * .10f, 1.225f, .053f);
      lathe(P, c, V(0, 0, 1), {{.011f, 0}, {.010f, .010f}, {0, .011f}}, 8, PAINT, i == 1 ? cOR : sST);
    }
    vector<V> q;
    for (int i = 0; i <= 10; i++) {
      float u = i / 10.f, a = PI / 2 + .36f + u * 1.0f;
      q.push_back(TORSO.on(a, 1.17f + u * .27f + sinf(u * PI) * -.03f, .045f + .018f * sinf(u * PI)));
    }
    tube(P, q, .013f, 7, PAINT, sBL * V(1.4f));
    for (int i = 1; i < 10; i++)
      lathe(P, q[i], q[i + 1 > 10 ? 10 : i + 1] - q[i], {{.013f, -.003f}, {.0165f, 0}, {.013f, .003f}}, 8,
            PAINT, sDK * V(1.8f));
    wrap(P, TORSO, PI / 2 - .92f, PI / 2 - .66f, 1.325f, 1.385f, .010f, PAINT, V(.55f, .55f, .52f), 4, 4,
         .1f);
  } else if (k == 1) {
    // shells: shoulders, upper arm, forearm, breast, thigh and shin
    both([&](int e, float s, const Limb& arm, const Limb& leg, auto out) {
      {
        Tag t(P, (e ? B_ARMR : B_ARML) | MARK);
        // three overlapping plates over the shoulder
        for (int i = 0; i < 3; i++)
          pillow(
              P,
              [&](float u, float v, float d) {
                float a = -1.25f + 2.5f * u, y = 1.500f - i * .048f - v * .064f;
                return arm.on(out(a), y, .010f + (2 - i) * .006f + d);
              },
              .014f, 9, 5, PAINT, V(1.f - .08f * i), .14f, 0);
      }
      {
        Tag t(P, (e ? B_ARMR : B_ARML) | KIT);
        wrap(P, arm, out(-.85f), out(.85f), 1.262f, 1.335f, .016f, PAINT, V(1), 7, 6);
      }
      {
        Tag t(P, (e ? B_FORER : B_FOREL) | KIT);
        wrap(P, arm, out(-1.0f), out(1.0f), 1.062f, 1.142f, .020f, PAINT, V(1), 8, 6);
        wrap(P, arm, out(-.72f), out(.72f), .975f, 1.058f, .016f, PAINT, V(.92f), 7, 6);
      }
      {
        Tag t(P, e ? B_FORER : B_FOREL);
        lathe(P, arm.on(out(0), 1.168f, 0), V(s, 0, 0),
              {{.040f, 0}, {.040f, .012f}, {.030f, .020f}, {.018f, .020f}, {.014f, .012f}, {0, .012f}}, 14,
              PAINT, sGY * V(1.3f));
      }
      {
        Tag t(P, (e ? B_LEGR : B_LEGL) | KIT);
        wrap(P, leg, PI / 2 - .95f, PI / 2 + .95f, .640f, .850f, .022f, PAINT, V(1), 9, 9);
      }
      {
        Tag t(P, (e ? B_LEGR : B_LEGL) | MARK);
        wrap(P, leg, PI / 2 + s * -.62f, PI / 2 + s * -.50f, .665f, .825f, .027f, PAINT, V(1), 3, 7, .1f);
      }
      {
        Tag t(P, (e ? B_SHINR : B_SHINL) | KIT);
        wrap(P, leg, PI / 2 - .95f, PI / 2 + .95f, .235f, .430f, .024f, PAINT, V(1), 9, 9);
        wrap(P, leg, PI / 2 - .60f, PI / 2 + .60f, .440f, .570f, .038f, PAINT, V(.95f), 8, 7);
      }
      Tag t(P, e ? B_SHINR : B_SHINL);
      wrap(P, leg, PI / 2 - .20f, PI / 2 + .20f, .372f, .388f, .0275f, GLOW, LED_C * V(1.6f / 16), 4, 2, .1f);
    });
    {
      Tag t(P, B_CHEST | KIT);
      for (float s : {-1.f, 1.f})
        wrap(P, TORSO, PI / 2 - s * .10f, PI / 2 - s * 1.02f, 1.285f, 1.445f, .024f, PAINT, V(1), 9, 7);
      for (int i = 0; i < 2; i++)
        wrap(P, TORSO, PI / 2 - .62f, PI / 2 + .62f, 1.105f + i * .080f, 1.178f + i * .080f, .016f, PAINT,
             V(.88f), 9, 5);
    }
    {
      Tag t(P, B_HIP | KIT);
      for (float a : {.0f, PI}) wrap(P, TORSO, a - .60f, a + .60f, .850f, .985f, .052f, PAINT, V(.92f), 8, 6);
    }
    Tag t(P, B_CHEST);
    wrap(P, TORSO, PI / 2 - .14f, PI / 2 + .14f, 1.330f, 1.400f, .036f, PAINT, sDK * V(1.5f), 5, 5);
    V c = TORSO.on(PI / 2, 1.365f, .035f);
    lathe(P, c, V(0, 0, 1), {{.017f, 0}, {.017f, .006f}, {.012f, .008f}}, 12, PAINT, sST);
    lathe(P, c, V(0, 0, 1), {{.012f, .004f}, {0, .006f}}, 12, GLOW, LED_C * V(2.2f / 16));
  } else if (k == 2) {
    // a frame that carries: bars along arms and legs, round joints, a spine of plates
    both([&](int e, float s, const Limb& arm, const Limb& leg, auto out) {
      const V x(s, 0, 0);
      auto joint = [&](V c, float R) {
        lathe(P, c, x,
              {{R, -.006f},
               {R, .012f},
               {R * .86f, .018f},
               {R * .52f, .018f},
               {R * .46f, .010f},
               {R * .24f, .010f},
               {R * .20f, .022f},
               {0, .023f}},
              16, PAINT, sST * V(1.15f));
      };
      auto bar = [&](V a, V b, float w0, float w1) {
        // two rails with holes between them
        V d = norm(b - a), n = norm(cross(d, x));
        for (float q : {-1.f, 1.f})
          hull(P,
               {a + n * V(q * w0) - n * V(.005f), a + n * V(q * w0) + n * V(.005f),
                b + n * V(q * w1) - n * V(.005f), b + n * V(q * w1) + n * V(.005f),
                a + n * V(q * w0) - n * V(.005f) + x * V(.012f),
                a + n * V(q * w0) + n * V(.005f) + x * V(.012f),
                b + n * V(q * w1) - n * V(.005f) + x * V(.012f),
                b + n * V(q * w1) + n * V(.005f) + x * V(.012f)},
               PAINT, sST, .002f);
        for (int i = 0; i < 4; i++) {
          V c = a + (b - a) * V(.14f + i * .24f);
          tube(P, {c - n * V(w0) + x * V(.006f), c + n * V(w0) + x * V(.006f)}, .005f, 6, PAINT,
               sGY * V(1.5f));
        }
        tube(P, {a + (b - a) * V(.06f) + x * V(.016f), a + (b - a) * V(.55f) + x * V(.016f)}, .009f, 8, PAINT,
             sGY);
        tube(P, {a + (b - a) * V(.52f) + x * V(.016f), a + (b - a) * V(.94f) + x * V(.016f)}, .0055f, 8,
             PAINT, V(.40f, .41f, .42f));
      };
      const V A = V(s * .322f, 1.445f, 0), B = V(s * .312f, 1.17f, 0), C = V(s * .300f, .945f, 0),
              H = V(s * .238f, .945f, -.01f), K = V(s * .204f, .505f, 0), F = V(s * .194f, .145f, -.01f);
      {
        Tag t(P, e ? B_ARMR : B_ARML);
        joint(A, .038f);
        bar(A, B, .017f, .015f);
        cuff(P, arm, 1.330f, 1.300f, .008f, PAINT, V(.12f, .055f, .025f), 16);
      }
      {
        Tag t(P, e ? B_FORER : B_FOREL);
        joint(B, .032f);
        bar(B, C, .015f, .012f);
        joint(C, .022f);
        cuff(P, arm, 1.095f, 1.070f, .008f, PAINT, V(.12f, .055f, .025f), 16);
      }
      {
        Tag t(P, B_HIP);
        joint(H, .042f);
        block(P, V(s * .160f - .010f, .925f, -.045f), V(s * .215f + .010f, .965f, .025f), PAINT, sGY, .008f);
      }
      {
        Tag t(P, e ? B_LEGR : B_LEGL);
        bar(H, K, .020f, .017f);
        for (float y : {.835f, .650f}) cuff(P, leg, y, y - .032f, .010f, PAINT, V(.12f, .055f, .025f), 18);
      }
      Tag t(P, e ? B_SHINR : B_SHINL);
      joint(K, .037f);
      bar(K, F, .017f, .014f);
      joint(F, .026f);
      for (float y : {.400f, .275f}) cuff(P, leg, y, y - .028f, .010f, PAINT, V(.12f, .055f, .025f), 18);
    });
    Tag t(P, B_CHEST);
    // girders from the spine to the shoulders, straps across the breast
    for (float s : {-1.f, 1.f}) {
      tube(P,
           {V(s * .05f, 1.43f, -.150f), V(s * .20f, 1.50f, -.115f), V(s * .30f, 1.485f, -.05f),
            V(s * .325f, 1.448f, 0)},
           .013f, 8, PAINT, sST);
      wrap(P, TORSO, PI / 2 - s * .05f, PI / 2 - s * 1.15f, 1.300f, 1.340f, .012f, PAINT,
           V(.12f, .055f, .025f), 8, 3, .2f);
      wrap(P, TORSO, PI / 2 - s * .05f, PI / 2 - s * 1.05f, 1.190f, 1.225f, .012f, PAINT,
           V(.12f, .055f, .025f), 8, 3, .2f);
      block(P, V(s * .055f - .018f, 1.302f, .148f), V(s * .055f + .018f, 1.338f, .172f), PAINT, sST, .004f);
    }
    wrap(P, TORSO, PI / 2 - .30f, PI / 2 + .30f, 1.075f, 1.165f, .020f, PAINT, sGY, 6, 5);
    for (int i = 0; i < 4; i++)
      wrap(P, TORSO, PI / 2 - .20f, PI / 2 + .20f, 1.083f + i * .020f, 1.096f + i * .020f, .026f, PAINT, sDK,
           4, 2, .3f);
  } else {
    // instruments: ribbed shoulders, breast pockets, thick hose to the collar, box at the hip with a coiled lead
    both([&](int e, float s, const Limb& arm, const Limb& leg, auto out) {
      {
        Tag t(P, e ? B_ARMR : B_ARML);
        for (int i = 0; i < 8; i++)
          wrap(P, arm, out(-1.35f), out(1.35f), 1.352f + i * .018f, 1.366f + i * .018f, .013f, PAINT,
               sDK * V(1.7f), 9, 3, .28f);
      }
      {
        Tag t(P, (e ? B_ARMR : B_ARML) | MARK);
        wrap(P, arm, out(.30f), out(.62f), 1.262f, 1.345f, .012f, PAINT, V(1), 4, 6, .2f);
      }
      Tag t(P, e ? B_LEGR : B_LEGL);
      wrap(P, leg, PI / 2 - s * .72f, PI / 2 - s * .50f, .68f, .84f, .010f, PAINT, sGY * V(.9f), 3, 7, .15f);
      V c = leg.on(PI / 2 - s * .12f, .800f, .004f);
      lathe(P, c, V(0, 0, 1), {{.022f, 0}, {.022f, .008f}, {.015f, .012f}, {0, .012f}}, 12, PAINT,
            sDK * V(1.5f));
      block(P, c + V(-.006f, -.055f, -.002f), c + V(.006f, 0, .012f), PAINT, V(.5f), .003f);
    });
    {
      Tag t(P, B_CHEST | KIT);
      for (float s : {-1.f, 1.f}) {
        wrap(P, TORSO, PI / 2 - s * .18f, PI / 2 - s * .62f, 1.120f, 1.235f, .022f, PAINT, V(.85f), 6, 6);
        wrap(P, TORSO, PI / 2 - s * .16f, PI / 2 - s * .64f, 1.210f, 1.250f, .030f, PAINT, V(.92f), 6, 3,
             .2f);
      }
    }
    Tag t(P, B_CHEST);
    wrap(P, TORSO, PI / 2 + .50f, PI / 2 + .76f, 1.330f, 1.420f, .008f, PAINT, V(.6f, .6f, .58f), 4, 5, .1f);
    wrap(P, TORSO, PI / 2 + .52f, PI / 2 + .74f, 1.398f, 1.415f, .010f, PAINT, V(.5f, .05f, .03f), 4, 2, .1f);
    vector<V> q;
    for (int i = 0; i <= 9; i++) {
      float u = i / 9.f;
      q.push_back(V(-.05f - .15f * sinf(u * PI) - .02f * u, 1.515f - .10f * sinf(u * PI * .8f),
                    .135f - .27f * u + .05f * sinf(u * PI)));
    }
    tube(P, q, .021f, 9, PAINT, V(.36f, .36f, .37f));
    for (int i = 0; i < 9; i++)
      for (int j = 0; j < 2; j++)
        lathe(P, q[i] + (q[i + 1] - q[i]) * V(.25f + .5f * j), q[i + 1] - q[i],
              {{.021f, -.006f}, {.027f, -.003f}, {.027f, .003f}, {.021f, .006f}}, 10, PAINT, sGY * V(1.6f));
    Tag t2(P, B_HIP);
    q.clear();
    for (int i = 0; i <= 80; i++) {
      float u = i / 80.f, a = i * PI / 3;
      V c(-.185f - .055f * sinf(u * PI), .90f - .20f * sinf(u * PI), .085f - .17f * u);
      q.push_back(c + V(cosf(a) * .010f, sinf(a) * .004f, sinf(a) * .010f));
    }
    tube(P, q, .0036f, 4, PAINT, sBL);
  }
  return P;
}
// ---- tools: the grip lies in the origin, z points away from the hand, y up
Part tool(int k) {
  Part P;
  Tag t(P, k < 6 ? B_TOOLR : B_TOOLL);
  const V z(0, 0, 1);
  if (k == 0) {  // torch
    lathe(P, V(0, 0, -.055f), z,
          {{0, 0},
           {.016f, .002f},
           {.018f, .012f},
           {.018f, .115f},
           {.030f, .150f},
           {.031f, .200f},
           {.025f, .200f}},
          14, PAINT, sGY);
    for (int i = 0; i < 5; i++)
      lathe(P, V(0, 0, -.035f + i * .018f), z, {{.018f, 0}, {.0205f, .003f}, {.0205f, .008f}, {.018f, .011f}},
            14, PAINT, sDK);
    lathe(P, V(0, 0, -.055f), z, {{.026f, .192f}, {0, .195f}}, 14, GLOW, V(1, .94f, .82f) * V(12 / 16.f));
  } else if (k == 1) {  // welding gun
    tube(P, {V(0, 0, -.06f), V(0, .004f, .05f)}, .017f, 10, PAINT, sDK * V(1.4f));
    block(P, V(-.016f, -.034f, .0f), V(.016f, .012f, .055f), PAINT, sGY, .006f);
    block(P, V(-.005f, -.045f, .012f), V(.005f, -.025f, .035f), PAINT, cOR, .002f);
    tube(P, {V(0, .006f, .05f), V(0, .020f, .11f), V(0, .012f, .165f), V(0, -.004f, .205f)}, .010f, 9, PAINT,
         sST);
    lathe(P, V(0, .000f, .190f), norm(V(0, -.36f, 1)),
          {{.010f, 0}, {.0165f, .006f}, {.0165f, .036f}, {.012f, .046f}, {.008f, .046f}}, 12, PAINT,
          V(.34f, .17f, .07f));
    tube(P, {V(0, -.018f, .238f), V(0, -.024f, .260f)}, .002f, 5, PAINT, V(.5f));
    tube(P, {V(0, 0, -.06f), V(0, -.012f, -.085f), V(.004f, -.040f, -.100f), V(.008f, -.075f, -.098f)}, .010f,
         8, PAINT, sBL * V(1.4f));
  } else if (k == 2) {  // ring spanner; the bolt stands along y at z = .24
    hull(P,
         {V(-.011f, -.004f, -.06f), V(.011f, -.004f, -.06f), V(-.011f, .004f, -.06f), V(.011f, .004f, -.06f),
          V(-.008f, -.004f, .20f), V(.008f, -.004f, .20f), V(-.008f, .004f, .20f), V(.008f, .004f, .20f)},
         PAINT, V(.42f, .43f, .44f), .002f);
    lathe(
        P, V(0, -.009f, .225f), V(0, 1, 0),
        {{.018f, 0}, {.033f, 0}, {.035f, .003f}, {.035f, .015f}, {.033f, .018f}, {.018f, .018f}, {.018f, 0}},
        16, PAINT, V(.42f, .43f, .44f));
    lathe(
        P, V(0, -.007f, -.075f), V(0, 1, 0),
        {{.012f, 0}, {.024f, 0}, {.025f, .003f}, {.025f, .011f}, {.024f, .014f}, {.012f, .014f}, {.012f, 0}},
        14, PAINT, V(.42f, .43f, .44f));
  } else if (k == 3) {  // hand scanner: grip below, head with a ring, small screen
    hull(P,
         {V(-.015f, -.05f, -.020f), V(.015f, -.05f, -.020f), V(-.015f, -.05f, .020f), V(.015f, -.05f, .020f),
          V(-.017f, .035f, -.012f), V(.017f, .035f, -.012f), V(-.017f, .035f, .034f), V(.017f, .035f, .034f)},
         PAINT, sDK * V(1.5f), .006f);
    block(P, V(-.034f, .030f, -.060f), V(.034f, .078f, .105f), PAINT, sGY * V(1.2f), .012f);
    block(P, V(-.026f, .076f, -.048f), V(.026f, .082f, .020f), PAINT, sDK, .003f);
    block(P, V(-.021f, .080f, -.042f), V(.021f, .084f, .014f), GLOW, V(.25f, .85f, .75f) * V(.8f / 16), 0);
    lathe(P, V(0, .054f, .10f), z,
          {{.030f, 0}, {.036f, .010f}, {.036f, .034f}, {.026f, .038f}, {.020f, .020f}, {0, .020f}}, 16, PAINT,
          sST);
    lathe(P, V(0, .054f, .10f), z, {{.026f, .030f}, {.022f, .032f}, {.018f, .026f}}, 16, GLOW,
          LED_C * V(3.0f / 16));
    block(P, V(.034f, .044f, -.03f), V(.042f, .064f, .06f), PAINT, cOR * V(.8f), .003f);
  } else if (k == 4) {  // brush
    hull(P,
         {V(-.011f, -.008f, -.07f), V(.011f, -.008f, -.07f), V(-.011f, .010f, -.07f), V(.011f, .010f, -.07f),
          V(-.013f, -.008f, .08f), V(.013f, -.008f, .08f), V(-.013f, .010f, .08f), V(.013f, .010f, .08f)},
         PAINT, cOR * V(.7f), .005f);
    block(P, V(-.030f, -.012f, .07f), V(.030f, .012f, .22f), PAINT, sGY, .006f);
    for (int i = 0; i < 6; i++)
      for (int j = 0; j < 3; j++)
        block(P, V(-.024f + j * .017f, -.052f, .078f + i * .023f),
              V(-.012f + j * .017f, -.008f, .094f + i * .023f), PAINT, V(.20f, .17f, .12f), 0);
  } else if (k == 5) {  // probe for the ground
    tube(P, {V(-.055f, 0, 0), V(.055f, 0, 0)}, .013f, 9, PAINT, sDK);
    tube(P, {V(0, 0, 0), V(0, 0, .52f)}, .008f, 8, PAINT, sST);
    block(P, V(-.022f, -.022f, .05f), V(.022f, .022f, .15f), PAINT, sGY * V(1.2f), .008f);
    block(P, V(-.014f, .020f, .065f), V(.014f, .025f, .115f), GLOW, V(.25f, .85f, .75f) * V(.7f / 16), 0);
    lathe(P, V(0, 0, .40f), z, {{.008f, 0}, {.014f, .01f}, {.014f, .11f}, {0, .17f}}, 10, PAINT, V(.4f));
    for (int i = 0; i < 4; i++)
      lathe(P, V(0, 0, .17f + i * .05f), z, {{.008f, 0}, {.010f, .002f}, {.010f, .006f}, {.008f, .008f}}, 8,
            PAINT, cOR);
  } else if (k == 6 || k == 8) {  // case hanging from its handle; 8 has glass walls with samples inside
    const bool g = k == 8;
    const float w = g ? .085f : .072f, l = g ? .155f : .195f, h = g ? -.275f : -.29f;
    if (!g) {
      block(P, V(-w, h, -l), V(w, -.06f, l), PAINT, V(.20f, .205f, .20f), .018f);
      for (float x : {-1.f, 1.f})
        for (float q : {-.10f, .10f})
          block(P, V(x * w - .004f, h + .03f, q - .075f), V(x * w + .004f, -.10f, q + .075f), PAINT, V(.16f),
                .003f);
      block(P, V(-w - .004f, -.105f, -.05f), V(w + .004f, -.075f, .05f), PAINT, cOR * V(.7f), .003f);
    } else {
      block(P, V(-w, h, -l), V(w, h + .035f, l), PAINT, V(.5f), .010f);
      block(P, V(-w, -.085f, -l), V(w, -.055f, l), PAINT, V(.5f), .010f);
      block(P, V(-w + .012f, h + .03f, -l + .012f), V(w - .012f, -.08f, l - .012f), GLOW,
            V(.55f, .80f, .70f) * V(.10f / 16), 0);
      for (float x : {-1.f, 1.f})
        for (float q : {-1.f, 0.f, 1.f})
          tube(P, {V(x * (w - .008f), h + .02f, q * (l - .010f)), V(x * (w - .008f), -.07f, q * (l - .010f))},
               .008f, 6, PAINT, sST);
      for (int i = 0; i < 4; i++)
        for (float x : {-1.f, 1.f})
          lathe(P, V(x * (w - .010f), h + .035f, -.105f + i * .07f), V(0, 1, 0),
                {{.012f, 0}, {.012f, .07f}, {.006f, .085f}, {0, .085f}}, 8, PAINT,
                i & 1 ? V(.12f, .25f, .10f) : V(.28f, .16f, .05f));
    }
    for (float q : {-1.f, 1.f})
      for (float x : {-1.f, 1.f})
        for (float y : {h, -.06f})
          block(P, V(x * (w - .012f) - .018f, y - .012f, q * (l - .012f) - .018f),
                V(x * (w - .012f) + .018f, y + .012f, q * (l - .012f) + .018f), PAINT, sDK * V(1.5f), .005f);
    tube(P, {V(0, -.06f, -.075f), V(0, -.004f, -.060f), V(0, -.004f, .060f), V(0, -.06f, .075f)}, .011f, 8,
         PAINT, sDK * V(1.4f));
  } else {  // tablet: held at its left edge, y looks out of the screen
    block(P, V(-.215f, -.010f, -.085f), V(.012f, .010f, .085f), PAINT, sDK * V(1.6f), .008f);
    block(P, V(-.196f, .009f, -.070f), V(-.022f, .0125f, .070f), GLOW, V(.20f, .55f, .70f) * V(.55f / 16), 0);
    for (int i = 0; i < 5; i++)
      block(P, V(-.180f, .012f, -.056f + i * .024f), V(-.105f + .03f * (i % 3), .0135f, -.047f + i * .024f),
            GLOW, V(.75f, .95f, 1.f) * V(1.0f / 16), 0);
    for (float x : {-.208f, .005f})
      for (float q : {-.078f, .078f})
        block(P, V(x - .014f, -.014f, q - .014f), V(x + .014f, .014f, q + .014f), PAINT, sGY, .005f);
  }
  return P;
}
// ---- the yard in front of the machine house: a pipe on trestles being welded, gas on a cart, tool chest, bench, windbreak
Part yard() {
  Part P;
  const V x(1, 0, 0), y(0, 1, 0);
  // trestles
  for (float a : {-1.15f, 1.05f}) {
    for (float z : {-1.f, 1.f})
      for (float q : {-1.f, 1.f})
        tube(P, {V(a + q * .04f, .74f, z * .10f), V(a + q * .16f, -.18f, z * .34f)}, .022f, 8, PAINT,
             cOR * V(.45f));
    for (float z : {-1.f, 1.f})
      tube(P, {V(a - .115f, .24f, z * .25f), V(a + .115f, .24f, z * .25f)}, .014f, 6, PAINT, cOR * V(.45f));
    tube(P, {V(a, .30f, -.235f), V(a, .30f, .235f)}, .014f, 6, PAINT, cOR * V(.45f));
    block(P, V(a - .07f, .715f, -.24f), V(a + .07f, .765f, .24f), PAINT, sGY, .010f);
    for (float z : {-1.f, 1.f})
      hull(P,
           {V(a - .05f, .76f, z * .10f), V(a + .05f, .76f, z * .10f), V(a - .05f, .76f, z * .22f),
            V(a + .05f, .76f, z * .22f), V(a - .05f, .875f, z * .205f), V(a + .05f, .875f, z * .205f)},
           PAINT, sGY * V(1.3f), .008f);
  }
  // the pipe: two lengths, the seam between them, a flange with bolts, a branch
  const float H = .92f, R = .17f;
  lathe(P, V(-1.75f, H, 0), x, {{R - .02f, .02f}, {R - .02f, 0}, {R, 0}, {R, 1.985f}, {R - .008f, 1.997f}},
        30, PAINT, V(.17f, .175f, .18f));
  lathe(P, V(.25f, H, 0), x, {{R - .008f, .003f}, {R, .015f}, {R, 1.30f}}, 30, PAINT, V(.20f, .095f, .05f));
  for (int k = 0; k < 40; k++) {
    float a = k * 2 * PI / 40;
    if (a > .75f && a < 1.15f) continue;  // the part still open
    V d(0, sinf(a), cosf(a));
    lathe(P, V(.25f, H, 0) + d * V(R - .004f), d, {{.013f, 0}, {.010f, .006f}, {0, .008f}}, 6, PAINT,
          V(.22f, .23f, .25f));
  }
  lathe(P, V(1.55f, H, 0), x,
        {{R, 0},
         {R + .10f, 0},
         {R + .105f, .005f},
         {R + .105f, .040f},
         {R + .10f, .045f},
         {R - .02f, .045f},
         {R - .02f, .0f}},
        30, PAINT, V(.24f, .245f, .25f));
  for (int k = 0; k < 8; k++) {
    float a = k * PI / 4 + PI / 8;
    V c(1.55f, H + sinf(a) * .222f, cosf(a) * .222f);
    lathe(P, c, x,
          {{0, -.026f},
           {.018f, -.026f},
           {.018f, 0},
           {.010f, 0},
           {.010f, .045f},
           {.020f, .045f},
           {.020f, .063f},
           {.010f, .065f},
           {.010f, .078f},
           {0, .078f}},
          6, PAINT, V(.40f, .41f, .42f));
  }
  lathe(P, V(-.62f, H, 0), norm(V(0, 1, -.35f)),
        {{.075f, .10f}, {.075f, .33f}, {.115f, .33f}, {.115f, .365f}, {.055f, .365f}, {.055f, .30f}}, 18,
        PAINT, V(.17f, .175f, .18f));
  // chain clamp beside the seam
  skin(P,
       {R3(0, .06f, 0, .172f, .172f), R3(0, .06f, 0, .186f, .186f), R3(0, .035f, 0, .186f, .186f),
        R3(0, .035f, 0, .172f, .172f)},
       24, PAINT, sST);
  for (size_t i = P.size() - 24 * 6; i < P.size(); i++)
    for (MV* v : {&P[i].a, &P[i].b, &P[i].c}) {
      v->p = V(v->p.y, H + v->p.x, v->p.z);
      v->n = V(v->n.y, v->n.x, v->n.z);
    }
  // gas cart
  {
    const V o(-1.95f, 0, .95f);
    for (float a : {-.14f, .14f}) {
      lathe(P, o + V(a, .10f, 0), y,
            {{0, 0},
             {.10f, 0},
             {.115f, .02f},
             {.115f, 1.02f},
             {.095f, 1.12f},
             {.045f, 1.18f},
             {.035f, 1.20f},
             {.035f, 1.23f},
             {.055f, 1.23f},
             {.055f, 1.36f},
             {0, 1.38f}},
            18, PAINT, a < 0 ? V(.05f, .075f, .11f) : V(.24f, .035f, .02f));
      lathe(P, o + V(a, 1.05f, 0), y, {{.115f, 0}, {.118f, .01f}, {.112f, .06f}, {.10f, .09f}}, 18, PAINT,
            V(.45f));
      block(P, o + V(a - .03f, 1.36f, -.09f), o + V(a + .03f, 1.41f, .03f), PAINT, V(.35f, .24f, .10f),
            .006f);
      lathe(P, o + V(a, 1.385f, -.09f), V(0, .3f, -1), {{.034f, 0}, {.034f, .022f}, {.028f, .024f}}, 12,
            PAINT, sST);
      lathe(P, o + V(a, 1.385f, -.09f), V(0, .3f, -1), {{.028f, .020f}, {0, .021f}}, 12, PAINT, V(.6f));
    }
    block(P, o + V(-.32f, .05f, -.16f), o + V(.32f, .09f, .20f), PAINT, sGY, .010f);
    for (float a : {-.30f, .30f}) {
      tube(P, {o + V(a, .08f, .17f), o + V(a, 1.02f, .19f), o + V(a, 1.14f, .30f)}, .016f, 8, PAINT,
           cOR * V(.6f));
      lathe(P, o + V(a + (a > 0 ? .03f : -.09f), .10f, .20f), x,
            {{0, 0}, {.13f, 0}, {.145f, .015f}, {.145f, .045f}, {.13f, .06f}, {0, .06f}}, 18, PAINT, sDK);
    }
    tube(P, {o + V(-.30f, 1.14f, .30f), o + V(.30f, 1.14f, .30f)}, .016f, 8, PAINT, cOR * V(.6f));
    for (float h : {.45f, .90f})
      tube(P,
           {o + V(-.30f, h, .185f), o + V(-.27f, h, -.10f), o + V(0, h, -.14f), o + V(.27f, h, -.10f),
            o + V(.30f, h, .185f)},
           .008f, 6, PAINT, sST);
    for (int k = 0; k < 2; k++) {
      vector<V> q;
      for (int i = 0; i <= 16; i++) {
        float u = i / 16.f;
        V a = o + V(k ? .14f : -.14f, 1.36f, -.12f), b(-.35f + .06f * k, .02f, .55f + .08f * k);
        V p = a + (b - a) * V(u);
        p.y = max(.018f, a.y + (b.y - a.y) * (1 - (1 - u) * (1 - u)) - .10f * sinf(u * PI));
        p.x += .22f * sinf(u * PI * 1.5f) * (k ? 1 : .6f);
        q.push_back(p);
      }
      tube(P, q, .012f, 7, PAINT, k ? V(.20f, .03f, .02f) : V(.03f, .05f, .09f));
    }
  }
  // tool chest with an open drawer and things on top
  {
    const V o(.05f, 0, 1.70f);
    block(P, o + V(-.42f, .10f, -.24f), o + V(.42f, .86f, .24f), PAINT, V(.22f, .055f, .018f), .016f);
    for (int k = 0; k < 4; k++) {
      float h = .15f + k * .17f, d = k == 2 ? .20f : .014f;
      block(P, o + V(-.38f, h, -.24f - d), o + V(.38f, h + .15f, -.20f - d), PAINT, V(.26f, .065f, .02f),
            .008f);
      tube(P, {o + V(-.20f, h + .115f, -.255f - d), o + V(.20f, h + .115f, -.255f - d)}, .009f, 7, PAINT,
           sST);
      if (k == 2)
        block(P, o + V(-.36f, h + .01f, -.40f), o + V(.36f, h + .09f, -.22f), PAINT, sDK * V(1.4f), 0);
    }
    for (float a : {-.36f, .36f})
      for (float b : {-.18f, .18f})
        lathe(P, o + V(a - .02f, .05f, b), x,
              {{0, 0}, {.055f, 0}, {.06f, .01f}, {.06f, .03f}, {.055f, .04f}, {0, .04f}}, 12, PAINT, sDK);
    block(P, o + V(-.42f, .86f, -.24f), o + V(.42f, .885f, .24f), PAINT, sGY, .006f);
    block(P, o + V(-.34f, .885f, -.10f), o + V(-.02f, 1.02f, .14f), PAINT, sGY * V(1.5f), .015f);
    tube(P,
         {o + V(-.30f, 1.01f, .02f), o + V(-.28f, 1.07f, .02f), o + V(-.08f, 1.07f, .02f),
          o + V(-.06f, 1.01f, .02f)},
         .010f, 7, PAINT, sDK);
    for (int k = 0; k < 4; k++)
      tube(P, {o + V(.10f + k * .06f, .895f, -.14f), o + V(.13f + k * .05f, .895f, .10f + .02f * k)}, .009f,
           6, PAINT, k & 1 ? sST : V(.4f));
    lathe(P, o + V(.32f, .885f, .10f), y,
          {{.045f, 0}, {.045f, .10f}, {.038f, .10f}, {.038f, .03f}, {0, .03f}}, 12, PAINT, cOR * V(.7f));
  }
  // bench of planks on steel feet, a box beside it
  {
    const V o(4.0f, 0, 1.15f);
    for (int k = 0; k < 3; k++)
      block(P, o + V(-1.0f, .425f, -.19f + k * .13f), o + V(1.0f, .465f, -.07f + k * .13f), PAINT,
            V(.15f, .115f, .075f) * V(.85f + .15f * k), .008f);
    for (float a : {-.8f, .8f}) {
      block(P, o + V(a - .04f, .385f, -.17f), o + V(a + .04f, .425f, .19f), PAINT, sGY, .006f);
      for (float b : {-.14f, .16f})
        tube(P, {o + V(a, .40f, b), o + V(a, -.15f, b * 1.25f)}, .022f, 8, PAINT, sGY);
    }
    block(P, o + V(1.18f, -.05f, -.20f), o + V(1.62f, .34f, .20f), PAINT, V(.10f, .13f, .12f), .02f);
    block(P, o + V(1.16f, .26f, -.22f), o + V(1.64f, .30f, .22f), PAINT, sGY, .008f);
    lathe(P, o + V(1.32f, .34f, .02f), y,
          {{.045f, 0}, {.048f, .17f}, {.036f, .20f}, {.036f, .24f}, {0, .25f}}, 12, PAINT, sST);
    lathe(P, o + V(1.48f, .34f, -.06f), y,
          {{.030f, 0}, {.034f, .075f}, {.029f, .075f}, {.026f, .02f}, {0, .02f}}, 12, PAINT, cOR * V(.8f));
  }
  // windbreak towards the sea: two frames with orange cloth
  for (int k = 0; k < 2; k++) {
    const float z0 = -1.45f + k * 1.55f, z1 = z0 + 1.46f, X = -2.75f + .16f * k;
    tube(P, {V(X, -.15f, z0), V(X, 1.95f, z0), V(X, 1.95f, z1), V(X, -.15f, z1)}, .022f, 8, PAINT, sGY);
    tube(P, {V(X, .28f, z0), V(X, .28f, z1)}, .014f, 6, PAINT, sGY);
    for (float z : {z0, z1}) tube(P, {V(X, .75f, z), V(X - .55f, -.12f, z)}, .014f, 6, PAINT, sGY);
    for (int i = 0; i < 12; i++) {
      // the cloth hangs in folds
      auto q = [&](int j, float h) {
        return V(X + .018f * sinf(j * 1.9f) * (1.4f - h * .5f), h, z0 + .04f + (z1 - z0 - .08f) * j / 12);
      };
      V a = q(i, .32f), b = q(i + 1, .32f), c = q(i + 1, 1.90f), d = q(i, 1.90f),
        n = norm(cross(b - a, d - a));
      for (float s : {-1.f, 1.f}) {
        V o = n * V(s * .002f), m = n * V(s);
        P.push_back({{a + o, m, .2f}, {b + o, m, .2f}, {c + o, m, .2f}, PAINT, V(.34f, .085f, .015f)});
        P.push_back({{a + o, m, .2f}, {c + o, m, .2f}, {d + o, m, .2f}, PAINT, V(.34f, .085f, .015f)});
      }
    }
  }
  // offcuts and an extinguisher
  lathe(P, V(-.75f, .02f, .95f), V(.3f, .02f, 1),
        {{.045f, 0}, {.06f, 0}, {.06f, .42f}, {.045f, .42f}, {.045f, 0}}, 14, PAINT, V(.18f, .09f, .05f));
  lathe(P, V(1.55f, 0, 1.55f), y,
        {{0, 0}, {.075f, 0}, {.08f, .02f}, {.08f, .40f}, {.05f, .47f}, {.02f, .49f}, {.02f, .53f}, {0, .53f}},
        14, PAINT, V(.36f, .02f, .012f));
  tube(P, {V(1.55f, .50f, 1.55f), V(1.65f, .48f, 1.52f), V(1.66f, .25f, 1.50f)}, .010f, 6, PAINT, sBL);
  return P;
}
// what they carry on their backs
Part pack(int k) {
  Part P;
  if (k == 0) {
    // the big rucksack of the reference
    {
      Tag t(P, B_CHEST | KIT);
      hull(P,
           {V(-.165f, .985f, -.15f), V(.165f, .985f, -.15f), V(-.150f, 1.50f, -.14f), V(.150f, 1.50f, -.14f),
            V(-.165f, 1.00f, -.335f), V(.165f, 1.00f, -.335f), V(-.150f, 1.44f, -.325f),
            V(.150f, 1.44f, -.325f)},
           PAINT, V(.20f), .03f);
      hull(P,
           {V(-.162f, 1.44f, -.14f), V(.162f, 1.44f, -.14f), V(-.162f, 1.44f, -.345f),
            V(.162f, 1.44f, -.345f), V(-.135f, 1.545f, -.16f), V(.135f, 1.545f, -.16f),
            V(-.135f, 1.525f, -.315f), V(.135f, 1.525f, -.315f)},
           PAINT, V(.25f), .026f);
      block(P, V(-.120f, 1.05f, -.385f), V(.120f, 1.28f, -.325f), PAINT, V(.235f), .024f);
      for (float s : {-1.f, 1.f})
        block(P, V(s * .160f, 1.02f, -.30f), V(s * .205f, 1.24f, -.18f), PAINT, V(.22f), .018f);
    }
    Tag t(P, B_CHEST);
    for (float x : {-.085f, .085f}) {
      block(P, V(x - .014f, 1.00f, -.345f), V(x + .014f, 1.50f, -.333f), PAINT, sDK, 0);
      block(P, V(x - .020f, 1.335f, -.352f), V(x + .020f, 1.375f, -.338f), PAINT, cST, .003f);
    }
    lathe(P, V(-.17f, .945f, -.24f), V(1, 0, 0),
          {{0, 0}, {.052f, .002f}, {.056f, .02f}, {.056f, .32f}, {.052f, .338f}, {0, .34f}}, 14, PAINT,
          sDK * V(2.2f));
    lathe(P, V(.10f, 1.40f, -.332f), V(0, 0, -1), {{.012f, 0}, {.010f, .006f}, {0, .007f}}, 8, GLOW,
          V(1, .33f, .04f) * V(4 / 16.f));
  } else if (k == 1) {
    // two bottles in a frame, hose to the collar
    {
      Tag t(P, B_CHEST | KIT);
      for (float x : {-.075f, .075f})
        lathe(P, V(x, .97f, -.215f), V(0, 1, 0),
              {{0, 0},
               {.045f, .004f},
               {.068f, .03f},
               {.070f, .06f},
               {.070f, .40f},
               {.062f, .45f},
               {.035f, .485f},
               {.022f, .49f},
               {.022f, .52f},
               {0, .52f}},
              16, PAINT, V(.42f));
    }
    Tag t(P, B_CHEST);
    block(P, V(-.13f, 1.00f, -.165f), V(.13f, 1.46f, -.135f), PAINT, sDK * V(1.5f), .012f);
    for (float y : {1.08f, 1.32f})
      block(P, V(-.155f, y, -.292f), V(.155f, y + .035f, -.15f), PAINT, sDK, .010f);
    block(P, V(-.045f, 1.455f, -.255f), V(.045f, 1.515f, -.175f), PAINT, cST, .012f);
    tube(P, {V(.03f, 1.50f, -.20f), V(.10f, 1.56f, -.17f), V(.155f, 1.56f, -.07f), V(.135f, 1.525f, .04f)},
         .014f, 8, PAINT, sBL);
    tube(P, {V(-.075f, 1.49f, -.215f), V(-.03f, 1.505f, -.215f)}, .010f, 6, PAINT, cST);
    lathe(P, V(0, 1.21f, -.285f), V(0, 0, -1), {{.012f, 0}, {.010f, .006f}, {0, .007f}}, 8, GLOW,
          V(1, .33f, .04f) * V(4 / 16.f));
  } else if (k == 2) {
    // surveyor: flat case with an aerial, rolled mat, tripod at the side
    {
      Tag t(P, B_CHEST | KIT);
      block(P, V(-.145f, 1.06f, -.27f), V(.145f, 1.44f, -.145f), PAINT, V(.17f, .19f, .18f), .03f);
    }
    Tag t(P, B_CHEST);
    block(P, V(-.10f, 1.10f, -.282f), V(.10f, 1.32f, -.262f), PAINT, sDK * V(1.4f), .008f);
    lathe(P, V(-.20f, 1.50f, -.205f), V(1, 0, 0),
          {{0, 0}, {.058f, .002f}, {.062f, .02f}, {.062f, .38f}, {.058f, .398f}, {0, .40f}}, 14, PAINT,
          cOR * V(.55f));
    for (float x : {-.11f, .11f})
      block(P, V(x - .012f, 1.42f, -.272f), V(x + .012f, 1.57f, -.14f), PAINT, sDK, 0);
    lathe(P, V(-.115f, 1.43f, -.235f), V(0, 1, 0),
          {{.010f, 0}, {.008f, .10f}, {.004f, .14f}, {.003f, .62f}, {0, .62f}}, 6, PAINT, sBL);
    for (int i = 0; i < 3; i++)
      tube(P, {V(.175f, .98f, -.23f + i * .028f), V(.168f, 1.62f, -.22f + i * .018f)}, .010f, 6, PAINT,
           i == 1 ? cOR * V(.8f) : cST);
    lathe(P, V(.05f, 1.38f, -.272f), V(0, 0, -1), {{.012f, 0}, {.010f, .006f}, {0, .007f}}, 8, GLOW,
          V(1, .33f, .04f) * V(4 / 16.f));
  } else {
    // mechanic: small breathing box, coil of cable, spanner
    {
      Tag t(P, B_CHEST | KIT);
      block(P, V(-.10f, 1.16f, -.245f), V(.10f, 1.43f, -.145f), PAINT, V(.40f), .026f);
    }
    Tag t(P, B_CHEST);
    vector<V> q;
    for (int i = 0; i <= 26; i++) {
      float a = i * 2 * PI / 13;
      q.push_back(V(sinf(a) * .125f, 1.16f + cosf(a) * .125f, -.262f - i * .0011f));
    }
    tube(P, q, .012f, 6, PAINT, cOR * V(.75f));
    tube(P, {V(.05f, 1.42f, -.20f), V(.09f, 1.50f, -.17f), V(.13f, 1.53f, -.06f)}, .012f, 6, PAINT, sBL);
    block(P, V(-.165f, .99f, -.165f), V(-.115f, 1.28f, -.142f), PAINT, cST, .006f);
    lathe(P, V(-.06f, 1.37f, -.246f), V(0, 0, -1), {{.012f, 0}, {.010f, .006f}, {0, .007f}}, 8, GLOW,
          V(1, .33f, .04f) * V(4 / 16.f));
  }
  return P;
}
// cab door that swings: 0 the opening behind it, seen while it is open; origin on the hinge at the front edge, +x outwards, z backwards is negative
Part hatchHole() {
  Part P;
  const float z0 = -.90f, z1 = -.04f, y0 = 2.10f, y1 = 4.08f;
  auto sd = [](float z, float y, float o) {
    return V(1.645f - (y - 2.76f) * (y > 2.76f ? .0411f : 0) + o, y, 3.72f + z);
  };
  V n = norm(V(1, .041f, 0));
  // stays inside the black surround of the window
  plate(P,
        {sd(z0, y0, -.02f), sd(z1 - .30f, y0, -.02f), sd(z1, y0 + .45f, -.02f), sd(z1, y1, -.02f),
         sd(z0, y1, -.02f)},
        n * V(.058f), PAINT, cBK * V(.8f), .01f);
  // warm light from the ceiling lamp falls on seat backs and floor
  for (int i = 0; i < 7; i++) {
    float a = y0 + .10f + i * .26f, k = .0045f;
    plate(P,
          {sd(z0 + .07f, a, .040f), sd(z1 - (i < 2 ? .34f - i * .16f : .06f), a, .040f),
           sd(z1 - (i < 1 ? .20f : .06f), a + .262f, .040f), sd(z0 + .07f, a + .262f, .040f)},
          n * V(.002f), GLOW, V(1, .52f, .24f) * V(k), 0);
  }
  return P;
}
Part hatchLeaf() {
  Part P;
  // closed it lies on the flank of the cab; x = 0 is the outside of the wall, the hinge at z = 0
  auto q = [](float z, float y, float x) { return V(x - (y > 2.76f ? (y - 2.76f) * .0411f : 0), y, z); };
  auto pl = [&](vector<array<float, 2>> o, float x, float d, int m, V c, float b) {
    vector<V> v;
    for (auto& p : o) v.push_back(q(p[0], p[1], x));
    plate(P, v, V(d, 0, 0), m, c, b);
  };
  pl({{-.92f, 2.08f}, {-.34f, 2.08f}, {0, 2.55f}, {0, 2.80f}, {-.92f, 2.80f}}, 0, .05f, PAINT, cOR * V(.78f),
     .012f);
  pl({{-.92f, 2.80f}, {0, 2.80f}, {0, 4.10f}, {-.80f, 4.10f}, {-.92f, 3.98f}}, 0, .05f, PAINT, cBK, .012f);
  pl({{-.80f, 3.10f}, {-.12f, 2.95f}, {-.12f, 3.98f}, {-.74f, 3.98f}, {-.80f, 3.90f}}, .048f, .008f, PAINT,
     V(.030f, .036f, .040f), .003f);
  pl({{-.86f, 2.16f}, {-.40f, 2.16f}, {-.08f, 2.60f}, {-.08f, 2.72f}, {-.86f, 2.72f}}, -.012f, .012f, PAINT,
     cGR, .004f);
  pl({{-.86f, 2.90f}, {-.06f, 2.90f}, {-.06f, 4.03f}, {-.78f, 4.03f}, {-.86f, 3.95f}}, -.010f, .010f, PAINT,
     cDK, .004f);
  tube(P, {q(-.78f, 2.42f, .05f), q(-.78f, 2.42f, .10f), q(-.78f, 2.68f, .10f), q(-.78f, 2.68f, .05f)}, .014f,
       6, PAINT, cDK);
  return P;
}
// what is seen through an open door of a building: a dim lit lobby, flat, a finger in front of the wall
Part lobby(float w, float h) {
  Part P;
  block(P, V(-.09f, -.05f, -.10f), V(w + .09f, h + .09f, .012f), PAINT, cDK, .008f);
  block(P, V(0, 0, .0f), V(w, h, .016f), GLOW, V(1, .50f, .22f) * V(.0075f), 0);
  block(P, V(w * .30f, .5f, .012f), V(w * .70f, h * .80f, .018f), GLOW, V(1, .50f, .22f) * V(.014f), 0);
  block(P, V(w * .36f, .62f, .014f), V(w * .64f, h * .76f, .020f), PAINT, cDK, 0);
  block(P, V(w * .2f, h - .24f, .012f), V(w * .8f, h - .16f, .019f), GLOW, V(1, .72f, .42f) * V(.16f), 0);
  return P;
}
// sliding doors of the buildings, one metre wide and high units: x along the wall, z outwards
Part slide(float w, float h) {
  Part P;
  int n = max(2, (int)roundf(h / .62f));
  block(P, V(0, 0, -.045f), V(w, h, .045f), PAINT, cGR * V(1.25f), .012f);
  for (int i = 0; i < n; i++) {
    float a = h * i / n + .035f, b = h * (i + 1) / n - .035f;
    block(P, V(.07f, a, .04f), V(w - .07f, b, .065f), PAINT, i == 0 ? cGR * V(.9f) : cGM * V(.62f), .014f);
    block(P, V(.07f, a, -.065f), V(w - .07f, b, -.04f), PAINT, cGM * V(.55f), .014f);
  }
  float y = min(1.12f, h * .45f);
  block(P, V(.05f, y, .06f), V(w - .05f, y + .10f, .078f), PAINT, cOR * V(.8f), .006f);
  for (float x : {.14f, w - .14f})
    lathe(P, V(x, h - .16f, .062f), V(0, 0, 1), {{.024f, 0}, {.020f, .010f}, {0, .012f}}, 10, GLOW,
          V(1, .33f, .04f) * V(4 / 16.f));
  return P;
}
void people() {
  auto add = [](Part p) {
    PARTS.push_back(p);
    return (int)PARTS.size() - 1;
  };
  CREW.push_back(add(person()));
  for (int k = 0; k < 4; k++) CREW.push_back(add(helmet(k)));
  for (int k = 0; k < 4; k++) CREW.push_back(add(kit(k)));
  for (int k = 0; k < 4; k++) CREW.push_back(add(pack(k)));
  CREW.push_back(add(mask()));
  for (int k = 0; k < 9; k++) CREW.push_back(add(tool(k)));
  HATCH = add(hatchHole());
  add(hatchLeaf());
  LEAF = add(slide(1.9f, 2.66f));
  GATE = add(slide(2.1f, 3.95f));
  LOBBY = add(lobby(1.72f, 2.5f));
  YARD = add(yard());
  V o = YARD_AT;
  o.y = ground(o.x, o.z);
  INST.push_back(
      {YARD, V(cosf(YARD_YAW), 0, sinf(YARD_YAW)), V(0, 1, 0), V(-sinf(YARD_YAW), 0, cosf(YARD_YAW)), o});
}
