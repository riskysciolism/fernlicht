// Coast, part 3: ropes, dirt, water, lamps on stands, things left on the beach.
#pragma once
#include "kueste_stations.hpp"
// ===================== wear, weather and small things =====================
struct P2 {
  float x, z;
};
// where vehicles go: lorries to the gate of the annex under the lift, turning on the forecourt; the crawler to the pad under the crane hook
const vector<P2> TRK{{-9, -135}, {-6, -90}, {-3.2f, -45}, {-1.2f, -10}, {.8f, 16},   {3.2f, 38},
                     {6.2f, 60}, {10, 76},  {16, 88},     {21.5f, 97},  {24.3f, 108}},
    CRW{{4.4f, 46}, {2.2f, 62}, {-2.5f, 78}, {-6.2f, 92}, {-8.6f, 106}, {-7.6f, 120}, {-5.4f, 131}},
    FTP{{5, -120}, {4.6f, -40}, {4.4f, 10},   {7, 44},        {14, 70},
        {25, 88},  {36, 102},   {37.2f, 111}, {34.2f, 119.4f}};
float polyD(const vector<P2>& p, float x, float z) {
  float m = 1e9;
  for (size_t i = 0; i + 1 < p.size(); i++) {
    float dx = p[i + 1].x - p[i].x, dz = p[i + 1].z - p[i].z,
          u = cl(((x - p[i].x) * dx + (z - p[i].z) * dz) / (dx * dx + dz * dz));
    m = min(m, hypotf(x - p[i].x - dx * u, z - p[i].z - dz * u));
  }
  return m;
}
const int ROPE = 6;  // free ends that move in the wind; anchored at a
void rope(V a, float l, float r, V c = V(.028f)) {
  S.push_back({1, ROPE, a, a - V(0, l, 0), r * 1.75f, c, V(0)});
}
void icicles(V a, V b, float dens, R& r) {
  float L = len(b - a);
  int n = L * dens;
  for (int i = 0; i < n; i++) {
    float u = r();
    if (fbm(V(u * L * .35f, a.y, a.x * .1f), 2) < .48f) continue;
    V p = a + (b - a) * V(u);
    float l = .18f + r() * r() * 1.25f, w = .018f + l * .028f;
    cap(p, p - V(0, l * .55f, 0), w, CONC, V(.42f, .52f, .57f));
    cap(p - V(0, l * .5f, 0), p - V(0, l, 0), w * .5f, CONC, V(.46f, .56f, .60f));
  }
}
// a lamp on a thin post: foot, post, one shaded head, cable running off along the ground
void stand(float x, float z, float h, float k, V c, float e, bool tri) {
  float g = ground(x, z);
  V p(x, g, z);
  if (tri)
    for (int i = 0; i < 3; i++) {
      float a = i * 2.094f + .4f;
      rod(p + V(cosf(a) * .62f, -.1f, sinf(a) * .62f), p + V(0, h * .42f, 0), .026f);
    }
  else
    bx3(p - V(.32f, .5f, .32f), p + V(.32f, .22f, .32f), CONC, co);
  cap(p, p + V(0, h, 0), .042f, METAL, me);
  cap(p + V(0, h, 0), p + V(-.20f, h + .16f, -.22f), .03f, METAL, me);
  V q = p + V(-.24f, h + .06f, -.26f);
  cyl(q + V(0, .10f, 0), q + V(0, .17f, 0), .26f, METAL, dk);
  cap(q - V(0, .05f, 0), q + V(0, .06f, 0), .115f, GLOW, V(0), c * V(e));
  for (int i = 0; i < 4; i++) {
    float a = i * 1.571f;
    V d(cosf(a) * .15f, 0, sinf(a) * .15f);
    cap(q + d + V(0, .1f, 0), q + d - V(0, .16f, 0), .010f, METAL, SD);
  }
  lamp(q - V(0, .35f, .1f), c, k);
  bx3(p + V(.05f, .55f, -.09f), p + V(.24f, .9f, .09f), METAL, ru);
}
void groundCable(V a, V b, R& r, float w = .035f) {
  int n = max(3, (int)(len(b - a) / 2.2f));
  V d = b - a, s = norm(V(d.z, 0, -d.x)), p = a;
  for (int i = 1; i <= n; i++) {
    float u = (float)i / n;
    V q = a + d * V(u) + s * V(sinf(u * PI * 3) * .5f * (r() * .6f + .7f) * (u < 1));
    q.y = i == n ? b.y : ground(q.x, q.z) + w * .6f;
    cap(p, q, w, METAL, V(.025f));
    p = q;
  }
}
void grit() {
  R r{909090};
  for (int i = 0; i < 9; i++) r();
  const V AM(1, .235f, .045f), RE(1, .10f, .03f);
  TH = 1;
  LOD = false;
  // ---- lamps along the ways, all fed from the machine house
  {
    float L[][3] = {{-2.6f, 58, 2.1f},   {3.4f, 80, 2.1f},    {31.5f, 91, 2.6f}, {-13.2f, 92, 2.3f},
                    {-14.5f, 110, 2.3f}, {-11.5f, 134, 2.6f}, {29.5f, 106, 1.9f}};
    V prev(-.5f, 1.9f, 103);
    int o[] = {3, 4, 5};
    for (int i = 0; i < 7; i++) stand(L[i][0], L[i][1], L[i][2], i < 2 ? 15 : 22, AM, 30, true);
    auto G = [&](int i) { return V(L[i][0] + .15f, ground(L[i][0], L[i][1]) + .6f, L[i][1]); };
    groundCable(G(0), G(1), r);
    groundCable(G(1), V(2, ground(2, 99) + .2f, 99.6f), r);
    groundCable(G(3), prev, r);
    groundCable(G(3), G(4), r);
    groundCable(G(4), G(5), r);
    groundCable(G(2), G(6), r);
    V A(-6, 1.1f, 124), B(-88, 1.1f, 322);
    for (int i = 0; i < 6; i++) {
      V p = A + (B - A) * V(.09f + i * .155f) + V(1.7f, 0, .4f);
      V b = p + V(0, 0, 0);
      cap(b, b + V(0, 2.6f, 0), .045f, METAL, me);
      V q = b + V(-.2f, 2.65f, -.2f);
      cyl(q + V(0, .1f, 0), q + V(0, .18f, 0), .28f, METAL, dk);
      cap(q - V(0, .05f, 0), q + V(0, .06f, 0), .13f, GLOW, V(0), (i & 1 ? RE : AM) * V(32));
      lamp(q - V(0, .4f, 0), i & 1 ? RE : AM, i & 1 ? 20 : 26);
      for (float s : {0.f, .5f})
        if (i < 5) {
          V n = p + (B - A) * V(.155f);
          sag(b + V(0, 1.0f + s, 0), n + V(0, 1.0f + s, 0), .5f, .016f, 5);
        }
    }
  }
  // ---- pad under the hook: slab, corner irons, slings, spreader beam, wooden chocks
  {
    float g = ground(-5.4f, 132.6f), y = max(g, 1.2f) + .16f;
    V c(-5.4f, y, 132.6f);
    ob(c - V(0, 1, 0), V(5.2f, 1, 5.2f), T1.yaw, 0, CONC, co * V(1.1f));
    for (float a : {-1.f, 1.f})
      for (float b : {-1.f, 1.f}) {
        V p = c + T1.u * V(a * 4.7f) + T1.w * V(b * 4.7f);
        ob(p + V(0, .12f, 0), V(.45f, .14f, .45f), T1.yaw, 0, METAL, V(.20f, .13f, .03f));
      }
    for (int k = 0; k < 4; k++)
      ob(c + T1.u * V(-2.6f + k * 1.7f) + T1.w * V(1.2f) + V(0, .2f, 0), V(.22f, .2f, 1.8f),
         T1.yaw + .05f * k, 0, CONC, V(.09f, .065f, .045f));
    V a = c + T1.u * V(-3.2f) + T1.w * V(-2.4f) + V(0, .3f, 0),
      b = c + T1.u * V(2.8f) + T1.w * V(-2.9f) + V(0, .3f, 0);
    beam(a, b, .14f, .22f, METAL, V(.16f, .10f, .03f));
    for (V p : {a, b}) {
      for (int k = 0; k < 8; k++) {
        float t = k * .785f, u = t + .785f;
        cap(p + V(cosf(t) * .4f, .12f, sinf(t) * .4f), p + V(cosf(u) * .4f, .12f, sinf(u) * .4f), .05f, METAL,
            SD);
      }
    }
    sag(a + V(0, .2f, 0), c + V(1, .05f, -1), .0f, .03f, 5);
  }
  // ---- snow stakes beside the track, some leaning, one lying
  for (float z = -70; z < 74; z += 17) {
    float x = -3.2f + (z + 45) * .055f + (z > 16 ? (z - 16) * .06f : 0) - 3.6f + r();
    float g = ground(x, z);
    V d((r() - .5f) * .35f, 2.0f, (r() - .5f) * .35f);
    if (r() < .14f) d = V(1.7f, .1f, .8f);
    V p(x, g - .1f, z);
    cap(p, p + d, .028f, CONC, V(.20f, .12f, .06f));
    cap(p + d * V(.72f), p + d * V(.9f), .034f, CONC, V(.35f, .07f, .03f));
  }
  // ---- wrack line: driftwood, planks, net floats, a coil of hawser, cans
  for (int i = 0; i < 120; i++) {
    float z = -60 + r() * 205, x = shoreX(z) + 4 + r() * r() * 7, g = ground(x, z),
          a = (r() - .5f) * 1.1f + 1.45f, q = r();
    if (x > -9 && z > 92) continue;
    if (q < .45f) {
      float l = .4f + r() * r() * 3.2f, w = .03f + l * .028f;
      V d(cosf(a) * l * .5f, (r() - .5f) * .12f, sinf(a) * l * .5f);
      V p(x, g + w * .5f, z);
      cap(p - d, p + d, w, CONC, V(.085f, .072f, .06f) * V(.6f + .7f * r()));
      if (l > 1.6f)
        cap(p + d * V(.3f), p + d * V(.5f) + V(.2f, .35f, .1f), w * .5f, CONC, V(.075f, .065f, .055f));
    } else if (q < .7f) {
      float l = .4f + r() * 1.1f;
      ob(V(x, g + .04f, z), V(l, .025f, .07f + .05f * r()), a * 2, (r() - .5f) * .12f, CONC,
         V(.11f, .09f, .07f) * V(.6f + .6f * r()));
    } else if (q < .8f)
      cap(V(x, g + .08f, z), V(x + .02f, g + .1f, z), .13f, CONC,
          r() < .5f ? V(.30f, .10f, .03f) : V(.05f, .10f, .09f));
    else if (q < .9f)
      barrel(V(x, g - .35f, z), .29f, .85f, ru);
    else
      for (int k = 0; k < 9; k++) {
        float t = k * .7f, u = t + .7f, R0 = .42f - .02f * k;
        cap(V(x + cosf(t) * R0, g + .05f + k * .012f, z + sinf(t) * R0),
            V(x + cosf(u) * R0, g + .06f + k * .012f, z + sinf(u) * R0), .045f, CONC, V(.12f, .10f, .07f));
      }
  }
  // ---- the heap at the right of the track: broken concrete, stones, bent bars
  for (int i = 0; i < 420; i++) {
    float a = r() * 6.283f, q = powf(r(), .7f), x = 18.5f + cosf(a) * q * 7.f, z = 17 + sinf(a) * q * 4.2f,
          g = ground(x, z) + (1 - q) * .35f * r(), s = .05f + .30f * powf(r(), 3.5f) * (1.15f - q * .6f);
    if (r() < .78f)
      S.push_back({1, CONC, V(x - s * .5f, g + s * .1f, z), V(x + s * .5f, g + s * .25f, z + s * .2f),
                   s * .8f, V(.05f, .053f, .055f) * V(.6f + r()), V(0)});
    else
      ob(V(x, g + s * .3f, z), V(s * 1.25f, s * .7f, s * (.7f + r() * .6f)), r() * 6, (r() - .5f) * 1.3f,
         CONC, co * V(.30f + .4f * r()));
    if (i % 31 == 0) {
      V p(x, g, z);
      cap(p, p + V((r() - .5f) * 1.3f, .5f + r() * .9f, (r() - .5f) * 1.3f), .018f, METAL, ru * V(.7f));
    }
  }
  for (int i = 0; i < 150; i++) {
    float z = 8 + r() * 70, x = 13 + r() * 34, g = ground(x, z), s = .05f + .3f * powf(r(), 4.f);
    if (fbm(V(x * .13f, 5, z * .13f), 2) < .5f) continue;
    S.push_back({1, CONC, V(x - s * .4f, g - s * .1f, z), V(x + s * .5f, g + s * .1f, z + s * .3f), s,
                 V(.045f, .048f, .05f) * V(.6f + r()), V(0)});
  }
  // ---- forecourt: pallets, a cable drum, fuel tank on legs, stacked pipes, a sledge
  {
    auto g = [&](float x, float z) { return ground(x, z); };
    float x = 33, z = 96;
    for (int k = 0; k < 4; k++)
      ob(V(x, g(x, z) + .08f + k * .16f, z), V(.6f, .05f, .5f), .3f + k * .04f, 0, CONC,
         V(.10f, .08f, .055f));
    {
      V c(29.5f, g(29.5f, 98) + 1.0f, 99.5f), d = norm(V(1, 0, .4f));
      for (float q : {-.55f, .55f})
        cyl(c + d * V(q - .05f), c + d * V(q + .05f), 1.0f, CONC, V(.12f, .09f, .06f));
      cyl(c - d * V(.5f), c + d * V(.5f), .62f, METAL, V(.03f));
    }
    {
      V c(38.6f, g(38, 103) + 1.5f, 103.5f);
      cap(c - T1.w * V(1.3f), c + T1.w * V(1.3f), .72f, METAL, ru * V(.8f));
      for (float a : {-1.1f, 1.1f})
        for (float b : {-.5f, .5f})
          rod(c + T1.w * V(a) + T1.u * V(b) - V(0, 1.5f, 0),
              c + T1.w * V(a) + T1.u * V(b * .8f) - V(0, .4f, 0), .05f);
    }
    for (int k = 0; k < 7; k++) {
      V p(12.5f + (k % 4) * .34f + (k > 3) * .17f, g(13, 96) + .18f + (k > 3) * .29f, 94.6f);
      cap(p, p + V(.5f, 0, -5.2f), .155f, METAL, k % 3 ? me : ru);
    }
  }
  // ---- first tower: ropes, slack cables, cable loops, drains, ladders, frost
  {
    FR F{T1, false};
    const float y = RY;
    for (int i = 0; i < 46; i++) {
      float o = 2 + r() * 44, s = 36 + r() * 36, Y = o < 24 ? y - 19.2f : o < 33 ? y - 10.6f : y - 5.6f;
      if (s > 52 && o < 34) Y = y - 10.8f;
      if (o > 34 && (s < 43 || s > 73)) continue;
      float l = 2 + r() * r() * (i % 7 == 0 ? 46 : 20);
      rope(F.P(o, s, Y), min(l, Y - 7), .022f + .035f * r());
      if (i % 6 == 0) {
        float w = .25f;
        V e = F.P(o, s, Y - min(l, Y - 7));
        S.push_back({1, ROPE, e, e - V(0, .35f, 0), .09f, SD, V(0)});
      }
    }
    for (int i = 0; i < 26; i++) {
      float o = 4 + r() * 38, s = 38 + r() * 30, o2 = o + (r() - .5f) * 20, s2 = s + (r() - .5f) * 18;
      o2 = max(.5f, min(46.f, o2));
      s2 = max(24.f, min(72.f, s2));
      float Y = (i & 1) ? y - 5.5f : y + 10 - .4f * (i % 5);
      if (i & 1 && o < 33) Y = y - 10.4f;
      sag(F.P(o, s, Y), F.P(o2, s2, Y - (r() * 4)), 2.5f + r() * 8, .04f + .05f * r(), 8);
    }
    {
      float H[][5] = {{38, 52, y - 5.6f, 34, .085f},  {40, 49.5f, y - 5.6f, 17, .06f},
                      {33, 40, y - 10.6f, 26, .075f}, {30.5f, 38.5f, y - 10.6f, 14, .055f},
                      {44, 60, y - 5.6f, 22, .06f},   {27, 64, y - 10.8f, 30, .07f},
                      {46.5f, 73, y - 5.6f, 12, .05f}};
      for (auto& h : H) rope(F.P(h[0], h[1], h[2]), h[3], h[4]);
      sag(F.P(40, 49.5f, y - 20), F.P(33, 40, y - 34), 5, .05f, 8);
      sag(F.P(38, 52, y - 36), F.P(12, 72, y - 30), 7, .05f, 10);
    }
    // cable loops down the wall, clamped every few metres
    for (int k = 0; k < 9; k++) {
      float s = k < 6 ? 1.8f + k * .55f : 29 + k * .7f, Y = k < 6 ? y - 3.4f : y - 19, b = 8 + r() * 34;
      V p = F.P(.35f, s, Y);
      while (Y > b) {
        float n = max(b, Y - 5 - r() * 5);
        V q = F.P(.35f, s + (r() - .5f) * .35f, n);
        sag(p, q, .0f, .035f, 2);
        if (r() < .25f) {
          V e = F.P(1.1f + r(), s + .6f, n - 1.2f);
          sag(p, e, .6f, .03f, 4);
          sag(e, q, -.2f, .03f, 3);
        }
        F.box(0, .42f, s - .14f, s + .14f, n - .06f, n + .06f, METAL, SD);
        p = q;
        Y = n;
      }
    }
    for (float s : {12.f, 66.f}) ladder(F.P(.45f, s, 2), F.P(.45f, s, y - 20), T1.w, T1.u * V(-1), true);
    for (float yy : {y - .6f, y - 5.5f}) icicles(F.P(47.6f, 43, yy), F.P(47.6f, 74, yy), 2.6f, r);
    icicles(F.P(1, 43, y - .6f), F.P(46, 43, y - .6f), 1.6f, r);
    icicles(F.P(25.5f, 33, y - 18.9f), F.P(25.5f, 51, y - 18.9f), 2.4f, r);
    icicles(F.P(34.5f, 35, y - 10.3f), F.P(34.5f, 53, y - 10.3f), 2.4f, r);
    icicles(F.P(5.6f, 7, y), F.P(33.6f, 41.5f, y), 2.2f, r);
    icicles(F.P(18.5f, 27.5f, 36.9f), F.P(18.5f, 47.5f, 36.9f), 2.4f, r);
    icicles(F.P(17.5f, 28.5f, 30.4f), F.P(17.5f, 46, 30.4f), 2.4f, r);
    icicles(F.P(8.2f, 1.2f, y - 3.3f), F.P(8.2f, 8.6f, y - 3.3f), 3, r);
    // drains: pipe stubs whose water runs down the wall and falls the rest
    for (float s : {31.f, 68.5f}) {
      float Y = s < 40 ? 24 : 19;
      V a = F.P(-.2f, s, Y), b = F.P(1.7f, s, Y - .25f);
      cap(a, b, .42f, METAL, ru * V(.6f));
      cyl(b - V(0, 0, 0), b + norm(b - a) * V(.12f), .52f, METAL, SD);
    }
    // work lights in the steel
    float W[][3] = {{36, 48, y + 14.6f}, {42, 66, y + 20.4f}, {12, 48, y - 10.8f},
                    {22, 43, y - 3.4f},  {14, 38, 36.6f},     {4, 20, y - 14.6f}};
    for (auto& w : W) {
      V p = F.P(w[0], w[1], w[2]);
      cyl(p, p + V(0, .1f, 0), .24f, METAL, SD);
      cap(p - V(0, .16f, 0), p - V(0, .06f, 0), .10f, GLOW, V(0), AM * V(24));
      lamp(p - V(0, .7f, 0), AM, 24);
      rope(p + V(0, 1.2f, 0), 1.1f, .02f);
    }
  }
  // the front wall: bent conduits with junction boxes, ropes from the roof, wall lamps
  {
    const TW& T = T1;
    for (int k = 0; k < 11; k++) {
      float a = 8 + r() * 96, Y = 20 + r() * 120;
      V p = T.at(a, -.42f, Y);
      float rr = .05f + .06f * r();
      for (int j = 0; j < 5; j++) {
        V q = (j & 1) ? p + T.u * V((r() < .5f ? -1 : 1) * (3 + r() * 11))
                      : p + V(0, (r() < .35f ? -1 : 1) * (5 + r() * 20), 0);
        float aa = dot(q - T.o, T.u);
        if (aa < 2 || aa > 110 || q.y < 8 || q.y > 190) break;
        cap(p, q, rr, METAL, r() < .3f ? ru * V(.5f) : ST);
        if (r() < .35f) {
          V d = q;
          ob(d, V(.38f, .5f, .22f), T.yaw, 0, METAL, SD);
        }
        p = q;
      }
    }
    for (int k = 0; k < 12; k++)
      rope(T.at(6 + r() * 108, -1.5f, T.H + .2f), 12 + r() * r() * 95, .03f + .03f * r());
    for (int k = 0; k < 5; k++) {
      float a = 20 + k * 21;
      V p = T.at(a, -.5f, 7 + k % 2 * 4);
      bx3(p - V(.2f, .1f, .2f), p + V(.2f, .12f, .2f), METAL, SD);
      cap(p - V(0, .22f, 0), p - V(0, .12f, 0), .10f, GLOW, V(0), AM * V(20));
      lamp(p + T.w * V(-1.2f) - V(0, .5f, 0), AM, 18);
    }
  }
  // ---- bridge: festoon cable below, ropes, ice along the lower chord
  {
    V a = path[1], b = path[2], d = b - a;
    float L = len(d);
    d = d * V(1 / L);
    V s(d.z, 0, -d.x);
    for (float t = 9; t < L - 16; t += 6.4f) {
      sag(a + d * V(t) + s * V(4.7f) - V(0, 1.5f, 0), a + d * V(t + 6.4f) + s * V(4.7f) - V(0, 1.5f, 0), 1.1f,
          .05f, 5);
      if (r() < .22f)
        rope(a + d * V(t) + s * V(r() < .5f ? 4.4f : -4.4f) - V(0, 1.3f, 0), 3 + r() * r() * 26,
             .025f + .03f * r());
    }
    icicles(a + d * V(10) - s * V(4.4f) - V(0, 1.5f, 0), a + d * V(80) - s * V(4.4f) - V(0, 1.5f, 0), 1.3f,
            r);
  }
  {
    V a = T2.at(.2f, 20, 40), b = T2.at(-2.6f, 20, 39.6f);
    cap(a, b, 1.15f, METAL, ru * V(.5f));
  }
  for (int k = 0; k < 2; k++) {
    FR F{k ? T3 : T2, false};
    for (int i = 0; i < 16; i++)
      rope(F.P(3 + r() * 42, 38 + r() * 34, RY - (r() < .5f ? 10.6f : 19)), 4 + r() * r() * 34,
           .07f + .05f * r());
  }
  // the machine house: gutters, downpipe, flue, frost, a hose
  {
    TW H{V(1.5f, 0, 101), V(cosf(.16f), 0, sinf(.16f)), V(-sinf(.16f), 0, cosf(.16f)), -.16f, 19, 18, 21};
    cap(H.at(-.5f, -.9f, 20.4f), H.at(19.5f, -.9f, 20.4f), .13f, METAL, me);
    cap(H.at(18.9f, -.8f, 20.4f), H.at(18.9f, -.8f, 2), .10f, METAL, ru);
    icicles(H.at(-.5f, -.95f, 20.3f), H.at(19.5f, -.95f, 20.3f), 2.6f, r);
    icicles(H.at(-1, -1.05f, 12.6f), H.at(20, -1.05f, 12.6f), 2.2f, r);
    icicles(H.at(-.7f, -.72f, 5.2f), H.at(12.6f, -.72f, 5.2f), 1.6f, r);
    V f = H.at(5, 8, 21);
    cap(f, f + V(0, 6, 0), .5f, METAL, me);
    cyl(f + V(0, 6.2f, 0), f + V(0, 6.35f, 0), .8f, METAL, me);
    for (float a : {0.f, 2.1f, 4.2f}) rod(f + V(0, 4.6f, 0), f + V(cosf(a) * 3, 0, sinf(a) * 3), .025f);
    for (int k = 0; k < 6; k++) {
      float a = 1 + k * 2.2f;
      cap(H.at(a, -.35f, 6.2f + k % 3), H.at(a, -.35f, 20), .05f, METAL, k & 1 ? ru : ST);
    }
    ob(H.at(6.2f, -.35f, 3.2f), V(.8f, 1.0f, .2f), H.yaw, 0, METAL, dk);
    ob(H.at(11.2f, -.3f, 3.4f), V(.55f, .8f, .14f), H.yaw, 0, METAL, ru);
    sag(H.at(6.2f, -.5f, 2.2f), V(2, ground(2, 97) + .1f, 97.4f), .3f, .05f, 5);
  }
}
