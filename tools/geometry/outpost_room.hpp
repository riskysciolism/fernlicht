// Scene "outpost", inside: the cabin with its faceted windows, the desk with its instruments, the living corner behind.
// Things that stand in the reference picture are placed by their pixels there: see px() and desk().
#pragma once
#include "mesh.hpp"
enum { GEAR = 17, WOOD, LEATHER, RUG, PAPER, KEYS, ROCK, LEAF, FLOOR, CLOTH };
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
const V cG(.034f, .041f, .044f), cGd(.016f, .019f, .021f), cGl(.085f, .10f, .102f), cK(.012f, .013f, .014f),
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
  // stand
  Fm g = fm(V(c.x, .752f, c.z), yaw);
  float top = c.y - .75f;
  fb(g, V(-.03f, 0, .055f), V(.03f, top, .085f), GEAR, cGd, .004f);
  fb(g, V(-.10f, 0, -.05f), V(.10f, .012f, .11f), GEAR, cGd, .004f);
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

// ================================================================ the cabin
const float WL = -2.9f;              // left wall
const float ZB = -7.4f;              // back wall
const V GA(3.35f, .42f, 0), GM(3.02f, 1.62f, 0), GT(1.95f, 2.62f, 0);  // section of the great glazing
void shell() {
  // windows in front, taken point by point from the reference picture
  window({P1.at(576, 616), P1.at(574, 326), P1.at(722, 96), P1.at(792, 62), P1.at(1345, 55), P1.at(1640, 93), P1.at(1768, 207), P1.at(1754, 550), P1.at(1562, 692), P1.at(880, 634)}, P1.n, .058f, .085f, .30f);
  window({P2.at(178, 63), P2.at(676, 73), P2.at(655, 112), P2.at(432, 386), P2.xy(-1.36f, .92f), P2.xy(-2.12f, .92f)}, P2.n, .060f, .07f, .22f);
  window({P2.xy(-2.76f, 1.92f), P2.at(66, 52), P2.xy(-2.32f, .92f), P2.xy(-2.80f, .92f)}, P2.n, .055f, .06f, .2f);
  // the pillar between them: a heavy bent beam with a second skin
  {
    V a = P1.at(395, 420), b = P1.at(716, 60), d = norm(b - a), n = norm(P1.n + P2.n);
    a = a - d * V(.75f);
    b = b + d * V(.12f);
    bar(a - n * V(.05f), b - n * V(.05f), n, .055f, .062f, GEAR, cG * V(1.15f), .016f);
    bar(a - n * V(.118f), b - n * V(.118f), n, .026f, .010f, GEAR, cG * V(1.7f), .005f);
    for (int i = 0; i < 12; i++) {
      V p = a + (b - a) * V((i + .5f) / 12) - n * V(.128f);
      lathe(RM, p, n * V(-1), {{.006f, 0}, {.006f, .004f}, {0, .006f}}, 6, GEAR, cGl);
    }
    V e = P2.xy(-2.2f, .86f), g = P2.at(120, 56);
    bar(e - P2.n * V(.07f), g - P2.n * V(.07f), P2.n, .05f, .05f, GEAR, cG * V(1.1f), .014f);
  }
  // from the head of the slanted windows up to the lid
  plate(RM, {P2.xy(-.42f, 2.06f), P2.xy(-2.98f, 1.99f), P2.xy(-2.98f, 2.80f), P2.xy(-.42f, 2.42f)}, P2.n * V(.04f), GEAR, cG * V(.62f), 0);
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
    hull(RM, {V(WL, a.y, a.z), V(2.0f, a.y, a.z), V(WL, b.y, b.z), V(2.0f, b.y, b.z), V(WL, a.y + .1f, a.z), V(2.0f, a.y + .1f, a.z), V(WL, b.y + .1f, b.z), V(2.0f, b.y + .1f, b.z)}, GEAR, cG * V(.5f), .003f);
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
  V top = V(.040f, .042f, .042f), dn(0, -.045f, 0);
  auto slab = [&](vector<V> q) { plate(RM, q, dn, GEAR, top, .006f); };
  slab({in[0], in[1], a0 + V(1.9f, 0, -.2f) * V(0), a1});
  slab({in[1], in[2], a0});
  slab({in[2], in[3], V(-1.9f, Y, 1.62f), a0});
  slab({in[3], in[4], V(WL, Y, .5f), b0, V(-1.9f, Y, 1.62f)});
  slab({in[4], in[5], V(WL, Y, .5f)});
  // worn wooden edge towards the room
  for (int i = 0; i < 4; i++) bar(in[i] + V(0, -.022f, 0), in[i + 1] + V(0, -.022f, 0), V(0, 1, 0), .014f, .027f, WOOD, cWald, .008f);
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
  crate(.72f, 1.62f, .08f, V(.17f, .27f, .16f), V(.052f, .056f, .054f), 3);
  crate(1.28f, 1.52f, .1f, V(.24f, .30f, .15f), V(.040f, .046f, .047f), 2);
  crate(-.9f, .86f, -.78f, V(.22f, .33f, .22f), V(.036f, .040f, .042f), 4);
  crate(-1.95f, .12f, -.6f, V(.24f, .33f, .24f), V(.046f, .050f, .050f), 3);

  // ---- three monitors, fitted to the picture
  monitor(V(-1.273f, 1.113f, 1.530f), -.666f, -.02f, .25f, .216f, 0, .07f);
  monitor(V(-.862f, 1.146f, 1.770f), -.509f, .02f, .148f, .206f, 1);
  monitor(V(-.430f, 1.243f, 1.690f), -.560f, .06f, .170f, .152f, 2);
  // camera pictures on the first one: one large, three small
  {
    Fm f = fm(V(-1.273f, 1.113f, 1.530f), -.666f).lean(-.02f).at(0, 0, -.002f);
    screen(f, V(-.0925f, .008f, 0), .100f, .141f, 0, 2);
    screen(f, V(.0665f, .0969f, 0), .052f, .052f, 1, 2);
    screen(f, V(.0665f, -.0157f, 0), .052f, .052f, 2, 2);
    screen(f, V(.1810f, .0242f, 0), .056f, .060f, 3, 2);
  }
  // things that live on top of the monitors
  {
    Fm f = fm(V(-1.36f, 1.356f, 1.47f), -.666f);
    fb(f, V(-.028f, 0, -.01f), V(.028f, .045f, .035f), KEYS, cK);
    knob(f, V(0, .024f, -.01f), .015f, .014f, V(.03f));
    fb(f, V(-.045f, -.004f, 0), V(.045f, .003f, .03f), GEAR, cG);
    Fm g = fm(V(-.98f, 1.375f, 1.70f), -.5f);
    fb(g, V(-.018f, 0, 0), V(.018f, .016f, .02f), KEYS, cK);
  }
  // ---- console with the red clock (left of the middle)
  {
    float yw = -.62f;
    Fm b = fm(V(-.845f, .752f, 1.300f), yw);
    wedge(b, .165f, .045f, .175f, .125f, GEAR, cGl * V(.8f), .008f);
    Fm f = fm(b.w(0, .112f, 0), yw).lean(1.09f).at(0, 0, -.012f);
    fb(f, V(-.155f, -.128f, 0), V(.155f, .128f, .02f), GEAR, cGl, .005f);
    screws(f, .155f, .128f);
    screen(f.at(-.062f, -.022f, -.0015f), V(0), .068f, .080f, 3);
    fb(f, V(.028f, .062f, -.010f), V(.140f, .108f, .002f), KEYS, cK, .003f);
    screen(f, V(.078f, .085f, -.0112f), .046f, .017f, 4);
    lathe(RM, f.w(.128f, .085f, -.010f), f.z * V(-1), {{.009f, 0}, {.009f, .004f}, {0, .010f}}, 12, GLOW, cRed * V(3));
    fb(f, V(.022f, -.052f, -.006f), V(.145f, .044f, .002f), KEYS, V(.018f), .003f);
    keys(f, V(.030f, .038f, -.007f), 3, 3, .036f, .029f, V(.030f), cAmb * V(2), .22f, 5);
    for (int i = 0; i < 4; i++) led(f, V(.055f + i * .015f, -.005f, -.0155f), cRed * V(3.5f), .003f);
    for (int i = 0; i < 6; i++) knob(f, V(.030f + i * .022f, -.085f, 0), i & 1 ? .006f : .008f, .012f, V(.10f));
    fb(f, V(-.140f, .072f, -.002f), V(.012f, .076f, .001f), KEYS, V(.25f), 0);
    // the low box in front of it
    Fm c = fm(V(-.660f, .752f, 1.115f), yw);
    wedge(c, .125f, .018f, .052f, .062f, GEAR, cG, .006f);
    Fm h = fm(c.w(0, .037f, 0), yw).lean(1.30f).at(0, 0, -.004f);
    panel(h, .115f, .052f, 41, .8f);
  }
  // ---- the console with amber text, glowing keys and a keyboard
  {
    float yw = -.47f;
    Fm b = fm(V(-.500f, .752f, 1.455f), yw);
    wedge(b, .205f, .050f, .265f, .135f, GEAR, cGd * V(1.6f), .008f);
    Fm f = fm(b.w(0, .160f, 0), yw).lean(.898f).at(0, 0, -.012f);
    fb(f, V(-.198f, -.165f, 0), V(.198f, .165f, .02f), GEAR, cGd, .005f);
    screws(f, .198f, .165f);
    screen(f, V(-.118f, .108f, -.0015f), .066f, .046f, 5);
    screen(f, V(.010f, .108f, -.0015f), .052f, .046f, 6);
    fb(f, V(-.045f, .030f, -.002f), V(.018f, .052f, .001f), GLOW, V(1.f, .86f, .55f) * V(1.8f), .001f);
    fb(f, V(-.186f, .012f, -.003f), V(-.06f, .046f, .001f), KEYS, cK, 0);
    keys(f, V(-.186f, .006f, 0), 8, 5, .0165f, .0230f, V(.028f, .024f, .018f), cAmb * V(3.4f), .92f, 11);
    keys(f, V(-.040f, .006f, 0), 7, 5, .0165f, .0230f, V(.028f, .024f, .018f), cAmb * V(3.4f), .92f, 12);
    for (int j = 0; j < 7; j++)
      for (int i = 0; i < 3; i++) {
        knob(f, V(.098f + i * .034f, .140f - j * .038f, 0), i == 1 ? .0095f : .006f, .013f, V(.022f));
        if ((i * 7 + j * 5) % 4 == 0) led(f, V(.098f + i * .034f, .140f - j * .038f + .0155f, 0), ((i + j) % 3 ? cAmb : cGrn) * V(3), .0024f);
      }
    Fm k = fm(V(-.360f, .752f, 1.245f), yw);
    wedge(k, .175f, .020f, .045f, .075f, GEAR, cK, .006f);
    Fm h = fm(k.w(0, .0335f, 0), yw).lean(1.40f).at(0, 0, -.004f);
    keys(h, V(-.160f, .060f, 0), 17, 5, .0185f, .0210f, V(.035f), cAmb * V(1.6f), .10f, 14);
  }
  // ---- two units at the lower left
  {
    Fm b = fm(V(-.985f, .752f, 1.105f), -.70f);
    wedge(b, .135f, .035f, .120f, .115f, GEAR, cGd * V(1.7f), .007f);
    Fm f = fm(b.w(0, .080f, 0), -.70f).lean(1.20f).at(0, 0, -.005f);
    screen(f, V(-.052f, .066f, -.0015f), .036f, .0135f, 7);
    panel(f, .118f, .100f, 61, 1.3f);
    Fm c = fm(V(-1.235f, .752f, .925f), -.78f);
    wedge(c, .130f, .040f, .125f, .120f, GEAR, cGd * V(1.4f), .007f);
    Fm g = fm(c.w(0, .085f, 0), -.78f).lean(1.20f).at(0, 0, -.005f);
    panel(g, .115f, .100f, 62, 1.7f);
    for (int i = 0; i < 7; i++) led(g, V(-.09f + i * .021f, -.060f, -.002f), cGrn * V(2.5f), .0028f);
    // behind them a rack that closes the row towards the wall
    Fm d = fm(V(-1.80f, .985f, 1.02f), -.80f);
    unit(d, .23f, .075f, .22f, cG, 71, 1.2f);
    unit(d.at(0, -.155f, 0), .23f, .070f, .22f, cGd * V(2), 72, .8f, cGrn);
    unit(fm(V(-2.32f, .93f, .42f), -1.0f), .24f, .16f, .25f, cG, 73, 1.1f);
    screen(fm(V(-2.32f, .93f, .42f), -1.0f).at(0, 0, -.006f), V(-.10f, .05f, 0), .085f, .065f, 8);
    Fm e = fm(V(-2.45f, .86f, -.02f), -1.35f);
    unit(e, .17f, .10f, .2f, cGl * V(.6f), 74, 1, cAmb);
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
  // ---- radios behind the amber console, cables curling over them
  {
    Fm a = fm(V(-.105f, .805f, 1.590f), -.33f);
    unit(a, .150f, .052f, .20f, cGd * V(1.6f), 81, .5f);
    unit(fm(V(-.125f, .905f, 1.585f), -.33f), .155f, .045f, .20f, cG, 82, .5f);
    fb(fm(V(-.13f, .952f, 1.66f), -.30f), V(-.05f, 0, -.05f), V(.05f, .016f, .06f), KEYS, cK);
    unit(fm(V(.072f, .815f, 1.640f), -.2f), .040f, .060f, .09f, cGd * V(1.5f), 83, .6f);
    wire({V(-.20f, .95f, 1.72f), V(-.13f, 1.02f, 1.74f), V(-.04f, .985f, 1.73f), V(.02f, .93f, 1.74f), V(.10f, .80f, 1.75f)}, .0042f);
    wire({V(-.30f, .96f, 1.70f), V(-.24f, 1.04f, 1.75f), V(-.10f, 1.03f, 1.76f), V(.03f, .99f, 1.75f), V(.08f, .90f, 1.74f), V(.13f, .76f, 1.75f)}, .0035f);
    wire({V(.04f, .93f, 1.70f), V(.07f, 1.0f, 1.71f), V(.11f, .97f, 1.72f), V(.115f, .86f, 1.72f), V(.13f, .76f, 1.70f)}, .006f);
    fb(fm(V(.02f, .752f, 1.52f), -.4f), V(-.06f, 0, -.035f), V(.06f, .018f, .035f), KEYS, V(.05f, .055f, .057f));
    fb(fm(V(-.075f, .752f, 1.44f), -.2f), V(-.055f, 0, -.022f), V(.055f, .026f, .022f), KEYS, cK, .008f);
  }
  // ---- loose things
  mug(V(-.340f, .752f, 1.150f), .036f, .078f, V(.36f, .34f, .30f), -.3f);
  {
    V p(.118f, .752f, 1.700f);  // the kettle
    lathe(RM, p, V(0, 1, 0), {{0, 0}, {.050f, 0}, {.050f, .02f}, {.040f, .085f}, {.036f, .100f}, {.030f, .106f}, {.008f, .110f}, {.008f, .120f}, {0, .121f}}, 22, KEYS, V(.018f));
    tube(RM, {p + V(.036f, .09f, 0), p + V(.066f, .088f, 0), p + V(.070f, .05f, 0), p + V(.046f, .02f, 0)}, .006f, 6, KEYS, V(.012f));
    tube(RM, {p + V(-.040f, .06f, 0), p + V(-.060f, .088f, 0)}, .008f, 7, KEYS, V(.018f));
  }
  paper({{940, 700}, {1066, 716}, {1030, 772}, {898, 745}}, .756f, 16);
  paper({{985, 694}, {1090, 706}, {1062, 742}, {952, 728}}, .7535f, 17);
  paper({{1090, 708}, {1260, 731}, {1222, 775}, {1064, 742}}, .768f, 18, true);
  paper({{1064, 700}, {1200, 712}, {1150, 760}, {1036, 738}}, .7545f, 16);
  {
    // case with a pile of papers
    Fm f = fm(V(-.135f, .752f, 1.115f), -.16f);
    fb(f, V(-.145f, .008f, -.105f), V(.145f, .106f, .105f), GEAR, cGd * V(1.4f), .012f);
    for (float x : {-.09f, .09f}) fb(f, V(x - .014f, .055f, -.112f), V(x + .014f, .085f, -.10f), GEAR, V(.14f), .003f);
    tube(RM, {f.w(-.05f, .06f, -.107f), f.w(-.045f, .045f, -.13f), f.w(.045f, .045f, -.13f), f.w(.05f, .06f, -.107f)}, .006f, 6, KEYS, cK);
    paper({{722, 806}, {905, 822}, {862, 884}, {676, 852}}, .876f, 17, true);
    paper({{746, 803}, {866, 818}, {832, 862}, {692, 846}}, .882f, 19, true);
    ghostF(f, V(-.145f, 0, -.105f), V(.145f, .11f, .105f), -.16f);
  }
  paper({{455, 872}, {628, 902}, {552, 1008}, {345, 968}}, .770f, 20, true);
  paper({{480, 880}, {640, 912}, {590, 1010}, {410, 990}}, .756f, 16);
  paper({{520, 836}, {640, 880}, {560, 900}, {470, 856}}, .754f, 17);
  paper({{640, 962}, {780, 1002}, {735, 1052}, {556, 1012}}, .757f, 16);
  {
    // small keyboard, tray, phones, joystick, box, book
    auto fl = [&](float x, float z, float yaw) { return fm(V(x, .752f, z), yaw); };
    Fm k = fl(-.055f, 1.335f, -.52f);
    wedge(k, .100f, .012f, .024f, .052f, GEAR, cK, .004f);
    keys(fm(k.w(0, .019f, 0), -.52f).lean(1.46f).at(0, 0, -.003f), V(-.094f, .044f, 0), 12, 5, .0152f, .0170f, V(.032f), cAmb, 0, 15);
    Fm t = fl(.115f, 1.300f, -.42f);
    fb(t, V(-.068f, 0, -.095f), V(.068f, .004f, .095f), KEYS, V(.022f, .026f, .028f));
    for (float s : {-1.f, 1.f}) {
      fb(t, V(s * .068f - .005f, 0, -.095f), V(s * .068f + .005f, .020f, .095f), KEYS, V(.018f), .003f);
      fb(t, V(-.068f, 0, s * .095f - .005f), V(.068f, .020f, s * .095f + .005f), KEYS, V(.018f), .003f);
    }
    fb(fl(.045f, 1.165f, -.9f), V(-.024f, 0, -.05f), V(.024f, .015f, .05f), KEYS, V(.014f), .006f);
    fb(fl(.735f, 1.50f, .5f), V(-.036f, 0, -.066f), V(.036f, .010f, .066f), KEYS, V(.012f), .004f);
    fb(fl(.16f, 1.53f, 1.0f), V(-.02f, 0, -.05f), V(.02f, .018f, .05f), KEYS, V(.010f), .008f);
    Fm j = fl(.955f, 1.470f, .1f);
    fb(j, V(-.066f, 0, -.066f), V(.066f, .072f, .066f), GEAR, cGl * V(.55f), .008f);
    lathe(RM, j.w(0, .072f, 0), V(0, 1, 0), {{.042f, 0}, {.040f, .008f}, {.026f, .016f}, {.012f, .022f}, {.006f, .03f}, {.005f, .07f}, {.011f, .078f}, {.011f, .094f}, {0, .098f}}, 16, KEYS, V(.014f));
    panel(j.at(0, .036f, -.067f), .056f, .026f, 91, .7f);
    Fm b = fl(.700f, 1.695f, .10f);
    fb(b, V(-.150f, 0, -.075f), V(.150f, .155f, .075f), GEAR, V(.030f, .032f, .031f), .006f);
    fb(b, V(-.045f, -.001f, -.078f), V(-.022f, .157f, .078f), GEAR, V(.05f), .002f);
    fb(b, V(-.152f, .120f, -.077f), V(.152f, .126f, .077f), GEAR, V(.018f), 0);
    fb(b, V(-.10f, .155f, -.03f), V(-.02f, .158f, .03f), KEYS, cK, 0);
    paper({{1478, 742}, {1612, 734}, {1674, 778}, {1546, 806}}, .790f, 18, true);
    fb(fm(desk(1577, 771, .752f), .35f), V(-.115f, 0, -.075f), V(.115f, .030f, .075f), PAPER, V(.23f, .20f, .15f), .006f);
    // binders against the right wall
    for (int i = 0; i < 4; i++) {
      Fm q = fm(V(1.60f + i * .012f, .752f + i * .032f, 1.44f - i * .008f), .5f + .16f * i);
      fb(q, V(-.135f, 0, -.10f), V(.135f, .029f, .10f), i & 1 ? PAPER : KEYS, i & 1 ? V(.20f, .19f, .17f) : V(.022f, .03f, .034f), .005f);
    }
    // sockets on the sill, a pen, a folded map
    fb(fl(.40f, 1.795f, .16f), V(-.03f, 0, -.018f), V(.03f, .012f, .018f), PAPER, V(.10f, .22f, .36f));
    tube(RM, {V(.30f, .772f, 1.44f), V(.43f, .772f, 1.47f)}, .0035f, 6, KEYS, V(.02f));
    tube(RM, {V(.21f, .760f, 1.56f), V(.32f, .760f, 1.555f)}, .0035f, 6, KEYS, V(.02f, .05f, .12f));
  }
  // cables across the desk
  wire({V(.74f, .76f, 1.56f), V(.80f, .756f, 1.60f), V(.86f, .756f, 1.52f), V(.90f, .756f, 1.58f), V(.98f, .756f, 1.60f), V(1.2f, .756f, 1.70f)}, .0035f);
  wire({V(-.02f, .762f, 1.40f), V(.02f, .757f, 1.46f), V(-.02f, .757f, 1.52f), V(.05f, .757f, 1.58f), V(.20f, .757f, 1.66f), V(.45f, .757f, 1.72f), V(.56f, .77f, 1.74f)}, .0030f);
  wire({V(-.42f, .757f, 1.12f), V(-.36f, .757f, 1.06f), V(-.30f, .757f, 1.10f), V(-.22f, .757f, 1.24f), V(-.14f, .757f, 1.22f), V(-.09f, .762f, 1.29f)}, .0032f);
  wire({V(-.72f, .757f, 1.04f), V(-.80f, .757f, .92f), V(-.95f, .757f, .90f), V(-1.05f, .757f, 1.0f)}, .0040f);
  wire({V(1.02f, .757f, 1.50f), V(1.10f, .757f, 1.58f), V(1.25f, .757f, 1.56f), V(1.40f, .757f, 1.62f), V(1.6f, .757f, 1.55f)}, .0032f);
  // ---- overhead: a duct, a boxed unit, hooks, a small lamp
  lathe(RM, V(-1.42f, 2.115f, 1.30f), norm(V(1, .02f, .28f)), {{0, 0}, {.085f, 0}, {.10f, .02f}, {.10f, .32f}, {.092f, .33f}, {.092f, .36f}, {.10f, .37f}, {.10f, .80f}, {.07f, .84f}, {0, .84f}}, 22, GEAR, cGd * V(1.3f));
  fb(fm(V(1.02f, 2.085f, 1.42f), .10f), V(-.36f, -.05f, -.17f), V(.52f, .07f, .20f), GEAR, cGd * V(1.4f), .014f);
  fb(fm(V(.02f, 2.10f, 1.75f), .1f), V(-1.0f, -.012f, -.03f), V(1.7f, .03f, .03f), GEAR, cG, .006f);
  auto hook = [&](V p, float l) {
    wire({p, p - V(.002f, l * .55f, 0), p - V(-.003f, l * .72f, 0), p - V(-.012f, l * .86f, 0), p - V(0, l, 0), p - V(.012f, l * .88f, 0), p - V(.004f, l * .74f, 0)}, .0042f, V(.010f), 6);
  };
  hook(P1.at(1310, 24) - P1.n * V(.12f), .21f);
  hook(P1.at(512, 26) - P1.n * V(.25f), .13f);
  lathe(RM, P1.at(994, 40) - P1.n * V(.15f), V(0, -1, 0), {{.026f, -.03f}, {.026f, .02f}, {.016f, .045f}, {0, .046f}}, 14, KEYS, cK);
  // ---- instruments up the right edge of the window
  {
    // same place in the picture, nearer to the eye
    auto in = [](float u, float v, float k) { return EYE + (P1.at(u, v) - EYE) * V(k); };
    struct It {
      float u, v, w, h;
      int s;
    };
    It it[] = {{1752, 238, .052f, .046f, 1}, {1778, 300, .050f, .040f, 2}, {1764, 366, .046f, .046f, 3}, {1784, 422, .056f, .032f, 4}, {1740, 488, .030f, .038f, 5}, {1772, 512, .050f, .070f, 6}};
    for (auto& q : it) {
      Fm f = fm(in(q.u, q.v, .90f), .62f);
      unit(f, q.w, q.h, .13f, cGl * V(.9f + .4f * (q.s & 1)), 100 + q.s, .5f, cAmb);
      if (q.s % 3 == 0 || q.s == 1) {
        lathe(RM, f.w(0, 0, -.002f), f.z * V(-1), {{0, .002f}, {q.h * .45f, .004f}, {q.h * .68f, .016f}, {q.h * .74f, .016f}, {q.h * .74f, 0}}, 20, KEYS, V(.06f));
      }
    }
    wire({in(1716, 212, .9f), in(1704, 250, .88f), in(1722, 290, .9f), in(1712, 420, .9f), in(1718, 500, .9f)}, .005f);
    wire({in(1740, 196, .9f), in(1720, 320, .87f), in(1735, 470, .9f), in(1730, 590, .87f), V(1.55f, .80f, 1.45f)}, .0065f);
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
