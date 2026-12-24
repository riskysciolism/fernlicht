// Coast, part 5: people in protective suits, and the doors that open for them.
// A person stands upright on y = 0, looks along +z and has +x on the left. Every triangle carries the number of the
// limb it hangs on; the page moves the limbs (src/engine/figure.js has the same joints).
#pragma once
#include "kueste_crawler.hpp"
enum { VISOR = 14, CLOTH = 15 };
enum {
  B_HIP = 1,
  B_CHEST,
  B_HEAD,
  B_ARML,
  B_HANDL,
  B_ARMR,
  B_HANDR,
  B_LEGL,
  B_SHINL,
  B_FOOTL,
  B_LEGR,
  B_SHINR,
  B_FOOTR,
  B_TORCH,
  B_CASE,
  SUIT = 32,
  KIT = 64
};
vector<int> CREW;  // parts: body, then the packs
int HATCH = -1, LEAF = -1, GATE = -1, LOBBY = -1;

struct Ring {
  V c;
  float rx, rz;
};
const float BAG = 1.14f;  // how wide the trousers are cut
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
const V sCL(.52f), sDK(.020f, .021f, .023f), sSH(.60f), sBL(.016f);

Part person() {
  Part P;
  auto R3 = [](float x, float y, float z, float rx, float rz) { return Ring{V(x, y, z), rx, rz}; };
  // hips
  {
    Tag t(P, B_HIP | SUIT);
    skin(P,
         {R3(0, .78f, 0, .05f, .05f), R3(0, .81f, 0, .135f, .115f), R3(0, .87f, -.004f, .172f, .138f),
          R3(0, .95f, -.004f, .178f, .140f), R3(0, 1.02f, 0, .170f, .130f), R3(0, 1.10f, 0, .160f, .122f)},
         18, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .018f);
  }
  {
    Tag t(P, B_HIP);
    // belt with pouches
    skin(P,
         {R3(0, .985f, 0, .180f, .142f), R3(0, .990f, 0, .188f, .150f), R3(0, 1.030f, 0, .186f, .148f),
          R3(0, 1.035f, 0, .172f, .134f)},
         18, PAINT, sDK);
    block(P, V(.150f, .90f, -.05f), V(.215f, 1.02f, .06f), PAINT, sDK * V(1.6f), .014f);
    block(P, V(-.215f, .92f, -.02f), V(-.155f, 1.02f, .09f), PAINT, sDK * V(1.6f), .014f);
    block(P, V(-.035f, .985f, .14f), V(.035f, 1.035f, .162f), PAINT, cST, .006f);
  }
  // chest
  {
    Tag t(P, B_CHEST | SUIT);
    skin(P,
         {R3(0, 1.00f, 0, .10f, .08f), R3(0, 1.03f, 0, .172f, .132f), R3(0, 1.09f, .004f, .186f, .146f),
          R3(0, 1.17f, .004f, .192f, .148f), R3(0, 1.26f, .002f, .200f, .148f), R3(0, 1.35f, 0, .205f, .145f),
          R3(0, 1.43f, -.005f, .190f, .132f), R3(0, 1.49f, -.008f, .140f, .112f),
          R3(0, 1.525f, -.008f, .09f, .09f)},
         20, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .016f);
  }
  {
    Tag t(P, B_CHEST);
    // collar ring, harness, box on the chest with a hose
    skin(P,
         {R3(0, 1.49f, 0, .118f, .116f), R3(0, 1.495f, 0, .136f, .134f), R3(0, 1.535f, 0, .138f, .136f),
          R3(0, 1.555f, 0, .124f, .122f)},
         18, PAINT, sDK * V(1.4f));
    for (float s : {-1.f, 1.f}) {
      vector<V> q{V(s * .105f, 1.04f, .140f),  V(s * .112f, 1.18f, .154f), V(s * .112f, 1.32f, .148f),
                  V(s * .108f, 1.43f, .112f),  V(s * .105f, 1.495f, .02f), V(s * .105f, 1.45f, -.112f),
                  V(s * .110f, 1.30f, -.152f), V(s * .112f, 1.06f, -.142f)};
      for (size_t i = 0; i + 1 < q.size(); i++) {
        V d = q[i + 1] - q[i], n = norm(cross(d, V(1, 0, 0)));
        if (dot(n, q[i] - V(0, 1.25f, 0)) < 0) n = n * V(-1);
        hull(P,
             {q[i] - V(.022f, 0, 0), q[i] + V(.022f, 0, 0), q[i + 1] - V(.022f, 0, 0),
              q[i + 1] + V(.022f, 0, 0), q[i] - V(.022f, 0, 0) + n * V(.014f),
              q[i] + V(.022f, 0, 0) + n * V(.014f), q[i + 1] - V(.022f, 0, 0) + n * V(.014f),
              q[i + 1] + V(.022f, 0, 0) + n * V(.014f)},
             PAINT, sDK * V(1.3f), 0);
      }
    }
    block(P, V(-.125f, 1.255f, .150f), V(.125f, 1.285f, .172f), PAINT, sDK * V(1.3f), .004f);
    block(P, V(-.062f, 1.16f, .145f), V(.062f, 1.262f, .196f), PAINT, cGR * V(1.4f), .012f);
    lathe(P, V(-.030f, 1.232f, .193f), V(0, 0, 1), {{.016f, 0}, {.016f, .008f}, {0, .009f}}, 10, PAINT, cST);
    lathe(P, V(.026f, 1.238f, .194f), V(0, 0, 1), {{.007f, 0}, {.005f, .005f}, {0, .006f}}, 8, GLOW,
          V(1, .33f, .04f) * V(3 / 16.f));
    tube(P,
         {V(.05f, 1.18f, .19f), V(.12f, 1.17f, .175f), V(.165f, 1.24f, .13f), V(.150f, 1.40f, .06f),
          V(.10f, 1.50f, .07f)},
         .011f, 6, PAINT, sBL);
  }
  // head: white shell, dark visor in a black frame, ear caps, lamp
  auto shell = [&](float r, float az0, float az1, float e0, float e1, int nu, int nv, int m, V col,
                   float rim) {
    const V c(0, 1.692f, .004f);
    auto pt = [&](float u, float v) {
      float a = az0 + (az1 - az0) * u, e = e0 + (e1 - e0) * v;
      V d(sinf(a) * cosf(e), sinf(e), cosf(a) * cosf(e));
      return MV{c + d * V(.150f * r, .162f * r, .166f * r), norm(d * V(1 / .150f, 1 / .162f, 1 / .166f)),
                .2f};
    };
    for (int i = 0; i < nu; i++)
      for (int j = 0; j < nv; j++) {
        // corners of the opening are cut
        auto w = [&](int a, int b) {
          float u = (float)a / nu, v = (float)b / nv;
          if (rim > 0) {
            float k = min(min(v, 1 - v) / rim, 1.f);
            u = .5f + (u - .5f) * (1 - .22f * (1 - k) * (1 - k));
          }
          return pt(u, v);
        };
        MV a = w(i, j), b = w(i + 1, j), c2 = w(i + 1, j + 1), d = w(i, j + 1);
        if (len(a.p - b.p) > 1e-4f) P.push_back({a, b, c2, m, col});
        if (len(c2.p - d.p) > 1e-4f) P.push_back({a, c2, d, m, col});
      }
  };
  {
    Tag t(P, B_HEAD | KIT);
    shell(1, -PI, PI, -PI / 2 + .35f, PI / 2, 24, 14, PAINT, V(1), 0);
  }
  {
    Tag t(P, B_HEAD);
    shell(1.022f, -1.14f, 1.14f, -.66f, .56f, 14, 8, PAINT, sBL, .30f);
    shell(1.040f, -1.02f, 1.02f, -.56f, .46f, 14, 8, VISOR, V(.012f), .30f);
    skin(P,
         {R3(0, 1.545f, 0, .100f, .100f), R3(0, 1.57f, .002f, .112f, .114f),
          R3(0, 1.60f, .003f, .128f, .138f)},
         18, PAINT, sDK);
    for (float s : {-1.f, 1.f})
      lathe(P, V(s * .138f, 1.675f, -.012f), V(s, 0, 0),
            {{.052f, 0}, {.050f, .020f}, {.036f, .028f}, {.030f, .022f}, {0, .022f}}, 14, PAINT,
            sDK * V(1.3f));
    block(P, V(.122f, 1.745f, .02f), V(.160f, 1.775f, .10f), PAINT, sDK * V(1.4f), .006f);
  }
  // arms
  for (int e = 0; e < 2; e++) {
    float s = e ? -1 : 1, x = s * .228f;
    {
      Tag t(P, (e ? B_ARMR : B_ARML) | SUIT);
      skin(P,
           {R3(x - s * .03f, 1.505f, 0, .03f, .03f), R3(x - s * .012f, 1.492f, 0, .066f, .072f),
            R3(x, 1.45f, 0, .084f, .090f), R3(x, 1.39f, 0, .082f, .088f), R3(x, 1.32f, 0, .072f, .078f),
            R3(x, 1.27f, 0, .078f, .082f), R3(x, 1.22f, 0, .068f, .073f), R3(x, 1.175f, 0, .074f, .078f),
            R3(x, 1.13f, 0, .060f, .064f), R3(x, 1.10f, 0, .02f, .02f)},
           12, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .03f);
    }
    {
      Tag t(P, (e ? B_HANDR : B_HANDL) | SUIT);
      skin(P,
           {R3(x, 1.215f, 0, .02f, .02f), R3(x, 1.195f, 0, .056f, .060f), R3(x, 1.15f, 0, .070f, .074f),
            R3(x, 1.09f, 0, .064f, .067f), R3(x, 1.04f, 0, .068f, .070f), R3(x, .985f, 0, .060f, .062f),
            R3(x, .955f, 0, .048f, .050f)},
           12, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .03f);
    }
    {
      Tag t(P, e ? B_HANDR : B_HANDL);
      skin(P,
           {R3(x, .985f, 0, .052f, .054f), R3(x, .975f, 0, .058f, .060f), R3(x, .925f, 0, .052f, .055f),
            R3(x, .90f, .002f, .038f, .046f), R3(x, .86f, .006f, .036f, .050f),
            R3(x - s * .004f, .815f, .012f, .032f, .046f), R3(x - s * .010f, .775f, .018f, .024f, .034f),
            R3(x - s * .014f, .760f, .02f, .008f, .012f)},
           10, PAINT, sBL * V(1.2f));
      tube(P, {V(x - s * .01f, .875f, .045f), V(x - s * .022f, .835f, .070f), V(x - s * .028f, .800f, .066f)},
           .015f, 6, PAINT, sBL * V(1.2f));
    }
    // arm patch
    Tag t(P, (e ? B_ARMR : B_ARML) | KIT);
    plate(P,
          {V(x + s * .066f, 1.42f, -.035f), V(x + s * .066f, 1.42f, .035f), V(x + s * .064f, 1.35f, .035f),
           V(x + s * .064f, 1.35f, -.035f)},
          V(s * .022f, 0, 0), PAINT, V(.5f), .004f);
  }
  // legs: wide trousers that bag over the boots, knee pads
  for (int e = 0; e < 2; e++) {
    float s = e ? -1 : 1, x = s * .098f;
    {
      Tag t(P, (e ? B_LEGR : B_LEGL) | SUIT);
      skin(P,
           {R3(x, .985f, 0, BAG * .03f, BAG * .03f), R3(x, .955f, 0, BAG * .082f, BAG * .095f),
            R3(x, .90f, 0, BAG * .098f, BAG * .118f), R3(x, .82f, 0, BAG * .100f, BAG * .115f),
            R3(x, .74f, 0, BAG * .092f, BAG * .104f), R3(x, .66f, 0, BAG * .092f, BAG * .100f),
            R3(x, .58f, 0, BAG * .082f, BAG * .090f), R3(x, .53f, 0, BAG * .086f, BAG * .094f),
            R3(x, .475f, 0, BAG * .070f, BAG * .078f), R3(x, .44f, 0, BAG * .02f, BAG * .02f)},
           14, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .025f);
    }
    {
      Tag t(P, (e ? B_SHINR : B_SHINL) | SUIT);
      skin(P,
           {R3(x, .565f, 0, BAG * .02f, BAG * .02f), R3(x, .545f, 0, BAG * .066f, BAG * .072f),
            R3(x, .49f, 0, BAG * .084f, BAG * .090f), R3(x, .42f, -.004f, BAG * .080f, BAG * .090f),
            R3(x, .35f, -.006f, BAG * .086f, BAG * .096f), R3(x, .28f, -.004f, BAG * .082f, BAG * .090f),
            R3(x, .225f, 0, BAG * .090f, BAG * .098f), R3(x, .185f, 0, BAG * .084f, BAG * .092f),
            R3(x, .175f, 0, BAG * .06f, BAG * .066f)},
           14, CLOTH, sCL, V(1, 0, 0), V(0, 0, 1), .03f);
    }
    {
      Tag t(P, e ? B_SHINR : B_SHINL);
      hull(P,
           {V(x - .050f, .56f, .070f), V(x + .050f, .56f, .070f), V(x - .056f, .45f, .072f),
            V(x + .056f, .45f, .072f), V(x - .034f, .545f, .108f), V(x + .034f, .545f, .108f),
            V(x - .038f, .47f, .112f), V(x + .038f, .47f, .112f)},
           PAINT, sDK * V(1.5f), .010f);
      skin(P,
           {R3(x, .22f, 0, .062f, .070f), R3(x, .12f, -.004f, .058f, .070f), R3(x, .07f, -.004f, .05f, .06f)},
           12, PAINT, sBL);
    }
    Tag t(P, e ? B_FOOTR : B_FOOTL);
    hull(P,
         {V(x - .046f, .035f, -.095f), V(x + .046f, .035f, -.095f), V(x - .044f, .115f, -.085f),
          V(x + .044f, .115f, -.085f), V(x - .044f, .130f, .03f), V(x + .044f, .130f, .03f),
          V(x - .054f, .035f, .11f), V(x + .054f, .035f, .11f), V(x - .042f, .085f, .15f),
          V(x + .042f, .085f, .15f), V(x - .034f, .035f, .185f), V(x + .034f, .035f, .185f)},
         PAINT, sBL, .014f);
    hull(P,
         {V(x - .050f, 0, -.095f), V(x + .050f, 0, -.095f), V(x - .052f, .038f, -.105f),
          V(x + .052f, .038f, -.105f), V(x - .060f, 0, .10f), V(x + .060f, 0, .10f),
          V(x - .060f, .038f, .11f), V(x + .060f, .038f, .11f), V(x - .034f, .006f, .185f),
          V(x + .034f, .006f, .185f), V(x - .036f, .040f, .197f), V(x + .036f, .040f, .197f)},
         PAINT, sDK * V(.9f), .006f);
  }
  // torch in the right hand, pointing along the forearm
  {
    Tag t(P, B_TORCH);
    V c(-.228f, .90f, .012f);
    lathe(P, c, V(0, -1, 0),
          {{0, 0}, {.018f, 0}, {.018f, .13f}, {.030f, .155f}, {.030f, .20f}, {.024f, .20f}}, 12, PAINT, cST);
    lathe(P, c, V(0, -1, 0), {{.025f, .194f}, {0, .197f}}, 12, GLOW, V(1, .94f, .82f) * V(12 / 16.f));
  }
  // tool case in the left hand; its own coordinates hang below the grip
  {
    Tag t(P, B_CASE);
    block(P, V(-.075f, -.30f, -.20f), V(.075f, -.06f, .20f), PAINT, cOR * V(.62f), .018f);
    block(P, V(-.079f, -.15f, -.204f), V(.079f, -.13f, .204f), PAINT, sDK, .004f);
    for (float z : {-.12f, .12f})
      block(P, V(-.084f, -.17f, z - .02f), V(.084f, -.11f, z + .02f), PAINT, cST, .004f);
    tube(P, {V(0, -.06f, -.075f), V(0, -.005f, -.062f), V(0, -.005f, .062f), V(0, -.06f, .075f)}, .012f, 6,
         PAINT, sDK);
  }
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
  for (int k = 0; k < 4; k++) CREW.push_back(add(pack(k)));
  HATCH = add(hatchHole());
  add(hatchLeaf());
  LEAF = add(slide(1.9f, 2.66f));
  GATE = add(slide(2.1f, 3.95f));
  LOBBY = add(lobby(1.72f, 2.5f));
}
