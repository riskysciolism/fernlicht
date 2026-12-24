// Faceted bodies: convex hulls with broken edges, plates, turned parts. Parts are stored once and placed as often as needed.
// Units are metres. A part lives in its own coordinates; an instance is a 3x4 matrix.
#pragma once
#include "kit.hpp"
enum { PAINT = 12, GLASS = 13 };
struct MV {
  V p, n;
  float d;  // distance to the nearest edge of the facet
};
struct MT {
  MV a, b, c;
  int m;
  V col;
  int tag = 0;  // moving pieces of a track unit: 1.. shoes of the belt, 101.. wheels
};
typedef vector<MT> Part;
struct Inst {
  int part;
  V x, y, z, o;
};
vector<Part> PARTS;
vector<Inst> INST;
// the belt of a track unit: where its shoes sit (height, along, direction there) and the wheels inside (height, along, radius)
vector<array<float, 4>> BELT;
vector<array<float, 3>> WHEEL;
float PITCH = 0;
int CAR_BODY = -1, CAR_UNIT = -1;  // parts of the vehicle that drives about

struct PL {
  V n;
  float d;
};
// one flat convex facet, fanned from its centre so that every triangle knows how far its edge is
void facet(Part& P, const vector<V>& q, V n, int m, V col) {
  if (q.size() < 3) return;
  V c(0);
  for (V p : q) c = c + p;
  c = c * V(1.f / q.size());
  float wide = 0;
  for (size_t i = 0; i < q.size(); i++) {
    V e = q[(i + 1) % q.size()] - q[i];
    wide = max(wide, len(cross(e, c - q[i])) / max(len(e), 1e-4f));
  }
  auto mv = [&](V p, float d) { return MV{p, n, d}; };
  // narrow facets need no centre
  if (wide < .06f) {
    for (size_t i = 1; i + 1 < q.size(); i++)
      P.push_back({mv(q[0], .02f), mv(q[i], .02f), mv(q[i + 1], .02f), m, col});
    return;
  }
  for (size_t i = 0; i < q.size(); i++) {
    V a = q[i], b = q[(i + 1) % q.size()], e = b - a;
    float l = len(e);
    if (l < 1e-4f) continue;
    P.push_back({mv(a, 0), mv(b, 0), mv(c, len(cross(e, c - a)) / l), m, col});
  }
}
vector<vector<V>> cutOut(const vector<PL>& pl) {
  vector<vector<V>> F;
  for (size_t i = 0; i < pl.size(); i++) {
    V n = pl[i].n, t = norm(cross(fabsf(n.y) > .9f ? V(1, 0, 0) : V(0, 1, 0), n)), s = cross(n, t),
      o = n * V(pl[i].d);
    const float K = 60;
    vector<V> q{o + t * V(K) + s * V(K), o - t * V(K) + s * V(K), o - t * V(K) - s * V(K),
                o + t * V(K) - s * V(K)};
    for (size_t j = 0; j < pl.size() && q.size() > 2; j++) {
      if (j == i) continue;
      vector<V> r;
      for (size_t k = 0; k < q.size(); k++) {
        V a = q[k], b = q[(k + 1) % q.size()];
        float da = dot(a, pl[j].n) - pl[j].d, db = dot(b, pl[j].n) - pl[j].d;
        if (da <= 1e-5f) r.push_back(a);
        if ((da < -1e-5f && db > 1e-5f) || (da > 1e-5f && db < -1e-5f))
          r.push_back(a + (b - a) * V(da / (da - db)));
      }
      q = r;
    }
    vector<V> r;
    for (V p : q)
      if (r.empty() || (len(p - r.back()) > 1e-3f && len(p - r[0]) > 1e-3f)) r.push_back(p);
    F.push_back(r);
  }
  return F;
}
// convex hull of a handful of points; bevel cuts off every edge by about that much
void hull(Part& P, const vector<V>& pts, int m, V col, float bevel = .012f) {
  vector<PL> pl;
  int n = pts.size();
  for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
      for (int k = j + 1; k < n; k++) {
        V c = cross(pts[j] - pts[i], pts[k] - pts[i]);
        float l = len(c);
        if (l < 1e-6f) continue;
        c = c * V(1 / l);
        float d = dot(c, pts[i]);
        bool up = false, dn = false;
        for (V p : pts) {
          float e = dot(c, p) - d;
          up |= e > 1e-4f;
          dn |= e < -1e-4f;
        }
        if (up && dn) continue;
        if (up) c = c * V(-1), d = -d;
        bool known = false;
        for (auto& q : pl) known |= dot(q.n, c) > .99999f && fabsf(q.d - d) < 1e-3f;
        if (!known) pl.push_back({c, d});
      }
  if (bevel > 0) {
    int f = pl.size();
    for (int i = 0; i < f; i++)
      for (int j = i + 1; j < f; j++) {
        if (dot(pl[i].n, pl[j].n) > .97f) continue;
        vector<V> on;
        for (V p : pts)
          if (fabsf(dot(p, pl[i].n) - pl[i].d) < 1e-3f && fabsf(dot(p, pl[j].n) - pl[j].d) < 1e-3f)
            on.push_back(p);
        if (on.size() < 2) continue;
        V c = norm(pl[i].n + pl[j].n);
        pl.push_back({c, dot(c, on[0]) - bevel * sqrtf(max(0.f, 1 - dot(pl[i].n, c))) - bevel * .3f});
      }
  }
  auto F = cutOut(pl);
  for (size_t i = 0; i < pl.size(); i++) facet(P, F[i], pl[i].n, m, col);
}
void block(Part& P, V a, V b, int m, V col, float bevel = .012f) {
  vector<V> p;
  for (int i = 0; i < 8; i++) p.push_back(V(i & 1 ? a.x : b.x, i & 2 ? a.y : b.y, i & 4 ? a.z : b.z));
  hull(P, p, m, col, bevel);
}
// a convex polygon pushed out by e
void plate(Part& P, vector<V> q, V e, int m, V col, float bevel = .006f) {
  size_t n = q.size();
  for (size_t i = 0; i < n; i++) q.push_back(q[i] + e);
  hull(P, q, m, col, bevel);
}
// the same on both sides of the vehicle
V flip(V p) {
  return V(-p.x, p.y, p.z);
}
void hull2(Part& P, vector<V> q, int m, V col, float bevel = .012f) {
  hull(P, q, m, col, bevel);
  for (V& p : q) p = flip(p);
  hull(P, q, m, col, bevel);
}
void plate2(Part& P, vector<V> q, V e, int m, V col, float bevel = .006f) {
  plate(P, q, e, m, col, bevel);
  for (V& p : q) p = flip(p);
  plate(P, q, flip(e), m, col, bevel);
}
// turned part: radius and height along the axis d
void lathe(Part& P, V c, V d, const vector<array<float, 2>>& prof, int seg, int m, V col) {
  d = norm(d);
  V x = norm(cross(fabsf(d.y) > .9f ? V(1, 0, 0) : V(0, 1, 0), d)), y = cross(d, x);
  for (size_t i = 0; i + 1 < prof.size(); i++) {
    float r0 = prof[i][0], h0 = prof[i][1], r1 = prof[i + 1][0], h1 = prof[i + 1][1],
          l = hypotf(r1 - r0, h1 - h0);
    if (l < 1e-5f) continue;
    float nr = (h1 - h0) / l, nh = -(r1 - r0) / l;
    for (int k = 0; k < seg; k++) {
      auto at = [&](int j, bool e) {
        float a = j * 6.2831853f / seg;
        V o = x * V(cosf(a)) + y * V(sinf(a));
        return MV{c + o * V(e ? r1 : r0) + d * V(e ? h1 : h0), norm(o * V(nr) + d * V(nh)), .2f};
      };
      MV A = at(k, false), Bv = at(k + 1, false), C = at(k + 1, true), E = at(k, true);
      if (r0 > 1e-4f) P.push_back({A, Bv, C, m, col});
      if (r1 > 1e-4f) P.push_back({A, C, E, m, col});
    }
  }
}
// tube through a row of points
void tube(Part& P, const vector<V>& q, float r, int seg, int m, V col) {
  for (size_t i = 0; i + 1 < q.size(); i++) {
    V d = q[i + 1] - q[i];
    float l = len(d);
    lathe(P, q[i], d, {{0, -r * .7f}, {r, 0}, {r, l}, {0, l + r * .7f}}, seg, m, col);
  }
}
