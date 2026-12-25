// Scene "outpost", inside: the cabin with its faceted windows, the desk with its instruments, the living corner behind.
// Things that stand in the reference picture are placed by their pixels there: see px() and desk().
#pragma once
#include "mesh.hpp"
enum { GEAR = 17, WOOD, LEATHER, RUG, PAPER, KEYS, ROCK, LEAF, FLOOR, CLOTH, DESK };
Part RM;  // everything that never moves in the cabin
struct Disp {
  int kind, cell;  // 0 screen, 1 printed paper, 2 camera picture, 3 dial
  V c, u, v;       // middle, half width, half height
};
vector<Disp> DISP;
struct Pane {
  vector<V> q;
  V n;
};
vector<Pane> PANES;

// ---- the camera of the first view: picture 1796 x 1010, 793 pixels per unit, horizon at row 215
const V EYE(0, 1.75f, 0);
V ray(float u, float v) {
  return V((u - 898) / 793, (505 - v) / 793 - .366f, 1);
}
struct Pl {
  V p, n;
  V at(float u, float v) const {
    V d = ray(u, v);
    return EYE + d * V(dot(p - EYE, n) / dot(d, n));
  }
  // the point of the plane at height y with x given
  V xy(float x, float y) const { return V(x, y, p.z - (n.x * (x - p.x) + n.y * (y - p.y)) / n.z); }
};
const Pl P1{V(-.043f, .75f, 1.91f), norm(V(.1635f, .1564f, .974f))};
const V HB = norm(V(-.72f, 0, -.694f));
const Pl P2{P1.at(430, 385), norm(cross(P1.at(690, 78) - P1.at(430, 385), HB))};
V desk(float u, float v, float y = .752f) {
  V d = ray(u, v);
  return EYE + d * V((y - EYE.y) / d.y);
}
// ---- a small frame of its own for each thing
struct Fm {
  V o, x, y, z;
  V w(float a, float b, float c) const { return o + x * V(a) + y * V(b) + z * V(c); }
  V d(V q) const { return x * V(q.x) + y * V(q.y) + z * V(q.z); }
  Fm at(float a, float b, float c) const { return {w(a, b, c), x, y, z}; }
  // leaned back by t: the front face looks up
  Fm lean(float t) const {
    float c = cosf(t), s = sinf(t);
    return {o, x, y * V(c) + z * V(s), z * V(c) - y * V(s)};
  }
};
// z points away from the one who looks at it, x to his right
Fm fm(V o, float yaw) {
  return {o, V(cosf(yaw), 0, -sinf(yaw)), V(0, 1, 0), V(sinf(yaw), 0, cosf(yaw))};
}
void fb(const Fm& f, V a, V b, int m, V col, float bev = .004f) {
  vector<V> q;
  for (int i = 0; i < 8; i++) q.push_back(f.w(i & 1 ? a.x : b.x, i & 2 ? a.y : b.y, i & 4 ? a.z : b.z));
  // small keys and lamps: six plain faces less the one nobody sees
  if (bev == 0 && (m == KEYS || m == GLOW) && b.x - a.x < .2f) {
    auto quad = [&](int p, int r, int s, int t) {
      V n = norm(cross(q[r] - q[p], q[s] - q[p])), c = (q[0] + q[7]) * V(.5f);
      if (dot(n, q[p] - c) < 0) n = n * V(-1);
      for (auto k : {array<int, 3>{p, r, s}, array<int, 3>{p, s, t}}) RM.push_back({{q[k[0]], n, .02f}, {q[k[1]], n, .02f}, {q[k[2]], n, .02f}, m, col});
    };
    quad(4, 5, 7, 6), quad(0, 1, 5, 4), quad(2, 3, 7, 6), quad(0, 2, 6, 4), quad(1, 3, 7, 5);
    if (b.z - a.z > .05f || b.y - a.y > .1f) quad(0, 1, 3, 2);
    return;
  }
  hull(RM, q, m, col, bev);
}
// box whose top is drawn in by t at the front and back
void wedge(const Fm& f, float w, float h0, float h1, float d, int m, V col, float bev = .005f) {
  hull(RM,
       {f.w(-w, 0, -d), f.w(w, 0, -d), f.w(-w, 0, d), f.w(w, 0, d), f.w(-w, h0, -d), f.w(w, h0, -d),
        f.w(-w, h1, d), f.w(w, h1, d)},
       m, col, bev);
}
void knob(const Fm& f, V p, float r, float h, V col = V(.02f), int m = KEYS) {
  lathe(RM, f.w(p.x, p.y, p.z), f.z * V(-1), {{0, 0}, {r, 0}, {r, h * .8f}, {r * .85f, h}, {0, h}}, r > .012f ? 14 : 8, m, col);
}
void led(const Fm& f, V p, V col, float r = .0032f) {
  fb(f, p + V(-r, -r, -.002f), p + V(r, r, .001f), GLOW, col, 0);
}
void screen(const Fm& f, V c, float w, float h, int cell, int kind = 0) {
  DISP.push_back({kind, cell, f.w(c.x, c.y, c.z), f.x * V(w), f.y * V(h)});
}
void ghostF(const Fm& f, V a, V b, float yaw, float lean = 0, int m = METAL) {
  V c = (a + b) * V(.5f);
  ob(f.w(c.x, c.y, c.z), (mx(a, b) - mn(a, b)) * V(.5f), yaw, lean, m, V(.05f));
  S.back().gh = 1;
}
// ---- colours
const V cG(.030f, .040f, .043f), cGd(.016f, .019f, .021f), cGl(.085f, .10f, .102f), cK(.012f, .013f, .014f),
    cWal(.115f, .050f, .021f), cWald(.060f, .026f, .012f), cLe(.085f, .038f, .018f), cBra(.30f, .20f, .075f),
    cAmb(1.f, .50f, .10f), cGrn(.15f, 1.f, .38f), cRed(1.f, .07f, .03f), cBlu(.22f, .62f, 1.f);

// ---- window: a closed line of points in one plane becomes a deep frame with seal, bolts and a pane
vector<V> rounded(const vector<V>& q, float r) {
  vector<V> o;
  size_t n = q.size();
  for (size_t i = 0; i < n; i++) {
    V a = q[(i + n - 1) % n], b = q[i], c = q[(i + 1) % n], u = norm(a - b), v = norm(c - b);
    float t = min(r, .42f * min(len(a - b), len(c - b)));
    V s = b + u * V(t), e = b + v * V(t);
    const int K = r > .08f ? 5 : 3;
    for (int k = 0; k <= K; k++) {
      float f = k / (float)K;
      o.push_back(s * V((1 - f) * (1 - f)) + b * V(2 * f * (1 - f)) + e * V(f * f));
    }
  }
  return o;
}
void window(vector<V> q, V n, float w, float r = .09f, float wall = .34f, V col = cG) {
  q = rounded(q, r);
  size_t N = q.size();
  V c(0);
  for (V p : q) c = c + p * V(1.f / N);
  // outward in the plane at every point, mitred
  auto off = [&](size_t i, float e) {
    V a = q[(i + N - 1) % N], b = q[i], d = q[(i + 1) % N];
    V n1 = norm(cross(b - a, n)), n2 = norm(cross(d - b, n));
    if (dot(n1, b - c) < 0) n1 = n1 * V(-1);
    if (dot(n2, b - c) < 0) n2 = n2 * V(-1);
    V m = norm(n1 + n2);
    return b + m * V(e / max(.35f, dot(m, n1)));
  };
  PANES.push_back({q, n});
  auto strip = [&](float e0, float e1, float z0, float z1, int m, V k, float bev) {
    for (size_t i = 0; i < N; i++) {
      size_t j = (i + 1) % N;
      hull(RM,
           {off(i, e0) + n * V(z0), off(i, e1) + n * V(z0), off(j, e0) + n * V(z0), off(j, e1) + n * V(z0),
            off(i, e0) + n * V(z1), off(i, e1) + n * V(z1), off(j, e0) + n * V(z1), off(j, e1) + n * V(z1)},
           m, k, bev);
    }
  };
  strip(-.012f, .012f, -.022f, .014f, KEYS, V(.010f), 0);         // rubber
  strip(.006f, w, -.075f, .05f, GEAR, col, 0);                    // the frame itself
  strip(w * .62f, w * .80f, -.090f, -.074f, GEAR, col * V(1.35f), 0);  // a raised rim on it
  strip(w * .9f, wall, -.05f, .035f, GEAR, col * V(.62f), 0);     // and the wall it sits in
  float run = 0;
  for (size_t i = 0; i < N; i++) {
    V a = off(i, w * .36f), b = off((i + 1) % N, w * .36f), d = b - a;
    float l = len(d);
    for (float t = .11f - run; t < l; t += .11f)
      if (t > 0) lathe(RM, a + d * V(t / l) - n * V(.075f), n * V(-1), {{.0075f, 0}, {.0075f, .004f}, {.0045f, .007f}, {0, .007f}}, 6, GEAR, col * V(1.8f));
    run = fmodf(run + l, .11f);
  }
}
void bar(V a, V b, V up, float w, float h, int m, V col, float bev = .008f) {
  V d = norm(b - a), s = norm(cross(d, up)), t = cross(s, d);
  vector<V> q;
  for (V e : {a, b})
    for (float i : {-1.f, 1.f})
      for (float j : {-1.f, 1.f}) q.push_back(e + s * V(i * w) + t * V(j * h));
  hull(RM, q, m, col, bev);
}
void wire(vector<V> q, float r, V col = V(.008f), int seg = 5) {
  // soften the corners
  vector<V> o{q[0]};
  for (size_t i = 0; i + 1 < q.size(); i++) {
    V a = q[i ? i - 1 : 0], b = q[i], c = q[i + 1], d = q[min(i + 2, q.size() - 1)];
    for (int k = 1; k <= 6; k++) {
      float t = k / 6.f, t2 = t * t, t3 = t2 * t;
      o.push_back((b * V(2) + (c - a) * V(t) + (a * V(2) - b * V(5) + c * V(4) - d) * V(t2) +
                   (b * V(3) - a - c * V(3) + d) * V(t3)) * V(.5f));
    }
  }
  for (size_t i = 0; i + 1 < o.size(); i++) {
    V d = o[i + 1] - o[i];
    if (len(d) > 1e-4f) lathe(RM, o[i], d, {{r, -r * .2f}, {r, len(d) + r * .2f}}, seg, KEYS, col);
  }
}

// ---- soft things: a rounded box with a belly, buttons pull it in
void soft(const Fm& f, V h, float r, float belly, int bx, int bz, int m, V col, int n = 12) {
  auto pt = [&](V c) {
    V q = c * h, in = mx(mn(q, h - V(r)), V(r) - h), e = q - in;
    float l = len(e);
    if (l > 1e-6f) q = in + e * V(r / l);
    float bl = (1 - c.x * c.x) * (1 - c.z * c.z);
    if (c.y > .5f) q.y += belly * sqrtf(max(0.f, bl)) * (c.y > .99f ? 1 : 0);
    if (bx && c.y > .99f) {
      float u = (c.x * .5f + .5f) * bx, v = (c.z * .5f + .5f) * bz, s = 0;
      float du = fabsf(u - floorf(u + .5f)), dv = fabsf(v - floorf(v + .5f));
      // creases between the buttons
      s = .35f * expf(-du * 9) + .35f * expf(-dv * 9) + .9f * expf(-(du * du + dv * dv) * 60);
      q.y -= .018f * s * min(1.f, 6 * bl);
    }
    return f.w(q.x, q.y, q.z);
  };
  n = bx ? 8 : n;
  const int F = bx ? max(n, 5 * max(bx, bz)) : n;
  for (int a = 0; a < 3; a++)
    for (float s : {-1.f, 1.f}) {
      if (a == 1 && s < 0) continue;
      int g = a == 1 ? min(F, 42) : n;
      auto at = [&](float i, float j) {
        V c;
        // points gather at the rim where it bends
        auto w = [&](float t) { t = t / g * 2 - 1; return a == 1 && bx ? t : t * (1.5f - .5f * t * t); };
        float u = w(i), v = w(j);
        (a == 0 ? c.x : a == 1 ? c.y : c.z) = s;
        (a == 0 ? c.y : a == 1 ? c.z : c.x) = u;
        (a == 0 ? c.z : a == 1 ? c.x : c.y) = v;
        return pt(c);
      };
      auto mv = [&](int i, int j) {
        float e = .4f;
        V p = at(i, j), u = at(min((float)g, i + e), j) - at(max(0.f, i - e), j), v = at(i, min((float)g, j + e)) - at(i, max(0.f, j - e));
        V n = cross(u, v) * V(s);
        return MV{p, len(n) > 1e-12f ? norm(n) : f.y, .2f};
      };
      vector<MV> G;
      for (int i = 0; i <= g; i++)
        for (int j = 0; j <= g; j++) G.push_back(mv(i, j));
      for (int i = 0; i < g; i++)
        for (int j = 0; j < g; j++) {
          MV A = G[i * (g + 1) + j], B = G[(i + 1) * (g + 1) + j], C = G[(i + 1) * (g + 1) + j + 1], D = G[i * (g + 1) + j + 1];
          RM.push_back({A, B, C, m, col});
          RM.push_back({A, C, D, m, col});
        }
    }
  if (bx)
    for (int i = 1; i < bx; i++)
      for (int j = 1; j < bz; j++) {
        V p = pt(V(i * 2.f / bx - 1, 1, j * 2.f / bz - 1));
        lathe(RM, p, f.y, {{.013f, -.004f}, {.011f, .004f}, {0, .007f}}, 8, m, col * V(.8f));
      }
}
void ball(V c, V h, int m, V col, float rough, int seed, int n = 14) {
  auto at = [&](int i, int j) {
    float a = i * 6.2831853f / n, b = -1.5708f + j * 3.14159f / (n / 2);
    V d(cosf(a) * cosf(b), sinf(b), sinf(a) * cosf(b));
    float k = 1 + rough * (fbm(d * V(1.3f) + V(seed * 7.1f), 3) - .5f) * 2;
    // broken rather than round: pushed against a few planes
    R r{(uint32_t)seed * 7919u + 13u};
    for (int q = 0; q < 6; q++) r();
    for (int q = 0; q < 9; q++) {
      V p = norm(V(r() - .5f, r() - .5f, r() - .5f) + V(1e-3f));
      float e = dot(p, d) * k, lim = .62f + .25f * r();
      if (e > lim) k *= lim / e;
    }
    return c + d * h * V(k);
  };
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n / 2; j++) {
      V a = at(i, j), b = at(i + 1, j), d = at(i + 1, j + 1), e = at(i, j + 1);
      for (auto t : {array<V, 3>{a, d, b}, array<V, 3>{a, e, d}}) {
        V n2 = cross(t[1] - t[0], t[2] - t[0]);
        if (len(n2) < 1e-9f) continue;
        n2 = norm(n2);
        if (dot(n2, t[0] - c) < 0) n2 = n2 * V(-1);
        RM.push_back({{t[0], n2, .1f}, {t[1], n2, .1f}, {t[2], n2, .1f}, m, col});
      }
    }
}

// ---- instruments
// keys in rows on a sloped face; lit: share of keys whose legend glows
void keys(const Fm& f, V o, int nx, int ny, float px, float py, V col, V glow, float lit, int seed) {
  R r{(uint32_t)seed * 40503u + 7u};
  for (int i = 0; i < 5; i++) r();
  for (int j = 0; j < ny; j++)
    for (int i = 0; i < nx; i++) {
      V c = o + V((i + .5f) * px + (j & 1 ? px * .25f : 0), -(j + .5f) * py, 0);
      float w = px * .42f, h = py * .40f;
      fb(f, c + V(-w, -h, -.006f), c + V(w, h, .002f), KEYS, col, 0);
      if (r() < lit) fb(f, c + V(-w * .5f, -h * .3f, -.0066f), c + V(w * .5f, h * .35f, -.005f), GLOW, glow * V(.35f + .65f * r()), 0);
    }
}
// a front panel at random: knobs, switches, lamps, small windows; always useful looking, never the same
void panel(const Fm& f, float w, float h, int seed, float dens = 1, V glow = cAmb) {
  R r{(uint32_t)seed * 2654435u + 99u};
  for (int i = 0; i < 6; i++) r();
  float y = h - .012f;
  while (y > -h + .02f) {
    float rh = .022f + .030f * r();
    float x = -w + .012f, q = r();
    while (x < w - .018f) {
      if (q < .34f) {
        float R0 = .006f + .008f * r();
        knob(f, V(x + R0, y - rh * .5f, 0), R0, .012f + R0 * .6f, r() < .2f ? V(.25f) : V(.018f));
        fb(f, V(x + R0 - .0008f, y - rh * .5f, -.0215f - R0 * .6f + .008f), V(x + R0 + .0008f, y - rh * .5f + R0 * .8f, -.012f), KEYS, V(.5f), 0);
        x += 2 * R0 + .012f + .01f * r();
      } else if (q < .62f) {
        fb(f, V(x, y - rh * .5f - .0045f, -.004f), V(x + .011f, y - rh * .5f + .0045f, .001f), KEYS, V(.03f), 0);
        if (r() < .55f * dens) led(f, V(x + .0055f, y - rh * .5f, -.0045f), (r() < .72f ? glow : r() < .6f ? cGrn : cRed) * V(2.2f + 2 * r()), .0026f);
        x += .0155f;
      } else if (q < .8f) {
        // toggle switches
        lathe(RM, f.w(x + .004f, y - rh * .5f, 0), f.z * V(-1), {{.004f, 0}, {.004f, .004f}, {0, .004f}}, 7, GEAR, V(.3f));
        V d = norm(V(0, r() < .5f ? .6f : -.6f, -1));
        lathe(RM, f.w(x + .004f, y - rh * .5f, -.003f), f.d(d), {{.0014f, 0}, {.0021f, .013f}, {0, .015f}}, 6, GEAR, V(.42f));
        x += .015f + .004f * r();
      } else {
        // plates with engraved lines, now and then a lit window
        float l = .03f + .05f * r();
        if (x + l > w) break;
        fb(f, V(x, y - rh * .82f, -.0025f), V(x + l, y - rh * .12f, .001f), KEYS, V(.011f), 0);
        if (r() < .4f * dens) fb(f, V(x + .004f, y - rh * .62f, -.0032f), V(x + l * (.4f + .5f * r()), y - rh * .40f, -.002f), GLOW, glow * V(1.6f), 0);
        x += l + .008f;
      }
    }
    y -= rh + .006f;
  }
}
void screws(const Fm& f, float w, float h) {
  for (float i : {-1.f, 1.f})
    for (float j : {-1.f, 1.f}) knob(f, V(i * (w - .008f), j * (h - .008f), 0), .0035f, .0022f, V(.2f), GEAR);
}
// a boxed instrument: front at z = 0 looks at the viewer
void unit(const Fm& f, float w, float h, float d, V col, int seed, float dens = 1, V glow = cAmb) {
  fb(f, V(-w, -h, 0), V(w, h, d), GEAR, col, .005f);
  fb(f, V(-w + .006f, -h + .006f, -.003f), V(w - .006f, h - .006f, .002f), GEAR, col * V(.7f), .0015f);
  Fm g = f.at(0, 0, -.003f);
  screws(g, w - .004f, h - .004f);
  panel(g, w - .014f, h - .010f, seed, dens, glow);
}
void monitor(V c, float yaw, float back, float w, float h, int cell, float deep = .05f) {
  Fm f = fm(c, yaw).lean(back);
  float b = w > .2f ? .030f : .024f;
  // rim round the glass, housing drawn in towards the back
  fb(f, V(-w - b, h, -.010f), V(w + b, h + b, .02f), KEYS, cK, .003f);
  fb(f, V(-w - b, -h - b * 1.35f, -.010f), V(w + b, -h, .02f), KEYS, cK, .003f);
  for (float s : {-1.f, 1.f}) fb(f, V(s * w, -h, -.010f), V(s * (w + b), h, .02f), KEYS, cK, .003f);
  hull(RM,
       {f.w(-w - b, -h - b, .02f), f.w(w + b, -h - b, .02f), f.w(-w - b, h + b, .02f), f.w(w + b, h + b, .02f),
        f.w(-w * .8f, -h * .8f, .02f + deep), f.w(w * .8f, -h * .8f, .02f + deep), f.w(-w * .8f, h * .8f, .02f + deep), f.w(w * .8f, h * .8f, .02f + deep)},
       KEYS, cK, .004f);
  screen(f, V(0, 0, -.001f), w, h, cell);
  led(f, V(w - .02f, -h - b * .7f, -.0105f), cGrn * V(2), .002f);
  led(f, V(w - .032f, -h - b * .7f, -.0105f), cAmb * V(2), .002f);
  ghostF(f, V(-w - b, -h - b, 0), V(w + b, h + b, .05f), yaw, -back);
}
void paper(vector<array<float, 2>> q, float y, int cell, bool stack = false) {
  V p[4];
  for (int i = 0; i < 4; i++) p[i] = desk(q[i][0], q[i][1], y);
  V c = (p[0] + p[1] + p[2] + p[3]) * V(.25f), u = (p[1] + p[2] - p[0] - p[3]) * V(.25f), v = (p[0] + p[1] - p[2] - p[3]) * V(.25f);
  if (stack) {
    hull(RM, {c - u - v, c + u - v, c - u + v, c + u + v, c - u - v - V(0, .012f, 0), c + u - v - V(0, .012f, 0), c - u + v - V(0, .012f, 0), c + u + v - V(0, .012f, 0)}, PAPER, V(.42f, .40f, .35f), 0);
  }
  DISP.push_back({1, cell, c + V(0, .0012f, 0), u, v});
}
void mug(V p, float r, float h, V col, float ha) {
  lathe(RM, p, V(0, 1, 0), {{0, 0}, {r * .9f, 0}, {r, h * .1f}, {r, h}, {r * .88f, h}, {r * .86f, h * .25f}, {0, h * .22f}}, 20, KEYS, col);
  lathe(RM, p + V(0, h * .74f, 0), V(0, 1, 0), {{r * .87f, 0}, {0, .0005f}}, 16, KEYS, V(.018f, .008f, .004f));
  vector<V> q;
  V o(cosf(ha), 0, sinf(ha));
  for (int i = 0; i <= 6; i++) {
    float a = -1.35f + 2.7f * i / 6;
    q.push_back(p + V(0, h * .52f, 0) + o * V(r * .92f + cosf(a) * r * .55f) + V(0, sinf(a) * h * .30f, 0));
  }
  tube(RM, q, r * .13f, 6, KEYS, col);
}

// ---- things by their four corners in the picture (back left, back right, front right, front left)
struct Slab {
  Fm f;  // on its face, z into the body
  float w, h;
};
struct Foot {
  string n;
  V c, x, z;
  float w, d, y0, y1;
};
vector<Foot> FEET;  // what stands where; clash() reports whatever runs into something else
void reg(const char* n, const Fm& f, float ox, float oz, float w, float d, float y0, float y1) {
  FEET.push_back({n, f.w(ox, 0, oz), norm(V(f.x.x, 0, f.x.z)), norm(V(f.z.x, 0, f.z.z)), w, d, f.o.y + y0, f.o.y + y1});
}
Slab slab4(const char* n, vector<array<float, 2>> q, float yb, float yf, int m, V col, float bev) {
  V p[4];
  for (int i = 0; i < 4; i++) p[i] = desk(q[i][0], q[i][1], i < 2 ? yb : yf);
  V c = (p[0] + p[1] + p[2] + p[3]) * V(.25f), x = (p[1] - p[0] + p[2] - p[3]) * V(.25f), y = (p[0] - p[3] + p[1] - p[2]) * V(.25f);
  float w = len(x), h = len(y);
  // a true rectangle: what is askew is shared between both directions
  V a = norm(x), b = norm(y), s = norm(a + b), d = norm(a - b);
  a = norm(s + d);
  b = norm(s - d);
  Fm f{c, a, b, cross(a, b)};
  // body: straight down to the desk
  vector<V> k;
  float lo = 1e9f, hi = -1e9f;
  for (float i : {-1.f, 1.f})
    for (float j : {-1.f, 1.f}) {
      V t = f.w(i * w, j * h, 0);
      k.push_back(t);
      k.push_back(V(t.x, .752f, t.z));
      lo = min(lo, t.y), hi = max(hi, t.y);
    }
  hull(RM, k, m, col, bev);
  V fx = norm(V(a.x, 0, a.z)), fz(-fx.z, 0, fx.x);
  FEET.push_back({n, V(c.x, 0, c.z), fx, fz, w * hypotf(a.x, a.z), h * hypotf(b.x, b.z), .752f, hi});
  if (hi > .80f) {
    ob(V(c.x, (.752f + c.y) / 2, c.z), V(w, (c.y - .752f) / 2, h * hypotf(b.x, b.z)), atan2f(-fx.z, fx.x), 0, METAL, V(.05f));
    S.back().gh = 1;
  }
  return {f, w, h};
}
void clash() {
  for (size_t i = 0; i < FEET.size(); i++)
    for (size_t j = i + 1; j < FEET.size(); j++) {
      auto &a = FEET[i], &b = FEET[j];
      if (min(a.y1, b.y1) - max(a.y0, b.y0) < .002f) continue;
      float least = 9;
      for (V ax : {a.x, a.z, b.x, b.z}) {
        float r = fabsf(dot(a.x, ax)) * a.w + fabsf(dot(a.z, ax)) * a.d + fabsf(dot(b.x, ax)) * b.w + fabsf(dot(b.z, ax)) * b.d;
        V dl(b.c.x - a.c.x, 0, b.c.z - a.c.z);
        least = min(least, r - fabsf(dot(dl, ax)));
      }
      if (least > .003f) printf("CLASH %s / %s: %.0f mm\n", a.n.c_str(), b.n.c_str(), least * 1000);
    }
}

// ================================================================ the cabin
const float WL = -2.9f;              // left wall
const float ZB = -7.4f;              // back wall
const V GA(3.35f, .42f, 0), GM(3.02f, 1.62f, 0), GT(1.95f, 2.62f, 0);  // section of the great glazing
void shell() {
  // windows in front, taken point by point from the reference picture
  window({P1.at(576, 616), P1.at(574, 326), P1.at(722, 96), P1.at(792, 62), P1.at(1345, 55), P1.at(1640, 93), P1.at(1768, 207), P1.at(1754, 550), P1.at(1562, 692), P1.at(880, 634)}, P1.n, .050f, .085f, .12f);
  // closed corners round the big window
  auto shut = [&](const Pl& P, vector<array<float, 2>> q) {
    vector<V> k;
    for (auto& p : q) k.push_back(P.at(p[0], p[1]) + P.n * V(.012f));
    plate(RM, k, P.n * V(.03f), GEAR, cG * V(.6f), 0);
  };
  shut(P1, {{1540, 712}, {1772, 548}, {1900, 548}, {1900, 790}, {1540, 790}});
  shut(P1, {{1630, 78}, {1790, 215}, {1900, 215}, {1900, -20}, {1630, -20}});
  shut(P1, {{1755, 200}, {1755, 560}, {1900, 560}, {1900, 200}});
  plate(RM, {P2.xy(-1.30f, .70f), P2.xy(WL, .70f), P2.xy(WL, .90f), P2.xy(-1.30f, .90f)}, P2.n * V(.03f), GEAR, cG * V(.6f), 0);
  window({P2.at(172, 40), P2.at(700, 52), P2.at(672, 104), P2.at(440, 384), P2.xy(-1.36f, .92f), P2.xy(-2.12f, .92f)}, P2.n, .036f, .06f, .06f);
  window({P2.xy(-2.76f, 1.92f), P2.at(66, 40), P2.xy(-2.32f, .92f), P2.xy(-2.80f, .92f)}, P2.n, .036f, .06f, .08f);
  // the pillar between them: a heavy bent beam with a second skin
  {
    V a = P1.at(395, 420), b = P1.at(716, 60), d = norm(b - a), n = norm(P1.n + P2.n);
    a = a - d * V(.75f);
    b = b + d * V(.12f);
    // one broad worn girder with a low rail along its middle
    bar(a - n * V(.040f), b - n * V(.040f), n, .062f, .050f, GEAR, V(.040f, .054f, .058f), .010f);
    bar(a - n * V(.094f), b - n * V(.094f), n, .040f, .005f, GEAR, V(.052f, .070f, .075f), .003f);
    for (int i = 0; i < 12; i++) {
      V p = a + (b - a) * V((i + .5f) / 12) - n * V(.099f);
      lathe(RM, p, n * V(-1), {{.006f, 0}, {.006f, .004f}, {0, .006f}}, 6, GEAR, cGl);
    }
    V e = P2.xy(-2.2f, .86f), g = P2.at(120, 56);
    bar(e - P2.n * V(.07f), g - P2.n * V(.07f), P2.n, .05f, .05f, GEAR, cG * V(1.1f), .014f);
  }
  // from the head of the slanted windows up to the lid
  plate(RM, {P2.xy(-.42f, 2.065f), P2.xy(-2.98f, 1.985f), P2.xy(-2.98f, 2.80f), P2.xy(-.42f, 2.42f)}, P2.n * V(.04f), GEAR, cG * V(.62f), 0);
  plate(RM, {V(WL - .1f, 1.96f, -.50f), V(WL - .1f, 1.96f, -.30f), V(WL - .1f, 2.80f, -.85f), V(WL - .1f, 2.80f, -1.3f)}, V(.11f, 0, 0), GEAR, cG * V(.62f), 0);
  // left wall with a long window towards the dish
  {
    V n(-1, 0, 0);
    window({V(WL, .92f, .62f), V(WL, 2.0f, -.62f), V(WL, 2.05f, -2.55f), V(WL, 1.72f, -2.9f), V(WL, 1.18f, -2.9f), V(WL, .92f, -2.62f)}, n, .06f, .10f, .2f);
    auto w = [&](float y0, float y1, float z0, float z1) {
      fb(fm(V(0), 0), V(WL - .12f, y0, z0), V(WL + .012f, y1, z1), GEAR, cG * V(.75f), .004f);
      box(V(WL - .12f, y0, z0), V(WL, y1, z1), METAL, V(.05f));
      S.back().gh = 1;
    };
    w(-.1f, .80f, -3.1f, 1.5f);
    w(2.12f, 2.8f, -3.1f, .1f);
    w(-.1f, 2.8f, ZB, -3.02f);
  }
  // walls under and over the front windows
  auto low = [&](V a, V b, V n, float y0, float y1) {
    V m(n.x, 0, n.z);
    m = norm(m);
    hull(RM, {V(a.x, y0, a.z), V(b.x, y0, b.z), V(a.x, y0, a.z) + m * V(.1f), V(b.x, y0, b.z) + m * V(.1f), V(a.x, y1, a.z), V(b.x, y1, b.z), V(a.x, y1, a.z) + m * V(.1f), V(b.x, y1, b.z) + m * V(.1f)}, GEAR, cG * V(.6f), .003f);
    V c = (a + b) * V(.5f) + m * V(.17f), d = b - a;
    ob(V(c.x, (y0 + y1) / 2 - .1f, c.z), V(hypotf(d.x, d.z) / 2 + .1f, (y1 - y0) / 2 + .1f, .18f), -atan2f(d.z, d.x), 0, METAL, V(.05f));
    S.back().gh = 1;
  };
  low(P1.xy(-1.45f, .75f), P1.xy(1.95f, .75f), P1.n, -.1f, .74f);
  low(P2.xy(-1.50f, .75f), P2.xy(WL, .75f), P2.n, -.1f, .74f);
  // right wall of the cockpit, then the step out to the living room
  fb(fm(V(0), 0), V(1.93f, -.1f, .12f), V(2.05f, 2.8f, 1.75f), GEAR, cG * V(.55f));
  box(V(1.93f, -.1f, .12f), V(2.05f, 2.8f, 1.75f), METAL, V(.05f));
  S.back().gh = 1;
  fb(fm(V(0), 0), V(1.93f, -.1f, .04f), V(3.42f, 2.8f, .16f), WOOD, cWald, .004f);
  box(V(1.93f, -.1f, .04f), V(3.45f, 2.8f, .16f), CONC, V(.1f));
  S.back().gh = 1;
  // roof: a low metal lid over the desk that climbs to the wooden ceiling
  V r0[] = {V(0, 2.13f, 1.98f), V(0, 2.20f, 1.10f), V(0, 2.62f, .10f)};
  for (int i = 0; i < 2; i++) {
    V a = r0[i], b = r0[i + 1];
    hull(RM, {V(WL, a.y, a.z), V(2.0f, a.y, a.z), V(WL, b.y, b.z), V(2.0f, b.y, b.z), V(WL, a.y + .1f, a.z), V(2.0f, a.y + .1f, a.z), V(WL, b.y + .1f, b.z), V(2.0f, b.y + .1f, b.z)}, KEYS, cK, .003f);
    V c = (a + b) * V(.5f), d = b - a;
    ob(c + V(-.45f, .06f, 0), V(2.5f, .05f, len(d) / 2 + .02f), 0, asinf(d.y / len(d)), METAL, V(.05f));
    S.back().gh = 1;
  }
  for (float x : {-2.0f, -1.05f, .05f, 1.15f}) {
    bar(V(x, 2.10f, 1.95f), V(x, 2.17f, 1.10f), V(0, 1, 0), .03f, .035f, GEAR, cG);
    bar(V(x, 2.17f, 1.10f), V(x, 2.59f, .10f), V(0, 1, 0), .03f, .035f, GEAR, cG);
  }
  // wooden ceiling: boards along the room
  {
    R r{880301};
    int n = 32;
    for (int i = 0; i < n; i++) {
      float x0 = WL + (GT.x + .05f - WL) * i / n, x1 = WL + (GT.x + .05f - WL) * (i + 1) / n;
      float z = .12f, l = 1.2f + 2 * r();
      while (z > ZB) {
        float e = max(ZB, z - l);
        fb(fm(V(0), 0), V(x0 + .0015f, 2.62f, e + .001f), V(x1 - .0015f, 2.66f, z - .001f), WOOD, cWal * V(.62f + .5f * r()), .003f);
        z = e;
        l = 2.2f + 1.4f * r();
      }
    }
    box(V(WL, 2.63f, ZB), V(GT.x + .1f, 2.8f, .15f), CONC, V(.1f));
    S.back().gh = 1;
    for (float z : {-1.9f, -3.9f, -5.9f}) bar(V(WL, 2.57f, z), V(GT.x, 2.57f, z), V(0, 1, 0), .035f, .055f, GEAR, cG, .008f);
  }
  // floor: polished screed
  fb(fm(V(0), 0), V(WL, -.12f, ZB), V(3.45f, 0, 2.2f), FLOOR, V(.060f, .056f, .052f), 0);
  box(V(WL, -.2f, ZB), V(3.5f, 0, 2.2f), CONC, V(.2f));
  S.back().gh = 1;
  // back wall: panelling to the left of the rock
  fb(fm(V(0), 0), V(WL, -.1f, ZB - .1f), V(3.45f, 2.8f, ZB), GEAR, cG * V(.45f));
  box(V(WL, -.1f, ZB - .12f), V(3.5f, 2.8f, ZB), CONC, V(.1f));
  S.back().gh = 1;
  // ---- the great glazing of the living room, leaning in like a greenhouse
  float zs[] = {-.02f, -2.25f, -4.45f, -6.65f};
  const float SK = .5f;  // the ribs lean along the wall
  auto g = [&](V s, float z, float k) { return V(s.x, s.y, z - SK * k); };
  V n1 = norm(V(1.20f, .33f, 0)), n2 = norm(V(1.0f, 1.07f, 0));
  for (int i = 0; i < 3; i++) {
    float a = zs[i], b = zs[i + 1];
    window({g(GA, a - .10f, 0), g(GA, b + .10f, 0), g(GM, b + .10f, .5f), g(GM, a - .10f, .5f)}, n1, .045f, .05f, .07f);
    window({g(GM, a - .10f, .5f) + V(-.03f, .03f, 0), g(GM, b + .10f, .5f) + V(-.03f, .03f, 0), g(GT, b + .10f, 1), g(GT, a - .10f, 1)}, n2, .045f, .05f, .07f);
  }
  for (float z : zs) {
    V p[] = {g(GA, z, 0) - V(0, .5f, 0), g(GA, z, 0), g(GM, z, .5f), g(GT, z, 1), g(GT, z, 1) + V(-.12f, .06f, 0)};
    vector<V> q = rounded({p[0], p[1], p[2], p[3], p[4]}, .22f);
    for (size_t i = 0; i + 1 < q.size(); i++) {
      V d = q[i + 1] - q[i];
      if (len(d) < .002f || len(d) > 1.6f) continue;
      bar(q[i] - V(.05f, .03f, 0), q[i + 1] - V(.05f, .03f, 0), V(0, 0, 1), .055f, .05f, GEAR, cG * V(1.15f), .010f);
    }
  }
  fb(fm(V(0), 0), V(3.30f, -.1f, ZB), V(3.45f, .37f, .1f), GEAR, cG * V(.8f));
  fb(fm(V(0), 0), V(3.06f, .355f, ZB), V(3.40f, .395f, .1f), WOOD, cWal * V(.8f), .006f);
  box(V(3.30f, -.1f, ZB), V(3.45f, .37f, .1f), METAL, V(.05f));
  S.back().gh = 1;
  // closed ends of the glazing, because the ribs lean
  for (int e = 0; e < 2; e++) {
    float z = e ? ZB : .1f, k = e ? zs[3] : zs[0];
    plate(RM, {V(GA.x, GA.y, z), V(GA.x, GA.y, k), V(GM.x, GM.y, k - SK * .5f), V(GM.x, GM.y, z)}, V(.05f, .01f, 0), GEAR, cG * V(.7f), 0);
    plate(RM, {V(GM.x, GM.y, z), V(GM.x, GM.y, k - SK * .5f), V(GT.x, GT.y, k - SK), V(GT.x, GT.y, z)}, V(.03f, .05f, 0), GEAR, cG * V(.7f), 0);
  }
}

// ================================================================ the desk in front of the windows
void deskRun() {
  const float Y = .75f;
  V a1 = P1.xy(1.93f, Y), a0 = P1.xy(-1.45f, Y), b0 = P2.xy(WL, Y);
  V in[] = {V(1.93f, Y, 1.30f), V(.37f, Y, 1.42f), V(-.05f, Y, .98f), V(-.92f, Y, .10f), V(-1.30f, Y, -.32f), V(WL, Y, -.32f)};
  V top = V(.034f, .030f, .027f), dn(0, -.045f, 0);
  auto slab = [&](vector<V> q) { plate(RM, q, dn, DESK, top, .004f); };
  slab({in[0], in[1], a0 + V(1.9f, 0, -.2f) * V(0), a1});
  slab({in[1], in[2], a0});
  slab({in[2], in[3], V(-1.9f, Y, 1.62f), a0});
  slab({in[3], in[4], V(WL, Y, .5f), b0, V(-1.9f, Y, 1.62f)});
  slab({in[4], in[5], V(WL, Y, .5f)});
  // worn wooden edge towards the room
  for (int i = 0; i < 4; i++) bar(in[i] + V(0, -.022f, 0), in[i + 1] + V(0, -.022f, 0), V(0, 1, 0), .010f, .030f, DESK, V(.030f, .026f, .023f), .005f);
  // ghosts for the light
  for (int i = 0; i < 9; i++) {
    float t = (i + .5f) / 9;
    V p = i < 4 ? V(1.7f - i * .42f, Y - .03f, 1.62f) : V(-.35f - (i - 4) * .5f, Y - .03f, 1.35f - (i - 4) * .27f);
    ob(p, i < 4 ? V(.22f, .02f, .24f) : V(.34f, .02f, .46f), i < 4 ? .16f : -.75f, 0, METAL, V(.05f));
    S.back().gh = 1;
    (void)t;
  }
  // under it: crates, drawers, a kick plate with cables behind
  auto crate = [&](float x, float z, float yaw, V h, V col, int k) {
    Fm f = fm(V(x, 0, z), yaw);
    fb(f, V(-h.x, 0, -h.z), V(h.x, h.y * 2, h.z), GEAR, col, .014f);
    for (int i = 0; i < k; i++) {
      float y0 = h.y * 2 * (i + .06f) / k, y1 = h.y * 2 * (i + .94f) / k;
      fb(f, V(-h.x + .014f, y0, -h.z - .010f), V(h.x - .014f, y1, -h.z + .01f), GEAR, col * V(1.25f), .006f);
      fb(f, V(-.05f, (y0 + y1) / 2 - .008f, -h.z - .026f), V(.05f, (y0 + y1) / 2 + .006f, -h.z - .008f), GEAR, V(.12f), .004f);
    }
    ghostF(f, V(-h.x, 0, -h.z), V(h.x, h.y * 2, h.z), yaw);
  };
  crate(.660f, 1.545f, .09f, V(.133f, .322f, .150f), V(.095f, .092f, .068f), 3);
  crate(1.055f, 1.500f, .10f, V(.200f, .330f, .165f), V(.060f, .076f, .084f), 1);
  crate(-.9f, .86f, -.78f, V(.22f, .33f, .22f), V(.036f, .040f, .042f), 4);
  crate(-1.95f, .12f, -.6f, V(.24f, .33f, .24f), V(.046f, .050f, .050f), 3);

  // ---- three monitors on one dark housing, fitted to the picture
  monitor(V(-1.273f, 1.113f, 1.530f), -.666f, -.02f, .25f, .216f, 0, .09f);
  monitor(V(-.862f, 1.146f, 1.770f), -.509f, .02f, .148f, .206f, 1, .09f);
  monitor(V(-.430f, 1.243f, 1.690f), -.560f, .06f, .170f, .152f, 2, .07f);
  {
    Fm a = fm(V(-1.273f, .752f, 1.530f), -.666f);
    fb(a, V(-.262f, 0, .035f), V(.285f, .150f, .235f), KEYS, cK, .012f);
    fb(a, V(-.20f, .02f, .028f), V(.20f, .125f, .04f), KEYS, cK * V(.7f), .004f);
    reg("Gehäuse 1", a, 0, .135f, .285f, .10f, 0, .15f);
    Fm b = fm(V(-.862f, .752f, 1.770f), -.509f);
    fb(b, V(-.165f, 0, .025f), V(.165f, .175f, .16f), KEYS, cK, .012f);
    reg("Gehäuse 2", b, 0, .092f, .165f, .067f, 0, .175f);
    // the third hangs on an arm behind the console
    Fm c = fm(V(-.430f, 1.243f, 1.690f), -.560f);
    bar(c.w(0, 0, .07f), c.w(0, 0, .15f), V(0, 1, 0), .030f, .030f, KEYS, cK);
    bar(c.w(0, .03f, .15f), c.w(0, -.49f, .15f), c.z, .022f, .022f, KEYS, cK);
    fb(fm(V(c.w(0, 0, .15f).x, .752f, c.w(0, 0, .15f).z), -.56f), V(-.07f, 0, -.05f), V(.07f, .012f, .05f), KEYS, cK, .004f);
    ghostF(a, V(-.262f, 0, .035f), V(.285f, .150f, .235f), -.666f);
  }
  // camera pictures on the first one: one large, three small
  {
    Fm f = fm(V(-1.273f, 1.113f, 1.530f), -.666f).lean(-.02f).at(0, 0, -.002f);
    screen(f, V(-.0925f, .008f, 0), .100f, .141f, 0, 2);
    screen(f, V(.0665f, .0969f, 0), .052f, .052f, 1, 2);
    screen(f, V(.0665f, -.0157f, 0), .052f, .052f, 2, 2);
    screen(f, V(.1810f, .0242f, 0), .056f, .060f, 3, 2);
    // a camera, a clip and loose wire on the rims
    Fm t = fm(V(-1.273f, 1.113f, 1.530f), -.666f);
    fb(t, V(-.020f, .247f, .002f), V(.030f, .292f, .045f), KEYS, cK, .006f);
    fb(t, V(-.028f, .285f, -.004f), V(.036f, .297f, .040f), KEYS, cK, .004f);
    knob(t.at(.004f, .268f, .002f), V(0), .012f, .010f, V(.022f));
    fb(t, V(.225f, .245f, .005f), V(.255f, .262f, .035f), KEYS, cK, .003f);
    wire({t.w(.03f, .262f, .03f), t.w(.09f, .268f, .035f), t.w(.16f, .252f, .03f), t.w(.225f, .252f, .02f)}, .0024f);
  }
  const V slate(.080f, .116f, .126f), night(.020f, .032f, .035f), deep(.030f, .047f, .053f);
  // ---- the slab with the red clock
  {
    Slab s = slab4("Uhrpult", {{238, 733}, {412, 665}, {492, 757}, {327, 838}}, .885f, .800f, GEAR, slate, .010f);
    Fm f = s.f;
    float w = s.w, h = s.h;
    screws(f, w - .003f, h - .004f);
    screen(f.at(-w * .42f, -h * .06f, -.0012f), V(0), w * .40f, h * .70f, 3);
    fb(f, V(w * .06f, h * .56f, -.0015f), V(w * .92f, h * .92f, .004f), KEYS, cK, .001f);
    screen(f, V(w * .42f, h * .74f, -.0024f), w * .30f, h * .115f, 4);
    lathe(RM, f.w(w * .84f, h * .78f, -.0015f), f.z * V(-1), {{.0085f, 0}, {.0085f, .003f}, {0, .009f}}, 14, GLOW, cRed * V(3));
    for (int i = 0; i < 7; i++) knob(f, V(w * (.14f + i * .125f), h * .46f, 0), .0040f, .007f, V(.02f));
    // key field: two rows of flat keys, a window with four lamps between them
    fb(f, V(w * .10f, -h * .52f, -.0012f), V(w * .90f, h * .34f, .004f), KEYS, cK, .001f);
    for (int j = 0; j < 2; j++)
      for (int i = 0; i < 4; i++) fb(f, V(w * (.14f + i * .19f), j ? -h * .48f : h * .06f, -.0050f), V(w * (.14f + i * .19f + .165f), j ? -h * .20f : h * .30f, 0), KEYS, V(.024f), .0015f);
    for (int i = 0; i < 4; i++) led(f, V(w * (.34f + i * .10f), -h * .07f, -.0014f), cRed * V(3.6f), .0032f);
    for (int i = 0; i < 9; i++) knob(f, V(w * (-.02f + i * .11f), -h * (i % 2 ? .74f : .80f), 0), i % 3 ? .0032f : .0050f, .008f, i % 3 ? V(.16f) : V(.02f));
    for (float y : {.12f, -.02f}) knob(f, V(w * .02f, h * y, 0), .0042f, .008f, V(.02f));
  }
  // ---- the low panel in front of it
  {
    Slab s = slab4("Schaltleiste", {{332, 866}, {465, 795}, {521, 816}, {383, 891}}, .800f, .786f, GEAR, slate * V(.85f), .006f);
    Fm f = s.f;
    fb(f, V(-s.w * .30f, -s.h * .20f, -.0012f), V(s.w * .45f, s.h * .55f, .003f), KEYS, V(.10f, .135f, .14f), .001f);
    fb(f, V(-s.w * .28f, s.h * .02f, -.0022f), V(s.w * .02f, s.h * .12f, 0), GLOW, cAmb * V(1.3f), 0);
    led(f, V(-s.w * .16f, s.h * .24f, -.0014f), cRed * V(3), .003f);
    panel(f, s.w - .006f, s.h - .005f, 41, .35f);
  }
  // ---- console with amber text and glowing keys, its lamp column to the right, the keyboard before it
  {
    Slab s = slab4("Textpult", {{453, 624}, {622, 580}, {692, 712}, {545, 766}}, .930f, .800f, GEAR, night, .008f);
    Fm f = s.f;
    float w = s.w, h = s.h;
    fb(f, V(-w * .97f, h * .30f, -.0012f), V(-w * .06f, h * .95f, .003f), KEYS, cK, .001f);
    fb(f, V(w * .02f, h * .42f, -.0012f), V(w * .95f, h * .95f, .003f), KEYS, cK, .001f);
    screen(f, V(-w * .52f, h * .62f, -.0022f), w * .42f, h * .29f, 5);
    screen(f, V(w * .48f, h * .68f, -.0022f), w * .43f, h * .24f, 6);
    fb(f, V(w * .30f, h * .18f, -.0016f), V(w * .72f, h * .32f, .002f), GLOW, V(1.f, .92f, .74f) * V(2.6f), .001f);
    fb(f, V(-w * .62f, h * .15f, -.0010f), V(-w * .18f, h * .175f, .001f), GLOW, V(.55f, 1.f, .12f) * V(2), 0);
    keys(f, V(-w * .92f, h * .02f, 0), 8, 5, w * .104f, h * .165f, V(.022f, .019f, .014f), cAmb * V(4.2f), .95f, 11);
    keys(f, V(w * .06f, h * .06f, 0), 8, 5, w * .108f, h * .165f, V(.022f, .019f, .014f), cAmb * V(4.2f), .95f, 12);
    Slab c = slab4("Lampenleiste", {{655, 616}, {702, 600}, {760, 688}, {720, 706}}, .915f, .812f, GEAR, night * V(1.2f), .005f);
    for (int j = 0; j < 7; j++)
      for (int i = 0; i < 3; i++) {
        V p(c.w * (-.62f + i * .62f), c.h * (.84f - j * .27f), 0);
        knob(c.f, p, (i + j) % 3 ? .0044f : .0070f, .009f, V(.018f));
        if ((i * 7 + j * 5) % 4 == 0) led(c.f, p + V(0, .0105f, 0), ((i + j) % 3 ? cAmb : cGrn) * V(3), .0022f);
      }
    led(c.f, V(-c.w * .60f, c.h * .93f, 0), V(1.f, .9f, .12f) * V(3.4f), .0050f);
    fb(c.f, V(c.w * .05f, -c.h * .93f, -.001f), V(c.w * .85f, -c.h * .70f, .002f), GLOW, V(.05f, .40f, .16f), 0);
    Slab k = slab4("Tastatur 1", {{545, 789}, {708, 735}, {743, 768}, {624, 823}}, .790f, .778f, KEYS, V(.030f, .040f, .043f), .005f);
    keys(k.f, V(-k.w * .66f, k.h * .55f, 0), 15, 5, k.w * .098f, k.h * .30f, V(.014f), V(.10f, .16f, .17f), .92f, 14);
    for (int i = 0; i < 3; i++) led(k.f, V(-k.w * (.76f + .06f * i), -k.h * .1f * i, -.001f), cRed * V(1.6f), .0034f);
    Slab q = slab4("Knopfleiste", {{722, 728}, {786, 707}, {799, 731}, {751, 751}}, .797f, .790f, GEAR, night * V(1.6f), .004f);
    lathe(RM, q.f.w(0, 0, 0), q.f.z * V(-1), {{.0085f, 0}, {.0085f, .005f}, {0, .010f}}, 14, GLOW, V(1.f, .42f, .08f) * V(2.8f));
    for (float x : {-.7f, -.4f, .42f, .74f}) knob(q.f, V(q.w * x, 0, 0), .0056f, .011f, V(.02f));
  }
  // ---- two units at the lower left, a box with a handset behind them
  {
    Slab s = slab4("Frequenzgerät", {{88, 848}, {202, 800}, {293, 893}, {190, 950}}, .850f, .788f, GEAR, deep, .007f);
    Fm f = s.f;
    float w = s.w, h = s.h;
    screws(f, w, h);
    fb(f, V(-w * .55f, h * .38f, -.0012f), V(w * .95f, h * .90f, .003f), KEYS, cK, .001f);
    screen(f, V(0, h * .62f, -.0022f), w * .34f, h * .085f, 7);
    for (int i = 0; i < 3; i++) fb(f, V(w * (.45f + .16f * i), h * (.50f + .1f * (i & 1)), -.0020f), V(w * (.57f + .16f * i), h * (.53f + .1f * (i & 1)), 0), GLOW, cAmb * V(2.4f), 0);
    led(f, V(-w * .72f, h * .42f, 0), cRed * V(2.6f), .0034f);
    for (float y : {.10f, -.02f}) fb(f, V(-w * .85f, h * y, -.0008f), V(w * .85f, h * (y + .02f), .001f), KEYS, cK, 0);
    fb(f, V(-w * .10f, -h * .52f, -.0010f), V(w * .72f, -h * .30f, .002f), KEYS, V(.006f), .001f);
    knob(f, V(-w * .62f, -h * .70f, 0), .0150f, .016f, V(.016f));
    knob(f, V(-w * .55f, h * .10f, 0), .0080f, .012f, V(.016f));
    led(f, V(w * .84f, -h * .42f, 0), V(1.f, .86f, .10f) * V(3), .0036f);
    for (int i = 0; i < 4; i++) fb(f, V(w * (.05f + i * .15f), -h * .80f, -.0030f), V(w * (.05f + i * .15f + .09f), -h * .70f, 0), KEYS, V(.16f, .24f, .26f), 0);
    Slab t = slab4("Lampengerät", {{-75, 915}, {75, 855}, {148, 932}, {5, 1003}}, .850f, .788f, GEAR, deep, .007f);
    panel(t.f, t.w - .008f, t.h * .92f, 62, 1.5f);
    for (int i = 0; i < 5; i++) led(t.f, V(t.w * (-.4f + i * .16f), -t.h * .05f, -.001f), cGrn * V(2.4f), .0026f);
    // box with rounded edge, a red lamp, on it a handset and a sheet of metal
    Fm b = fm(V(-1.375f, .752f, 1.215f), -.74f);
    fb(b, V(-.17f, 0, -.055f), V(.12f, .100f, .10f), GEAR, slate * V(.8f), .014f);
    reg("Kasten links", b, -.025f, .0225f, .145f, .0775f, 0, .10f);
    fb(b, V(.055f, .040f, -.0565f), V(.082f, .054f, -.05f), GLOW, cRed * V(3.4f), .001f);
    lathe(RM, b.w(-.06f, .100f, .02f), V(0, 1, 0), {{.042f, 0}, {.040f, .010f}, {.022f, .020f}, {.014f, .034f}, {.026f, .040f}, {0, .044f}}, 18, KEYS, cK);
    fb(b.at(.06f, .100f, .035f), V(-.075f, 0, -.05f), V(.10f, .0025f, .055f), GEAR, V(.12f, .165f, .175f), 0);
    // cables running down between the units
    wire({f.w(w * .8f, -h * .7f, .02f), V(-.700f, .757f, 1.010f), V(-.690f, .757f, .955f), V(-.735f, .757f, .925f), V(-.775f, .770f, .945f)}, .0030f);
    fb(fm(V(-.765f, .752f, .950f), -.6f), V(-.026f, 0, -.018f), V(.026f, .016f, .018f), KEYS, V(.05f, .07f, .075f), .004f);
  }
  // ---- the far left end: steering of the telescope, a chart table, a lamp
  {
    float yw = -1.18f;
    Fm b = fm(V(-1.70f, .752f, .335f), yw);
    wedge(b, .24f, .04f, .16f, .17f, GEAR, cGl * V(.62f), .009f);
    Fm f = fm(b.w(0, .10f, 0), yw).lean(1.23f).at(0, 0, -.006f);
    screen(f, V(-.135f, .055f, -.0015f), .085f, .085f, 24, 3);
    screen(f, V(.055f, .055f, -.0015f), .085f, .085f, 26, 3);
    fb(f, V(.15f, .0f, -.004f), V(.225f, .14f, .001f), KEYS, cK, .003f);
    keys(f, V(.155f, .132f, -.004f), 3, 6, .0215f, .0205f, V(.03f), cAmb * V(2.6f), .6f, 77);
    panel(Fm{f.w(0, -.115f, 0), f.x, f.y, f.z}, .222f, .050f, 78, 1.1f);
    // two wheels to turn it by hand
    for (float x : {-.12f, .10f}) {
      Fm w = fm(b.w(x, .05f, -.185f), yw);
      lathe(RM, w.o, w.z * V(-1), {{0, 0}, {.012f, 0}, {.012f, .03f}, {.038f, .032f}, {.044f, .038f}, {.038f, .044f}, {0, .044f}}, 24, KEYS, V(.03f));
    }
    monitor(V(-2.18f, 1.125f, .600f), -1.02f, .04f, .205f, .150f, 22);
    monitor(V(-2.52f, 1.125f, .135f), -1.30f, .04f, .205f, .150f, 21);
    paper({{0, 0}, {0, 0}, {0, 0}, {0, 0}}, .756f, 19);
    DISP.pop_back();
    auto sheet = [&](float x, float z, float yaw, float w, float h, int cell) { DISP.push_back({1, cell, V(x, .7565f + .0006f * cell / 16, z), V(cosf(yaw) * w, 0, -sinf(yaw) * w), V(sinf(yaw) * h, 0, cosf(yaw) * h)}); };
    sheet(-1.52f, -.08f, -.9f, .15f, .20f, 18);
    sheet(-1.75f, -.14f, -1.25f, .15f, .20f, 17);
    sheet(-1.12f, .30f, -.55f, .11f, .15f, 20);
    // leather pad with the log, loose sheets, headphones laid aside
    Fm pad = fm(V(-1.20f, .752f, .72f), -.72f);
    fb(pad, V(-.24f, 0, -.16f), V(.24f, .004f, .16f), LEATHER, V(.030f, .020f, .014f), .001f);
    sheet(-1.27f, .66f, -.72f, .105f, .14f, 19);
    sheet(-1.10f, .80f, -.66f, .105f, .14f, 16);
    sheet(-1.52f, .46f, -1.05f, .12f, .16f, 20);
    for (float s : {-1.f, 1.f}) lathe(RM, V(-1.62f + s * .055f, .754f, .74f + s * .05f), V(0, 1, 0), {{0, 0}, {.040f, 0}, {.044f, .012f}, {.040f, .030f}, {.026f, .034f}, {0, .030f}}, 20, LEATHER, V(.018f));
    tube(RM, {V(-1.675f, .775f, .69f), V(-1.71f, .772f, .78f), V(-1.665f, .770f, .86f), V(-1.585f, .772f, .85f), V(-1.565f, .775f, .79f)}, .0065f, 7, GEAR, V(.10f));
    wire({V(-1.60f, .762f, .70f), V(-1.52f, .757f, .62f), V(-1.42f, .757f, .60f), V(-1.38f, .757f, .50f)}, .0022f);
    mug(V(-1.42f, .752f, .13f), .034f, .072f, V(.05f, .11f, .12f), 1.7f);
    // desk lamp, jointed
    V o(-2.62f, .752f, -.18f), k1 = o + V(.05f, .34f, .10f), k2 = o + V(.40f, .52f, .18f);
    lathe(RM, o, V(0, 1, 0), {{0, 0}, {.075f, 0}, {.075f, .014f}, {.02f, .022f}, {0, .022f}}, 24, KEYS, V(.17f, .055f, .02f));
    tube(RM, {o, k1, k2}, .006f, 7, GEAR, cBra);
    for (V q : {k1, k2}) lathe(RM, q - V(0, 0, .012f), V(0, 0, 1), {{0, 0}, {.014f, 0}, {.014f, .024f}, {0, .024f}}, 12, GEAR, cBra);
    V dd = norm(V(.25f, -1, .05f));
    lathe(RM, k2 - dd * V(.03f), dd, {{0, 0}, {.022f, .004f}, {.03f, .04f}, {.075f, .13f}, {.072f, .13f}, {.026f, .045f}, {0, .02f}}, 26, KEYS, V(.17f, .055f, .02f));
    cap(k2 + dd * V(.055f), k2 + dd * V(.065f), .022f, GLOW, V(0), V(1.f, .58f, .26f) * V(6));
    lamp(k2 + dd * V(.17f), V(1.f, .50f, .20f), .16f);
  }
  // ---- printer, a second unit on it, a slim one beside them, cables curling over
  {
    // corner nearest to the eye, the next one to the right, depth and height
    auto dev = [&](const char* n, V N, V Rr, float d, float h, V col, float bev) {
      V x = Rr - N;
      float w = hypotf(x.x, x.z) / 2, yaw = atan2f(-x.z, x.x);
      Fm f = fm((N + Rr) * V(.5f), yaw);
      fb(f, V(-w, 0, 0), V(w, h, d), GEAR, col, bev);
      reg(n, Fm{V(f.o.x, f.o.y, f.o.z), f.x, f.y, f.z}, 0, d / 2, w, d / 2, 0, h);
      return Slab{f, w, h};
    };
    V a = desk(773, 705), b = desk(843, 677);
    Slab p = dev("Drucker", a, b, .150f, .098f, night * V(1.7f), .009f);
    fb(p.f, V(-p.w * .30f, .018f, -.010f), V(p.w * .80f, .070f, .01f), GEAR, slate * V(.62f), .005f);
    fb(p.f, V(-p.w * .10f, .040f, -.0125f), V(p.w * .55f, .047f, -.008f), KEYS, cK, 0);
    fb(p.f, V(-p.w * .92f, .016f, -.0025f), V(-p.w * .62f, .036f, .002f), KEYS, cK, 0);
    V up(0, .100f, 0), sh(-.012f, 0, .055f);
    Slab q = dev("Gerät darauf", a + up + sh, b + up + sh, .140f, .078f, night * V(1.5f), .012f);
    fb(q.f, V(-q.w * .15f, .022f, -.016f), V(q.w * .92f, .066f, .01f), GEAR, slate * V(.50f), .010f);
    lathe(RM, q.f.w(q.w * .80f, .046f, -.016f), q.f.z * V(-1), {{.017f, 0}, {.017f, .006f}, {.012f, .010f}, {0, .010f}}, 18, KEYS, V(.03f));
    lathe(RM, q.f.w(-q.w * .15f, .078f, .07f), V(0, 1, 0), {{.030f, 0}, {.028f, .006f}, {0, .008f}}, 20, KEYS, cK);
    for (int i = 0; i < 6; i++) fb(q.f, V(-q.w * .1f + i * .011f, .078f, .03f), V(-q.w * .1f + i * .011f + .006f, .0795f, .11f), KEYS, V(.02f), 0);
    Slab r = dev("Netzteil", desk(852, 664), desk(884, 654), .055f, .135f, night * V(1.9f), .007f);
    knob(r.f, V(-r.w * .1f, .045f, 0), .012f, .012f, V(.03f));
    knob(r.f, V(r.w * .1f, .098f, 0), .008f, .010f, V(.03f));
    led(r.f, V(r.w * .4f, .112f, -.001f), cRed * V(1.4f), .003f);
    fb(r.f, V(-.012f, .135f, .01f), V(.016f, .150f, .04f), KEYS, cK, .004f);
    // thick hose with a bend, thin wires behind
    V t0 = r.f.w(.002f, .150f, .025f), t1 = q.f.w(q.w * .7f, .070f, .06f);
    wire({t1, t1 + V(.012f, .035f, 0), (t0 + t1) * V(.5f) + V(.0f, .055f, 0), t0 + V(0, .035f, 0), t0}, .0068f, V(.007f), 8);
    wire({q.f.w(-.03f, .07f, .10f), q.f.w(-.03f, .125f, .11f), q.f.w(.03f, .135f, .11f), q.f.w(.07f, .115f, .10f), q.f.w(.075f, .07f, .09f)}, .0036f);
    wire({q.f.w(.045f, .07f, .11f), q.f.w(.06f, .13f, .12f), q.f.w(.10f, .135f, .12f), q.f.w(.13f, .08f, .10f), q.f.w(.135f, -.02f, .09f)}, .0030f);
    wire({t0 + V(.01f, -.03f, 0), V(.005f, .885f, 1.79f), V(.020f, .82f, 1.77f), V(.010f, .757f, 1.76f), V(.05f, .757f, 1.74f)}, .0030f);
    // router, below it a flat drive, adapters and a cube, all wired up
    Slab u = slab4("Router", {{862, 665}, {928, 682}, {877, 707}, {810, 688}}, .784f, .784f, GEAR, slate * V(1.15f), .003f);
    fb(u.f, V(-u.w * .2f, u.h * .2f, -.004f), V(u.w * .3f, u.h * .55f, 0), KEYS, cK, .001f);
    fb(u.f, V(u.w * .35f, -u.h * .5f, -.003f), V(u.w * .75f, -u.h * .25f, 0), KEYS, cK, .001f);
    Fm m = fm(desk(812, 722), -.15f);
    fb(m, V(-.040f, 0, -.012f), V(.030f, .024f, .014f), KEYS, cK, .006f);
    reg("Adapter", m, -.005f, .001f, .035f, .013f, 0, .024f);
    Fm n = fm(desk(912, 727), -.1f);
    fb(n, V(-.014f, 0, -.012f), V(.014f, .036f, .014f), KEYS, cK, .003f);
    reg("Würfel", n, 0, .001f, .014f, .013f, 0, .036f);
    wire({m.w(-.04f, .012f, 0), m.w(-.075f, .006f, -.01f), m.w(-.085f, .006f, .02f), m.w(-.05f, .006f, .04f)}, .0026f);
    wire({m.w(.03f, .012f, 0), m.w(.07f, .006f, .01f), m.w(.085f, .006f, .035f), m.w(.05f, .006f, .045f), m.w(.01f, .022f, .02f)}, .0030f);
    wire({m.w(.02f, .012f, -.012f), m.w(.045f, .006f, -.035f), m.w(.055f, .006f, -.07f), desk(858, 762)}, .0028f);
    wire({n.w(.014f, .02f, 0), n.w(.05f, .008f, 0), n.w(.085f, .006f, .008f), n.w(.12f, .006f, -.004f)}, .0028f);
  }
  // ---- cup, kettle, papers
  mug(desk(662, 904), .0290f, .062f, V(.17f, .165f, .155f), .15f);
  reg("Becher", fm(desk(662, 904), 0), 0, 0, .029f, .029f, 0, .062f);
  {
    V p = desk(946, 678);  // the kettle
    lathe(RM, p, V(0, 1, 0), {{0, 0}, {.056f, 0}, {.058f, .006f}, {.050f, .012f}, {.036f, .092f}, {.030f, .104f}, {.024f, .108f}, {.022f, .114f}, {0, .115f}}, 26, KEYS, V(.013f, .016f, .017f));
    tube(RM, {p + V(.030f, .100f, 0), p + V(.050f, .104f, 0), p + V(.062f, .088f, 0), p + V(.063f, .050f, 0), p + V(.050f, .030f, 0)}, .0064f, 8, KEYS, V(.010f));
    fb(fm(p + V(-.050f, .056f, 0), 0), V(-.008f, 0, -.004f), V(.012f, .005f, .004f), KEYS, cK, 0);
    reg("Kanne", fm(p, 0), .002f, 0, .060f, .056f, 0, .115f);
  }
  paper({{940, 703}, {1078, 716}, {1056, 771}, {897, 742}}, .7565f, 17);
  paper({{960, 698}, {1030, 701}, {1000, 722}, {930, 716}}, .7545f, 16);
  // open notebook: two pages that bulge, a yellowed block under them
  paper({{1066, 703}, {1116, 706}, {1100, 749}, {1030, 733}}, .7660f, 16, true);
  paper({{1118, 706}, {1262, 729}, {1224, 774}, {1102, 749}}, .7680f, 18, true);
  {
    Fm s = fm(desk(975, 712, .757f), .10f);  // spectacle case, pen, a small folder
    soft(Fm{s.w(-.01f, .010f, .018f), s.x, s.y, s.z}, V(.052f, .010f, .014f), .010f, .002f, 0, 0, KEYS, V(.020f, .028f, .031f), 6);
    tube(RM, {desk(957, 717, .762f), desk(998, 727, .762f)}, .0032f, 6, KEYS, V(.014f));
    fb(fm(desk(1048, 701, .752f), .12f), V(-.046f, 0, -.012f), V(.046f, .013f, .012f), KEYS, V(.026f, .038f, .042f), .004f);
    fb(fm(desk(1027, 716, .757f), .12f), V(-.036f, 0, -.016f), V(.036f, .002f, .016f), PAPER, V(.05f, .16f, .20f), 0);
    tube(RM, {desk(1088, 722, .771f), desk(1103, 711, .771f)}, .0026f, 6, KEYS, V(.014f));
    fb(fm(desk(1165, 724, .771f), .16f), V(-.022f, 0, -.007f), V(.026f, .0015f, .007f), KEYS, V(.05f, .035f, .02f), 0);
  }
  {
    // machine case with a pile of papers: near corner, corner to the left, depth to the right
    V N = desk(860, 960), L = desk(693, 925), x = N - L;
    float w = hypotf(x.x, x.z) / 2, yaw = atan2f(-x.z, x.x), d = .084f;
    Fm f = fm((N + L) * V(.5f), yaw);
    fb(f, V(-w, .006f, 0), V(w, .092f, d * 2), GEAR, night * V(1.2f), .008f);
    fb(f, V(-w * .97f, 0, .006f), V(w * .97f, .010f, d * 2 - .006f), KEYS, cK, .002f);
    fb(f, V(-w * .80f, .040f, -.006f), V(-w * .42f, .060f, .004f), GEAR, slate * V(.7f), .004f);
    tube(RM, {f.w(-w * .42f, .050f, -.004f), f.w(-w * .12f, .046f, -.010f)}, .0065f, 7, KEYS, cK);
    lathe(RM, f.w(w * .30f, .056f, 0), f.z * V(-1), {{.024f, 0}, {.022f, .004f}, {0, .005f}}, 18, GEAR, night * V(2.f));
    // right side: grip, dial, latch
    Fm s{f.w(w, 0, d), f.z, f.y, f.x * V(-1)};
    tube(RM, {s.w(-.080f, .030f, -.004f), s.w(-.070f, .030f, -.026f), s.w(-.018f, .040f, -.026f), s.w(-.010f, .042f, -.004f)}, .0085f, 8, KEYS, V(.014f));
    lathe(RM, s.w(.040f, .052f, 0), s.z * V(-1), {{.017f, 0}, {.017f, .008f}, {.013f, .011f}, {0, .011f}}, 18, GEAR, V(.06f, .075f, .08f));
    fb(s, V(.058f, .070f, -.008f), V(.090f, .088f, .002f), GEAR, slate * V(.5f), .003f);
    reg("Maschine", f, 0, d, w, d, 0, .092f);
    ghostF(f, V(-w, 0, 0), V(w, .12f, d * 2), yaw);
    paper({{672, 854}, {762, 806}, {915, 825}, {868, 886}}, .862f, 18, true);
    paper({{684, 851}, {770, 804}, {905, 822}, {852, 880}}, .872f, 16, true);
    paper({{712, 843}, {752, 803}, {864, 818}, {838, 857}}, .882f, 19, true);
  }
  // large pile in front, beige folder under it, mat and a second sheet
  paper({{505, 838}, {644, 886}, {628, 905}, {480, 851}}, .7545f, 18);
  paper({{470, 868}, {632, 914}, {566, 1012}, {340, 985}}, .7570f, 16);
  paper({{455, 872}, {614, 903}, {522, 1012}, {345, 972}}, .772f, 17, true);
  {
    V p[] = {desk(640, 946, .7535f), desk(868, 1006, .7535f), desk(800, 1080, .7535f), desk(556, 1030, .7535f)};
    plate(RM, {p[0], p[1], p[2], p[3]}, V(0, -.0012f, 0), KEYS, V(.010f, .020f, .026f), 0);
  }
  paper({{636, 964}, {782, 1001}, {735, 1056}, {552, 1013}}, .7565f, 16);
  // ---- keyboard with its bar, tray with a key in it
  {
    Slab k = slab4("Tastatur 2", {{783, 806}, {862, 752}, {930, 772}, {868, 822}}, .772f, .772f, KEYS, V(.020f, .028f, .031f), .004f);
    keys(k.f, V(-k.w * .93f, k.h * .52f, 0), 14, 5, k.w * .132f, k.h * .28f, V(.013f), V(.10f, .16f, .17f), .92f, 15);
    fb(k.f, V(-k.w * .98f, k.h * .62f, -.010f), V(k.w * .98f, k.h * .98f, 0), KEYS, cK, .003f);
    wire({k.f.w(-k.w * .2f, k.h, -.004f), k.f.w(-k.w * .3f, k.h * 1.1f, -.03f), k.f.w(-k.w * .35f, k.h * 1.05f, -.045f)}, .0028f);
    Slab t = slab4("Schale", {{965, 765}, {1042, 780}, {990, 838}, {908, 822}}, .764f, .764f, KEYS, V(.018f, .026f, .029f), .002f);
    for (float s : {-1.f, 1.f}) {
      fb(t.f, V(s * t.w - .006f, -t.h, -.024f), V(s * t.w + .006f, t.h, .008f), KEYS, V(.016f, .022f, .025f), .003f);
      fb(t.f, V(-t.w, s * t.h - .006f, -.024f), V(t.w, s * t.h + .006f, .008f), KEYS, V(.016f, .022f, .025f), .003f);
    }
    lathe(RM, t.f.w(-.012f, -t.h * .62f, 0), t.f.z * V(-1), {{.010f, 0}, {.010f, .003f}, {.005f, .003f}, {.005f, 0}}, 14, GEAR, V(.05f));
    fb(t.f, V(0, -t.h * .66f, -.003f), V(.022f, -t.h * .58f, 0), GEAR, V(.05f), 0);
    // telephone receiver and a small socket at the edge
    Fm r = fm(desk(940, 893), .06f);
    soft(Fm{r.w(0, .011f, 0), r.x, r.y, r.z}, V(.033f, .011f, .013f), .011f, .002f, 0, 0, KEYS, V(.012f, .017f, .019f), 7);
    reg("Hörer", r, 0, 0, .033f, .013f, 0, .022f);
    fb(fm(desk(918, 929), .15f), V(-.018f, 0, -.008f), V(.018f, .004f, .008f), KEYS, cK, 0);
  }
  // ---- right side: box with tape, organiser, spectacles, stick, book, folders
  {
    V L = desk(1166, 700), N = desk(1309, 722), x = N - L;
    float w = hypotf(x.x, x.z) / 2, yaw = atan2f(-x.z, x.x);
    Fm b = fm((N + L) * V(.5f), yaw);
    fb(b, V(-w, 0, 0), V(w, .118f, .125f), GEAR, V(.020f, .027f, .029f), .004f);
    fb(b, V(-w * .06f, -.001f, -.002f), V(w * .02f, .120f, .127f), PAPER, V(.075f, .082f, .070f), 0);
    fb(b, V(w * .07f, -.001f, -.002f), V(w * .11f, .120f, .127f), PAPER, V(.075f, .082f, .070f), 0);
    fb(b, V(-w * .82f, .1172f, .055f), V(-w * .22f, .1188f, .095f), KEYS, V(.006f), 0);
    lathe(RM, b.w(w * .42f, .118f, .075f), V(0, 1, 0), {{.018f, 0}, {.018f, .003f}, {.011f, .003f}, {.010f, .001f}, {0, .001f}}, 18, KEYS, V(.012f));
    reg("Kiste", b, 0, .0625f, w, .0625f, 0, .118f);
    ghostF(b, V(-w, 0, 0), V(w, .118f, .125f), yaw);
    Slab o = slab4("Mappe", {{1278, 724}, {1322, 728}, {1310, 768}, {1259, 763}}, .772f, .770f, KEYS, V(.012f, .017f, .019f), .004f);
    fb(o.f, V(-o.w * .8f, -o.h * .86f, -.002f), V(o.w * .8f, o.h * .80f, 0), KEYS, V(.020f, .028f, .031f), .001f);
    tube(RM, {o.f.w(-o.w * .95f, -o.h * .96f, -.002f), o.f.w(o.w * .95f, -o.h * .96f, -.002f)}, .0050f, 7, KEYS, cK);
    for (int k = 0; k < 2; k++) {
      V c = desk(k ? 1368 : 1343, k ? 727 : 740, .768f);
      vector<V> r;
      for (int i = 0; i <= 12; i++) r.push_back(c + V(cosf(i * .5236f) * .021f, sinf(i * .5236f) * .010f, sinf(i * .5236f) * .012f));
      tube(RM, r, .0016f, 5, KEYS, cK);
    }
    wire({desk(1390, 780, .757f), desk(1382, 756, .757f), desk(1392, 728, .770f), desk(1368, 720, .772f)}, .0020f);
    wire({desk(1330, 690, .757f), desk(1342, 700, .757f), desk(1322, 716, .757f), desk(1300, 725, .757f)}, .0022f);
    Fm j = fm((desk(1395, 777) + desk(1472, 781)) * V(.5f), .055f);
    fb(j, V(-.068f, .004f, 0), V(.068f, .066f, .120f), GEAR, V(.026f, .034f, .037f), .005f);
    fb(j, V(-.066f, 0, .002f), V(.066f, .006f, .118f), KEYS, cK, 0);
    fb(j, V(-.0685f, .038f, -.0012f), V(.0685f, .041f, .121f), KEYS, cK, 0);
    lathe(RM, j.w(0, .066f, .062f), V(0, 1, 0), {{.052f, 0}, {.050f, .006f}, {.040f, .010f}, {.036f, .020f}, {.018f, .026f}, {.008f, .030f}, {.004f, .034f}, {.0035f, .072f}, {.0060f, .076f}, {.0055f, .084f}, {0, .086f}}, 22, KEYS, V(.013f, .017f, .018f));
    for (int i = 0; i < 5; i++) {
      float a = i * 1.2566f;
      fb(fm(j.w(cosf(a) * .034f, .086f, .062f + sinf(a) * .034f), a), V(-.012f, 0, -.005f), V(.012f, .006f, .005f), KEYS, V(.03f, .042f, .046f), .002f);
    }
    reg("Steuerknüppel", j, 0, .060f, .068f, .060f, 0, .15f);
    Slab k = slab4("Buch", {{1478, 745}, {1603, 731}, {1670, 774}, {1540, 784}}, .796f, .790f, PAPER, V(.24f, .235f, .185f), .004f);
    fb(k.f, V(-k.w * .985f, -k.h * .97f, .006f), V(k.w * .985f, k.h * .97f, .028f), PAPER, V(.30f, .29f, .24f), 0);
    fb(k.f, V(-k.w, -k.h, .028f), V(k.w, k.h, .034f), PAPER, V(.20f, .195f, .155f), .002f);
    // folders by the wall, a fan and a leaf of paper on them
    Fm q = fm(V(1.615f, .752f, 1.475f), .20f);
    for (int i = 0; i < 3; i++) {
      Fm e = fm(q.w(i * .006f, i * .021f, -i * .003f), .20f + .05f * (i - 1));
      fb(e, V(-.150f, 0, -.105f), V(.150f, .0195f, .105f), i == 1 ? PAPER : KEYS, i == 1 ? V(.26f, .26f, .22f) : V(.030f, .046f, .052f), .004f);
    }
    for (int i = 0; i < 9; i++) fb(q, V(-.125f, .0635f, -.085f + i * .013f), V(.05f, .0665f, -.079f + i * .013f), KEYS, V(.045f, .066f, .072f), 0);
    reg("Ordner", q, 0, 0, .155f, .110f, 0, .07f);
    {
      Fm e = fm(q.w(.085f, .080f, -.01f), .55f).lean(1.25f);
      DISP.push_back({1, 17, e.o, e.x * V(.055f), e.y * V(.070f)});
    }
    fb(fm(desk(1130, 663, .765f), .16f), V(-.030f, 0, -.016f), V(.030f, .007f, .016f), PAPER, V(.10f, .24f, .34f), .002f);
  }
  // wires along the sill
  wire({desk(960, 690, .757f), desk(985, 678, .757f), desk(1050, 684, .757f), desk(1120, 690, .757f), desk(1160, 700, .757f)}, .0024f);
  wire({desk(1500, 760, .757f), desk(1545, 722, .757f), desk(1610, 712, .757f), desk(1660, 732, .757f), desk(1690, 760, .757f)}, .0028f);
  wire({desk(610, 851, .757f), desk(560, 846, .757f), desk(500, 838, .757f)}, .0024f);
  fb(fm(desk(597, 851), -.2f), V(-.020f, 0, -.008f), V(.020f, .016f, .010f), KEYS, cK, .003f);
  wire({desk(612, 852, .757f), desk(640, 858, .757f), desk(676, 842, .757f), desk(700, 822, .757f), desk(668, 826, .757f), desk(720, 818, .757f)}, .0030f);
  // ---- overhead: a rounded unit at the left, a boxed one at the right, hooks, a small lamp
  lathe(RM, V(-1.36f, 2.135f, 1.22f), norm(V(1, .02f, .34f)), {{0, 0}, {.095f, 0}, {.115f, .03f}, {.115f, .36f}, {.105f, .37f}, {.105f, .40f}, {.115f, .41f}, {.112f, .74f}, {.07f, .80f}, {0, .80f}}, 26, KEYS, cK);
  for (float x : {-1.15f, -.80f}) fb(fm(V(x, 2.02f, 1.28f), -.33f), V(-.02f, -.006f, -.09f), V(.02f, .02f, .09f), KEYS, cK, .004f);
  fb(fm(V(1.02f, 2.115f, 1.42f), .10f), V(-.36f, -.05f, -.17f), V(.62f, .07f, .20f), KEYS, cK * V(1.3f), .014f);
  fb(fm(V(.02f, 2.13f, 1.75f), .1f), V(-1.0f, -.012f, -.03f), V(1.7f, .03f, .03f), KEYS, cK, .006f);
  auto hook = [&](V p, float l) {
    wire({p, p - V(.002f, l * .55f, 0), p - V(-.003f, l * .72f, 0), p - V(-.012f, l * .86f, 0), p - V(0, l, 0), p - V(.012f, l * .88f, 0), p - V(.004f, l * .74f, 0)}, .0042f, V(.008f), 6);
  };
  hook(P1.at(1310, 14) - P1.n * V(.12f), .22f);
  hook(P1.at(510, 14) - P1.n * V(.25f), .14f);
  lathe(RM, P1.at(994, 34) - P1.n * V(.15f), V(0, -1, 0), {{.026f, -.03f}, {.026f, .02f}, {.016f, .045f}, {0, .046f}}, 14, KEYS, cK);
  // ---- the column of instruments up the right edge of the window
  {
    // same place in the picture, nearer to the eye
    auto in = [](float u, float v, float k) { return EYE + (P1.at(u, v) - EYE) * V(k); };
    const float yw = .40f;
    // carrier behind everything
    {
      vector<V> q;
      for (auto& p : vector<array<float, 2>>{{1752, 205}, {1830, 190}, {1830, 600}, {1762, 560}})
        for (float k : {.93f, .955f}) q.push_back(in(p[0], p[1], k));
      hull(RM, q, KEYS, V(.014f, .018f, .019f), .006f);
    }
    auto blk = [&](float u, float v, float w, float h, float d, V col, int m = GEAR, float k = .915f) {
      Fm f = fm(in(u, v, k), yw);
      fb(f, V(-w, -h, -d), V(w, h, .05f), m, col, .005f);
      return f.at(0, 0, -d);
    };
    auto disc = [&](float u, float v, float r, V col, float k = .895f) {
      Fm f = fm(in(u, v, k), yw);
      lathe(RM, f.w(0, 0, .03f), f.z * V(-1), {{r, 0}, {r, .032f}, {r * .92f, .038f}, {r * .86f, .034f}, {0, .036f}}, 26, GEAR, col);
      return f;
    };
    const V tl(.12f, .18f, .195f);
    // camera like head with arms, two round covers, small dials
    Fm a = blk(1744, 228, .030f, .030f, .030f, tl * V(.8f));
    fb(a, V(-.052f, -.030f, -.004f), V(-.018f, -.016f, .02f), GEAR, tl * V(.7f), .003f);
    fb(a, V(-.068f, -.056f, -.004f), V(-.052f, -.018f, .012f), GEAR, tl * V(.6f), .003f);
    fb(a, V(-.026f, -.105f, 0), V(-.012f, -.030f, .02f), KEYS, cK, .003f);
    disc(1757, 243, .042f, tl);
    disc(1762, 289, .044f, tl * V(1.1f));
    disc(1742, 314, .016f, V(.04f, .055f, .06f), .885f);
    disc(1755, 322, .018f, V(.10f, .10f, .055f), .880f);
    Fm r0 = blk(1772, 345, .040f, .030f, .012f, V(.022f, .026f, .026f));
    panel(r0, .036f, .026f, 501, .4f);
    fb(fm(in(1732, 330, .89f), yw), V(-.022f, -.003f, 0), V(.022f, .003f, .006f), KEYS, cK, 0);
    fb(fm(in(1732, 351, .89f), yw), V(-.014f, -.012f, 0), V(.010f, .012f, .02f), KEYS, cK, .003f);
    // radio with a small window
    Fm b = blk(1777, 392, .078f, .046f, .034f, V(.040f, .052f, .055f));
    fb(b, V(-.070f, -.034f, -.002f), V(-.044f, .034f, .002f), GEAR, tl * V(.8f), .002f);
    fb(b, V(-.030f, -.010f, -.002f), V(-.012f, .032f, .002f), KEYS, V(.10f, .17f, .20f), .001f);
    fb(b, V(.004f, -.004f, -.002f), V(.040f, .026f, .002f), KEYS, cK, .001f);
    for (int i = 0; i < 4; i++) knob(b, V(-.026f + i * .020f, -.030f, 0), .0050f, .009f, V(.06f));
    // tubes that wind around it
    wire({in(1716, 427, .885f), in(1728, 424, .885f), in(1734, 414, .885f), in(1760, 420, .885f), in(1800, 424, .885f)}, .0042f, V(.030f, .042f, .046f), 6);
    wire({in(1736, 408, .882f), in(1735, 440, .882f), in(1748, 450, .882f), in(1800, 449, .885f)}, .0050f, V(.026f, .036f, .040f), 6);
    wire({in(1750, 400, .878f), in(1757, 418, .876f), in(1790, 436, .878f), in(1810, 432, .88f)}, .0036f, cK, 6);
    Fm c = blk(1772, 434, .058f, .018f, .02f, V(.024f, .030f, .032f));
    led(c, V(-.040f, 0, -.001f), cRed * V(1.6f), .0055f);
    for (int i = 0; i < 3; i++) knob(c, V(-.010f + i * .024f, 0, 0), .0070f, .012f, V(.05f));
    // loudspeaker with a clamp on its edge
    Fm d = blk(1756, 514, .036f, .098f, .050f, tl * V(.72f));
    lathe(RM, d.w(0, -.012f, 0), d.z * V(-1), {{.030f, 0}, {.030f, .003f}, {.026f, .003f}, {.018f, -.006f}, {.008f, -.004f}, {0, -.002f}}, 24, KEYS, V(.018f, .026f, .029f));
    for (int i = 0; i < 4; i++) fb(d, V(-.020f, .062f + i * .006f, -.0008f), V(.020f, .064f + i * .006f, .001f), KEYS, cK, 0);
    Fm e = blk(1789, 520, .030f, .10f, .03f, V(.050f, .060f, .052f));
    disc(1800, 502, .020f, V(.05f, .07f, .075f), .875f);
    Fm g = fm(in(1722, 508, .885f), yw);
    fb(g, V(-.008f, -.068f, 0), V(.008f, .062f, .02f), KEYS, cK, .003f);
    for (float y : {.055f, .022f, -.018f}) {
      lathe(RM, g.w(-.034f, y, .008f), g.x, {{0, 0}, {.010f, 0}, {.011f, .004f}, {.011f, .020f}, {.006f, .024f}, {.006f, .044f}, {0, .044f}}, 12, KEYS, V(.016f, .022f, .024f));
    }
    (void)e;
  }
  // ---- things that lie on the slope of the window at the lower right
  {
    auto in = [](float u, float v, float k) { return EYE + (P1.at(u, v) - EYE) * V(k); };
    V q[] = {in(1698, 672, .86f), in(1788, 598, .86f), in(1828, 626, .80f), in(1722, 706, .80f)};
    V x = norm(q[1] - q[0] + q[2] - q[3]), y = q[0] - q[3] + q[1] - q[2];
    y = norm(y - x * V(dot(x, y)));
    Fm f{(q[0] + q[1] + q[2] + q[3]) * V(.25f), x, y, cross(x, y)};
    float w = len(q[1] - q[0] + q[2] - q[3]) / 4, h = len(q[0] - q[3] + q[1] - q[2]) / 4;
    fb(f, V(-w, -h, 0), V(w, h, .024f), GEAR, V(.060f, .088f, .096f), .006f);
    fb(f, V(-w * .85f, -h * .55f, -.002f), V(-w * .15f, h * .7f, .002f), KEYS, V(.085f, .135f, .15f), .002f);
    for (int i = 0; i < 4; i++) knob(f, V(w * (.05f + .24f * i), h * .1f, 0), .009f, .018f, V(.018f));
    // receiver on a hook with its cord
    wire({in(1668, 694, .87f), in(1690, 672, .86f), in(1716, 668, .855f), in(1738, 684, .85f)}, .0100f, V(.028f, .042f, .046f), 9);
    wire({in(1628, 706, .88f), in(1624, 730, .87f), in(1634, 752, .87f), desk(1662, 748, .757f)}, .0036f, V(.010f), 6);
    wire({in(1628, 706, .88f), in(1640, 694, .88f), in(1656, 690, .88f), in(1668, 694, .87f)}, .0052f, V(.012f), 7);
    fb(fm(in(1656, 600, .97f), .3f), V(-.012f, -.012f, -.01f), V(.012f, .012f, .01f), KEYS, cK, .003f);
  }
  {
    // low racks on the right wall
    Fm f = fm(V(1.80f, 0, 1.08f), 1.35f);
    unit(f.at(0, 1.02f, 0), .20f, .085f, .14f, cG, 111, 1.1f);
    unit(f.at(0, .86f, .0f), .20f, .065f, .14f, cGd * V(1.7f), 112, .9f, cGrn);
    unit(f.at(.02f, 1.62f, .03f), .24f, .11f, .12f, cG, 113, .8f);
    screen(f.at(.02f, 1.62f, .025f), V(-.12f, .02f, 0), .080f, .060f, 9);
    screen(f.at(0, 1.33f, .06f), V(-.10f, 0, 0), .085f, .085f, 24, 3);
    screen(f.at(0, 1.33f, .06f), V(.10f, 0, 0), .085f, .085f, 25, 3);
    fb(f, V(-.22f, 1.22f, .065f), V(.22f, 1.44f, .13f), GEAR, cG, .006f);
    ghostF(f, V(-.2f, .78f, 0), V(.2f, 1.75f, .14f), 1.35f);
  }
}
