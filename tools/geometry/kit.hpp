// Building kit shared by all scenes: vectors, primitives, lamps, ray tracing, small parts.
// Units are metres, y points up. Everything a scene builds ends up in S (primitives), SOL (turned solids) and Ls (lamps).
//
// S[i].t  shape: 0 axis-aligned box (a..b), 1 capsule or cylinder (a to b, radius r), 2 turned box (centre a, half size b, yaw yw, tilt tl)
// S[i].m  material: CONC, METAL, WIN(dow), GLOW, WET, SIGN; 6 = rope that sways in the wind
#pragma once
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <set>
#include <string>
#include <vector>
#include <algorithm>
#include <thread>
#include <array>
#include <atomic>
#include <cstdint>
using namespace std;
struct V {
  float x, y, z;
  V(float a = 0) : x(a), y(a), z(a) {}
  V(float a, float b, float c) : x(a), y(b), z(c) {}
};
#define O(o)                                   \
  inline V operator o(V a, V b) {              \
    return V(a.x o b.x, a.y o b.y, a.z o b.z); \
  }
O(+) O(-) O(*) O(/) inline float dot(V a, V b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline V cross(V a, V b) {
  return V(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline float len(V a) {
  return sqrtf(dot(a, a));
}
inline V norm(V a) {
  return a * V(1 / len(a));
}
inline V mn(V a, V b) {
  return V(min(a.x, b.x), min(a.y, b.y), min(a.z, b.z));
}
inline V mx(V a, V b) {
  return V(max(a.x, b.x), max(a.y, b.y), max(a.z, b.z));
}
inline float cl(float x, float a = 0, float b = 1) {
  return x < a ? a : x > b ? b : x;
}
inline float ss(float a, float b, float x) {
  x = cl((x - a) / (b - a));
  return x * x * (3 - 2 * x);
}
struct R {
  uint32_t s;
  float operator()() {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return (s >> 8) * (1.f / 16777216.f);
  }
};
inline float h3(int x, int y, int z) {
  uint32_t h = x * 374761393u + y * 668265263u + z * 2147483647u * 3u + z * 1274126177u;
  h = (h ^ (h >> 13)) * 1274126177u;
  h ^= h >> 16;
  return (h & 0xffffff) / 16777216.f;
}
inline float ns(V p) {
  float fx = floorf(p.x), fy = floorf(p.y), fz = floorf(p.z);
  int x = fx, y = fy, z = fz;
  float a = p.x - fx, b = p.y - fy, c = p.z - fz;
  a = a * a * (3 - 2 * a);
  b = b * b * (3 - 2 * b);
  c = c * c * (3 - 2 * c);
  auto L = [](float u, float v, float t) { return u + (v - u) * t; };
  return L(
      L(L(h3(x, y, z), h3(x + 1, y, z), a), L(h3(x, y + 1, z), h3(x + 1, y + 1, z), a), b),
      L(L(h3(x, y, z + 1), h3(x + 1, y, z + 1), a), L(h3(x, y + 1, z + 1), h3(x + 1, y + 1, z + 1), a), b),
      c);
}
inline float fbm(V p, int o = 4) {
  float s = 0, a = .5;
  for (int i = 0; i < o; i++) {
    s += a * ns(p);
    p = p * V(2.03) + V(17.1, 3.7, 9.2);
    a *= .5;
  }
  return s / (1 - powf(.5f, o));
}
enum { CONC, METAL, WIN, GLOW, WET, SIGN = 8 };
struct P {
  int t, m;
  V a, b;
  float r;
  V c;
  V e;
  float yw = 0, tl = 0;
  int li = -1;
  int gh = 0;
};
inline void ax(const P& p, V& X, V& Y, V& Z) {
  float s = sinf(p.yw), c = cosf(p.yw), a = sinf(p.tl), b = cosf(p.tl);
  X = V(c, 0, -s);
  V z(s, 0, c);
  Y = V(0, b, 0) + z * V(a);
  Z = V(0, -a, 0) + z * V(b);
}
struct L {
  V p, c, d;
  float k;
};
vector<P> S;
vector<L> Ls;
void box(V a, V b, int m, V c, V e = V(0)) {
  S.push_back({0, m, mn(a, b), mx(a, b), 0, c, e});
}
void cap(V a, V b, float r, int m, V c, V e = V(0)) {
  S.push_back({1, m, a, b, r, c, e});
  if (m < 2 && r >= .1f && len(b - a) < 2.2f * r) S.back().tl = 1;
}
void cyl(V a, V b, float r, int m, V c, V e = V(0)) {
  S.push_back({1, m, a, b, r, c, e});
  S.back().tl = 1;
}
// smooth solids: a profile (radius, height, rounding) turned around an axis
struct Q {
  float r, h, f;
};
struct SO {
  V c, d, e;
  vector<Q> p;
  bool cl;
  float a0, a1;
  int seg, pan, m;
  V col;
  float var, rim;
};
vector<SO> SOL;
void turn(V c, V d, V e, vector<Q> p, bool cl, float a0, float a1, int seg, int pan, int m, V col,
          float var = .3f, float rim = 0) {
  SOL.push_back({c, d, e, p, cl, a0, a1, seg, pan, m, col, var, rim});
}
// replaced by a smooth solid: still there for collisions and picking, no longer drawn
void ghost(size_t a) {
  for (size_t i = a; i < S.size(); i++) S[i].gh = 1;
}
void bnd(const P& p, V& a, V& b) {
  if (p.t == 2) {
    V X, Y, Z;
    ax(p, X, Y, Z);
    V e(fabsf(X.x) * p.b.x + fabsf(Y.x) * p.b.y + fabsf(Z.x) * p.b.z,
        fabsf(X.y) * p.b.x + fabsf(Y.y) * p.b.y + fabsf(Z.y) * p.b.z,
        fabsf(X.z) * p.b.x + fabsf(Y.z) * p.b.y + fabsf(Z.z) * p.b.z);
    a = p.a - e;
    b = p.a + e;
    return;
  }
  if (p.t) {
    a = mn(p.a, p.b) - V(p.r);
    b = mx(p.a, p.b) + V(p.r);
  } else
    a = p.a, b = p.b;
}
struct N {
  V a, b;
  int l, n;
};
vector<N> B;
int bld(int s, int e) {
  int id = B.size();
  B.push_back({});
  V a(1e9), b(-1e9), ca(1e9), cb(-1e9);
  for (int i = s; i < e; i++) {
    V p, q;
    bnd(S[i], p, q);
    a = mn(a, p);
    b = mx(b, q);
    V c = (p + q) * V(.5);
    ca = mn(ca, c);
    cb = mx(cb, c);
  }
  if (e - s <= 3) {
    B[id] = {a, b, s, e - s};
    return id;
  }
  V d = cb - ca;
  int ax = d.x > d.y && d.x > d.z ? 0 : d.y > d.z ? 1 : 2;
  auto k = [&](const P& p) {
    V u, v;
    bnd(p, u, v);
    u = u + v;
    return ax == 0 ? u.x : ax == 1 ? u.y : u.z;
  };
  // SAH over sorted order
  sort(S.begin() + s, S.begin() + e, [&](const P& p, const P& q) { return k(p) < k(q); });
  int n = e - s;
  vector<float> ra(n + 1, 0);
  auto ar = [](V u, V v) {
    V d = v - u;
    return d.x * d.y + d.y * d.z + d.z * d.x;
  };
  V u(1e9), v(-1e9);
  for (int i = n - 1; i > 0; i--) {
    V p, q;
    bnd(S[s + i], p, q);
    u = mn(u, p);
    v = mx(v, q);
    ra[i] = ar(u, v) * (n - i);
  }
  u = V(1e9);
  v = V(-1e9);
  float be = 1e30;
  int m = n / 2;
  for (int i = 1; i < n; i++) {
    V p, q;
    bnd(S[s + i - 1], p, q);
    u = mn(u, p);
    v = mx(v, q);
    float c = ar(u, v) * i + ra[i];
    if (c < be) be = c, m = i;
  }
  bld(s, s + m);
  int r = bld(s + m, e);
  B[id] = {a, b, r, 0};
  return id;
}
struct H {
  float t;
  int i;
  V n;
};
inline bool bx(V a, V b, V o, V id, float tm, float& t0, float& t1) {
  float x0 = (a.x - o.x) * id.x, x1 = (b.x - o.x) * id.x, y0 = (a.y - o.y) * id.y, y1 = (b.y - o.y) * id.y,
        z0 = (a.z - o.z) * id.z, z1 = (b.z - o.z) * id.z;
  t0 = max(max(min(x0, x1), min(y0, y1)), min(z0, z1));
  t1 = min(min(max(x0, x1), max(y0, y1)), max(z0, z1));
  return t1 >= max(t0, 0.f) && t0 < tm;
}
float capi(V o, V d, const P& p) {
  V ba = p.b - p.a, oa = o - p.a;
  float bb = dot(ba, ba), bd = dot(ba, d), bo = dot(ba, oa), rd = dot(d, oa), oo = dot(oa, oa);
  float a = bb - bd * bd, b = bb * rd - bo * bd, c = bb * oo - bo * bo - p.r * p.r * bb, h = b * b - a * c;
  if (h >= 0) {
    float t = (-b - sqrtf(h)) / a, y = bo + t * bd;
    if (y > 0 && y < bb) return t;
    V oc = y <= 0 ? oa : o - p.b;
    b = dot(d, oc);
    c = dot(oc, oc) - p.r * p.r;
    h = b * b - c;
    if (h > 0) return -b - sqrtf(h);
  }
  return -1;
}
bool tr(V o, V d, float tm, H& h, bool any) {
  V id(1 / (fabsf(d.x) < 1e-9 ? 1e-9f : d.x), 1 / (fabsf(d.y) < 1e-9 ? 1e-9f : d.y),
       1 / (fabsf(d.z) < 1e-9 ? 1e-9f : d.z));
  int st[64], sp = 0;
  st[sp++] = 0;
  h.t = tm;
  h.i = -1;
  float t0, t1;
  while (sp) {
    int k = st[--sp];
    N& n = B[k];
    if (!bx(n.a, n.b, o, id, h.t, t0, t1)) continue;
    if (n.n) {
      for (int i = n.l; i < n.l + n.n; i++) {
        P& p = S[i];
        if (any && (p.e.x + p.e.z) > 0) continue;
        float t;
        if (p.t == 2) {
          V X, Y, Z;
          ax(p, X, Y, Z);
          V q = o - p.a, lo(dot(q, X), dot(q, Y), dot(q, Z)), ld(dot(d, X), dot(d, Y), dot(d, Z));
          auto g = [](float v) { return 1 / (fabsf(v) < 1e-9f ? 1e-9f : v); };
          if (!bx(V(0) - p.b, p.b, lo, V(g(ld.x), g(ld.y), g(ld.z)), h.t, t0, t1)) continue;
          t = t0;
        } else if (p.t)
          t = capi(o, d, p);
        else {
          if (!bx(p.a, p.b, o, id, h.t, t0, t1)) continue;
          t = t0;
        }
        if (t > 1e-3 && t < h.t) {
          h.t = t;
          h.i = i;
          if (any) return true;
        }
      }
    } else {
      st[sp++] = n.l;
      st[sp++] = k + 1;
    }
  }
  if (h.i < 0) return false;
  P& p = S[h.i];
  V q = o + d * V(h.t);
  if (p.t == 2) {
    V X, Y, Z;
    ax(p, X, Y, Z);
    V l = q - p.a;
    l = V(dot(l, X), dot(l, Y), dot(l, Z));
    float x = p.b.x - fabsf(l.x), y = p.b.y - fabsf(l.y), z = p.b.z - fabsf(l.z);
    h.n = x < y && x < z ? X * V(l.x > 0 ? 1 : -1)
          : y < z        ? Y * V(l.y > 0 ? 1 : -1)
                         : Z * V(l.z > 0 ? 1 : -1);
  } else if (p.t) {
    V ba = p.b - p.a;
    float u = cl(dot(q - p.a, ba) / dot(ba, ba));
    h.n = norm(q - p.a - ba * V(u));
  } else {
    V c = (p.a + p.b) * V(.5), e = (p.b - p.a) * V(.5);
    V r = (q - c);
    float x = fabsf(fabsf(r.x) - e.x), y = fabsf(fabsf(r.y) - e.y), z = fabsf(fabsf(r.z) - e.z);
    if (x < y && x < z)
      h.n = V(r.x > 0 ? 1 : -1, 0, 0);
    else if (y < z)
      h.n = V(0, r.y > 0 ? 1 : -1, 0);
    else
      h.n = V(0, 0, r.z > 0 ? 1 : -1);
  }
  return true;
}

// each lamp owns the emitters created just before it
void lamp(V p, V c, float k, int n = 1) {
  for (int i = (int)S.size() - 1; i >= 0 && n > 0; i--)
    if (S[i].e.x + S[i].e.z > 0 && S[i].li < 0) {
      S[i].li = Ls.size();
      n--;
    }
  Ls.push_back({p, c * V(k), V(0), k});
}
const float D = 3.14159265f / 180;
const V OR(1, .40f, .13f), RD(1, .05f, .03f);
V co(.20f, .225f, .23f), dk(.10f, .115f, .12f), me(.075f, .085f, .09f), ru(.21f, .16f, .12f);
void ob(V c, V h, float yw, float tl, int m, V col, V e = V(0)) {
  P p{2, m, c, h, 0, col, e};
  p.yw = yw;
  p.tl = tl;
  S.push_back(p);
}
V pol(float t, float r, float y) {
  return V(r * cosf(t), y, r * sinf(t));
}
// block in the curved frame: x along the wall, y up, z towards the shaft axis
void sg(float t, float r, float y, float hx, float hy, float hz, float tl, int m, V c, V e = V(0)) {
  ob(pol(t, r, y), V(hx, hy, hz), -t - 3.14159265f / 2, tl, m, c, e);
}
void bx3(V a, V b, int m, V c, V e = V(0)) {
  ob((a + b) * V(.5), (b - a) * V(.5), 0, 0, m, c, e);
}
void rail(float t0, float t1, float r, float y, int n) {
  for (int i = 0; i < n; i++) {
    float a = t0 + (t1 - t0) * i / n, b = t0 + (t1 - t0) * (i + 1) / n;
    V p = pol(a, r, y), q = pol(b, r, y);
    cap(p, p + V(0, 1.15f, 0), .05f, METAL, me);
    for (float h : {.6f, 1.15f}) cap(p + V(0, h, 0), q + V(0, h, 0), .045f, METAL, dk);
  }
}
void railx(V a, V b, int n) {
  for (int i = 0; i <= n; i++) {
    V p = a + (b - a) * V((float)i / n);
    cap(p, p + V(0, 1.15f, 0), .05f, METAL, me);
  }
  for (float h : {.6f, 1.15f}) cap(a + V(0, h, 0), b + V(0, h, 0), .05f, METAL, dk);
}
void cable(V a, V b, float sag, float r) {
  int n = 9;
  V p = a;
  for (int i = 1; i <= n; i++) {
    float u = (float)i / n;
    V q = a + (b - a) * V(u) - V(0, 4 * sag * u * (1 - u), 0);
    cap(p, q, r, METAL, V(.03f));
    p = q;
  }
}

// a sign: thin plate whose picture is cell n of the atlas; its face looks along local z
void sign(V c, float w, float h, float yw, int n) {
  P p{2, SIGN, c, V(w, h, .05f), (float)n, V(.22f, .22f, .2f), V(0)};
  p.yw = yw;
  S.push_back(p);
}
void sgsign(float t, float r, float y, float w, float h, int n) {
  sign(pol(t, r, y), w, h, -t - 3.14159265f / 2, n);
}
void ladder(V a, V b, V side, V out, bool cage) {
  float L = len(b - a);
  V u = (b - a) * V(1 / L);
  for (float q : {-.26f, .26f}) cap(a + side * V(q), b + side * V(q), .035f, METAL, V(.16f, .15f, .13f));
  int n = L / .45f;
  for (int i = 0; i <= n; i++) {
    V p = a + u * V(i * .45f);
    cap(p - side * V(.26f), p + side * V(.26f), .022f, METAL, me);
  }
  if (cage)
    for (int i = 3; i * 1.35f < L; i++) {
      V p = a + u * V(i * 1.35f);
      V k[4] = {p - side * V(.38f), p - side * V(.36f) + out * V(.55f), p + side * V(.36f) + out * V(.55f),
                p + side * V(.38f)};
      for (int j = 0; j < 3; j++) cap(k[j], k[j + 1], .025f, METAL, V(.16f, .15f, .13f));
    }
}
void valve(V c, V ax2, float r) {
  V u = fabsf(ax2.y) > .9f ? V(1, 0, 0) : V(0, 1, 0), w = norm(cross(ax2, u));
  u = cross(w, ax2);
  V p = c + u * V(r);
  for (int i = 1; i <= 10; i++) {
    float a = i * .6283185f;
    V q = c + u * V(r * cosf(a)) + w * V(r * sinf(a));
    cap(p, q, .045f, METAL, V(.30f, .07f, .03f));
    p = q;
  }
  for (int i = 0; i < 4; i++) {
    float a = i * 1.5708f;
    cap(c, c + u * V(r * cosf(a)) + w * V(r * sinf(a)), .03f, METAL, V(.30f, .07f, .03f));
  }
  cap(c - ax2 * V(.6f), c, .06f, METAL, me);
}
void barrel(V c, float r, float h, V col) {
  cyl(c + V(0, .02f, 0), c + V(0, h * .97f, 0), r, METAL, col);
  for (float y : {0.f, .33f, .64f, .96f})
    cyl(c + V(0, h * y, 0), c + V(0, h * y + .045f, 0), r * 1.05f, METAL, col * V(.75f));
  cyl(c + V(r * .45f, h * .96f, 0), c + V(r * .45f, h * .96f + .07f, 0), r * .16f, METAL, V(.05f));
}
