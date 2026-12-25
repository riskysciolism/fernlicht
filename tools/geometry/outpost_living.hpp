// Scene "outpost": the living room behind the desk. Mid-century furniture between consoles, rock and a wall of glass.
#pragma once
#include "outpost_room.hpp"
// a lamp that can be switched by a click: glowing body plus its light
void bulb(V a, V b, V c, float e, V at, float k, V lc) {
  bx3(a, b, GLOW, V(0), c * V(e));
  lamp(at, lc, k);
}
const V WARM(1.f, .56f, .24f), WLT(1.f, .50f, .20f);
void legs(const Fm& f, float x, float z, float h, float r = .014f) {
  for (float i : {-1.f, 1.f})
    for (float j : {-1.f, 1.f}) {
      V a = f.w(i * x, h, j * z), b = f.w(i * (x + .04f), 0, j * (z + .04f)), d = b - a;
      lathe(RM, a, d, {{r, 0}, {r * .62f, len(d) - .03f}, {r * .7f, len(d) - .03f}, {r * .6f, len(d)}, {0, len(d)}}, 10, WOOD, cWal);
    }
}
void sofa() {
  // two runs that meet in the corner by the partition; z of the frame points to the back rest
  auto run = [&](Fm f, int n, float w, bool armL, bool armR) {
    float W = n * w * .5f;
    fb(f, V(-W, .10f, -.40f), V(W, .20f, .40f), WOOD, cWald, .010f);
    legs(f, W - .10f, .30f, .11f, .018f);
    for (int i = 0; i < n; i++) {
      float x = -W + (i + .5f) * w;
      soft(Fm{f.w(x, .315f, -.06f), f.x, f.y, f.z}, V(w * .5f - .006f, .115f, .37f), .055f, .030f, 4, 4, LEATHER, cLe);
      Fm b = Fm{f.w(x, .60f, .355f), f.x, f.z * V(-1), f.y};  // back rest: its belly looks at whoever sits there
      float t = .20f;
      b.y = norm(f.z * V(-cosf(t)) + f.y * V(sinf(t)));
      b.z = norm(f.y * V(cosf(t)) + f.z * V(sinf(t)));
      soft(b, V(w * .5f - .006f, .095f, .25f), .055f, .028f, 4, 3, LEATHER, cLe * V(1.06f));
    }
    for (int s = 0; s < 2; s++)
      if (s ? armR : armL) soft(Fm{f.w((s ? 1 : -1) * (W + .085f), .36f, 0), f.x, f.y, f.z}, V(.085f, .22f, .40f), .06f, .014f, 0, 0, LEATHER, cLe * V(.95f));
    ghostF(f, V(-W, .1f, -.42f), V(W, .42f, .42f), atan2f(f.z.x, f.z.z), 0, CONC);
    ghostF(f, V(-W, .42f, .26f), V(W, .84f, .44f), atan2f(f.z.x, f.z.z), 0, CONC);
  };
  run(fm(V(2.62f, 0, -3.55f), 1.5708f), 5, .80f, false, true);
  run(fm(V(2.02f, 0, -.52f), 0), 2, .82f, true, false);
  soft(Fm{V(2.62f, .315f, -1.14f), V(1, 0, 0), V(0, 1, 0), V(0, 0, 1)}, V(.40f, .115f, .40f), .055f, .03f, 4, 4, LEATHER, cLe);
  // cushions and a folded blanket
  auto pil = [&](V c, float yaw, float t, V col) {
    Fm f = fm(c, yaw).lean(-t);
    soft(Fm{f.o, f.x, f.z * V(-1), f.y}, V(.23f, .055f, .23f), .05f, .055f, 0, 0, CLOTH, col, 14);
  };
  pil(V(2.72f, .60f, -2.35f), 1.35f, -.35f, V(.020f, .046f, .070f));
  pil(V(2.66f, .58f, -4.95f), 1.75f, -.40f, V(.020f, .046f, .070f));
  pil(V(2.35f, .58f, -.62f), .25f, -.38f, V(.150f, .062f, .016f));
  fb(fm(V(2.42f, .455f, -3.95f), .1f), V(-.22f, 0, -.16f), V(.22f, .016f, .16f), KEYS, V(.016f), .005f);
}
void table() {
  Fm f = fm(V(.62f, 0, -3.25f), .06f);
  fb(f, V(-.46f, .30f, -.80f), V(.46f, .385f, .80f), WOOD, cWal, .008f);
  fb(f, V(-.42f, .06f, -.74f), V(.42f, .30f, .74f), WOOD, cWald * V(1.3f), .006f);
  for (float s : {-1.f, 1.f})
    for (int i = 0; i < 2; i++) {
      float z0 = -.72f + i * .73f;
      fb(f, V(s * .432f - .012f, .085f, z0), V(s * .432f + .012f, .285f, z0 + .71f), WOOD, cWal * V(.92f), .005f);
      lathe(RM, f.w(s * .444f, .185f, z0 + .355f), f.x * V(s), {{.007f, 0}, {.007f, .012f}, {.014f, .016f}, {.014f, .026f}, {0, .028f}}, 12, GEAR, cBra);
    }
  ghostF(f, V(-.46f, .05f, -.80f), V(.46f, .385f, .80f), .06f, 0, CONC);
  // tray with pot, bowls, books
  lathe(RM, f.w(-.08f, .386f, .34f), V(0, 1, 0), {{0, 0}, {.19f, 0}, {.20f, .018f}, {.192f, .018f}, {.185f, .006f}, {0, .006f}}, 30, KEYS, V(.020f));
  V pot = f.w(-.08f, .392f, .36f);
  lathe(RM, pot, V(0, 1, 0), {{0, 0}, {.040f, 0}, {.052f, .06f}, {.050f, .085f}, {.044f, .085f}, {.043f, .07f}, {0, .07f}}, 20, KEYS, V(.30f, .27f, .22f));
  R r{4242};
  for (int i = 0; i < 26; i++) {
    float a = r() * 6.28f, l = .05f + .10f * r(), e = .3f + r();
    V p = pot + V(0, .07f, 0), q = p + V(cosf(a) * l * .7f, l * e, sinf(a) * l * .7f);
    ball(q, V(.013f, .009f, .013f), LEAF, V(.035f, .075f, .040f), .1f, i + 3, 6);
    tube(RM, {p, q}, .0014f, 4, LEAF, V(.05f, .07f, .03f));
  }
  lathe(RM, f.w(.12f, .386f, -.10f), V(0, 1, 0), {{0, 0}, {.10f, .004f}, {.115f, .022f}, {.108f, .022f}, {.09f, .008f}, {0, .006f}}, 28, KEYS, V(.33f, .30f, .26f));
  mug(f.w(.10f, .390f, -.12f), .034f, .062f, V(.045f, .10f, .11f), 1.2f);
  for (int i = 0; i < 3; i++) {
    Fm b = fm(f.w(-.10f, .386f + i * .024f, -.44f), .06f + .22f * i);
    fb(b, V(-.11f, 0, -.15f), V(.11f, .022f, .15f), i == 1 ? PAPER : KEYS, i == 0 ? V(.10f, .028f, .018f) : i == 1 ? V(.24f, .21f, .15f) : V(.02f, .045f, .05f), .003f);
  }
  // the rug under it
  Fm g = fm(V(.55f, 0, -3.2f), .06f);
  fb(g, V(-1.55f, 0, -1.95f), V(1.55f, .012f, 1.95f), RUG, V(.14f, .05f, .035f), .003f);
  for (int i = 0; i < 88; i++)
    for (float s : {-1.f, 1.f}) fb(g, V(-1.53f + i * .035f, .001f, s * 1.985f - .035f), V(-1.516f + i * .035f, .006f, s * 1.985f + .035f), CLOTH, V(.30f, .26f, .19f), 0);
}
void chair(V o, float yaw) {
  Fm f = fm(o, yaw);
  for (int i = 0; i < 5; i++) {
    float a = i * 1.25664f;
    V e = f.w(cosf(a) * .29f, .055f, sinf(a) * .29f);
    bar(f.w(0, .085f, 0), e, V(0, 1, 0), .016f, .013f, GEAR, V(.42f), .005f);
    lathe(RM, e - V(0, .055f, 0) - f.x * V(.012f), f.x, {{0, 0}, {.026f, 0}, {.026f, .024f}, {0, .024f}}, 12, KEYS, cK);
  }
  lathe(RM, f.w(0, .07f, 0), V(0, 1, 0), {{.030f, 0}, {.030f, .08f}, {.017f, .09f}, {.017f, .33f}, {.06f, .35f}, {0, .36f}}, 14, GEAR, V(.40f));
  soft(Fm{f.w(0, .47f, 0), f.x, f.y, f.z}, V(.25f, .045f, .24f), .04f, .02f, 1, 5, LEATHER, V(.20f, .185f, .155f), 12);
  Fm b = fm(f.w(0, .80f, .285f), yaw).lean(.16f);
  soft(Fm{b.o, b.x, b.z * V(-1), b.y}, V(.245f, .038f, .33f), .035f, .018f, 1, 6, LEATHER, V(.20f, .185f, .155f), 12);
  for (float s : {-1.f, 1.f}) {
    tube(RM, {f.w(s * .26f, .47f, .16f), f.w(s * .30f, .66f, .14f), f.w(s * .30f, .67f, -.14f), f.w(s * .26f, .47f, -.13f)}, .011f, 7, GEAR, V(.42f));
    fb(f, V(s * .30f - .022f, .672f, -.14f), V(s * .30f + .022f, .69f, .13f), LEATHER, V(.03f), .006f);
  }
  ghostF(f, V(-.26f, 0, -.25f), V(.26f, .5f, .3f), yaw);
}
// tall cabinet with glowing line displays, as in the second picture
void rack(const Fm& f, float w, float h, int seed, vector<array<float, 5>> sc, float dens = 1) {
  fb(f, V(-w, 0, 0), V(w, h, .3f), GEAR, cG * V(1.1f), .008f);
  fb(f, V(-w + .012f, .012f, -.004f), V(w - .012f, h - .012f, .004f), GEAR, cG * V(.75f), .002f);
  Fm g = f.at(0, 0, -.004f);
  float low = h;
  for (auto& s : sc) {
    // sunk screen with a raised rim
    fb(g, V(s[0] - s[2] - .012f, s[1] - s[3] - .012f, -.007f), V(s[0] + s[2] + .012f, s[1] + s[3] + .012f, .002f), KEYS, V(.020f, .024f, .026f), .004f);
    screen(g, V(s[0], s[1], -.0082f), s[2], s[3], s[4]);
    low = min(low, s[1] - s[3]);
  }
  screws(Fm{g.w(0, h / 2, 0), g.x, g.y, g.z}, w - .02f, h / 2 - .02f);
  if (dens > 0 && low > .09f) panel(Fm{g.w(0, (low - .02f) / 2, 0), g.x, g.y, g.z}, w - .03f, (low - .02f) / 2 - .012f, seed, dens);
}
void station() {
  // ---- work place at the back wall
  float z = ZB + .02f;
  Fm f = fm(V(-.35f, 0, z), 3.14159265f);  // z of the frame points into the wall, x to the right of whoever sits there
  fb(f, V(-1.35f, .70f, -.86f), V(1.35f, .745f, 0), GEAR, V(.036f), .010f);
  fb(f, V(-1.36f, .694f, -.885f), V(1.36f, .750f, -.855f), WOOD, cWal, .008f);
  for (float s : {-1.f, 1.f}) {
    fb(f, V(s * 1.05f - .26f, .05f, -.80f), V(s * 1.05f + .26f, .70f, -.05f), GEAR, cG * V(.9f), .010f);
    for (int i = 0; i < 3; i++) fb(f, V(s * 1.05f - .24f, .075f + i * .208f, -.815f), V(s * 1.05f + .24f, .265f + i * .208f, -.79f), GEAR, cG * V(1.2f), .006f);
  }
  ghostF(f, V(-1.36f, .05f, -.88f), V(1.36f, .745f, 0), 0);
  rack(fm(f.w(-.98f, .75f, -.36f), 3.14159265f), .36f, .98f, 201, {{-.17f, .78f, .13f, .11f, 10}, {.17f, .78f, .13f, .11f, 11}, {-.17f, .47f, .13f, .13f, 12}, {.17f, .47f, .13f, .13f, 13}});
  rack(fm(f.w(.98f, .75f, -.36f), 3.14159265f), .36f, .98f, 202, {{0, .68f, .27f, .22f, 14}, {-.17f, .30f, .12f, .09f, 11}, {.15f, .30f, .14f, .09f, 10}});
  rack(fm(f.w(0, 1.34f, -.40f), 3.14159265f), .60f, .42f, 203, {{-.36f, .23f, .17f, .13f, 13}, {.02f, .23f, .16f, .13f, 12}, {.39f, .23f, .15f, .13f, 15}});
  fb(f, V(-.60f, .75f, -.30f), V(.60f, 1.34f, 0), GEAR, cG * V(.7f));
  monitor(f.w(-.25f, 1.05f, -.42f), 3.14159265f, .02f, .20f, .145f, 21);
  monitor(f.w(.26f, 1.05f, -.42f), 3.14159265f, .02f, .20f, .145f, 22);
  Fm c = fm(f.w(0, .75f, -.62f), 3.14159265f);
  wedge(c, .46f, .02f, .07f, .11f, GEAR, cGd * V(1.6f), .006f);
  Fm h = fm(c.w(0, .045f, 0), 3.14159265f).lean(1.346f).at(0, 0, -.004f);
  keys(h, V(-.17f, .085f, 0), 18, 6, .0190f, .0230f, V(.035f), cAmb * V(1.6f), .16f, 31);
  panel(Fm{h.w(-.32f, 0, 0), h.x, h.y, h.z}, .125f, .10f, 32, 1.4f);
  panel(Fm{h.w(.32f, 0, 0), h.x, h.y, h.z}, .125f, .10f, 33, 1.4f);
  mug(f.w(.66f, .752f, -.70f), .034f, .075f, V(.16f, .055f, .02f), 2.f);
  ghostF(f, V(-1.35f, .75f, -.40f), V(1.35f, 1.75f, 0), 0);
  // light over it: a long lamp under the shelf, two spots
  fb(f, V(-1.2f, 1.82f, -.52f), V(1.2f, 1.86f, 0), WOOD, cWal, .006f);
  fb(f, V(-.42f, 1.785f, -.50f), V(.42f, 1.822f, -.42f), GEAR, cG, .006f);
  bulb(f.w(-.38f, 1.776f, -.485f), f.w(.38f, 1.786f, -.435f), WARM, 8.f, f.w(0, 1.70f, -.52f), 1.35f, WLT);
  // books and boxes on the shelf
  R r{5150};
  for (float x = -1.15f; x < 1.12f;) {
    float w = .016f + .026f * r(), hh = .15f + .11f * r();
    if (r() < .10f) {
      x += .07f + .1f * r();
      continue;
    }
    V cs[] = {V(.11f, .032f, .020f), V(.020f, .055f, .062f), V(.17f, .115f, .045f), V(.032f, .034f, .036f), V(.20f, .185f, .15f), V(.045f, .060f, .032f)};
    fb(f, V(x, 1.86f, -.30f), V(x + w, 1.86f + hh, -.08f), r() < .7f ? CLOTH : PAPER, cs[(int)(r() * 5.99f)], .002f);
    x += w + .0015f;
  }
  // ---- consoles along the left wall, sloped desks with cabinets above
  Fm g = fm(V(WL + .02f, 0, -5.1f), -1.5707963f);  // x of the frame runs towards the back of the room... seen from the room, to the right
  for (int i = 0; i < 3; i++) {
    float x = -1.12f + i * 1.12f;
    Fm q = g.at(x, 0, 0);
    // foot, sloped desk, cabinet
    fb(q, V(-.55f, 0, -.72f), V(.55f, .62f, 0), GEAR, cG, .010f);
    fb(q, V(-.52f, .05f, -.732f), V(.52f, .57f, -.71f), GEAR, cG * V(.7f), .004f);
    {
      Fm l = q.at(0, .31f, -.733f);
      if (i != 1) {
        fb(l, V(-.42f, -.20f, -.008f), V(-.02f, .20f, .002f), KEYS, V(.02f), .004f);
        screen(l, V(-.22f, 0, -.0095f), .185f, .185f, 14 + (i & 1));
        fb(l, V(.06f, -.15f, -.006f), V(.44f, .16f, .002f), KEYS, V(.02f), .004f);
        screen(l, V(.25f, 0, -.0075f), .175f, .140f, i ? 23 : 11);
      } else {
        for (int k = 0; k < 7; k++) fb(l, V(-.40f, -.19f + k * .055f, -.004f), V(.40f, -.165f + k * .055f, .001f), KEYS, V(.012f), 0);
      }
    }
    vector<V> w;
    for (float s : {-.55f, .55f}) {
      w.push_back(q.w(s, .62f, -.72f));
      w.push_back(q.w(s, .62f, 0));
      w.push_back(q.w(s, .72f, -.72f));
      w.push_back(q.w(s, 1.10f, -.34f));
      w.push_back(q.w(s, 1.10f, 0));
    }
    hull(RM, w, GEAR, cG * V(1.05f), .008f);
    Fm sl = fm(q.w(0, .91f, -.53f), -1.5707963f).lean(.785f).at(0, 0, -.004f);
    fb(sl, V(-.52f, -.245f, -.002f), V(.52f, .245f, .004f), GEAR, cG * V(.7f), .002f);
    fb(sl, V(-.16f, -.04f, -.008f), V(.16f, .225f, .0f), KEYS, V(.02f), .004f);
    screen(sl, V(0, .092f, -.0095f), .145f, .118f, 10 + (i * 2 + 1) % 5);
    keys(sl.at(0, 0, -.003f), V(-.15f, -.070f, 0), 12, 6, .025f, .026f, V(.03f), cAmb * V(2.6f), .45f, 300 + i);
    panel(Fm{sl.w(-.34f, 0, -.003f), sl.x, sl.y, sl.z}, .155f, .225f, 310 + i, 1.2f);
    panel(Fm{sl.w(.34f, 0, -.003f), sl.x, sl.y, sl.z}, .155f, .225f, 320 + i, 1.2f);
    rack(q.at(0, 1.10f, -.30f), .55f, .86f, 330 + i, {{-.27f, .50f, .20f, .26f, 12.f + i}, {.27f, .50f, .20f, .26f, 14.f - i}}, .9f);
    // shaded lamp on top
    fb(q, V(-.30f, 2.02f, -.42f), V(.30f, 2.05f, -.20f), GEAR, cG, .006f);
  }
  ghostF(g, V(-1.7f, 0, -.72f), V(1.7f, .80f, 0), -1.5707963f);
  ghostF(g, V(-1.7f, .80f, -.32f), V(1.7f, 1.98f, 0), -1.5707963f);
  bulb(g.w(-.75f, 2.008f, -.40f), g.w(.75f, 2.018f, -.26f), WARM, 7.f, g.w(0, 1.90f, -.62f), 1.25f, WLT);
  // light from the many amber screens
  lamp(g.w(-.7f, 1.35f, -.75f), V(1, .52f, .12f), .30f, 0);
  lamp(g.w(.7f, .42f, -1.0f), V(1, .52f, .12f), .30f, 0);
  lamp(f.w(-.7f, 1.35f, -.70f), V(1, .52f, .12f), .22f, 0);
  chair(V(-.18f, 0, -5.62f), 3.35f);
}
void sideboard() {
  Fm f = fm(V(WL + .25f, 0, -1.72f), -1.5707963f);
  fb(f, V(-.98f, .20f, -.22f), V(.98f, .70f, .22f), WOOD, cWal, .006f);
  fb(f, V(-.95f, .225f, -.226f), V(.95f, .675f, -.21f), KEYS, V(.008f), 0);
  for (int i = 0; i < 4; i++) {
    float x = -.935f + i * .47f;
    fb(f, V(x, .235f, -.232f), V(x + .458f, .665f, -.215f), WOOD, cWal * V(i & 1 ? 1.12f : .92f), .003f);
    fb(f, V(x + (i & 1 ? .03f : .40f), .40f, -.245f), V(x + (i & 1 ? .045f : .415f), .50f, -.228f), GEAR, cBra, .003f);
  }
  legs(f, .82f, .15f, .20f, .016f);
  ghostF(f, V(-.98f, 0, -.22f), V(.98f, .70f, .22f), -1.5707963f, 0, CONC);
  // record player
  fb(f, V(-.72f, .70f, -.17f), V(-.24f, .765f, .17f), WOOD, cWald * V(1.4f), .006f);
  lathe(RM, f.w(-.52f, .765f, 0), V(0, 1, 0), {{0, 0}, {.150f, 0}, {.150f, .012f}, {.147f, .014f}, {.050f, .014f}, {.050f, .0155f}, {.004f, .0155f}, {.004f, .024f}, {0, .024f}}, 40, KEYS, V(.010f));
  lathe(RM, f.w(-.52f, .7806f, 0), V(0, 1, 0), {{.049f, 0}, {.006f, .0004f}}, 24, PAPER, V(.45f, .14f, .03f));
  tube(RM, {f.w(-.32f, .80f, .11f), f.w(-.325f, .80f, .02f), f.w(-.40f, .79f, -.10f)}, .0045f, 6, GEAR, V(.5f));
  lathe(RM, f.w(-.32f, .765f, .11f), V(0, 1, 0), {{.022f, 0}, {.022f, .02f}, {.010f, .024f}, {.010f, .045f}, {0, .046f}}, 14, GEAR, V(.4f));
  // table lamp with a paper shade; its light can be switched
  V l = f.w(.62f, .70f, .02f);
  lathe(RM, l, V(0, 1, 0), {{0, 0}, {.075f, 0}, {.075f, .012f}, {.03f, .02f}, {.055f, .10f}, {.062f, .15f}, {.045f, .21f}, {.012f, .24f}, {.010f, .30f}, {0, .30f}}, 26, KEYS, V(.035f, .095f, .10f));
  lathe(RM, l + V(0, .25f, 0), V(0, 1, 0), {{.150f, 0}, {.105f, .20f}, {.103f, .20f}, {.148f, 0}}, 30, GLOW, V(1.f, .50f, .19f) * V(.30f));
  cyl(l + V(0, .29f, 0), l + V(0, .36f, 0), .030f, GLOW, V(0), WARM * V(7));
  lamp(l + V(0, .50f, 0), WLT, .85f);
  // globe, vase, a framed picture leaning on the wall
  lathe(RM, f.w(.12f, .70f, .02f), V(0, 1, 0), {{0, 0}, {.05f, 0}, {.035f, .03f}, {.022f, .10f}, {.030f, .17f}, {.024f, .19f}, {.018f, .19f}, {0, .15f}}, 22, KEYS, V(.24f, .085f, .03f));
  tube(RM, {f.w(.12f, .88f, .02f), f.w(.14f, 1.05f, .03f), f.w(.21f, 1.20f, .05f)}, .0025f, 5, LEAF, V(.10f, .06f, .03f));
  tube(RM, {f.w(.12f, .88f, .02f), f.w(.09f, 1.08f, .0f), f.w(.03f, 1.16f, .02f)}, .0022f, 5, LEAF, V(.10f, .06f, .03f));
}
void hearth() {
  R r{777123};
  // the rock the house is built against comes through at the back
  for (int i = 0; i < 46; i++) {
    float u = r(), x = 1.42f + u * 1.95f, h = 1.55f + .8f * sinf(u * 5 + 1), y = r() * h, s = .20f + .26f * r();
    float z = ZB + .10f + (1 - y / 2.4f) * .55f * r() + .05f;
    if (fabsf(x - 2.02f) < .36f + s * .6f && y < .86f && z > ZB + .1f) continue;
    float k = .055f + .045f * r();
    ball(V(x, y, z), V(s * (1 + .4f * r()), s * (.65f + .4f * r()), s * .85f), ROCK, V(k * 1.02f, k * .98f, k * .90f), .32f, 400 + i, 16);
  }
  for (int i = 0; i < 9; i++) {
    // stones around the fire place
    float a = 3.14159f * (i + .5f) / 9;
    ball(V(2.02f - cosf(a) * .40f, .10f + sinf(a) * .62f, ZB + .74f), V(.14f, .13f, .17f), ROCK, V(.075f, .070f, .062f) * V(.8f + .4f * r()), .3f, 470 + i, 14);
  }
  fb(fm(V(0), 0), V(1.45f, 0, ZB), V(3.0f, .075f, ZB + 1.05f), ROCK, V(.06f, .057f, .052f), .02f);
  fb(fm(V(0), 0), V(1.66f, .07f, ZB + .05f), V(2.38f, .75f, ZB + .20f), ROCK, V(.012f), .01f);
  for (int i = 0; i < 26; i++) {
    float a = r() * 6.28f, q = sqrtf(r()) * .20f;
    ball(V(2.02f + cosf(a) * q * 1.2f, .105f + .05f * (1 - q * 5) + .02f * r(), ZB + .58f + sinf(a) * q * .7f), V(.045f, .034f, .040f), i % 3 ? ROCK : GLOW, i % 3 ? V(.018f, .012f, .010f) : V(1.f, .22f, .03f) * V(.6f + 2.4f * r()), .3f, 500 + i, 8);
  }
  for (int i = 0; i < 4; i++) {
    float a = -.5f + i * .4f;
    V c(2.02f, .17f + .03f * i, ZB + .58f), d(cosf(a) * .22f, .03f, sinf(a) * .12f);
    lathe(RM, c - d, d, {{0, 0}, {.034f, 0}, {.036f, .1f}, {.032f, 2 * len(d)}, {0, 2 * len(d)}}, 9, ROCK, V(.022f, .014f, .010f));
  }
  bx3(V(1.86f, .115f, ZB + .52f), V(2.18f, .135f, ZB + .64f), GLOW, V(0), V(1.f, .30f, .05f) * V(5));
  lamp(V(2.02f, .42f, ZB + .92f), V(1, .30f, .06f), .62f);
  box(V(1.35f, 0, ZB), V(3.3f, 1.6f, ZB + .35f), CONC, V(.1f));
  S.back().gh = 1;
}
void plant(V o, float h, int n, int seed, V col) {
  R r{(uint32_t)seed};
  for (int i = 0; i < 5; i++) r();
  lathe(RM, o, V(0, 1, 0), {{0, 0}, {.13f, 0}, {.175f, .26f}, {.180f, .30f}, {.160f, .30f}, {.155f, .26f}, {0, .26f}}, 26, KEYS, V(.055f, .056f, .055f));
  for (int k = 0; k < 9; k++) {
    float a = k * 2.4f + r(), sp = .10f + .30f * r();
    vector<V> st;
    for (int i = 0; i <= 5; i++) {
      float t = i / 5.f;
      st.push_back(o + V(cosf(a) * sp * t * t + .03f * cosf(a), .25f + (h * (.72f + .35f * r()) - .25f) * t, sinf(a) * sp * t * t + .03f * sinf(a)));
    }
    tube(RM, st, .0045f, 5, LEAF, V(.055f, .045f, .025f));
    for (int j = 0; j < n; j++) {
      float t = .22f + .78f * sqrtf(r());
      int s = min(4, (int)(t * 5));
      V p = st[s] + (st[s + 1] - st[s]) * V(t * 5 - s);
      float b = r() * 6.283f, l = .07f + .085f * r(), dr = -.25f + .75f * r();
      V d = norm(V(cosf(b), dr, sinf(b))), w = norm(cross(d, V(0, 1, 0))), nn = norm(cross(w, d));
      // a leaf folded along its middle: four triangles
      V m0 = p + d * V(.018f), tip = m0 + d * V(l) - V(0, l * .30f, 0), mid = m0 + d * V(l * .48f) + V(0, l * .02f, 0);
      V c = col * V(.65f + .7f * r());
      for (float q : {-1.f, 1.f}) {
        V e = mid + w * V(q * l * .30f) + nn * V(l * .10f), n2 = norm(cross(e - m0, mid - m0));
        if (n2.y < 0) n2 = n2 * V(-1);
        RM.push_back({{m0, n2, .1f}, {mid, n2, .1f}, {e, n2, .1f}, LEAF, c});
        RM.push_back({{mid, n2, .1f}, {tip, n2, .1f}, {e, n2, .1f}, LEAF, c});
      }
    }
  }
}
void floorLamp() {
  // arc lamp over the end of the sofa
  V o(3.02f, 0, -5.95f);
  lathe(RM, o, V(0, 1, 0), {{0, 0}, {.16f, 0}, {.16f, .03f}, {.02f, .045f}, {0, .045f}}, 28, KEYS, V(.03f));
  vector<V> q;
  for (int i = 0; i <= 12; i++) {
    float t = i / 12.f;
    q.push_back(o + V(-.95f * t * t, .04f + 1.95f * sinf(t * 1.75f) / sinf(1.5708f), .25f * t));
  }
  tube(RM, q, .009f, 9, GEAR, cBra);
  V e = q.back();
  lathe(RM, e + V(0, .02f, 0), V(0, -1, 0), {{0, -.02f}, {.03f, -.01f}, {.10f, .05f}, {.155f, .14f}, {.16f, .19f}, {.154f, .19f}, {.148f, .14f}, {.09f, .055f}, {0, .02f}}, 34, GEAR, cBra * V(.9f));
  cyl(e + V(0, -.13f, 0), e + V(0, -.07f, 0), .045f, GLOW, V(0), WARM * V(9));
  lamp(e + V(0, -.36f, 0), WLT, 1.5f);
}
void living() {
  sofa();
  table();
  station();
  sideboard();
  hearth();
  plant(V(1.22f, 0, -6.55f), 1.75f, 46, 90210, V(.030f, .085f, .038f));
  plant(V(3.0f, .0f, -6.5f), 1.05f, 30, 8123, V(.036f, .080f, .030f));
  floorLamp();
}
