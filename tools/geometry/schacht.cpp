// Scene "schacht": a waterfall in an abandoned industrial shaft.
#include "kit.hpp"
// the broken conduit: a giant stepped ring around an open mouth, torn plates and loose cables behind it
void openring() {
  R r{4711};
  for (int i = 0; i < 5; i++) r();
  const float cr = 64, cy = 18.8f;
  auto hoop = [&](float d, float ra, float hw, float th, int n, V c, float gap) {
    for (int k = 0; k < n; k++) {
      float a = (k + .5f) * 360 / n * D;
      float o = (r() - .5f) * gap;
      sg(d * D, cr - sinf(a) * (ra + o), cy + cosf(a) * (ra + o), hw, th,
         (ra + th) * tanf(3.14159265f / n) * .99f, a, CONC, c * V(.8f + .35f * r()));
      S.back().gh = 1;
    }
    float f = min(.28f, min(hw, th) * .45f), i0 = ra - th, o0 = ra + th;
    V t(-sinf(d * D), 0, cosf(d * D));
    turn(pol(d * D, cr, cy), t, V(0, 1, 0), {{o0, -hw, f}, {o0, hw, f}, {i0, hw, f}, {i0, -hw, f}}, true, 0,
         6.2831853f, n * 4 > 64 ? 64 + n % 2 : 64, n, n == 16 || th > 1 ? CONC : METAL, c, .4f);
  };
  hoop(274.4f, 7.3f, 2.0f, 1.0f, 16, co, .1f);
  hoop(276.4f, 9.1f, 1.5f, 2.1f, 24, dk * V(1.3f), .25f);
  hoop(277.9f, 9.9f, .75f, 1.3f, 24, co * V(.8f), .1f);
  hoop(277.5f, 7.2f, 1.5f, .35f, 24, V(.05f), 0);
  hoop(276.1f, 6.5f, .35f, .45f, 24, ru * V(.7f), 0);
  for (int k = 0; k < 32; k++) {
    float a = k * 11.25f * D;
    V t(-sinf(278.6f * D), 0, cosf(278.6f * D)),
        p = pol(278.6f * D, cr - sinf(a) * 9.1f, cy + cosf(a) * 9.1f);
    cyl(p, p + t * V(.16f), .16f, METAL, me);
  }
  for (int k = 0; k < 12; k++) {
    float a = (k * 30 + 15) * D;
    sg(278.75f * D, cr - sinf(a) * 9.9f, cy + cosf(a) * 9.9f, .22f, .8f, .5f, a, METAL, me);
  }
  sg(276.5f * D, 69, 8.2f, 2.2f, 4.8f, 4.5f, 0, CONC, dk);
  sg(276.5f * D, 60, 7.9f, 1.4f, .8f, 5.5f, -.5f, CONC, dk);
  for (int k = 0; k < 5; k++) {
    float a = (200 + k * 31) * D;
    V p = pol((278.6f + r() * .4f) * D, cr - sinf(a) * 6.9f, cy + cosf(a) * 6.9f);
    cap(p, p - V(0, 2 + r() * 5, 0), .06f, METAL, V(.03f));
  }
  sg(276.6f * D, 55.6f, 15.4f, 1.1f, .8f, .5f, 0, METAL, me);
  sg(277.1f * D, 55.0f, 15.6f, .3f, .1f, .05f, 0, GLOW, V(0), OR * V(14));
  lamp(pol(277.1f * D, 54.4f, 15.6f), OR, 5);
  sg(272.6f * D, cr, cy + 5.1f, .2f, .08f, 1.1f, 0, GLOW, V(0), OR * V(9));
  lamp(pol(272.6f * D, cr, cy + 4.4f), OR, 22);
  // what is left of the pipe between the two ends: brackets, a sagging cable bundle, bent plates
  for (float d : {283.f, 289.f, 295.f}) {
    sg(d * D, 69.2f, 9.5f, .7f, 1.0f, 1.8f, 0, CONC, dk);
    sg(d * D, 68.6f, 27.5f, .6f, .9f, 1.9f, 0, METAL, me);
    cap(pol(d * D, 67.4f, 26.8f), pol(d * D, 67.4f, 19 + r() * 4), .07f, METAL, me);
  }
  for (int k = 0; k < 4; k++)
    cable(pol(278.8f * D, 66 + k * .7f, cy + 3 - k * 1.6f), pol(300 * D, 66 + k * .7f, cy + 4 - k * 1.5f),
          2.5f + k * 1.1f, .09f + .03f * (k % 2));
  sg(281.2f * D, 69.3f, 17.5f, 2.4f, 3.6f, .35f, .18f, METAL, ru);
  sg(291.6f * D, 69.2f, 20.f, 1.8f, 2.8f, .3f, -.12f, METAL, co);
}
void details() {
  R r{24681357};
  for (int i = 0; i < 9; i++) r();
  const float st = 6 * D;
  auto U = [&](float a, float b) { return a + (b - a) * r(); };
  const V rail0(.16f, .15f, .13f), led(.25f, .9f, .6f);
  auto rad = [&](float t) { return V(cosf(t), 0, sinf(t)); };
  auto tan = [&](float t) { return V(-sinf(t), 0, cosf(t)); };
  for (int i = 30; i < 60; i++) {
    float t = (i + .5f) * st;
    bool bay = (i % 5 == 2 || i % 7 == 3);
    bool walkway = i == 44 || i == 45;
    V in = rad(t) * V(-1), tg = tan(t);
    // back wall of the terrace: cable trays, boxes, pipes, signs
    sg(t, 69.6f, 10.9f, 70 * st / 2 + .1f, .06f, .32f, 0, METAL, me);
    for (int k = 0; k < 4; k++) {
      V a = pol(t - st / 2, 69.45f + k * .13f, 11.02f), b = pol(t + st / 2, 69.45f + k * .13f, 11.02f);
      cap(a, b, .05f + .02f * (k & 1), METAL, k == 2 ? V(.2f, .07f, .03f) : V(.04f));
    }
    if (!bay) {
      int n = 2 + r() * 3;
      for (int k = 0; k < n; k++) {
        float o = t + U(-.38f, .38f) * st;
        float h = U(.5f, 1.3f);
        sg(o, 69.7f, U(1.2f, 1.9f) + h / 2, U(.3f, .7f), h / 2, .28f, 0, METAL,
           r() < .3f ? ru : V(.12f, .14f, .14f));
        if (r() < .6f) {
          sg(o + .002f, 69.38f, 2.f, .05f, .05f, .02f, 0, GLOW, V(0), r() < .7f ? led * V(4) : RD * V(8));
        }
        V p = pol(o, 69.7f, 2.2f);
        cap(p, V(p.x, 10.8f, p.z), .05f, METAL, me);
      }
      if (i % 3 == 0) sgsign(t, 69.62f, 6.2f, 2.1f, 1.05f, (i * 7) % 13);
      if (i % 4 == 1) {
        V c = pol(t + .02f, 68.7f, 1.5f);
        valve(c, in, .45f);
        cap(pol(t + .02f, 69.4f, -0.f), pol(t + .02f, 69.4f, 8), .24f, METAL, ru);
        cap(pol(t + .02f, 69.4f, 1.5f), c, .12f, METAL, me);
        for (float y : {.4f, 2.8f, 5.5f})
          cap(pol(t + .02f, 69.4f, y), pol(t + .02f, 69.4f, y + .12f), .33f, METAL, me);
      }
    } else {
      sg(t, 75.5f, 11.35f, 80 * st / 2 + .5f, .3f, 5, 0, CONC, dk);
      for (int k = 0; k < 5; k++)
        sg(t + U(-.4f, .4f) * st, 76.6f, U(.4f, 1.2f), U(.3f, .8f), U(.4f, 1.2f), U(.3f, .5f),
           U(-.1f, .1f) * 0, METAL, r() < .3f ? ru : me);
      for (float q : {-.3f, .0f, .3f})
        cap(pol(t + q * st, 70.6f, 9.7f), pol(t + q * st, 78, 9.7f), .09f, METAL, me);
      sgsign(t, 70.0f, 11.9f, 1.5f, .75f, (i * 5) % 13);
    }
    // things standing on the terrace, kept off the walking line
    if (!walkway && i != 46 && i != 43) {
      int n = 1 + r() * 3;
      for (int k = 0; k < n; k++) {
        float o = t + U(-.4f, .4f) * st, R0 = U(66.6f, 68.2f);
        float q = r();
        if (q < .45f) {
          float a = U(.4f, .8f);
          sg(o, R0, a * .8f, a, a * .8f, a * .8f, 0, METAL, r() < .4f ? ru : V(.13f, .15f, .14f));
          if (r() < .5f) sg(o + .004f, R0 + .1f, a * 1.6f + .28f, a * .6f, .28f, a * .5f, 0, METAL, me);
        } else if (q < .8f) {
          for (int j = 0; j < 2 + r() * 3; j++) {
            V c = pol(o + j * .013f, R0 + (j & 1) * .75f, .05f);
            barrel(c, .34f, 1.0f, j & 1 ? V(.24f, .11f, .05f) : V(.10f, .17f, .19f));
          }
        } else {
          V c = pol(o, R0, 0);
          for (int j = 0; j < 5; j++) {
            V p = c + V(U(-.5f, .5f), 0, U(-.5f, .5f));
            cap(p + V(0, .12f, 0), p + in * V(.2f) + tg * V(U(1.2f, 2.6f)) + V(0, .12f + j * .07f, 0), .06f,
                METAL, j & 1 ? ru : me);
          }
        }
      }
    }
    // parapet: posts with small lights, drain spouts
    if (!walkway) {
      for (float q : {-.33f, 0.f, .33f}) sg(t + q * st, 56.75f, .35f, .16f, .35f, .12f, 0, CONC, dk);
      if (i % 2 == 0) {
        sg(t, 56.70f, 1.05f, .35f, .05f, .05f, 0, GLOW, V(0), OR * V(7));
        lamp(pol(t, 57.5f, .95f), OR, 2.2f);
      }
      for (float q : {-.25f, .25f})
        cap(pol(t + q * st, 56, -3.4f), pol(t + q * st, 52.6f, -3.6f), .16f, METAL, ru);
    }
    // conduit: straps, bolts, hatches and a service rail
    if (i > 31 && i < 58 && (i < 45 || i > 50)) {
      const float cr = 64, cy = 18.8f;
      for (float o : {-.28f, .28f})
        for (int k = 0; k < 8; k++) {
          float a = (k + .5f) * 45 * D;
          sg(t + o * st, cr - sinf(a) * 6.33f, cy + cosf(a) * 6.33f, .22f, .08f, 2.62f, a, METAL, me);
          S.back().gh = 1;
          for (float z : {-1.7f, 1.7f})
            sg(t + o * st, cr - sinf(a) * 6.44f - cosf(a) * z, cy + cosf(a) * 6.44f - sinf(a) * z, .09f, .06f,
               .09f, a, METAL, V(.2f, .18f, .15f));
        }
      float a = 67.5f * D;
      sg(t + .02f, cr - sinf(a) * 6.4f, cy + cosf(a) * 6.4f, .8f, .14f, .7f, a, METAL, ru);
      if (i % 3 == 0)
        ob(pol(t - .02f, cr - sinf(a) * 6.36f, cy + cosf(a) * 6.36f), V(1.7f, .85f, .05f),
           -t - 3.14159265f / 2, -(90 * D - a) * 1.f, SIGN, V(.22f)),
            S.back().r = (i * 3) % 13;
      for (float q : {-.5f, 0.f}) {
        V p = pol(t + q * st, cr - 1.6f, cy + 6.2f);
        cap(p, p + V(0, 1.05f, 0), .045f, METAL, rail0);
      }
      for (float h : {.55f, 1.05f})
        cap(pol(t - st / 2, cr - 1.6f, cy + 6.2f + h), pol(t + st / 2, cr - 1.6f, cy + 6.2f + h), .035f,
            METAL, rail0);
    }
    // gallery ring far below, for depth
    for (float y : {-34.f, -68.f}) {
      sg(t, 54.6f, y, 55 * st / 2 + .1f, .16f, 1.5f, 0, METAL, me);
      for (float q : {-.5f, -.17f, .17f}) {
        V p = pol(t + q * st, 53.2f, y + .16f);
        cap(p, p + V(0, 1.05f, 0), .045f, METAL, rail0);
        cap(pol(t + q * st, 53.6f, y - .1f), pol(t + q * st, 56.2f, y - 2.4f), .09f, METAL, me);
      }
      for (float h : {.55f, 1.05f})
        cap(pol(t - st / 2, 53.2f, y + .16f + h), pol(t + st / 2, 53.2f, y + .16f + h), .035f, METAL, rail0);
      if (i % 3 == 0) {
        sg(t, 55.9f, y + 2.7f, .5f, .07f, .12f, 0, GLOW, V(0), OR * V(9));
        lamp(pol(t, 55.0f, y + 2.4f), OR, y > -50 ? 14 : 9);
      }
    }
    // pipe bundles and ladders on the walls
    if (i % 5 == 0 && i != 45) {
      for (int k = 0; k < 4; k++) {
        float R0 = k & 1 ? .22f : .32f;
        V a = pol(t + (k - 1.5f) * .014f, 55.6f, -6), b = pol(t + (k - 1.5f) * .014f, 55.6f, -120);
        cap(a, b, R0, METAL, k == 1 ? ru : me);
        for (int j = 0; j < 9; j++)
          cap(V(a.x, -9 - j * 11.f, a.z), V(a.x, -9.2f - j * 11.f, a.z), R0 + .09f, METAL, V(.12f));
      }
      for (int j = 0; j < 10; j++) sg(t, 56.0f, -12 - j * 11.f, 1.9f, .12f, .25f, 0, METAL, me);
    }
    if (i % 6 == 3 && !walkway) ladder(pol(t, 55.4f, -34), pol(t, 55.4f, -4), tg, in, true);
    if (i % 7 == 4) ladder(pol(t, 69.0f, 27), pol(t, 69.0f, 70), tg, in, true);
    if (i % 7 == 0) ladder(pol(t, 69.3f, 0), pol(t, 69.3f, 10.5f), tg, in, false);
    // upper wall: vents, ducts, big faded numerals
    if (i % 4 == 2) sgsign(t, 69.0f, U(32, 38), 4.6f, 2.3f, (i * 11) % 13);
    if (i % 3 == 1) {
      float y = U(48, 66);
      sg(t, 69.2f, y, 1.5f, 1.0f, .45f, 0, METAL, dk);
      for (int k = 0; k < 6; k++) sg(t, 68.72f, y - .75f + k * .3f, 1.3f, .05f, .12f, .5f, METAL, me);
      cap(pol(t + .012f, 69.3f, y + 1), pol(t + .012f, 69.3f, y + 9), .3f, METAL, me);
    }
    for (float y : {30.6f, 57.f}) cap(pol(t - st / 2, 69.0f, y), pol(t + st / 2, 69.0f, y), .13f, METAL, me);
  }
  // ---- dam face: ribs, drain slots, ladders, gauge plates
  for (float x : {-70.f, -58.f, -46.f, -34.f, 58.f, 68.f}) {
    bx3(V(x - .5f, -120, -1.7f), V(x + .5f, 46, 0), CONC, dk);
    for (int k = 0; k < 9; k++) bx3(V(x - .8f, 40 - k * 18, -2.f), V(x + .8f, 41 - k * 18, 0), CONC, co);
  }
  for (float x : {-64.f, -40.f, 63.f}) {
    ladder(V(x, -4, -1.6f), V(x, 48, -1.6f), V(1, 0, 0), V(0, 0, -1), true);
  }
  for (int k = 0; k < 14; k++) {
    float x = -72 + k * 3.6f;
    bx3(V(x, 26, -1.35f), V(x + 1.8f, 26.5f, 0), METAL, me);
    cap(V(x + .9f, 25.8f, -1.3f), V(x + .9f, 22.5f, -1.35f), .07f, METAL, ru);
  }
  for (float y : {12.f, 34.f}) {
    cap(V(-76, y, -1.5f), V(-24, y, -1.5f), .28f, METAL, y > 20 ? ru : me);
    cap(V(-76, y + .7f, -1.4f), V(-24, y + .7f, -1.4f), .14f, METAL, me);
    for (int k = 0; k < 13; k++) bx3(V(-75 + k * 4, y - .5f, -1.9f), V(-74.7f + k * 4, y + 1, 0), METAL, me);
  }
  for (int k = 0; k < 4; k++)
    sign(V(-68 + k * 13, k & 1 ? 19 : 39, -1.75f), 4.2f, 2.1f, 3.14159265f, (k * 4 + 2) % 13);
  // ---- crest: hoists, lamps and hand wheels
  for (float x : {-70.f, -60.f, -50.f, -40.f, -30.f, 60.f, 70.f}) {
    V b(x, 53.8f, 4);
    bx3(b + V(-.9f, 0, -.8f), b + V(.9f, 1.7f, .8f), METAL, V(.12f, .14f, .14f));
    cap(b + V(-1.6f, 1, 0), b + V(1.6f, 1, 0), .4f, METAL, ru);
    valve(b + V(0, 1.2f, -1.1f), V(0, 0, -1), .5f);
    V p(x + 4, 53.8f, .6f);
    cap(p, p + V(0, 4.2f, 0), .07f, METAL, me);
    cap(p + V(0, 4.2f, 0), p + V(0, 4.3f, -1.4f), .05f, METAL, me);
    bx3(p + V(-.3f, 4.12f, -1.7f), p + V(.3f, 4.2f, -1.1f), GLOW, V(0), OR * V(10));
    lamp(p + V(0, 3.8f, -1.4f), OR, 14);
  }
  // ---- bridge: cross beams, pipes, low lights
  for (int k = 0; k < 17; k++) {
    float z = -48 + k * 1.5f;
    bx3(V(-1.6f, -4.95f, z - .07f), V(1.6f, -4.72f, z + .07f), METAL, me);
  }
  for (float x : {-1.65f, 1.65f}) cap(V(x, -4.55f, -55), V(x, -4.55f, -22), .09f, METAL, x < 0 ? ru : me);
  for (int k = 0; k < 5; k++) {
    float z = -46 + k * 5.2f;
    for (float x : {-1.36f, 1.36f})
      bx3(V(x - .05f, -3.75f, z - .16f), V(x + .05f, -3.67f, z + .16f), GLOW, V(0), OR * V(6));
    lamp(V(0, -3.5f, z), OR, 2.4f, 2);
  }
  // ---- house: roof gear, deck gear, gutter, wiring
  V H(0, -4.2f, -15);
  auto HP = [&](float a, float ra, float y) { return H + V(cosf(a * D) * ra, y, sinf(a * D) * ra); };
  for (int k = 0; k < 36; k++)
    cap(HP(k * 10.f, 7.7f, 3.66f), HP(k * 10.f + 10, 7.7f, 3.66f), .075f, METAL, me);
  for (int k = 0; k < 12; k++) {
    float a = k * 30 + 15.f;
    cap(HP(a, 7.6f, 3.6f), HP(a, 6.45f, 3.0f), .05f, METAL, me);
    if (k % 3 == 0) cap(HP(a, 7.62f, 3.6f), HP(a, 7.62f, 0), .06f, METAL, ru);
  }
  for (float a : {200.f, 232.f, 300.f, 335.f}) {
    V p = HP(a, 6.45f, 3.98f);
    ob(p + V(0, .4f, 0), V(.55f, .4f, .4f), -a * D, 0, METAL, V(.12f, .14f, .14f));
    for (int j = 0; j < 4; j++) ob(p + V(0, .2f + j * .16f, 0), V(.57f, .02f, .42f), -a * D, 0, METAL, me);
    cap(p + V(0, .8f, 0), p + V(0, 1.25f, 0), .14f, METAL, me);
  }
  {
    V p = HP(262, 2.2f, 7.9f);
    cap(p, p + V(0, 1.4f, 0), .06f, METAL, me);
    for (int k = 0; k < 10; k++) {
      float a = k * 36 * D;
      V q = p + V(0, 1.5f, 0);
      cap(q, q + V(cosf(a) * .8f, sinf(a) * .8f + .15f, -.45f), .02f, METAL, V(.4f));
      V q2 = q + V(cosf(a) * .8f, sinf(a) * .8f + .15f, -.45f),
        q3 = q + V(cosf(a + .628f) * .8f, sinf(a + .628f) * .8f + .15f, -.45f);
      cap(q2, q3, .025f, METAL, V(.4f));
    }
  }
  for (float a : {40.f, 160.f, 222.f}) {
    V p = HP(a, 3.3f, 8.1f);
    cap(p, p + V(0, .6f, 0), .22f, METAL, me);
    cap(p + V(0, .7f, 0), p + V(0, .74f, 0), .34f, METAL, ru);
  }
  for (float a : {205.f, 238.f, 318.f}) {
    V p = HP(a, 7.7f, 0);
    barrel(p, .29f, .88f, ru);
    barrel(p + V(.62f, 0, .1f), .29f, .88f, V(.1f, .17f, .19f));
  }
  for (float a : {255.f, 285.f}) {
    V p = HP(a, 6.75f, 2.5f);
    cap(p, p + V(0, .12f, 0), .09f, GLOW, V(0), OR * V(16));
    lamp(HP(a, 7.2f, 2.3f), OR, 5);
  }
  sign(HP(270, 6.55f, 3.25f) + V(0, 0, -.08f), 1.35f, .36f, 3.14159265f, 7);
  // inside: desks in use, shelves, ceiling pipes, wall charts
  for (int k = 0; k < 3; k++) {
    float a = (k == 0 ? 120 : k == 1 ? 180 : 330);
    V o(cosf(a * D), 0, sinf(a * D)), t(-sinf(a * D), 0, cosf(a * D));
    V d = H + o * V(5.4f) + V(0, .84f, 0);
    float yw = -a * D - 1.5708f;
    ob(d + o * V(.22f) + V(0, .33f, 0), V(.42f, .26f, .03f), yw, -.12f, METAL, me);
    ob(d + o * V(.18f) + V(0, .33f, 0), V(.38f, .22f, .015f), yw, -.12f, GLOW, V(0),
       V(.25f, .9f, .85f) * V(1.2f));
    ob(d - o * V(.16f) + V(0, .02f, 0), V(.3f, .02f, .1f), yw, 0, METAL, V(.05f));
    ob(d + t * V(.75f) + V(0, .05f, 0), V(.16f, .05f, .2f), yw + .3f, 0, CONC, V(.35f, .33f, .28f));
    ob(d + t * V(.72f) + V(0, .12f, 0), V(.14f, .02f, .19f), yw - .2f, 0, CONC, V(.12f, .2f, .24f));
    V m = d - t * V(.62f);
    cap(m + V(0, .05f, 0), m + V(0, .11f, 0), .05f, METAL, V(.4f, .12f, .05f));
    cap(d - t * V(.95f), d - t * V(.95f) + V(0, .45f, 0), .02f, METAL, me);
    V l = d - t * V(.95f) + V(0, .45f, 0) - o * V(.25f);
    cap(d - t * V(.95f) + V(0, .45f, 0), l, .02f, METAL, me);
    cap(l, l - V(0, .03f, 0), .07f, METAL, ru);
  }
  for (int k = 0; k < 12; k += 1)
    if (k != 3 && k != 9) {
      float a = k * 30;
      V p = HP(a, 5.0f, 3.35f), q = HP(a + 30, 5.0f, 3.35f);
      cap(p, q, .06f, METAL, k & 1 ? ru : me);
      cap(HP(a, 4.8f, 3.42f), HP(a + 30, 4.8f, 3.42f), .035f, METAL, V(.05f));
    }
  {
    float a = 30;
    V o(cosf(a * D), 0, sinf(a * D)), t(-sinf(a * D), 0, cosf(a * D));
    for (int s = 0; s < 3; s++)
      ob(H + o * V(5.15f) + V(0, .16f + s * .62f, 0), V(.95f, .025f, .2f), -a * D - 1.5708f, 0, METAL, me);
    for (int s = 0; s < 3; s++)
      for (int j = 0; j < 7; j++) {
        V p = H + o * V(5.2f) + t * V(-.75f + j * .24f) + V(0, .35f + s * .62f, 0);
        ob(p - V(0, .02f, 0), V(.05f + r() * .05f, .12f + r() * .09f, .09f), -a * D - 1.5708f, 0, CONC,
           r() < .4f   ? V(.22f, .10f, .05f)
           : r() < .5f ? V(.10f, .17f, .2f)
                       : V(.3f, .28f, .22f));
      }
  }
  for (int k = 0; k < 6; k++) {
    float a = k * 60 + 30.f;
    V p = H + V(cosf(a * D) * 1.75f, .97f, sinf(a * D) * 1.75f);
    ob(p, V(.26f, .03f, .12f), -a * D - 1.5708f, -.2f, METAL, V(.05f));
    for (int j = 0; j < 4; j++)
      ob(p + V(-sinf(a * D) * (-.18f + j * .12f), .05f, cosf(a * D) * (-.18f + j * .12f)),
         V(.02f, .02f, .02f), -a * D - 1.5708f, 0, GLOW, V(0), (j & 1 ? led : OR) * V(2.5f));
  }
  // ---- tunnel: cables, boxes, hand rail, trolley, signs
  for (int k = 0; k < 4; k++)
    for (int j = 0; j < 10; j++) {
      float x0 = -3 + j * 5.f;
      V a(x0, .55f - k * .12f, 5.25f), b(x0 + 5, .55f - k * .12f, 5.25f);
      if (x0 + 5 < 44) cable(a, b, .12f + .04f * k, .028f + .008f * (k & 1));
    }
  for (int j = 0; j < 9; j++) {
    float x = 1 + j * 5.f;
    if ((x > 16 && x < 23) || (x > 28 && x < 35)) continue;
    bx3(V(x - .3f, -2.9f, 5), V(x + .3f, -2.0f, 5.25f), METAL, j & 1 ? ru : V(.12f, .14f, .14f));
    bx3(V(x + .12f, -2.3f, 5.24f), V(x + .18f, -2.24f, 5.27f), GLOW, V(0), led * V(3));
    cap(V(x, -2, 5.15f), V(x, .5f, 5.2f), .03f, METAL, me);
  }
  for (int j = 0; j < 21; j++) {
    float x = -4 + j * 2.4f;
    bx3(V(x - .11f, -4.2f, 6.8f), V(x + .11f, -4.14f, 9.7f), CONC, V(.12f, .09f, .06f));
  }
  {
    V c(47, -4.2f, 37);
    bx3(c + V(-1.1f, .45f, -1.6f), c + V(1.1f, .6f, 1.6f), METAL, ru);
    for (float x : {-1.f, 1.f})
      for (float z : {-1.1f, 1.1f}) cap(c + V(x - .06f, .28f, z), c + V(x + .06f, .28f, z), .27f, METAL, me);
    bx3(c + V(-.8f, .6f, -1.2f), c + V(.1f, 1.3f, -.2f), CONC, V(.2f, .14f, .08f));
    bx3(c + V(-.2f, .6f, .1f), c + V(.8f, 1.1f, 1.2f), METAL, V(.1f, .15f, .16f));
    for (float x : {-.9f, .9f}) cap(c + V(x, .6f, 1.55f), c + V(x, 1.6f, 1.7f), .03f, METAL, rail0);
    cap(c + V(-.9f, 1.6f, 1.7f), c + V(.9f, 1.6f, 1.7f), .03f, METAL, rail0);
  }
  sign(V(8, -1.6f, 11.42f), 1.1f, .55f, 3.14159265f, 13);
  sign(V(-4.93f, -1.7f, 8.3f), 1.2f, .6f, 1.5708f, 10);
  sign(V(38, -1.6f, 11.42f), 1.1f, .55f, 3.14159265f, 5);
  // hazard stripes at the edges that matter
  bx3(V(-1.4f, -4.19f, -48.9f), V(1.4f, -4.17f, -48.6f), METAL, V(.4f, .25f, .04f));
  sign(V(0, 4.2f, -53.1f), 2.0f, .22f, 3.14159265f, 14);
  sign(V(0, -.72f, -9.35f), 1.8f, .18f, 3.14159265f, 14);
  // small stuff everywhere on the far walls: brackets, bolts, junctions
  for (int i = 0; i < 1300; i++) {
    float t = (181 + 178 * r()) * D;
    bool up = r() < .6f;
    float y = up ? 28 + r() * 46 : -6 - powf(r(), 1.3f) * 70;
    float R0 = up ? 69.6f : 55.7f;
    float a = .08f + r() * .22f;
    if (r() < .35f) {
      V p = pol(t, R0, y);
      cap(p, p + V(0, 1 + r() * 5, 0), .04f + .05f * r(), METAL, r() < .3f ? ru : me);
    } else
      sg(t, R0, y, a * (1 + 2 * r()), a, .12f + .2f * r(), 0, METAL,
         r() < .25f ? ru : dk * V(.8f + .8f * r()));
  }
}
void scene() {
  R r{98765};
  for (int i = 0; i < 9; i++) r();
  const int N = 60;
  const float st = 2 * 3.14159265f / N, PI = 3.14159265f;
  const float CR = 48, DY = -4.2f;
  auto shift = [&](size_t a, size_t l, V d) {
    for (size_t i = a; i < S.size(); i++) {
      S[i].a = S[i].a + d;
      if (S[i].t != 2) S[i].b = S[i].b + d;
    }
    for (size_t i = l; i < Ls.size(); i++) Ls[i].p = Ls[i].p + d;
  };
  // ---- the half circle: z<0, centre on the straight dam
  for (int i = 30; i < 60; i++) {
    float t = (i + .5f) * st, dg = t / D;
    bool bay = (i % 5 == 2 || i % 7 == 3);
    float hx = 70 * st / 2 + .35f;
    float top = 116 + 7 * sinf(i * 1.7f) + 5 * r();
    float y = bay ? 11 : 0;
    if (bay) {
      sg(t, 79, 5.5f, hx + 1, 5.5f, 1, 0, CONC, dk);
      sg(t - st / 2, 73.5f, 5.5f, .6f, 5.5f, 4.5f, 0, CONC, dk);
      sg(t + st / 2, 73.5f, 5.5f, .6f, 5.5f, 4.5f, 0, CONC, dk);
      sg(t, 70.6f, 10.4f, hx, .7f, .9f, 0, METAL, dk);
      for (int k = -1; k <= 1; k++)
        cap(pol(t + k * .016f, 77.2f, 0), pol(t + k * .016f, 77.2f, 9), .45f, METAL, k ? ru : me);
      sg(t, 75, 9.6f, 1.3f, .08f, .18f, 0, GLOW, V(0), OR * V(20));
      lamp(pol(t, 74.6f, 8.9f), OR, 120);
      sg(t + .02f, 77.9f, 2.2f, .9f, 2.2f, .1f, 0, WIN, V(0), OR * V(2.2f));
    }
    while (y < top) {
      float h = 9 + r() * 17;
      if (y + h > top - 8) h = top - y;
      float y1 = y + h;
      float off = (r() - .35f) * 1.5f;
      sg(t, 73 - off * .5f, (y + y1) / 2, hx, h / 2, 3 + off * .5f, 0, CONC, co * V(.8f + .4f * r()));
      if (r() < .5f) sg(t, 69.7f - off, y1, hx, .35f, .5f, 0, CONC, dk);
      y = y1;
    }
    sg(t, 72.5f, top + .5f, hx + .1f, .5f, 4, 0, CONC, dk);
    if (i % 4 == 0) sg(t + st / 2, 69.2f, 65, .9f, 53, 1.6f, 0, CONC, dk);
    bool gate = i == 44 || i == 45;
    sg(t, 64, -.6f, 68 * st / 2 + .6f, .6f, 9.2f, 0, WET, co);
    sg(t, 58.6f, -2.6f, 56 * st / 2 + .4f, 1.6f, 2.4f, 0, CONC, dk);
    if (bay) sg(t, 77, -.6f, hx + 1, .6f, 4, 0, WET, co);
    if (!gate) {
      sg(t, 56.2f, .75f, 56 * st / 2 + .12f, .75f, .45f, 0, CONC, co * V(.9f));
      sg(t, 54.6f, -1.5f, 56 * st / 2 + .05f, 2.3f, .45f, -.72f, CONC, V(.16f, .145f, .125f));
    }
    if (i % 3 == 0 && !gate) sg(t, 56.0f, 1.0f, .7f, 1.35f, .75f, 0, CONC, dk);
    sg(t, 54.6f, -3.9f, 56 * st / 2 + .1f, .7f, 1.3f, 0, CONC, dk);
    float yy = -4;
    while (yy > -150) {
      float h = 12 + r() * 24;
      float off = r() * 1.1f;
      if (r() < .13f && yy < -8) {
        sg(t, 60.5f, yy - h / 2, 56 * st / 2 + .4f, h / 2, 1.5f, 0, CONC, dk * V(.6f));
        if (r() < .6f) {
          float q = yy - 3 - r() * (h - 5);
          sg(t, 58.9f, q, 1.3f, .8f, .1f, 0, WIN, V(0), OR * V(1.8f));
          lamp(pol(t, 57.8f, q), OR, 9);
        }
      } else
        sg(t, 58.6f - off, yy - h / 2, 56 * st / 2 + .35f, h / 2, 2.4f, 0, CONC, co * V(.7f + .45f * r()));
      yy -= h;
    }
    if (i % 6 == 1) sg(t + st / 2, 55.8f, -80, 1.1f, 76, 1.5f, 0, CONC, dk);
    if (i > 31 && i < 58 && (i < 46 || i > 49)) {
      const float cr = 64, cy = 18.8f, ra = 5.9f;
      for (int k = 0; k < 8; k++) {
        float a = (k + .5f) * 45 * D;
        sg(t, cr - sinf(a) * ra, cy + cosf(a) * ra, (cr - sinf(a) * ra) * st / 2 + .12f, .38f, 2.5f, a, CONC,
           co * V(.8f + .35f * r()));
        S.back().gh = 1;
      }
      if ((i % 5 == 0 && i != 45) || i == 43 || i == 32 || i == 57) {
        for (int k = 0; k < 16; k++) {
          float a = (k + .5f) * 22.5f * D;
          sg(t, cr - sinf(a) * 7.9f, cy + cosf(a) * 7.9f, 1.75f, 1.6f, 1.95f, a, CONC, dk * V(1.25f));
          S.back().gh = 1;
        }
        {
          V T(-sinf(t), 0, cosf(t)), C = pol(t, cr, cy);
          turn(C, T, V(0, 1, 0),
               {{9.0f, -1.75f, .1f},
                {9.5f, -1.35f, .1f},
                {9.5f, -.3f, .05f},
                {9.3f, -.22f, .04f},
                {9.3f, .22f, .04f},
                {9.5f, .3f, .05f},
                {9.5f, 1.35f, .1f},
                {9.0f, 1.75f, .1f},
                {7.0f, 1.75f, .06f},
                {6.75f, 1.55f, .06f},
                {6.2f, 1.55f, 0},
                {6.2f, -1.55f, 0},
                {6.75f, -1.55f, .06f},
                {7.0f, -1.75f, .06f}},
               true, 0, 2 * PI, 60, 20, CONC, dk * V(1.35f), .45f);
          for (int k = 0; k < 20; k++)
            for (float q : {-1.f, 1.f}) {
              float a = (k + .5f) * 18 * D;
              V p = C + T * V(q * 1.7f) +
                    (V(0, 1, 0) * V(cosf(a)) - V(cosf(t), 0, sinf(t)) * V(sinf(a))) * V(8.1f);
              cyl(p, p + T * V(q * .17f), .15f, METAL, me);
            }
        }
        sg(t, 67, 8.6f, 1.2f, 4.2f, 3.f, 0, CONC, dk);
      }
      if (i % 4 == 3) {
        sg(t, cr, cy + 5.1f, 1.4f, .08f, .2f, 0, GLOW, V(0), OR * V(16));
        lamp(pol(t, cr, cy + 4.6f), OR, 70);
      }
      if (i % 5 == 1) {
        sg(t, 57.6f, cy + .5f, 1.6f, 1.5f, .7f, 0, METAL, me);
        sg(t + .012f, 56.86f, cy + .8f, .35f, .12f, .05f, 0, GLOW, V(0), OR * V(14));
        lamp(pol(t + .012f, 56.2f, cy + .8f), OR, 3);
      }
      if (r() < .7f)
        sg(t + (r() - .5f) * .05f, cr - 3.f, cy + 6.4f, 1 + r() * 1.6f, .5f + r() * .5f, .8f + r(), 0, METAL,
           me);
    }
    for (int k = 0; k < 3; k++) {
      V p = pol(t - st / 2, 68.4f - (k == 1) * .5f, 43 + k * 1.5f),
        q = pol(t + st / 2, 68.4f - (k == 1) * .5f, 43 + k * 1.5f);
      cap(p, q, .5f + .2f * (k == 1), METAL, k == 1 ? ru : me);
    }
    if (i % 4 == 1) {
      sg(t, 69.5f, 12.6f, .9f, .1f, .2f, 0, GLOW, V(0), OR * V(10));
      lamp(pol(t, 67.6f, 11.8f), OR, 30);
    }
  }
  for (int i = 0; i < 2000; i++) {
    float t = (181 + 178 * r()) * D;
    bool up = r() < .55f;
    float y = up ? 29 + powf(r(), 1.2f) * 80 : -6 - powf(r(), 1.4f) * 110;
    float s = r();
    float hx = .2f + s * s * 2.2f, hy = .2f + r() * r() * 3.4f;
    if (r() < .25f) {
      hx = .12f;
      hy = 2 + r() * 7;
    } else if (r() < .2f) {
      hx = 1 + r() * 3;
      hy = .12f;
    }
    sg(t, up ? 70 : 56.2f, y, hx, hy, .35f + r() * .75f, 0, r() < .5f ? METAL : CONC,
       r() < .12f ? ru : dk * V(.7f + r() * .9f));
  }
  for (int i = 0; i < 60; i++) {
    float t = (183 + 174 * r()) * D;
    bool up = r() < .55f;
    float y = up ? 33 + r() * 62 : -9 - r() * 85;
    sg(t, up ? 69.0f : 55.4f, y, .45f + r() * .5f, .28f, .3f, 0, WIN, V(0), OR * V(1.6f + 1.5f * r()));
  }
  for (float d : {209.f, 246.f, 292.f, 340.f}) {
    float t = d * D, R0 = d < 210 ? 7.4f : 4.8f;
    float b = d < 210 ? 41 : 44 + fmodf(d, 12), tp = 126;
    cap(pol(t, 67, b), pol(t, 67, tp), R0, CONC, co);
    for (int k = 0; b + 6 + k * 11 < tp; k++)
      cap(pol(t, 67, b + 6 + k * 11), pol(t, 67, b + 6.5f + k * 11), R0 + .35f, METAL, dk);
    for (int k = -1; k < 2; k++)
      cap(pol(t + k * .03f, 66, 30), pol(t + k * .03f, 66, b + 3), .5f, METAL, k ? me : ru);
  }
  openring();
  {
    const float cy = 18.8f;
    auto sec = [&](float ap, float f) {
      vector<Q> q;
      for (int k = 0; k < 8; k++) {
        float a = (k * 45 - 67.5f) * D, ra = ap / cosf(22.5f * D);
        q.push_back({64 + cosf(a) * ra, cy + sinf(a) * ra, f});
      }
      return q;
    };
    auto in = [&](float ap) {
      auto q = sec(ap, 0);
      reverse(q.begin(), q.end());
      return q;
    };
    for (int k = 0; k < 2; k++) {
      float a = k ? 300 * D : 192 * D, b = k ? 348 * D : 276 * D;
      int n = roundf((b - a) / (6 * D));
      turn(V(0), V(0, 1, 0), V(1, 0, 0), sec(6.28f, 1.5f), true, a, b, n * 3, n, CONC, co * V(1.22f), .4f);
      turn(V(0), V(0, 1, 0), V(1, 0, 0), in(5.5f), true, a, b, n * 2, n, CONC, dk, .3f);
    }
    for (int i = 32; i < 58; i++)
      if (i < 45 || i > 50)
        for (float o : {-.28f, .28f}) {
          float t = (i + .5f + o) * st;
          turn(V(0), V(0, 1, 0), V(1, 0, 0), sec(6.4f, 1.5f), true, t - .0036f, t + .0036f, 1, 1, METAL, me,
               0, .2f);
        }
  }
  rail(181 * D, 264 * D, 55.9f, 1.5f, 42);
  rail(276 * D, 358 * D, 55.9f, 1.5f, 42);
  // ---- the straight dam: courses of slabs, z 0..5, water runs over its crest
  auto dam = [&](float x0, float x1, float y0, float y1, float o) {
    bx3(V(x0, y0, -o), V(x1, y1, 5), CONC, co * V(.75f + .45f * r()));
  };
  for (float y = -150; y < -1.5f + DY;) {
    float B0 = -1 + DY, h = min(10 + r() * 18, B0 - y);
    if (B0 - y - h < 5) h = B0 - y;
    for (float x = -78; x < 78;) {
      float w = min(7 + r() * 11, 78 - x);
      dam(x, x + w + .02f, y, y + h, r() * 1.1f);
      x += w;
    }
    y += h;
  }
  for (float y = 6.5f + DY; y < CR - 1;) {
    float h = min(8 + r() * 12, CR - y);
    if (CR - y - h < 5) h = CR - y;
    for (float x = -78; x < 78;) {
      float w = min(7 + r() * 11, 78 - x);
      bool sp = x + w > -22 && x < 51;
      dam(x, x + w + .02f, y, y + h, sp ? r() * .4f : r() * 1.2f);
      x += w;
    }
    y += h;
  }
  // band with the door behind the house and two openings behind the water
  {
    size_t a0 = S.size(), l0 = Ls.size();
    float h[] = {-78, -2.2f, 2.2f, 18, 21.6f, 30, 33.6f, 78};
    for (int i = 0; i < 7; i += 2)
      for (float x = h[i]; x < h[i + 1] - .01f;) {
        float w = min(11.f, h[i + 1] - x);
        dam(x, x + w, -1, 6.5f, r() * .35f);
        x += w;
      }
    bx3(V(-2.2f, 3.4f, 0), V(2.2f, 6.5f, 5), CONC, dk);
    bx3(V(-2.2f, -1, 0), V(2.2f, 0, 5), WET, dk);
    for (float x : {18.f, 30.f}) {
      bx3(V(x, -1, 0), V(x + 3.6f, .9f, 5), CONC, dk);
      bx3(V(x, 4.6f, 0), V(x + 3.6f, 6.5f, 5), CONC, dk);
      for (float q : {1.45f, 2.f}) cap(V(x, q, .4f), V(x + 3.6f, q, .4f), .05f, METAL, dk);
    }
    shift(a0, l0, V(0, DY, 0));
  }
  for (int i = 0; i < 700; i++) {
    float x = -68 + 136 * r(), y = r() < .4f ? 9 + r() * 36 : -6 - powf(r(), 1.4f) * 110;
    if (x > -23 && x < 52 && y > -7) continue;
    float s = r();
    float hx = .2f + s * s * 2.2f, hy = .2f + r() * r() * 3.4f;
    if (r() < .25f) {
      hx = .12f;
      hy = 2 + r() * 6;
    }
    float d = .9f + r() * .8f;
    bx3(V(x - hx, y - hy, -d), V(x + hx, y + hy, .3f), r() < .5f ? METAL : CONC,
        r() < .12f ? ru : dk * V(.7f + r() * .9f));
  }
  for (int i = 0; i < 34; i++) {
    float x = -66 + 132 * r(), y = r() < .4f ? 12 + r() * 30 : -9 - r() * 80;
    if (x > -25 && x < 54 && y > -8) continue;
    bx3(V(x - .7f, y - .3f, -1.75f), V(x + .7f, y + .3f, -.2f), WIN, V(0), OR * V(1.6f + 1.4f * r()));
  }
  // crest, piers, reservoir
  bx3(V(-78, CR, 0), V(-23, CR + 5, 9), CONC, dk);
  bx3(V(51, CR, 0), V(78, CR + 5, 9), CONC, dk);
  bx3(V(-78, CR + 5, -.8f), V(-23, CR + 5.8f, 9.6f), CONC, co);
  bx3(V(51, CR + 5, -.8f), V(78, CR + 5.8f, 9.6f), CONC, co);
  for (float x : {-23.f, 51.f}) {
    bx3(V(x - 1.6f, CR - 7, -3), V(x + 1.6f, CR + 10, 16), CONC, co);
    bx3(V(x - 1.9f, CR + 10, -3.4f), V(x + 1.9f, CR + 10.8f, 16.4f), CONC, dk);
    bx3(V(x - .8f, CR + 8.6f, -3.2f), V(x + .8f, CR + 9, -3), GLOW, V(0), OR * V(14));
    lamp(V(x, CR + 8.6f, -3.9f), OR, 45);
  }
  railx(V(-74, CR + 5.8f, -.5f), V(-25, CR + 5.8f, -.5f), 24);
  railx(V(53, CR + 5.8f, -.5f), V(74, CR + 5.8f, -.5f), 10);
  bx3(V(-120, CR - 3, 5), V(120, CR + .6f, 170), 5, V(.1f, .16f, .18f));
  bx3(V(-23, CR - 1.6f, -.6f), V(51, CR + .55f, 5), 5, V(.1f, .16f, .18f));
  ob(V(14, CR - 2.6f, -.9f), V(36, 2.4f, .6f), 0, .35f, CONC, dk);
  for (int k = 0; k < 9; k++)
    cap(V(-100 + k * 25, CR - 1, 150), V(-100 + k * 25, CR + 3 + k % 3, 150), .7f, CONC, dk);
  // ---- tunnel behind the water: along x, then deep into the rock
  size_t ta = S.size(), tl = Ls.size();
  {
    float x0 = -22, x1 = 33, z0 = 5, z1 = 11.5f, H = 5.4f;
    bx3(V(x0, -.8f, z0 - .2f), V(x1, 0, z1), WET, co * V(.8f));
    bx3(V(x0, H, z0 - .2f), V(x1, H + 1, z1), CONC, dk);
    bx3(V(x0, 0, z1), V(27, H, z1 + 1), CONC, co * V(.8f));
    bx3(V(x0 - 1, 0, z0), V(x0, H, z1), CONC, dk);
    bx3(V(x1, 0, z0), V(x1 + 1, H, 44), CONC, co * V(.8f));
    bx3(V(26, 0, z1), V(27, H, 44), CONC, co * V(.8f));
    bx3(V(27, -.8f, z1), V(x1, 0, 44), WET, co * V(.8f));
    bx3(V(27, H, z1), V(x1, H + 1, 44), CONC, dk);
    bx3(V(26, 0, 44), V(34, H, 45), CONC, dk);
    for (float x = -18; x < 27; x += 5) {
      bx3(V(x - .35f, 0, z1 - .55f), V(x + .35f, H, z1), CONC, dk);
      bx3(V(x - .35f, H - .5f, z0), V(x + .35f, H, z1), CONC, dk);
      ob(V(x, H - .6f, z1 - .7f), V(.35f, .22f, 1.0f), 0, -.7f, CONC, dk);
    }
    for (float z = 16; z < 44; z += 5) {
      bx3(V(27, 0, z - .35f), V(27.5f, H, z + .35f), CONC, dk);
      bx3(V(32.5f, 0, z - .35f), V(33, H, z + .35f), CONC, dk);
      bx3(V(27, H - .5f, z - .35f), V(33, H, z + .35f), CONC, dk);
    }
    for (int k = 0; k < 3; k++) {
      float y = 4.3f - k * .55f, rr = k == 1 ? .14f : .22f;
      cap(V(x0, y, z1 - .8f), V(27.3f, y, z1 - .8f), rr, METAL, k == 1 ? ru : me);
      cap(V(27.8f, y, z1), V(27.8f, y, 44), rr, METAL, k == 1 ? ru : me);
    }
    for (float z : {7.2f, 9.3f}) bx3(V(x0, 0, z - .06f), V(x1 - 1, .09f, z + .06f), METAL, ru);
    for (float x : {-12.f, 9.f, 24.f}) {
      bx3(V(x - .55f, H - .62f, 8.0f), V(x + .55f, H - .54f, 8.25f), GLOW, V(0), OR * V(13));
      lamp(V(x, H - 1.0f, 8.1f), OR, x < 0 ? 17 : 13);
    }
    bx3(V(29.9f, H - .62f, 29.5f), V(30.1f, H - .54f, 30.5f), GLOW, V(0), OR * V(11));
    lamp(V(30, H - 1, 30), OR, 11);
    bx3(V(28.6f, 0, 43.7f), V(31.4f, 3.6f, 44), METAL, ru);
    bx3(V(29.8f, 3.9f, 43.6f), V(30.2f, 4.05f, 43.9f), GLOW, V(0), RD * V(20));
    lamp(V(30, 3.95f, 43.1f), RD, 2.2f);
    for (int k = 0; k < 7; k++) {
      float x = -20 + k * 6.3f + r() * 2;
      float h = .5f + r() * .9f;
      ob(V(x, h / 2, 5.7f + r() * .3f), V(.4f + r() * .5f, h / 2, .4f), r() * .4f, 0, METAL, k % 3 ? me : ru);
    }
  }
  shift(ta, tl, V(17, DY, 0));
  // ---- the house: twelve-sided, stands under the edge of the fall
  size_t ha = S.size(), hl = Ls.size(), hs = SOL.size();
  V P0(0, 0, -15);
  const int n = 12;
  auto ring = [&](float ra, float y0, float y1, float th, float tl, int m, V c, V e = V(0), float w = 1,
                  int skip = 0) {
    for (int i = 0; i < n; i++) {
      if (skip && (i == 3 || i == 9)) continue;
      float a = i * 2 * PI / n;
      ob(P0 + V(cosf(a) * ra, (y0 + y1) / 2, sinf(a) * ra),
         V((ra + th) * tanf(PI / n) * w, (y1 - y0) / 2, th), -a - PI / 2, tl, m, c, e);
    }
  };
  cap(P0 + V(0, -150, 0), P0 + V(0, -11, 0), 2.5f, CONC, dk);
  for (int k = 0; k < 9; k++) cap(P0 + V(0, -22 - k * 12, 0), P0 + V(0, -22.6f - k * 12, 0), 2.9f, METAL, me);
  for (int k = 0; k < 6; k++) {
    float a = k * 60 * D + .3f;
    cap(P0 + V(cosf(a) * 5.6f, -9.6f, sinf(a) * 5.6f), P0 + V(cosf(a) * 2.1f, -18, sinf(a) * 2.1f), .34f,
        METAL, me);
    cap(P0 + V(cosf(a + .4f) * 4.6f, -10, sinf(a + .4f) * 4.6f),
        P0 + V(cosf(a + .4f) * 4.6f, -12 - 4 * r(), sinf(a + .4f) * 4.6f), .05f, METAL, me);
  }
  size_t g0 = S.size();
  ring(6.1f, -10.2f, -5.4f, .5f, -.36f, CONC, co);
  ring(7.0f, -5.6f, -1.3f, .4f, 0, CONC, co);
  ring(4.2f, -10.2f, -9.6f, 4.2f, 0, METAL, me);
  ring(4.3f, -.5f, 0, 4.3f, 0, WET, dk);
  ring(7.7f, -2.2f, -1.2f, .35f, 0, METAL, ru);
  ghost(g0);
  const V UP(0, 1, 0), XX(1, 0, 0);
  auto T360 = [&](vector<Q> p, bool cl, int pan, int m, V c, float var = .3f) {
    turn(P0, UP, XX, p, cl, 0, 2 * PI, 72, pan, m, c, var);
  };
  T360({{0, -11.3f, 0},
        {2.9f, -11.3f, .12f},
        {3.5f, -10.9f, .15f},
        {5.2f, -10.5f, .3f},
        {7.5f, -7.1f, .55f},
        {7.5f, -4.7f, .03f},
        {7.44f, -4.66f, .02f},
        {7.44f, -4.56f, .02f},
        {7.5f, -4.52f, .03f},
        {7.5f, -2.35f, .05f}},
       false, 18, CONC, co * V(.95f), .38f);
  T360({{7.5f, -2.35f, .03f}, {8.0f, -2.2f, .1f}, {8.0f, -1.35f, .1f}}, false, 24, METAL, ru, .3f);
  T360({{8.0f, -1.35f, 0}, {8.75f, -.62f, .12f}, {8.95f, -.5f, .08f}}, false, 24, CONC, dk * V(1.2f), .2f);
  T360({{8.95f, -.5f, .05f}, {8.95f, 0, .05f}, {6.2f, 0, 0}}, false, 24, WET, dk, .15f);
  T360({{6.2f, 0, 0}, {0, 0, 0}}, false, 12, WET, dk, .1f);
  // plates, vents, ribs and small lights on the hull
  {
    R q{777123};
    for (int i = 0; i < 9; i++) q();
    auto hp = [&](float a, float y, float w, float h, float d, int m, V c, V e = V(0)) {
      float o = 7.5f * sqrtf(max(0.f, 1 - w * w / 56.f));
      ob(P0 + V(cosf(a) * (o + d * .5f), y, sinf(a) * (o + d * .5f)), V(w, h, d), -a - PI / 2, 0, m, c, e);
      if (m == WIN) S.back().li = -2;
    };
    for (int i = 0; i < 46; i++) {
      float a = q() * 2 * PI, y = -6.6f + q() * 4.f;
      {
        float w = fmodf(a / D + 15, 30) - 15;
        int k = ((int)roundf(a / D / 30)) % 12;
        if (k % 3 != 1 && fabsf(w) < 11 && y > -4.75f) y -= 1.9f;
      }
      if (q() < .3f)
        hp(a, y, .06f, .3f + q() * .7f, .07f, METAL, me);
      else
        hp(a, y, .15f + q() * .42f, .1f + q() * .42f, .05f + .07f * q(), q() < .7f ? METAL : CONC,
           q() < .15f ? ru : dk * V(.8f + q()));
    }
    for (int i = 0; i < 12; i++) {
      float a = (i * 30 + 15) * D;
      V o(cosf(a), 0, sinf(a));
      cap(P0 + o * V(7.5f) + V(0, -7.0f, 0), P0 + o * V(7.5f) + V(0, -2.3f, 0), .085f, METAL, me);
      cap(P0 + o * V(7.5f) + V(0, -7.0f, 0), P0 + o * V(5.2f) + V(0, -10.45f, 0), .085f, METAL, me);
      for (float y : {-6.2f, -4.6f, -3.f})
        ob(P0 + o * V(7.56f) + V(0, y, 0), V(.17f, .05f, .07f), -a - PI / 2, 0, METAL, dk);
    }
    for (float d : {212.f, 248.f, 292.f, 331.f}) {
      float a = d * D;
      hp(a, -5.6f, .75f, .5f, .09f, METAL, me);
      for (int k = 0; k < 5; k++) hp(a, -5.95f + k * .17f, .62f, .035f, .15f, METAL, dk);
    }
    for (float d : {222.f, 262.f, 278.f, 318.f, 345.f, 196.f}) {
      float a = d * D;
      hp(a, -6.35f, .34f, .09f, .08f, METAL, V(.03f));
      hp(a, -6.35f, .28f, .045f, .1f, WIN, V(0), V(1, .16f, .07f) * V(1.7f));
    }
    // what hangs below: loops, loose ends, struts, a sensor boom
    for (int i = 0; i < 9; i++) {
      float a = (200 + i * 20) * D, b = a + (.25f + q() * .4f), ra = 4.9f + q() * .6f;
      cable(P0 + V(cosf(a) * ra, -10.4f, sinf(a) * ra), P0 + V(cosf(b) * ra, -10.4f, sinf(b) * ra),
            1 + q() * 2.6f, .035f + .02f * q());
    }
    for (int i = 0; i < 16; i++) {
      float a = q() * 2 * PI, ra = 3.2f + q() * 1.8f;
      V p = P0 + V(cosf(a) * ra, -10.6f, sinf(a) * ra);
      cap(p, p - V(0, .5f + q() * q() * 4, 0), .025f + .03f * q(), METAL, V(.04f));
    }
    for (int i = 0; i < 5; i++) {
      float a = (195 + i * 37) * D, ra = 4;
      V p = P0 + V(cosf(a) * ra, -10.8f, sinf(a) * ra);
      cyl(p, p - V(0, .7f + q() * .8f, 0), .22f + .14f * q(), METAL, i & 1 ? ru : me);
    }
  }
  for (int i = 0; i < n; i++) {
    if (i % 3 == 1) continue;
    float a = i * 30 * D;
    ob(P0 + V(cosf(a) * 7.48f, -3.5f, sinf(a) * 7.48f), V(.8f, .35f, .06f), -a - PI / 2, 0, WIN, V(0),
       OR * V(1.6f));
    for (float q : {-1.f, 1.f}) {
      ob(P0 + V(cosf(a) * 7.5f, -3.5f + q * .4f, sinf(a) * 7.5f), V(.92f, .06f, .13f), -a - PI / 2, 0, METAL,
         me);
      ob(P0 + V(cosf(a) * 7.5f - sinf(a) * q * .86f, -3.5f, sinf(a) * 7.5f + cosf(a) * q * .86f),
         V(.06f, .4f, .13f), -a - PI / 2, 0, METAL, me);
    }
  }
  for (int i = 0; i < 48; i++) {
    float dg = i * 7.5f;
    auto gap = [](float m) { return m > 75 && m < 105 || m > 255 && m < 285; };
    if (gap(dg + 3.75f)) continue;
    float a = dg * D, b = a + 7.5f * D;
    V p = P0 + V(cosf(a) * 8.7f, 0, sinf(a) * 8.7f), q = P0 + V(cosf(b) * 8.7f, 0, sinf(b) * 8.7f);
    if (i % 2 == 0 || gap(dg - 3.75f)) cap(p, p + V(0, 1.15f, 0), .05f, METAL, me);
    if (gap(dg + 11.25f)) cap(q, q + V(0, 1.15f, 0), .05f, METAL, me);
    for (float h : {.6f, 1.15f}) cap(p + V(0, h, 0), q + V(0, h, 0), .04f, METAL, dk);
  }
  // main room with real openings, so its light and furniture show from outside
  const float RR = 6.2f;
  g0 = S.size();
  ring(RR, 0, .95f, .14f, 0, CONC, co, V(0), 1, 1);
  ring(RR, 2.75f, 3.7f, .2f, 0, CONC, co);
  ring(3.55f, 3.7f, 4.15f, 3.75f, 0, METAL, dk);
  ring(7.2f, 3.55f, 3.95f, .14f, 0, METAL, me);
  ghost(g0);
  ring(3.2f, 3.7f, 4.05f, 3.2f, 0, METAL, dk);
  for (float a0 : {105.f, 285.f})
    turn(P0, UP, XX,
         {{6.38f, 0, 0},
          {6.38f, .82f, .02f},
          {6.5f, .86f, .03f},
          {6.5f, .97f, .03f},
          {6.0f, .97f, .03f},
          {6.02f, 0, 0}},
         true, a0 * D, (a0 + 150) * D, 32, 5, CONC, co, .3f);
  // some bays are closed with hull plates, with a slit to look through
  for (int i : {0, 5, 7, 10}) {
    float a = i * 30 * D, h = 14.2f * D;
    for (int k = 0; k < 2; k++)
      turn(P0, UP, XX,
           {{6.42f, k ? 2.2f : .9f, .03f},
            {6.42f, k ? 2.78f : 1.75f, .03f},
            {6.2f, k ? 2.78f : 1.75f, 0},
            {6.2f, k ? 2.2f : .9f, 0}},
           true, a - h, a + h, 8, 2, METAL, dk * V(1.5f), .35f, .22f);
    for (float w : {-.62f, .0f, .62f})
      ob(P0 + V(cosf(a) * 6.36f - sinf(a) * w * 1.75f, 1.97f, sinf(a) * 6.36f + cosf(a) * w * 1.75f),
         V(.09f, .24f, .1f), -a - PI / 2, 0, METAL, me);
    for (int j = 0; j < 3; j++)
      ob(P0 + V(cosf(a + (j - 1) * .13f) * 6.45f, 1.3f, sinf(a + (j - 1) * .13f) * 6.45f),
         V(.26f, j == 1 ? .16f : .26f, .06f + .03f * j), -a - (j - 1) * .13f - PI / 2, 0, METAL,
         j == 2 ? ru : dk);
    cap(P0 + V(cosf(a + .2f) * 6.5f, .95f, sinf(a + .2f) * 6.5f),
        P0 + V(cosf(a + .2f) * 6.5f, 3.3f, sinf(a + .2f) * 6.5f), .05f, METAL, me);
  }
  T360({{6.44f, 2.72f, .05f},
        {6.44f, 3.3f, .12f},
        {7.5f, 3.52f, .06f},
        {7.62f, 3.6f, .05f},
        {7.62f, 3.78f, .07f},
        {5.3f, 4.3f, .1f},
        {5.3f, 4.05f, 0},
        {6.0f, 3.72f, 0},
        {6.0f, 2.72f, .05f}},
       true, 24, CONC, co * V(1.05f), .3f);
  for (int i = 0; i < n; i++) {
    float a = (i + .5f) * 30 * D;
    V p = P0 + V(cosf(a) * 6.42f, 0, sinf(a) * 6.42f);
    cap(p, p + V(0, 3.6f, 0), .17f, METAL, me);
    if (i != 3 && i != 9)
      for (float q : {-.55f, .55f}) {
        float b = i * 30 * D;
        V c = P0 + V(cosf(b) * RR - sinf(b) * q, 0, sinf(b) * RR + cosf(b) * q);
        cap(c + V(0, .95f, 0), c + V(0, 2.75f, 0), .045f, METAL, dk);
      }
  }
  g0 = S.size();
  ring(.62f, 0, 3.7f, .5f, 0, METAL, me);
  ring(1.7f, 0, .82f, .28f, 0, METAL, dk);
  ring(1.72f, .82f, .9f, .42f, 0, METAL, me);
  ghost(g0);
  T360({{1.05f, 0, 0}, {1.05f, 3.7f, 0}}, false, 6, METAL, me, .2f);
  T360({{1.95f, 0, 0}, {1.95f, .8f, .03f}, {2.14f, .83f, .02f}, {2.14f, .9f, .03f}, {1.0f, .9f, 0}}, false,
       12, METAL, dk * V(1.1f), .2f);
  for (int i = 0; i < n; i += 2) {
    float a = (i + .5f) * 30 * D;
    V o(cosf(a), 0, sinf(a));
    ob(P0 + o * V(1.35f) + V(0, 1.25f, 0), V(.36f, .25f, .03f), -a - PI / 2, .0f, GLOW, V(0),
       V(.25f, .9f, .85f) * V(1.5f));
    ob(P0 + o * V(1.3f) + V(0, 1.25f, 0), V(.4f, .29f, .03f), -a - PI / 2, 0, METAL, dk);
  }
  for (int i : {0, 1, 4, 6, 7, 11}) {
    float a = i * 30 * D;
    V o(cosf(a), 0, sinf(a)), t(-sinf(a), 0, cosf(a));
    if (i == 4 || i == 6 || i == 11) {
      ob(P0 + o * V(5.45f) + V(0, .78f, 0), V(1.25f, .05f, .45f), -a - PI / 2, 0, METAL, ru);
      for (float q : {-1.1f, 1.1f})
        ob(P0 + o * V(5.45f) + t * V(q) + V(0, .38f, 0), V(.05f, .38f, .4f), -a - PI / 2, 0, METAL, me);
      V c = P0 + o * V(4.5f);
      cap(c, c + V(0, .45f, 0), .05f, METAL, me);
      ob(c + V(0, .5f, 0), V(.24f, .05f, .24f), -a - PI / 2, 0, METAL, dk);
      ob(c - o * V(.24f) + V(0, .85f, 0), V(.24f, .3f, .04f), -a - PI / 2, 0, METAL, dk);
    } else if (i == 7 || i == 1)
      ob(P0 + o * V(5.6f) + V(0, 1.05f, 0), V(.9f, 1.05f, .3f), -a - PI / 2, 0, METAL, i == 7 ? me : ru);
  }
  for (int i = 0; i < n; i += 2) {
    float a = (i + 1) * 30 * D;
    V o(cosf(a), 0, sinf(a));
    ob(P0 + o * V(4.1f) + V(0, 3.62f, 0), V(.75f, .05f, .14f), -a - PI / 2, 0, GLOW, V(0), OR * V(15));
    lamp(P0 + o * V(4.1f) + V(0, 3.1f, 0), V(1, .40f, .13f), 34);
  }
  // upper lookout, roof and masts
  g0 = S.size();
  ring(5.0f, 4.1f, 5.1f, .3f, 0, CONC, co);
  ghost(g0);
  T360({{5.34f, 4.2f, 0}, {5.34f, 4.92f, .04f}, {5.5f, 4.98f, .03f}, {5.5f, 5.08f, .03f}, {4.8f, 5.12f, 0}},
       false, 24, CONC, co, .3f);
  T360({{4.8f, 6.86f, 0},
        {5.4f, 6.88f, .03f},
        {5.85f, 6.95f, .05f},
        {6.0f, 7.02f, .04f},
        {6.0f, 7.24f, .07f},
        {4.75f, 8.12f, .16f},
        {4.55f, 8.18f, .05f},
        {4.5f, 8.12f, .03f},
        {0, 8.16f, 0}},
       false, 24, METAL, co * V(1.15f), .32f);
  T360({{2.1f, 8.1f, 0}, {2.1f, 8.5f, .08f}, {1.8f, 8.62f, .06f}, {0, 8.64f, 0}}, false, 12, METAL, me, .2f);
  for (int i = 0; i < 12; i++) {
    float a = (i * 30 + 15) * D;
    V o(cosf(a), 0, sinf(a));
    ob(P0 + o * V(5.06f) + V(0, 5.95f, 0), V(.25f, 1.0f, .19f), -a - PI / 2, 0, METAL, dk);
    V p = P0 + o * V(5.98f) + V(0, 7.27f, 0), q = P0 + o * V(4.78f) + V(0, 8.13f, 0);
    cap(p, q, .065f, METAL, me);
    V u(cosf(a + .2618f), 0, sinf(a + .2618f));
    cap(P0 + u * V(5.1f) + V(0, 5.05f, 0), P0 + u * V(5.1f) + V(0, 6.95f, 0), .04f, METAL, dk);
  }
  g0 = S.size();
  {
    size_t w0 = S.size();
    ring(4.95f, 5.1f, 7.0f, .12f, 0, WIN, V(0), OR * V(4.2f), .86f);
    g0 = S.size();
  }
  ring(3.0f, 7.25f, 7.75f, 2.75f, -.16f, METAL, co);
  ring(5.45f, 6.95f, 7.3f, .3f, 0, METAL, dk);
  ring(1.6f, 7.6f, 8.5f, 1.4f, 0, METAL, me);
  ghost(g0);
  {
    V m = P0 + V(.3f, 7.4f, -3.0f);
    cap(m, m + V(0, 13, 0), .13f, METAL, me);
    for (float h : {4.f, 7.f, 10.f}) cap(m + V(-.8f, h, 0), m + V(.8f, h, 0), .05f, METAL, me);
    cap(m + V(-.9f, -1, 1.4f), m + V(-.9f, 6, 1.4f), .05f, METAL, me);
    cap(m + V(.8f, -1, -1.2f), m + V(.8f, 4, -1.2f), .05f, METAL, me);
    cap(m + V(0, 13, 0), m + V(0, 13.1f, 0), .2f, GLOW, V(0), RD * V(30));
    lamp(m + V(0, 13.6f, 0), RD, 3);
    cable(m + V(0, 11, 0), pol(262 * D, 69, 50), 6, .07f);
    cable(m + V(0, 11, 0), pol(290 * D, 69, 44), 6, .07f);
  }
  // covered passage from the house to the dam
  {
    float x0 = -2.2f, x1 = 2.2f, z0 = -9.0f, z1 = .3f;
    bx3(V(x0, -.6f, z0 - .6f), V(x1, 0, z1), WET, dk);
    bx3(V(x0 - .25f, 3.2f, z0), V(x1 + .25f, 3.6f, z1), METAL, dk);
    for (float x : {x0, x1}) {
      bx3(V(x - .16f, 0, z0), V(x + .16f, 1.0f, z1), CONC, co);
      bx3(V(x - .16f, 2.5f, z0), V(x + .16f, 3.2f, z1), CONC, co);
      for (int k = 0; k < 6; k++)
        bx3(V(x - .16f, 1, z0 + k * 1.6f), V(x + .16f, 2.5f, z0 + k * 1.6f + .3f), METAL, me);
    }
    bx3(V(-.35f, 3.1f, -4.6f), V(.35f, 3.18f, -4.4f), GLOW, V(0), OR * V(11));
    lamp(V(0, 2.7f, -4.5f), OR, 8);
    for (float q : {-1.f, 1.f}) ob(V(q * 1.6f, -3, -1.5f), V(.25f, 3.2f, .3f), 0, -.6f, METAL, me);
  }
  // footbridge: on the axis of house and tunnel, square to the wall; stairs lead up to the terrace
  {
    float z0 = -48.5f, z1 = -23.2f;
    bx3(V(-1.4f, -.55f, z0 - 1), V(1.4f, 0, z1), METAL, me);
    int m = 11;
    float s = (z1 - z0) / m;
    for (float q : {-1.35f, 1.35f}) {
      railx(V(q, 0, z0), V(q, 0, z1), 13);
      cap(V(q, -1.9f, z0), V(q, -1.9f, z1), .13f, METAL, me);
      for (int i = 0; i < m; i++) {
        float z = z0 + i * s;
        cap(V(q, -.4f, z), V(q, -1.9f, z + s / 2), .07f, METAL, me);
        cap(V(q, -1.9f, z + s / 2), V(q, -.4f, z + s), .07f, METAL, me);
      }
    }
    for (int i = 0; i < 14; i++)
      bx3(V(-1.4f, i * .3f - .35f, z0 - .5f - i * .5f), V(1.4f, (i + 1) * .3f, z0 - i * .5f), METAL, me);
    for (float q : {-1.55f, 1.55f}) {
      V a(q, 0, z0), b(q, 4.2f, z0 - 7);
      ob((a + b) * V(.5) + V(0, -.1f, 0), V(.09f, .24f, 4.1f), 0, -.5404f, METAL, me);
      for (int i = 0; i <= 5; i++) {
        V p = a + (b - a) * V(i / 5.f);
        cap(p, p + V(0, 1.15f, 0), .05f, METAL, me);
      }
      for (float h : {.6f, 1.15f}) cap(a + V(0, h, 0), b + V(0, h, 0), .05f, METAL, dk);
    }
    bx3(V(-2.3f, -120, -56.6f), V(2.3f, -.55f, -48.2f), CONC, co);
    bx3(V(-2.7f, -2.4f, -56.6f), V(2.7f, -1.2f, -47.7f), CONC, dk);
    for (float q : {-1.f, 1.f})
      for (float z : {-48.6f, -53.2f}) {
        cap(V(q * 2.05f, -6, z), V(q * 2.05f, 9.5f, z), .17f, METAL, me);
        for (int k = 0; k < 8; k++)
          cap(V(q * 2.05f, 1.5f + k, z), V(q * 2.05f, 1.5f + k, z - .8f), .04f, METAL, me);
        cap(V(q * 2.05f, 0, z - .8f), V(q * 2.05f, 9.5f, z - .8f), .06f, METAL, me);
      }
    for (float z : {-48.6f, -53.2f}) cap(V(-2.05f, 9.2f, z), V(2.05f, 9.2f, z), .1f, METAL, me);
    bx3(V(1.75f, .9f, -49.6f), V(1.95f, 2.6f, -48.9f), GLOW, V(0), V(1, .22f, .08f) * V(6));
    lamp(V(2.7f, 1.8f, -49.2f), V(1, .25f, .09f), 26);
    bx3(V(-.5f, 8.9f, -48.75f), V(.5f, 9.05f, -48.45f), GLOW, V(0), OR * V(18));
    lamp(V(0, 8.3f, -48.6f), OR, 60);
    for (float q : {-1.f, 1.f}) railx(V(q * 1.6f, 4.2f, -55.6f), V(q * 5.7f, 4.2f, -55.6f), 3);
    cable(V(1.4f, -1.9f, -44), V(1.4f, -1.9f, -34), 1.9f, .05f);
    cable(V(1.4f, -1.9f, -33), V(1.4f, -2.4f, -23), 2.6f, .05f);
    cable(V(1.4f, -1.9f, -29), V(1.4f, -2.4f, -23), 1.5f, .04f);
  }
  shift(ha, hl, V(0, DY, 0));
  for (size_t i = hs; i < SOL.size(); i++) SOL[i].c = SOL[i].c + V(0, DY, 0);
  for (float d : {222.f, 268.f, 330.f}) {
    float t = d * D;
    cap(pol(t, 60, -19), pol(t, 53.4f, -19), 1.5f, METAL, ru);
  }
  for (int i = 0; i < 5; i++) {
    float t = (195 + i * 37) * D;
    sg(t, 55, -104, .2f, .2f, .2f, 0, GLOW, V(0), RD * V(20));
    lamp(pol(t, 54, -104), RD, 3);
  }
  details();
  lamp(V(0, -125, -25), V(1, .42f, .16f), 1700, 0);
}

// ===================== light volume (see bake.cpp) =====================
// a plain grid; must match SCENES.schacht.volume in src/scenes/schacht.js
const int NX = 80, NY = 137, NZ = 70;
const float CELL = 1.75f;
const V ORIGIN(-70, -140, -77);
V toWorld(float x, float y, float z) {
  return V(x, y, z) * V(CELL) + ORIGIN;
}
V toGrid(V p) {
  return (p - ORIGIN) * V(1 / CELL);
}
const int SKY_RAYS = 160, BOUNCE_RAYS = 48;
const float SKY_DIST = 500, LAMP_SOFT = .4f;
float albedo(int m) {
  return m == METAL ? .12f : .26f;
}
void bakeOnly() {}
