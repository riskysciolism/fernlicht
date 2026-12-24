// Coast, part 1: ground, towers, bridges, rails and the inside of the first tower.
#pragma once
#include "kit.hpp"
// ===================== the coast: three concrete towers, steel bridges, a beach under snow =====================
const float PI = 3.14159265f;
struct TW {
  V o, u, w;
  float yaw, A, B, H;
  V at(float a, float b, float y) const { return o + u * V(a) + w * V(b) + V(0, y, 0); }
};
TW tw(float x, float z, float A, float B, float H, float an = 0) {
  float c = cosf(an * D), s = sinf(an * D);
  return {V(x, 0, z), V(c, 0, s), V(-s, 0, c), atan2f(-s, c), A, B, H};
}
const TW T1 = tw(55, 94, 120, 72, 200, 37.9f), T2 = tw(-129, 330, 120, 72, 750, 37.9f),
         T3 = tw(-459, 754, 120, 72, 750, 37.9f);
const float RY = 78;  // height of the rails
V path[] = {T1.at(37, 58, RY), T1.at(-34, 58, RY), T2.at(-34, 58, RY), T3.at(-34, 58, RY), T3.at(18, 58, RY)};
float shoreX(float z) {
  return -11.5f - .065f * z - (z > 150 ? (z - 150) * .45f : 0) + 1.6f * sinf(z * .045f) +
         .8f * sinf(z * .13f + 1);
}
// where the crawler stands: middle of the vehicle and the direction it faces
const V CRAWLER_AT(-2.35f, 0, 77.6f), CRAWLER_TO(.2819f, 0, -.9594f);
float ground(float x, float z) {
  float d = x - shoreX(z);
  float h = d < 0 ? d * .045f : d * .050f - .0004f * d * d;
  if (d > 45) h = 1.45f;
  if (d < -240) h = -10.8f;
  h += (fbm(V(x * .05f, 3, z * .05f), 3) - .5f) * (d > 0 ? .55f : .35f) * ss(-60, 20, d);
  float D = x - 20 - .10f * (z - 40);
  float e = ss(0, 48, D) * ss(135, 74, z) * (z > -20 ? 1 : ss(-90, -20, z) * .4f + .6f);
  h += e * (6.6f + 2.6f * (fbm(V(x * .035f, 9, z * .035f), 4) - .5f));
  h += ss(6, 30, D) * (fbm(V(x * .16f, 1, z * .16f), 3) - .5f) * 1.5f * ss(120, 80, z);
  // road bed runs flat, ground around the buildings too
  h += 1.15f * expf(-((x - 18.5f) * (x - 18.5f) / 34 + (z - 17) * (z - 17) / 13));
  float rx = z < 16 ? -1.2f + (z + 10) * .077f : z < 60 ? .8f + (z - 16) * .123f : 6.2f + (z - 60) * .24f;
  float rd = fabsf(x - rx);
  float k = ss(9, 3, rd) * ss(-40, 10, z) * ss(108, 85, z);
  h = h + (min(h, 1.0f + .004f * z) - h) * k;
  if (z > 86 && x > -14) h = h + (1.9f - h) * ss(86, 100, z) * ss(-14, 0, x) * ss(70, 20, D);
  {
    // pressed level under the crawler
    V q(x - CRAWLER_AT.x, 0, z - CRAWLER_AT.z);
    float a = max(0.f, fabsf(dot(q, CRAWLER_TO)) - 5.6f),
          b = max(0.f, fabsf(q.x * CRAWLER_TO.z - q.z * CRAWLER_TO.x) - 2.6f);
    h = h + (.86f - h) * ss(5, .5f, hypotf(a, b));
  }
  // towards the rim of the map the land runs out evenly
  float h0 = d < 0 ? max(-10.8f, d * .045f) : min(1.45f, d * .050f - .0004f * min(d, 45.f) * min(d, 45.f));
  if (d > 45) h0 = 1.45f;
  h = h0 + (h - h0) * ss(228, 150, x) * ss(428, 340, z) * ss(-128, -80, z);
  return h;
}
void lb(const TW& T, float a0, float a1, float b0, float b1, float y0, float y1, int m, V c, V e = V(0)) {
  ob(T.at((a0 + a1) * .5f, (b0 + b1) * .5f, (y0 + y1) * .5f),
     V(fabsf(a1 - a0) * .5f, fabsf(y1 - y0) * .5f, fabsf(b1 - b0) * .5f), T.yaw, 0, m, c, e);
}
void beam(V p, V q, float hw, float hh, int m, V c) {
  V d = q - p;
  float L = len(d);
  d = d * V(1 / L);
  ob((p + q) * V(.5f), V(hw, hh, L * .5f), atan2f(d.x, d.z), -asinf(d.y), m, c);
}
void sag(V a, V b, float s, float r, int n = 6) {
  V p = a;
  for (int i = 1; i <= n; i++) {
    float u = (float)i / n;
    V q = a + (b - a) * V(u) - V(0, 4 * s * u * (1 - u), 0);
    cap(p, q, r, METAL, V(.03f));
    p = q;
  }
}
struct HO {
  float s0, s1, y0, y1;
};
// a wall of poured lifts: panels of different depth, ledges, seams, openings cut out
static float PZ = 1;
void wall(const TW& T, int side, float s0, float s1, float y0, float y1, vector<HO> ho, R& r, float out = 0,
          float th = 3, float tone = 1) {
  auto P = [&](float a, float b, float ya, float yb, float d0, float d1, int m, V c, V e = V(0)) {
    if (side == 0)
      lb(T, -d1, -d0, a, b, ya, yb, m, c, e);
    else if (side == 1)
      lb(T, a, b, -d1, -d0, ya, yb, m, c, e);
    else if (side == 2)
      lb(T, T.A + d0, T.A + d1, a, b, ya, yb, m, c, e);
    else
      lb(T, a, b, T.B + d0, T.B + d1, ya, yb, m, c, e);
  };
  vector<float> Y{y0};
  while (Y.back() < y1) {
    float n = Y.back() + (8 + r() * 9) * PZ;
    for (auto& h : ho)
      for (float e : {h.y0, h.y1})
        if (e > Y.back() + .01f && e < n + 4) n = min(n, e);
    if (n > y1 - 5) n = y1;
    Y.push_back(n);
  }
  for (size_t k = 0; k + 1 < Y.size(); k++) {
    float a = Y[k], b = Y[k + 1];
    vector<float> X{s0};
    while (X.back() < s1) {
      float n = X.back() + (13 + r() * 24) * PZ;
      for (auto& h : ho)
        if (h.y0 < b - .01f && h.y1 > a + .01f)
          for (float e : {h.s0, h.s1})
            if (e > X.back() + .01f && e < n + 3) n = min(n, e);
      if (n > s1 - 4) n = s1;
      X.push_back(n);
    }
    for (size_t j = 0; j + 1 < X.size(); j++) {
      float p = X[j], q = X[j + 1];
      bool in = false;
      for (auto& h : ho)
        if (h.y0 < b - .01f && h.y1 > a + .01f && p > h.s0 - .01f && q < h.s1 + .01f) in = true;
      if (in) continue;
      P(p, q, a, b, -th, out + r() * r() * .30f, CONC, co * V(tone * (1.42f + .16f * r())));
    }
    if (r() < .22f) P(s0, s1, b - .22f, b + .16f, -1, out + .55f, CONC, co * V(1.1f));
  }
  auto clear = [&](float a, float b, float c, float d) {
    for (auto& h : ho)
      if (b > h.s0 - .6f && a < h.s1 + .6f && d > h.y0 - .6f && c < h.y1 + .6f) return false;
    return true;
  };
  float S = s1 - s0, Hh = y1 - y0;
  int n = S * Hh / 170 / (PZ * PZ);
  for (int i = 0; i < n; i++) {
    float s = s0 + 1 + r() * (S - 2), y = y0 + 2 + r() * (Hh - 4), q = r();
    float d = out + .45f;
    if (q < .20f) {
      float l = 6 + r() * r() * 60;
      if (clear(s - .4f, s + .4f, y, min(y1, y + l))) {
        V a = side == 0   ? T.at(-d - .2f, s, y)
              : side == 1 ? T.at(s, -d - .2f, y)
              : side == 2 ? T.at(T.A + d + .2f, s, y)
                          : T.at(s, T.B + d + .2f, y);
        float rr = .05f + r() * .11f;
        cap(a, a + V(0, min(l * 1.6f, y1 - y - 1), 0), rr, METAL, r() < .3f ? ru : me);
      }
    } else if (q < .42f) {
      int m = 2 + r() * 5;
      float st = 5 + r() * 4;
      for (int k = 0; k < m; k++)
        for (float e : {0.f, 1.6f}) {
          float yy = y + k * st;
          if (yy < y1 - 2 && s + e < s1 - .5f && (e == 0 || q < .31f) &&
              clear(s + e - .4f, s + e + .4f, yy, yy + 1))
            P(s + e - .24f, s + e + .24f, yy, yy + .62f, 0, out + .33f, CONC, V(.02f));
        }
    } else if (q < .45f) {
      float w = .3f + r() * .4f, h = .4f + r() * .5f;
      if (clear(s - w, s + w, y - h, y + h))
        P(s - w, s + w, y - h, y + h, 0, d + .1f + r() * .25f, METAL, dk * V(.7f + .5f * r()));
    } else if (q < .62f) {
      float w = 2 + r() * 6, h = .12f + r() * .25f;
      if (clear(s - w, s + w, y - h, y + h))
        P(max(s0, s - w), min(s1, s + w), y - h, y + h, 0, d + .15f, CONC, co * V(.9f));
    } else if (q < .80f) {
      float w = .05f + r() * .10f, h = 6 + r() * 26;
      if (r() < .45f && clear(s - w, s + w, y - h, y + h))
        P(s - w, s + w, max(y0, y - h), min(y1, y + h), 0, d + .12f + r() * .4f, CONC,
          co * V(1.05f + .35f * r()));
    } else if (q < .83f) {
      float w = .8f + r() * 1.6f, h = .8f + r() * 2.4f;
      if (clear(s - w, s + w, y - h, y + h)) {
        P(s - w, s + w, y - h, y + h, 0, d + .05f, CONC, V(.05f));
        for (float e : {-1.f, 1.f}) {
          P(s - w - .2f, s + w + .2f, y + e * h - .15f, y + e * h + .15f, 0, d + .35f, CONC, co * V(.7f));
          P(s + e * w - .15f, s + e * w + .15f, y - h, y + h, 0, d + .3f, CONC, co * V(.7f));
        }
      }
    } else if (q < .94f && y < y1 - 8) {
      float w = .5f;
      if (clear(s - w, s + w, y - .4f, y + .4f)) {
        P(s - w, s + w, y - .3f, y + .3f, 0, d + .06f, WIN, V(0), OR * V(1.5f));
      S0:;
      }
    }
  }
}
void tower(const TW& T, vector<HO> fa, uint32_t sd, float base, float bh) {
  R r{sd};
  for (int i = 0; i < 9; i++) r();
  PZ = bh > 0 ? 2.1f : 1;
  wall(T, 0, 0, T.B, -6, T.H, fa, r);
  wall(T, 1, 0, T.A, -6, T.H, {}, r);
  wall(T, 2, 0, T.B, -6, T.H, {}, r, 0, 3, .9f);
  wall(T, 3, 0, T.A, -6, T.H, {}, r, 0, 3, .9f);
  PZ = 1;
  // the foot stands out on two sides
  if (bh > 0) {
    float o = base;
    lb(T, -1.2f, T.A * .98f, -o, .5f, -6, bh, CONC, co * V(1.4f));
    for (int k = 0; k < 9; k++)
      lb(T, k * T.A / 9 + .5f, (k + 1) * T.A / 9 - .2f + r() * .3f, -o - .25f - r() * .5f, 0, -6 + k % 3,
         bh - 1 - r() * bh * .35f, CONC, co * V(1.4f + .15f * r()));
    lb(T, -1.5f, T.A + .2f, -o - .7f, .6f, bh - .5f, bh + .3f, CONC, dk);
    lb(T, T.A - .5f, T.A + o * .7f, 2, T.B - 2, -6, bh * .9f, CONC, co * V(.9f));
  }
  // roof: parapet, plant, masts, beacons
  lb(T, -1, T.A + 1, -1, T.B + 1, T.H - .5f, T.H + .3f, CONC, dk);
  for (int s = 0; s < 2; s++) {
    lb(T, -1.1f, T.A + 1.1f, s ? T.B : -1.1f, s ? T.B + 1.1f : 0, T.H + .2f, T.H + 1.7f, CONC, co * V(.8f));
    lb(T, s ? T.A : -1.1f, s ? T.A + 1.1f : 0, -1, T.B + 1, T.H + .2f, T.H + 1.75f, CONC, co * V(.8f));
  }
  for (int i = 0; i < 22; i++) {
    float a = 3 + r() * (T.A - 8), b = 3 + r() * (T.B - 8);
    lb(T, a, a + 2 + r() * 7, b, b + 2 + r() * 7, T.H, T.H + 1.5f + r() * r() * 8, r() < .5f ? CONC : METAL,
       dk * V(.8f + r()));
  }
  for (int i = 0; i < 13; i++) {
    V p = T.at(r() * T.A, r() * T.B, T.H + 1);
    cap(p, p + V(0, 4 + r() * r() * 20, 0), .08f + .12f * r(), METAL, me);
  }
  for (float a : {0.f, T.A})
    for (float b : {0.f, T.B}) {
      V p = T.at(a, b, T.H + 1.7f);
      cap(p, p + V(0, 1.2f, 0), .12f, METAL, me);
      cap(p + V(0, 1.3f, 0), p + V(0, 1.45f, 0), .3f, GLOW, V(0), RD * V(34));
    }
}
float pathDist(V p) {
  float m = 1e9;
  for (int i = 0; i < 4; i++) {
    V a = path[i], b = path[i + 1];
    V d = b - a, q = p - a;
    d.y = q.y = 0;
    float u = cl(dot(q, d) / dot(d, d));
    m = min(m, len(q - d * V(u)));
  }
  return m;
}
// steel: a frame of cells inside an envelope, grown over with decks, tanks, boxes, pipes and cables
template <class FN>
void rig(const TW& T, float a0, float a1, float b0, float b1, float y0, float y1, float ca, float cb,
         float cy, FN env, uint32_t sd, float busy) {
  R r{sd};
  for (int i = 0; i < 9; i++) r();
  int na = roundf((a1 - a0) / ca), nb = roundf((b1 - b0) / cb), ny = roundf((y1 - y0) / cy);
  auto id = [&](int i, int j, int k) { return (k * (nb + 1) + j) * (na + 1) + i; };
  vector<char> in((na + 1) * (nb + 1) * (ny + 1), 0);
  auto IN = [&](int i, int j, int k) {
    return i >= 0 && j >= 0 && k >= 0 && i < na && j < nb && k < ny && in[id(i, j, k)];
  };
  for (int k = 0; k < ny; k++)
    for (int j = 0; j < nb; j++)
      for (int i = 0; i < na; i++) {
        float a = a0 + (i + .5f) * ca, b = b0 + (j + .5f) * cb, y = y0 + (k + .5f) * cy;
        V p = T.at(a, b, y);
        bool lane = y > RY - .5f && y - cy * .5f < RY + 7.5f && y + cy * .5f > RY + .6f &&
                    pathDist(p) < ca * .5f + 3.6f;
        in[id(i, j, k)] = env(a, b, y, ns(V(i * 1.7f + sd % 7, j * 1.3f, k * 1.9f))) && !lane;
      }
  set<int> E;
  auto P = [&](int i, int j, int k) { return T.at(a0 + i * ca, b0 + j * cb, y0 + k * cy); };
  const bool fa = sd > 3000 && sd != 4242;
  const V st = me * V(fa ? .38f : .8f);
  auto edge = [&](int i, int j, int k, int ax) {
    int key = id(i, j, k) * 3 + ax;
    if (!E.insert(key).second) return;
    V p = P(i, j, k), q = P(i + (ax == 0), j + (ax == 1), k + (ax == 2));
    float t = (ax == 2 ? .34f + .12f * r() : .20f + .16f * r()) * (fa ? .62f : 1);
    V col = r() < .12f ? ru * V(.7f) : st * V(.7f + .6f * r());
    if (ax == 2)
      ob((p + q) * V(.5f), V(t, cy * .5f, t), T.yaw, 0, METAL, col);
    else
      ob((p + q) * V(.5f), ax == 0 ? V(ca * .5f, t * 1.3f, t * .6f) : V(t * .6f, t * 1.3f, cb * .5f), T.yaw,
         0, METAL, col);
  };
  for (int k = 0; k < ny; k++)
    for (int j = 0; j < nb; j++)
      for (int i = 0; i < na; i++)
        if (IN(i, j, k)) {
          for (int s = 0; s < 2; s++)
            for (int t = 0; t < 2; t++) {
              edge(i, j + s, k + t, 0);
              edge(i + s, j, k + t, 1);
              edge(i + s, j + t, k, 2);
            }
          float a = a0 + i * ca, b = b0 + j * cb, y = y0 + k * cy;
          bool ex[4] = {!IN(i - 1, j, k), !IN(i, j - 1, k), !IN(i + 1, j, k), !IN(i, j + 1, k)};
          // braces on outer faces
          if (ex[0] && r() < .7f) {
            bool f = r() < .5f;
            cap(P(i, j, k + f), P(i, j + 1, k + !f), .13f + .08f * r(), METAL, st);
            if (r() < .35f) cap(P(i, j, k + !f), P(i, j + 1, k + f), .13f, METAL, st);
          }
          if (ex[1] && r() < .7f) {
            bool f = r() < .5f;
            cap(P(i, j, k + f), P(i + 1, j, k + !f), .13f + .08f * r(), METAL, st);
            if (r() < .35f) cap(P(i, j, k + !f), P(i + 1, j, k + f), .13f, METAL, st);
          }
          if (r() < .62f)
            lb(T, a + .1f, a + ca - .1f, b + .1f, b + cb - .1f, y - .08f, y + .07f + r() * .05f, METAL,
               st * V(.8f + .5f * r()));
          if (!IN(i, j, k - 1) && r() < .5f)
            cap(T.at(a + r() * ca, b + r() * cb, y), T.at(a + r() * ca, b + r() * cb, y - 1 - r() * r() * 9),
                .04f + .05f * r(), METAL, V(.04f));
          for (int e = 0; e < 2; e++)
            if (ex[e] && r() < .5f) {
              V p = e ? T.at(a, b + .1f, y) : T.at(a + .1f, b, y),
                q = e ? T.at(a + ca, b + .1f, y) : T.at(a + .1f, b + cb, y);
              for (float h : {.6f, 1.15f}) cap(p + V(0, h, 0), q + V(0, h, 0), .05f, METAL, me);
              for (float u : {.0f, .33f, .66f}) {
                V s = p + (q - p) * V(u);
                cap(s, s + V(0, 1.15f, 0), .05f, METAL, me);
              }
            }
          int n = busy * (1 + 3.2f * r());
          for (int z = 0; z < n; z++) {
            float q = r(), w = .4f + r() * 1.5f, d = .4f + r() * 1.5f, h = .4f + r() * r() * 2.6f,
                  A = a + w + r() * max(.1f, ca - 2 * w), B = b + d + r() * max(.1f, cb - 2 * d);
            V c = r() < .16f ? ru * V(.8f) : r() < .5f ? st : dk * V(.6f + .8f * r());
            if (q < .52f)
              lb(T, A - w, A + w, B - d, B + d, y + .05f, y + .05f + 2 * h, METAL, c);
            else if (q < .60f) {
              V p = T.at(A, B, y + .1f);
              cyl(p, p + V(0, 2 + r() * (cy - 2.5f), 0), .6f + r() * 1.1f, METAL, c);
            } else if (q < .84f) {
              bool al = r() < .5f;
              float L = 1 + (int)(r() * 2.5f);
              V p = T.at(a, B, y + cy * (.55f + .4f * r()));
              V e = al ? T.at(a + ca * L, B, 0) : T.at(a, B + cb * L, 0);
              e.y = p.y;
              float rr = .10f + r() * r() * .35f;
              cap(p, e, rr, METAL, c);
              if (r() < .4f) cap(p + V(0, -.5f, 0), e + V(0, -.5f, 0), rr * .6f, METAL, me);
            } else if (q < .93f) {
              V p = T.at(A, B, y);
              cap(p, p + V(0, cy * (1 + (int)(r() * 2)), 0), .1f + r() * .22f, METAL, c);
            } else if (r() < .6f) {
              sag(T.at(a + r() * ca, b, y + cy),
                  T.at(a + r() * ca * 2, b + cb * (1 + r()), y + cy * (.6f + r())), 1 + r() * 2.5f,
                  .05f + .04f * r(), 5);
            }
          }
          if (!IN(i, j, k + 1) && r() < .22f) {
            V p = T.at(a + r() * ca, b + r() * cb, y + cy);
            cap(p, p + V(0, 3 + r() * r() * 12, 0), .06f + .05f * r(), METAL, me);
            if (r() < .4f) cap(p + V(-.8f, 3, 0), p + V(.8f, 3, 0), .04f, METAL, me);
          }
        }
}
// a bridge: box truss with a rail deck
void bridge(V p, V q, float bay = 6.4f) {
  V d = q - p;
  float L = len(d);
  d = d * V(1 / L);
  V s(d.z, 0, -d.x);
  const V st = me * V(.85f);
  int n = roundf(L / bay);
  float h = 8.2f, wd = 4.3f;
  auto at = [&](float t, float x, float y) { return p + d * V(t) + s * V(x) + V(0, y, 0); };
  float l = L / n;
  for (float x : {-wd, wd}) {
    beam(at(0, x, -1.0f), at(L, x, -1.0f), .26f, .42f, METAL, st);
    beam(at(0, x, h), at(L, x, h), .24f, .34f, METAL, st);
    beam(at(0, x, 1.1f), at(L, x, 1.1f), .06f, .07f, METAL, me);
    cap(at(0, x * 1.05f, -1.9f), at(L, x * 1.05f, -1.9f), .18f, METAL, x < 0 ? ru : me);
    for (int i = 0; i <= n; i++) {
      beam(at(i * l, x, -1), at(i * l + .01f, x, h), .16f, .16f, METAL, st);
      if (i < n) {
        bool f = i & 1;
        cap(at(i * l, x, f ? h : -1), at((i + 1) * l, x, f ? -1 : h), .17f, METAL, st);
        cap(at(i * l, x, (h - 1) * .5f), at((i + 1) * l, x, f ? h : -1), .08f, METAL, st);
      }
    }
  }
  for (int i = 0; i <= n; i++) {
    beam(at(i * l, -wd, -1), at(i * l, wd, -1), .16f, .34f, METAL, st);
    beam(at(i * l, -wd, h), at(i * l, wd, h), .12f, .2f, METAL, st);
    if (i < n) {
      cap(at(i * l, -wd, h), at((i + 1) * l, wd, h), .1f, METAL, st);
      cap(at(i * l, i & 1 ? wd : -wd, -1.2f), at((i + 1) * l, i & 1 ? -wd : wd, -1.2f), .12f, METAL, st);
    }
    // arched ribs over the top
    if (i % 2 == 0) {
      V a = at(i * l, -wd, h);
      for (int k = 1; k <= 5; k++) {
        float u = k * PI / 5;
        V b = at(i * l, -cosf(u) * wd, h + sinf(u) * 1.9f);
        cap(a, b, .09f, METAL, st);
        a = b;
      }
    }
  }
  for (float x : {-3.f, 3.f}) beam(at(0, x, -.12f), at(L, x, -.12f), 1.0f, .05f, METAL, st * V(.9f));
}
void rails() {
  for (int i = 0; i < 4; i++) {
    V a = path[i], b = path[i + 1], d = norm(b - a), s(d.z, 0, -d.x);
    for (float x : {-1.6f, 1.6f}) {
      beam(a + s * V(x) + V(0, .12f, 0), b + s * V(x) + V(0, .12f, 0), .09f, .13f, METAL,
           V(.16f, .13f, .11f));
    }
    float L = len(b - a);
    for (float t = 0; t < L; t += i < 2 ? 1.6f : 7.f)
      beam(a + d * V(t) - s * V(2.1f) + V(0, -.07f, 0), a + d * V(t) + s * V(2.1f) + V(0, -.07f, 0), .13f,
           .08f, METAL, ru * V(.55f));
  }
  for (int i = 1; i < 4; i++) {
    V c = path[i];
    cyl(c + V(0, -.5f, 0), c + V(0, -.02f, 0), 5.4f, METAL, me);
  }
}
// hatch, stair, landings: the first tower inside
struct IN1 {
  float a0 = 9, a1 = 25, b0 = 27, b1 = 43, y0 = 2, rise = 76 / 18.f;
} SH;
void lrail(V p, V q) {
  int n = max(1, (int)(len(q - p) / 1.4f));
  for (int i = 0; i <= n; i++) {
    V s = p + (q - p) * V((float)i / n);
    cap(s, s + V(0, 1.1f, 0), .03f, METAL, me);
  }
  for (float h : {.55f, 1.1f}) cap(p + V(0, h, 0), q + V(0, h, 0), .032f, METAL, ru * V(.8f));
}
void inside1(R& r) {
  const TW& T = T1;
  float a0 = SH.a0, a1 = SH.a1, b0 = SH.b0, b1 = SH.b1, y0 = SH.y0, top = 97;
  const V cw = co * V(.8f), W = V(1, .55f, .22f);
  auto ring = [&](float ya, float yb, int skip, float s0, float s1, float o0,
                  float o1) {  // four shaft walls, one may have an opening
    auto seg = [&](int side, float s, float e, float p, float q) {
      if (e - s < .02f || q - p < .02f) return;
      V c = cw * V(.8f + .35f * r());
      float t = .8f + .12f * r();
      if (side == 0)
        lb(T, a0 - t, a0, s, e, p, q, CONC, c);
      else if (side == 1)
        lb(T, s, e, b0 - t, b0, p, q, CONC, c);
      else if (side == 2)
        lb(T, a1, a1 + t, s, e, p, q, CONC, c);
      else
        lb(T, s, e, b1, b1 + t, p, q, CONC, c);
    };
    for (int s = 0; s < 4; s++) {
      float l = (s & 1) ? a0 - .8f : b0 - .8f, h = (s & 1) ? a1 + .8f : b1 + .8f;
      if (s == skip) {
        seg(s, l, s0, ya, yb);
        seg(s, s1, h, ya, yb);
        seg(s, s0, s1, ya, o0);
        seg(s, s0, s1, o1, yb);
      } else
        for (float m = l; m < h - .1f;) {
          float n = min(h, m + 6 + r() * 5);
          if (h - n < 3) n = h;
          seg(s, m, n, ya, yb);
          m = n;
        }
    }
  };
  ring(y0 - 1, y0 + 7, 0, 33.6f, 36.4f, y0, y0 + 3.1f);
  float ry = y0 + 3 * SH.rise;
  ring(y0 + 7, ry - 1, -1, 0, 0, 0, 0);
  ring(ry - 1, ry + 4, 0, 41.0f, 42.3f, ry, ry + 2.2f);
  for (float y = ry + 4; y < RY - 2;) {
    float n = min(RY - 2.f, y + 6 + r() * 6);
    if (RY - 2 - n < 3) n = RY - 2;
    ring(y, n, -1, 0, 0, 0, 0);
    y = n;
  }
  ring(RY - 2, RY + 5, 3, 21.2f, 23.6f, RY, RY + 2.8f);
  ring(RY + 5, top, -1, 0, 0, 0, 0);
  lb(T, a0 - 1, a1 + 1, b0 - 1, b1 + 1, top, top + 1, CONC, dk);
  lb(T, a0 - 1, a1 + 1, b0 - 1, b1 + 1, y0 - 1, y0, CONC, cw);
  // entrance passage
  lb(T, -1.0f, a0, 33.0f, 33.6f, y0 - 1, y0 + 4, CONC, cw);
  lb(T, -1.0f, a0, 36.4f, 37.0f, y0 - 1, y0 + 4, CONC, cw);
  lb(T, -1.6f, a0, 33.4f, 36.6f, y0 - 1, y0, CONC, cw);
  lb(T, -1.0f, a0, 33.4f, 36.6f, y0 + 3.1f, y0 + 4, CONC, dk);
  for (float a : {1.5f, 4.f, 6.5f}) {
    lb(T, a - .12f, a + .12f, 33.6f, 33.75f, y0, y0 + 3.1f, CONC, dk);
    lb(T, a - .12f, a + .12f, 36.25f, 36.4f, y0, y0 + 3.1f, CONC, dk);
  }
  for (int k = 0; k < 3; k++)
    cap(T.at(-.5f, 33.8f, y0 + 2.85f - k * .2f), T.at(a0, 33.8f, y0 + 2.85f - k * .2f),
        .06f + .03f * (k == 1), METAL, k == 1 ? ru : me);
  // the service door stands ajar; its frame, a step, the amber lamp above
  lb(T, -1.9f, -.6f, 32.7f, 33.6f, y0 - 1, y0 + 3.5f, CONC, co);
  lb(T, -1.9f, -.6f, 36.4f, 37.3f, y0 - 1, y0 + 3.5f, CONC, co);
  lb(T, -2.3f, -.6f, 32.7f, 37.3f, y0 + 3.1f, y0 + 3.9f, CONC, co);
  {
    V h = T.at(-1.1f, 36.3f, y0 + 1.5f), d = norm(T.u * V(-.92f) + T.w * V(-.38f));
    V c = h + d * V(1.3f);
    ob(c, V(1.3f, 1.48f, .07f), atan2f(-d.z, d.x), 0, METAL, ru * V(.9f));
    for (float y : {-1.f, 0.f, 1.f})
      ob(c + V(0, y, 0), V(1.32f, .07f, .11f), atan2f(-d.z, d.x), 0, METAL, me);
  }
  lb(T, -2.5f, -2.1f, 34.6f, 35.4f, y0 + 3.25f, y0 + 3.55f, GLOW, V(0), OR * V(24));
  lamp(T.at(-3.1f, 35, y0 + 3.2f), V(1, .46f, .15f), 70);
  // stairs: eighteen flights along the walls, a landing at every corner
  const float sw = 1.7f;
  V cs[4] = {V(a0, 0, b0), V(a1, 0, b0), V(a1, 0, b1), V(a0, 0, b1)},
    in[4] = {V(1, 0, 1), V(-1, 0, 1), V(-1, 0, -1), V(1, 0, -1)};
  auto L = [&](V p, float y) { return T.at(p.x, p.z, y); };
  for (int f = 0; f < 18; f++) {
    int c = f & 3, n = (f + 1) & 3;
    float y = y0 + f * SH.rise, y1 = y + SH.rise;
    V p = cs[c], q = cs[n];
    V d = norm(q - p), o = in[c] * V(1) - d * V(dot(in[c], d));
    V s = p + d * V(2.6f) + o * V(sw * .5f + .05f), e = q - d * V(2.6f) + o * V(sw * .5f + .05f);
    int N = 22;
    float run = len(e - s) / N;
    for (int k = 0; k < N; k++) {
      V m = s + d * V((k + .5f) * run);
      float yy = y + (k + 1) * SH.rise / N;
      bool al = fabsf(d.x) > .5f;
      ob(L(m, yy - .03f), al ? V(run * .56f, .03f, sw * .5f) : V(sw * .5f, .03f, run * .56f), T.yaw, 0, METAL,
         k % 7 == 3 ? ru * V(.8f) : me * V(1.5f));
    }
    for (float x : {-.5f, .5f}) {
      V k = o * V(x * sw);
      beam(L(s + k, y + .02f), L(e + k, y1 - .06f), .05f, .16f, METAL, me);
    }
    V k = o * V(sw * .5f);
    {
      V P = L(s + k, y + .1f), Q = L(e + k, y1);
      for (int i = 0; i <= 5; i++) {
        V t = P + (Q - P) * V(i / 5.f);
        cap(t, t + V(0, 1.1f, 0), .03f, METAL, me);
      }
      for (float h : {.55f, 1.1f}) cap(P + V(0, h, 0), Q + V(0, h, 0), .034f, METAL, ru * V(.8f));
    }
    // landing: steel grating that juts out over the shaft
    V g = q + in[n] * V(1.45f);
    ob(L(g, y1 - .05f), V(1.45f, .05f, 1.45f), T.yaw, 0, METAL, me * V(1.4f));
    V t0 = q + in[n] * V(2.9f);
    V dn = norm(cs[(n + 1) & 3] - q);
    if (f < 17) {
      V A = t0, Bb = q + d * V(-2.9f) + (in[n] - d * V(dot(in[n], d))) * V(1.8f);
      lrail(L(A, y1), L(Bb, y1));
      V C = q + dn * V(2.9f) + (in[n] - dn * V(dot(in[n], dn))) * V(1.8f);
      lrail(L(A, y1), L(C, y1));
    }
    beam(L(q + in[n] * V(.1f), y1 - 1.6f), L(t0, y1 - .1f), .07f, .07f, METAL, me);
    if (f % 2 == 0 || f == 17) {
      V b = q + in[n] * V(.28f);
      ob(L(b, y1 + 2.45f), V(.16f, .10f, .16f), T.yaw, 0, GLOW, V(0), W * V(f == 2 ? 9 : 6));
      lamp(L(q + in[n] * V(.75f), y1 + 2.2f), W, f == 2 ? 26 : 19);
    }
  }
  for (int k = 0; k < 5; k++) {
    float b = b0 + 5 + k * .7f;
    cap(T.at(a1 - .25f, b, y0), T.at(a1 - .25f, b, top), k == 2 ? .22f : .11f, METAL, k & 1 ? ru : me);
    if (k == 2)
      for (int j = 0; j < 18; j++)
        cyl(T.at(a1 - .25f, b, y0 + 3 + j * 5.2f), T.at(a1 - .25f, b, y0 + 3.2f + j * 5.2f), .3f, METAL, me);
  }
  for (int k = 0; k < 3; k++)
    cap(T.at(a0 + 6 + k * .35f, b0 + .15f, y0), T.at(a0 + 6 + k * .35f, b0 + .15f, top), .05f, METAL,
        V(.04f));
  {
    V c = T.at(17, 35, 0);
    for (int k = 0; k < 2; k++)
      cap(c + V(k * .5f, top, 0), c + V(k * .5f, 12 + k * 20.f, 0), .035f, METAL, V(.05f));
    lb(T, 14, 20, 34, 36, top - 1.4f, top, METAL, me);
  }
  for (int i = 0; i < 9; i++) {
    float a = a0 + 3 + r() * 11, b = b0 + 8 + r() * 6, h = .2f + r() * .5f;
    lb(T, a, a + .5f + r(), b, b + .5f + r(), y0, y0 + h * 2, r() < .5f ? METAL : CONC, r() < .4f ? ru : me);
  }
  {
    V c = T.at(a0 + .35f, 38.5f, y0 + 2.7f);
    ob(c, V(.12f, .10f, .25f), T.yaw, 0, GLOW, V(0), W * V(9));
    lamp(T.at(a0 + 1.0f, 38.5f, y0 + 2.6f), W, 34);
  }
  // the small room: a made-up bed, a table, a lamp, warm pipes, a window to the sea
  {
    float x0 = 1.6f, x1 = 8.2f, z0 = 38, z1 = 43.6f, h = 2.75f;
    lb(T, x0 - .4f, x1, z0 - .4f, z1 + .4f, ry - .5f, ry, CONC, V(.16f, .13f, .10f));
    lb(T, x0 - .4f, x1, z0 - .4f, z1 + .4f, ry + h, ry + h + .5f, CONC, cw);
    lb(T, x0 - .4f, x1, z0 - .5f, z0, ry, ry + h, CONC, cw);
    lb(T, x0 - .4f, x1, z1, z1 + .5f, ry, ry + h, CONC, cw);
    lb(T, -.2f, x0, z0, 40, ry, ry + h, CONC, cw);
    lb(T, -.2f, x0, 41.8f, z1, ry, ry + h, CONC, cw);
    lb(T, -.2f, x0, 40, 41.8f, ry, ry + 1.05f, CONC, cw);
    lb(T, -.2f, x0, 40, 41.8f, ry + 2.25f, ry + h, CONC, cw);
    for (float b : {40.02f, 40.9f, 41.78f})
      lb(T, .4f, .5f, b - .03f, b + .03f, ry + 1.05f, ry + 2.25f, METAL, me);
    for (float y : {1.08f, 1.65f, 2.22f}) lb(T, .4f, .5f, 40, 41.8f, ry + y - .03f, ry + y + .03f, METAL, me);
    lb(T, 2.2f, 4.3f, 38.1f, 39.1f, ry + .1f, ry + .42f, METAL, me);
    lb(T, 2.15f, 4.35f, 38.1f, 39.12f, ry + .42f, ry + .58f, CONC, V(.38f, .36f, .31f));
    lb(T, 2.9f, 4.38f, 38.08f, 39.16f, ry + .56f, ry + .66f, CONC, V(.20f, .08f, .05f));
    lb(T, 2.25f, 2.75f, 38.25f, 38.95f, ry + .58f, ry + .72f, CONC, V(.45f, .44f, .40f));
    lb(T, 2.0f, 3.1f, 42.9f, 43.5f, ry + .72f, ry + .77f, CONC, V(.18f, .11f, .06f));
    for (float a : {2.05f, 3.05f}) lb(T, a - .03f, a + .03f, 42.95f, 43.45f, ry, ry + .72f, METAL, me);
    cyl(T.at(2.3f, 43.2f, ry + .77f), T.at(2.3f, 43.2f, ry + .90f), .07f, METAL, ru);
    cap(T.at(2.3f, 43.2f, ry + .98f), T.at(2.3f, 43.2f, ry + 1.06f), .055f, GLOW, V(0),
        V(1, .55f, .2f) * V(14));
    lamp(T.at(2.45f, 42.95f, ry + 1.15f), V(1, .52f, .19f), 15);
    for (int k = 0; k < 4; k++)
      cap(T.at(x1 - 2.5f + k * .18f, z1 - .14f, ry), T.at(x1 - 2.5f + k * .18f, z1 - .14f, ry + h), .06f,
          METAL, k & 1 ? ru : me);
    for (int k = 0; k < 9; k++)
      cap(T.at(5.0f + k * .12f, 38.12f, ry + .15f), T.at(5.0f + k * .12f, 38.12f, ry + .85f), .045f, METAL,
          V(.2f, .19f, .17f));
    for (float q : {0.f, .2f})
      lb(T, 4.7f, 5.0f, 38.6f + q, 38.72f + q, ry, ry + .26f, CONC, V(.05f, .035f, .025f));
    lb(T, 8.1f, 8.2f, 41, 42.3f, ry + 2.2f, ry + h, METAL, me);
  }
  // rail hall behind the great opening
  {
    float x1 = 40, z0 = 48, z1 = 68, y = RY, H = 15;
    lb(T, -2.0f, x1 + 1, z0 - 1, z1 + 1, y - 1.4f, y - .17f, CONC, cw);
    lb(T, 2, x1 + 1, z0 - 1, z1 + 1, y + H, y + H + 1, CONC, dk);
    for (float a = 2; a < x1; a += 9.5f) {
      float e = min(x1, a + 9.5f);
      if (a > 18 && a < 25) {
        lb(T, a, 21.2f, z0 - 1, z0, y - .2f, y + H, CONC, cw);
        lb(T, 23.6f, e, z0 - 1, z0, y - .2f, y + H, CONC, cw);
        lb(T, 21.2f, 23.6f, z0 - 1, z0, y + 2.8f, y + H, CONC, cw);
      } else if (a < 21.2f && e > 21.2f) {
        lb(T, a, 21.2f, z0 - 1, z0, y - .2f, y + H, CONC, cw);
        lb(T, 23.6f, e + .01f, z0 - 1, z0, y - .2f, y + H, CONC, cw);
        lb(T, 21.2f, 23.6f, z0 - 1, z0, y + 2.8f, y + H, CONC, cw);
      } else
        lb(T, a, e, z0 - 1, z0, y - .2f, y + H, CONC, cw * V(.8f + .3f * r()));
      lb(T, a, e, z1, z1 + 1, y - .2f, y + H, CONC, cw * V(.8f + .3f * r()));
      lb(T, a - .4f, a + .4f, z0, z0 + .7f, y, y + H, CONC, dk);
      lb(T, a - .4f, a + .4f, z1 - .7f, z1, y, y + H, CONC, dk);
      lb(T, a - .4f, a + .4f, z0, z1, y + H - 1.3f, y + H, CONC, dk);
    }
    lb(T, x1, x1 + 1, z0 - 1, z1 + 1, y - .2f, y + H, CONC, cw);
    lb(T, 20.4f, 24.4f, 44, 48.2f, y - .6f, y, CONC, cw);
    lb(T, 20.4f, 21.2f, 43.8f, 48, y, y + 3.6f, CONC, cw);
    lb(T, 23.6f, 24.4f, 43.8f, 48, y, y + 3.6f, CONC, cw);
    lb(T, 20.4f, 24.4f, 43.8f, 48, y + 2.8f, y + 3.6f, CONC, dk);
    for (float a : {10.f, 28.f})
      for (float b : {53.f, 63.f}) {
        lb(T, a - 1, a + 1, b - .18f, b + .18f, y + 13.2f, y + 13.4f, GLOW, V(0), OR * V(7));
        lamp(T.at(a, b, y + 12.2f), V(1, .46f, .17f), a < 20 ? 95 : 70);
      }
    for (int k = 0; k < 14; k++) {
      float a = 4 + r() * 33, b = r() < .5f ? z0 + 1.4f + r() * 2 : z1 - 1.4f - r() * 2, w = .5f + r() * 1.1f;
      lb(T, a - w, a + w, b - w * .7f, b + w * .7f, y, y + w * 1.5f, METAL, r() < .4f ? ru : me);
    }
    for (int k = 0; k < 5; k++)
      barrel(T.at(33 + k * .85f, z0 + 1.1f + (k & 1) * .6f, y), .34f, 1.0f, k & 1 ? ru : V(.1f, .17f, .19f));
    // four anchor points above the opening, worn bright on the inside
    for (int k = 0; k < 4; k++) {
      float b = 50.2f + k * 5.2f, Y = y + 18.6f;
      V c = T.at(-2.6f, b, Y);
      lb(T, -1.6f, .3f, b - 1.5f, b + 1.5f, Y + .4f, Y + 4.2f, CONC, dk);
      lb(T, -3.6f, -.2f, b - .55f, b + .55f, Y + 1.2f, Y + 3.2f, METAL, me);
      turn(c, T.w, V(0, 1, 0), {{2.0f, -.5f, .2f}, {2.0f, .5f, .2f}, {1.18f, .42f, .0f}, {1.18f, -.42f, .0f}},
           true, 0, 2 * PI, 36, 12, METAL, me * V(1.2f), .3f);
      turn(c, T.w, V(0, 1, 0), {{1.17f, .44f, 0}, {1.10f, .2f, .1f}, {1.10f, -.2f, .1f}, {1.17f, -.44f, 0}},
           false, 0, 2 * PI, 36, 1, METAL, V(.62f, .60f, .56f), 0);
    }
  }
}
