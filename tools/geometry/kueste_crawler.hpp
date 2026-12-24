// Coast, part 4: the crawler, a snow transporter on four track units with a cab and a long container.
// Own coordinates: x to the side, y up, z forwards, origin on the ground below the middle.
#pragma once
#include "kueste_wear.hpp"
#include "mesh.hpp"
const V cWH(.54f, .565f, .59f), cGR(.085f, .092f, .100f), cGM(.19f, .20f, .213f), cDK(.026f, .028f, .031f),
    cBK(.013f), cOR(.60f, .185f, .022f), cFR(.20f, .225f, .245f), cSN(.72f, .77f, .82f),
    cST(.115f, .122f, .13f);

// ---- one track unit; +x is outboard, +z the end with the big wheel
Part trackUnit() {
  Part P;
  R r{5150};
  for (int i = 0; i < 9; i++) r();
  struct W {
    float z, y, r;
  };
  const W big{1.12f, .66f, .50f}, back{-1.14f, .60f, .37f}, top{-.62f, 1.33f, .21f};
  const float road[] = {.50f, .14f, -.22f, -.58f};
  // the belt lies around all wheels like a rubber band
  vector<W> all{big, back, top, {.50f, .30f, .21f}, {-.58f, .30f, .21f}};
  vector<array<float, 2>> pts, H;
  for (auto& w : all)
    for (int k = 0; k < 120; k++) {
      float a = k * PI / 60;
      pts.push_back({w.z + cosf(a) * (w.r + .03f), w.y + sinf(a) * (w.r + .03f)});
    }
  sort(pts.begin(), pts.end());
  for (int pass = 0; pass < 2; pass++) {
    size_t base = H.size();
    for (auto& p : pts) {
      while (H.size() >= base + 2) {
        auto &a = H[H.size() - 2], &b = H.back();
        if ((b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]) <= 0)
          H.pop_back();
        else
          break;
      }
      H.push_back(p);
    }
    H.pop_back();
    reverse(pts.begin(), pts.end());
  }
  float L = 0;
  vector<float> at;
  for (size_t i = 0; i < H.size(); i++) {
    at.push_back(L);
    auto &a = H[i], &b = H[(i + 1) % H.size()];
    L += hypotf(b[0] - a[0], b[1] - a[1]);
  }
  auto pos = [&](float s) {
    s = fmodf(s + L, L);
    size_t i = upper_bound(at.begin(), at.end(), s) - at.begin() - 1;
    auto &a = H[i], &b = H[(i + 1) % H.size()];
    float l = hypotf(b[0] - a[0], b[1] - a[1]), u = l > 1e-6f ? (s - at[i]) / l : 0;
    return V(0, a[1] + (b[1] - a[1]) * u, a[0] + (b[0] - a[0]) * u);
  };
  const int N = roundf(L / .255f);
  const float p = L / N;
  PITCH = p;
  BELT.assign(N, {});
  for (int i = 0; i < N; i++) {
    const size_t first = P.size();
    V a = pos(i * p - p * .47f), b = pos(i * p + p * .47f), o = (a + b) * V(.5f), t = norm(b - a),
      n(0, -t.z, t.y);
    n = n * V(-1);
    if (dot(n, o - V(0, .75f, 0)) < 0) n = n * V(-1);
    auto q = [&](float x, float h, float s) { return o + V(x, 0, 0) + n * V(h) + t * V(s); };
    // carrier, two pads with sloping flanks, guide horns
    plate(P, {q(-.56f, 0, -p * .47f), q(.56f, 0, -p * .47f), q(.56f, 0, p * .47f), q(-.56f, 0, p * .47f)},
          n * V(.028f), PAINT, cDK, 0);
    for (float s : {-1.f, 1.f}) {
      float x0 = s * .045f, x1 = s * .575f, k = p * .43f;
      hull(P,
           {q(x0, .02f, -k), q(x1, .02f, -k), q(x1, .02f, k), q(x0, .02f, k),
            q(x0 + s * .03f, .062f, -k * .85f), q(x1 - s * .035f, .062f, -k * .85f),
            q(x1 - s * .035f, .062f, k * .85f), q(x0 + s * .03f, .062f, k * .85f)},
           PAINT, cST * V(.75f + .4f * r()), 0);
      hull(P,
           {q(x0 + s * .02f, .055f, -k * .42f), q(x1 - s * .01f, .055f, -k * .42f),
            q(x1 - s * .01f, .055f, k * .3f), q(x0 + s * .02f, .055f, k * .3f),
            q(x0 + s * .05f, .105f, -k * .2f), q(x1 - s * .05f, .105f, -k * .2f),
            q(x1 - s * .05f, .105f, k * .08f), q(x0 + s * .05f, .105f, k * .08f)},
           PAINT, cST * V(1.0f + .5f * r()), 0);
      // caked snow
      if (r() < .62f && o.y > .3f) {
        float xa = x0 + s * (.06f + .18f * r()), w = .10f + .22f * r(), h = .075f + .045f * r();
        hull(P,
             {q(xa, .05f, -k * .9f), q(xa + s * w, .05f, -k * .8f), q(xa + s * w, .05f, k * .9f),
              q(xa, .05f, k * .7f), q(xa + s * w * .3f, h, -k * .5f),
              q(xa + s * w * .75f, h * .95f, -k * .1f), q(xa + s * w * .5f, h, k * .5f)},
             0, cSN, 0);
      }
    }
    if (i % 2 == 0) block(P, q(-.05f, -.09f, -.03f), q(.05f, 0, .03f), PAINT, cST * V(.8f), 0);
    // shoes are kept in their own frame: across, outwards, along the way the belt runs (forwards on top)
    bool turned = n.y * t.z - n.z * t.y < 0;
    int k = turned ? N - 1 - i : i;
    if (turned) t = t * V(-1);
    BELT[k] = {o.y, o.z, t.y, t.z};
    for (size_t j = first; j < P.size(); j++) {
      P[j].tag = 1 + k;
      for (MV* v : {&P[j].a, &P[j].b, &P[j].c}) {
        V e = v->p - o;
        v->p = V(e.x, dot(e, n), dot(e, t));
        v->n = V(v->n.x, dot(v->n, n), dot(v->n, t));
      }
    }
  }
  V X(1, 0, 0);
  // wheels: tyre, sunken dish, hub with bolts, dark holes
  auto wheel = [&](W w, float x0, float x1, V tyre, V dish, int seg, int holes) {
    V c(0, w.y, w.z);
    float R = w.r;
    const size_t first = P.size();
    size_t me = 0;
    while (me < WHEEL.size() && (WHEEL[me][0] != w.y || WHEEL[me][1] != w.z)) me++;
    if (me == WHEEL.size()) WHEEL.push_back({w.y, w.z, w.r});
    vector<array<float, 2>> pr{{0, holes ? x0 : x0 + .08f},
                               {R * .82f, holes ? x0 : x0 + .08f},
                               {R * .84f, x0},
                               {R * .97f, x0 + .015f},
                               {R, x0 + .05f},
                               {R, x1 - .05f},
                               {R * .97f, x1 - .015f},
                               {R * .84f, x1}};
    lathe(P, c, X, pr, seg, PAINT, tyre);
    lathe(P, c, X,
          {{R * .84f, x1},
           {R * .78f, x1 - .05f},
           {R * .42f, x1 - .075f},
           {R * .38f, x1 - .01f},
           {R * .30f, x1 + .035f},
           {R * .15f, x1 + .05f},
           {0, x1 + .05f}},
          seg, PAINT, dish);
    if (R > .3f && !holes) {
      lathe(P, c, X * V(-1),
            {{R * .84f, -x0 + .001f},
             {R * .78f, -x0 - .05f},
             {R * .40f, -x0 - .07f},
             {R * .36f, -x0 + .02f},
             {R * .2f, -x0 + .04f},
             {0, -x0 + .04f}},
            seg, PAINT, dish);
      for (int k = 0; k < 7; k++) {
        float a = k * .8976f;
        lathe(P, c + V(0, sinf(a), cosf(a)) * V(R * .6f) + X * V(x0 + .062f), X * V(-1),
              {{R * .11f, 0}, {R * .10f, .006f}, {0, .006f}}, 8, PAINT, cBK);
      }
    }
    for (int k = 0; k < holes; k++) {
      float a = k * 6.2832f / holes + .2f;
      V d(0, sinf(a), cosf(a));
      lathe(P, c + d * V(R * .61f) + X * V(x1 - .066f), X, {{R * .105f, 0}, {R * .10f, .006f}, {0, .006f}}, 8,
            PAINT, cBK);
    }
    for (int k = 0; k < 8; k++) {
      float a = k * .7854f;
      V d(0, sinf(a), cosf(a));
      lathe(P, c + d * V(R * .30f) + X * V(x1 + .02f), X, {{.018f, 0}, {.016f, .025f}, {0, .028f}}, 6, PAINT,
            cST);
    }
    for (size_t j = first; j < P.size(); j++) P[j].tag = 101 + me;
  };
  wheel(big, -.44f, -.06f, cDK, cGR, 22, 0);
  wheel(big, .06f, .40f, cDK, cGR * V(1.1f), 24, 8);
  wheel(back, -.40f, -.06f, cDK, cGR, 18, 0);
  wheel(back, .06f, .42f, cDK, cGR * V(1.1f), 20, 7);
  wheel(top, -.34f, .36f, cDK, cGR, 18, 0);
  for (float z : road) {
    wheel({z, .30f, .205f}, -.42f, -.07f, cDK, cGR, 16, 0);
    wheel({z, .30f, .205f}, .07f, .44f, cDK, cGR * V(1.15f), 18, 6);
  }
  wheel({.18f, 1.02f, .15f}, .1f, .34f, cDK, cGR, 16, 0);
  // carrier between the wheels
  hull(P,
       {V(-.05f, .42f, .75f), V(-.05f, .42f, -.8f), V(-.05f, .98f, -.55f), V(-.05f, .92f, .35f),
        V(.05f, .42f, .75f), V(.05f, .42f, -.8f), V(.05f, .98f, -.55f), V(.05f, .92f, .35f)},
       PAINT, cDK);
  // bogie beam over the road wheels
  hull(P,
       {V(.46f, .36f, .62f), V(.46f, .50f, .56f), V(.46f, .52f, -.62f), V(.46f, .36f, -.72f),
        V(.53f, .36f, .62f), V(.53f, .50f, .56f), V(.53f, .52f, -.62f), V(.53f, .36f, -.72f)},
       PAINT, cGR * V(1.25f));
  for (float z : {.32f, -.04f, -.40f}) {
    hull(P,
         {V(.46f, .48f, z + .13f), V(.46f, .48f, z - .13f), V(.46f, .68f, z - .05f), V(.46f, .68f, z + .05f),
          V(.525f, .48f, z + .13f), V(.525f, .48f, z - .13f), V(.525f, .68f, z - .05f),
          V(.525f, .68f, z + .05f)},
         PAINT, cGR);
    lathe(P, V(.52f, .62f, z), X, {{.05f, 0}, {.045f, .03f}, {0, .035f}}, 10, PAINT, cST);
  }
  // swing arm from the big hub back and up to its pivot
  auto arm = [&](V a, V b, float wa, float wb, float x0, float x1, V c) {
    V d = norm(b - a), s(0, -d.z, d.y);
    vector<V> q;
    for (float x : {x0, x1}) {
      q.push_back(V(x, 0, 0) + a + s * V(wa) - d * V(wa * .6f));
      q.push_back(V(x, 0, 0) + a - s * V(wa) - d * V(wa * .6f));
      q.push_back(V(x, 0, 0) + b + s * V(wb) + d * V(wb * .6f));
      q.push_back(V(x, 0, 0) + b - s * V(wb) + d * V(wb * .6f));
    }
    hull(P, q, PAINT, c, .015f);
  };
  arm(V(0, big.y, big.z), V(0, .90f, -.10f), .12f, .10f, .44f, .54f, cGR * V(1.35f));
  arm(V(0, .90f, -.05f), V(0, back.y, back.z), .10f, .10f, .43f, .52f, cGR * V(1.2f));
  arm(V(0, .92f, -.12f), V(0, top.y, top.z), .08f, .07f, .40f, .49f, cGR * V(1.2f));
  for (V c : {V(.52f, big.y, big.z), V(.52f, .90f, -.08f), V(.50f, back.y, back.z), V(.47f, top.y, top.z)}) {
    float q = c.z > 1 ? .165f : c.y > 1.2f ? .09f : .125f;
    lathe(P, c, X, {{q, 0}, {q, .035f}, {q * .9f, .05f}, {q * .55f, .055f}, {q * .5f, .085f}, {0, .09f}}, 18,
          PAINT, cGM);
    for (int k = 0; k < 6; k++) {
      float a = k * 1.0472f;
      lathe(P, c + V(.045f, sinf(a) * q * .75f, cosf(a) * q * .75f), X,
            {{.014f, 0}, {.012f, .02f}, {0, .022f}}, 6, PAINT, cDK);
    }
  }
  // snow on the arm
  hull(P,
       {V(.45f, .82f, .75f), V(.53f, .82f, .75f), V(.45f, .955f, .15f), V(.53f, .955f, .15f),
        V(.47f, .90f, .62f), V(.51f, 1.005f, .22f)},
       0, cSN, 0);
  // damper in its rubber boot
  {
    V a(.30f, .86f, .52f), b(.30f, 1.16f, -.18f), d = b - a;
    float l = len(d);
    vector<array<float, 2>> q{{0, 0}, {.05f, 0}, {.05f, .08f}};
    int n = 9;
    for (int i = 0; i < n; i++) {
      float h = .09f + (l - .2f) * i / n, s = (l - .2f) / n;
      q.push_back({.052f, h});
      q.push_back({.085f, h + s * .5f});
    }
    q.push_back({.05f, l - .1f});
    q.push_back({.05f, l});
    q.push_back({0, l});
    lathe(P, a, d, q, 14, PAINT, cDK);
  }
  return P;
}

struct Crawler {
  V O, X, Z;
  float yaw;
  Part P;
  // the sister that drives: shorter, own colour, lights are part of the body
  bool moving = false;
  V paint = cWH;
  float rear = -3.90f, tail = -5.4f, tank0 = -1.95f, tank1 = 1.55f;
  V w(V p) const { return O + X * V(p.x) + V(0, p.y, 0) + Z * V(p.z); }
  // light strips and lenses are ordinary primitives, so they can be switched
  void led(V a, V b, float r, V e) {
    if (moving)
      tube(P, {a, b}, r, 6, GLOW, e * V(1 / 16.f));
    else
      cap(w(a), w(b), r, GLOW, V(0), e);
  }
  void shine(V p, V c, float k, int n) {
    if (!moving) lamp(w(p), c, k, n);
  }
  void ghostBox(V a, V b) {
    ob(w((a + b) * V(.5f)), (mx(a, b) - mn(a, b)) * V(.5f), yaw, 0, METAL, cGR);
    S.back().gh = 1;
  }
  // dark line drawn on a surface: joints of doors and panels
  void seam(const vector<V>& q, V n, float wd, bool loop = true) {
    for (size_t i = 0; i + (loop ? 0 : 1) < q.size(); i++) {
      V a = q[i], b = q[(i + 1) % q.size()], d = norm(b - a), s = cross(n, d) * V(wd * .5f);
      a = a - d * V(wd * .5f);
      b = b + d * V(wd * .5f);
      for (int k = 0; k < 2; k++) {
        V N = k ? flip(n) : n;
        vector<V> f{a - s + n * V(.004f), b - s + n * V(.004f), b + s + n * V(.004f), a + s + n * V(.004f)};
        if (k) {
          if (fabsf(n.x) < .3f) break;
          for (V& p : f) p = flip(p);
        }
        facet(P, f, N, PAINT, cBK);
      }
    }
  }
  void cab();
  void box();
  void under();
  void bed();
};

void Crawler::cab() {
  // ---- nose: flat front, facets with the headlamps, broken corners
  auto ring = [](float y, float f, float w) {
    vector<V> q;
    for (float s : {-1.f, 1.f}) {
      q.push_back(V(s * .92f * w, y, 5.62f - f));
      q.push_back(V(s * 1.50f * w, y, 5.36f - f));
      q.push_back(V(s * 1.64f * w, y, 5.02f - f));
      q.push_back(V(s * 1.64f * w, y, 3.70f));
    }
    return q;
  };
  auto add = [](vector<V> a, const vector<V>& b) {
    a.insert(a.end(), b.begin(), b.end());
    return a;
  };
  hull(P, add(ring(1.90f, .03f, .985f), ring(2.58f, 0, 1)), PAINT, cGR * V(1.2f), .022f);
  // sloping shoulder up to the glass
  {
    vector<V> q = ring(2.578f, .01f, .995f);
    for (float s : {-1.f, 1.f}) {
      q.push_back(V(s * 1.0f, 2.74f, 5.13f));
      q.push_back(V(s * 1.60f, 2.74f, 4.55f));
      q.push_back(V(s * 1.62f, 2.74f, 3.7f));
    }
    hull(P, q, PAINT, cGM * V(1.25f), .02f);
  }
  // chin: tapers in and back to the belly
  hull(P,
       {V(-.92f, 1.902f, 5.58f), V(.92f, 1.902f, 5.58f), V(-1.47f, 1.902f, 5.32f), V(1.47f, 1.902f, 5.32f),
        V(-1.60f, 1.902f, 4.98f), V(1.60f, 1.902f, 4.98f), V(-1.60f, 1.902f, 3.0f), V(1.60f, 1.902f, 3.0f),
        V(-.86f, 1.70f, 5.50f), V(.86f, 1.70f, 5.50f), V(-1.18f, 1.68f, 5.0f), V(1.18f, 1.68f, 5.0f),
        V(-1.18f, 1.68f, 3.0f), V(1.18f, 1.68f, 3.0f)},
       PAINT, cGR, .02f);
  hull(P,
       {V(-.86f, 1.702f, 5.49f), V(.86f, 1.702f, 5.49f), V(-1.17f, 1.69f, 4.98f), V(1.17f, 1.69f, 4.98f),
        V(-1.0f, 1.69f, 3.0f), V(1.0f, 1.69f, 3.0f), V(-.72f, 1.0f, 4.72f), V(.72f, 1.0f, 4.72f),
        V(-.72f, 1.0f, 3.0f), V(.72f, 1.0f, 3.0f)},
       PAINT, cGR * V(.72f), .02f);
  // grille: frame, dark pit, honeycomb
  {
    const float z = 5.605f, x0 = .80f, y0 = 2.06f, y1 = 2.47f;
    plate(P,
          {V(-x0 - .07f, y0 - .06f, z), V(x0 + .07f, y0 - .06f, z), V(x0 + .07f, y1 + .06f, z),
           V(-x0 - .07f, y1 + .06f, z)},
          V(0, 0, .045f), PAINT, cGR * V(.8f), .016f);
    facet(P, {V(-x0, y0, z + .049f), V(x0, y0, z + .049f), V(x0, y1, z + .049f), V(-x0, y1, z + .049f)},
          V(0, 0, 1), PAINT, cBK * V(.6f));
    const float s = .046f, wx = s * 1.732f, hy = s * 1.5f;
    for (int j = 0; y0 + s + j * hy < y1 - s * .4f; j++)
      for (float x = -x0 + s + (j & 1) * wx * .5f; x < x0 - s * .5f; x += wx) {
        V c(x, y0 + s + j * hy, z + .062f);
        for (int k = 0; k < 3; k++) {
          float a = PI / 2 + k * PI / 3, b = a + PI / 3;
          V p = c + V(cosf(a) * s, sinf(a) * s, 0), q = c + V(cosf(b) * s, sinf(b) * s, 0), d = norm(q - p),
            n = V(-d.y, d.x, 0) * V(.0075f);
          facet(P, {p - n, q - n, q + n, p + n}, norm(V(0, .3f, 1)), PAINT, cGR * V(1.1f));
        }
      }
    for (float y : {y0, y1})
      plate(P,
            {V(-x0, y - .014f, z + .03f), V(x0, y - .014f, z + .03f), V(x0, y + .014f, z + .03f),
             V(-x0, y + .014f, z + .03f)},
            V(0, 0, .045f), PAINT, cGR, .005f);
    plate(P, {V(.38f, 2.08f, 5.67f), V(.62f, 2.08f, 5.67f), V(.62f, 2.12f, 5.67f), V(.38f, 2.12f, 5.67f)},
          V(0, 0, .012f), PAINT, cOR, 0);
  }
  // air intakes under it, tow eyes, a small plate
  for (int i = 0; i < 4; i++) {
    float x = -.62f + i * .33f;
    plate(P,
          {V(x, 1.75f, 5.528f), V(x + .26f, 1.75f, 5.528f), V(x + .26f, 1.86f, 5.565f), V(x, 1.86f, 5.565f)},
          V(0, 0, .012f), PAINT, cBK, 0);
  }
  for (float s : {-1.f, 1.f}) {
    block(P, V(s * .74f - .06f, 1.70f, 5.48f), V(s * .74f + .06f, 1.84f, 5.62f), PAINT, cDK, .012f);
    vector<V> q;
    for (int k = 0; k <= 10; k++) {
      float a = -.35f + k * (PI + .7f) / 10;
      q.push_back(V(s * .74f + cosf(a) * .078f, 1.60f - sinf(a) * .085f, 5.60f));
    }
    q.push_back(V(s * .74f - .055f, 1.74f, 5.60f));
    q.insert(q.begin(), V(s * .74f + .055f, 1.74f, 5.60f));
    tube(P, q, .024f, 8, PAINT, cOR * V(.8f));
  }
  // headlamps: housing in the facet, three lenses, a bar below
  for (float s : {-1.f, 1.f}) {
    V a(s * .98f, 0, 5.595f), b(s * 1.46f, 0, 5.38f), t = norm(b - a), n = norm(V(s * .409f, 0, .912f));
    float l = len(b - a);
    auto q = [&](float u, float y, float o) { return a + t * V(u * l) + V(0, y, 0) + n * V(o); };
    plate(P,
          {q(-.04f, 1.98f, 0), q(1.03f, 1.98f, 0), q(1.03f, 2.42f, 0), q(.92f, 2.50f, 0), q(-.04f, 2.50f, 0)},
          n * V(.05f), PAINT, cGR * V(1.5f), .014f);
    facet(P,
          {q(.03f, 2.03f, .054f), q(.96f, 2.03f, .054f), q(.96f, 2.40f, .054f), q(.88f, 2.45f, .054f),
           q(.03f, 2.45f, .054f)},
          n, PAINT, cBK);
    for (int k = 0; k < 3; k++) {
      V c = q(.18f + k * .30f, 2.31f, .05f);
      lathe(P, c, n, {{.082f, 0}, {.082f, .03f}, {.064f, .036f}, {.058f, .012f}}, 16, PAINT, cST);
      float e = k == (s > 0 ? 2 : 0) ? 2.6f : 6.5f;
      led(c + n * V(.004f), c + n * V(.012f), .052f, V(1, .93f, .80f) * V(e));
    }
    led(q(.14f, 2.10f, .055f), q(.84f, 2.10f, .055f), .026f, V(1, .94f, .84f) * V(6));
    shine(q(.5f, 1.70f, 2.6f), V(1, .84f, .62f), 8, 4);
    // indicator below the corner
    V i(s * 1.40f, 1.80f, 5.27f);
    lathe(P, i - n * V(.03f), n, {{.07f, 0}, {.07f, .045f}, {.055f, .05f}}, 14, PAINT, cDK);
    led(i + n * V(.01f), i + n * V(.02f), .045f, V(1, .33f, .04f) * V(4.6f));
    // little orange markers and a service flap on the flank
    plate(P,
          {V(s * 1.643f, 2.36f, 4.80f), V(s * 1.643f, 2.36f, 4.58f), V(s * 1.643f, 2.44f, 4.58f),
           V(s * 1.643f, 2.44f, 4.80f)},
          V(s * .012f, 0, 0), PAINT, cOR, 0);
    led(V(s * 1.655f, 2.02f, 4.30f), V(s * 1.655f, 2.02f, 4.12f), .016f, V(1, .33f, .04f) * V(4));
    led(V(s * 1.655f, 1.98f, 2.55f), V(s * 1.655f, 1.98f, 2.05f), .014f, V(1, .33f, .04f) * V(4));
  }
  seam({V(1.642f, 2.06f, 4.45f), V(1.642f, 2.06f, 3.98f), V(1.642f, 2.46f, 3.98f), V(1.642f, 2.46f, 4.45f)},
       V(1, 0, 0), .014f);
  seam({V(1.642f, 1.92f, 3.72f), V(1.642f, 2.72f, 3.72f)}, V(1, 0, 0), .018f, false);

  // ---- white body behind the glass with the door
  hull(P,
       {V(-1.62f, 1.96f, 1.60f), V(1.62f, 1.96f, 1.60f), V(-1.62f, 1.96f, 3.74f), V(1.62f, 1.96f, 3.74f),
        V(-1.62f, 2.76f, 4.30f), V(1.62f, 2.76f, 4.30f), V(-1.56f, 4.22f, 1.60f), V(1.56f, 4.22f, 1.60f),
        V(-1.56f, 4.22f, 4.18f), V(1.56f, 4.22f, 4.18f)},
       PAINT, paint, .02f);
  // black glasshouse
  const V A0(1.0f, 2.70f, 5.10f), B0(1.585f, 2.70f, 4.52f), A1(.97f, 4.22f, 4.92f), B1(1.53f, 4.22f, 4.38f);
  hull(P,
       {A0, flip(A0), B0, flip(B0), A1, flip(A1), B1, flip(B1), V(1.6f, 2.70f, 3.9f), V(-1.6f, 2.70f, 3.9f),
        V(1.54f, 4.22f, 3.9f), V(-1.54f, 4.22f, 3.9f)},
       PAINT, cBK, .02f);
  auto pane = [&](V a, V b, V c, V d, float u0, float u1, float v0, float v1, float cutc, bool twin) {
    auto q = [&](float u, float v) {
      return (a * V(1 - u) + b * V(u)) * V(1 - v) + (d * V(1 - u) + c * V(u)) * V(v);
    };
    V n = norm(cross(b - a, d - a));
    if (dot(n, a - V(0, 3, 3)) < 0) n = n * V(-1);
    float k = cutc;
    vector<V> f{q(u0 + k, v0), q(u1 - k, v0), q(u1, v0 + k), q(u1, v1 - k),
                q(u1 - k, v1), q(u0 + k, v1), q(u0, v1 - k), q(u0, v0 + k)};
    for (V& p : f) p = p + n * V(.002f);
    if (twin)
      plate2(P, f, n * V(.014f), GLASS, V(1), .004f);
    else
      plate(P, f, n * V(.014f), GLASS, V(1), .004f);
  };
  pane(flip(A0), A0, A1, flip(A1), .045f, .955f, .085f, .915f, .035f, false);
  pane(A0, B0, B1, A1, .10f, .90f, .07f, .92f, .05f, true);
  // strut across the corner pane
  {
    auto q = [&](float u, float v) {
      return (A0 * V(1 - u) + B0 * V(u)) * V(1 - v) + (A1 * V(1 - u) + B1 * V(u)) * V(v);
    };
    V n = norm(cross(B0 - A0, A1 - A0));
    if (n.x < 0) n = n * V(-1);
    plate2(P,
           {q(.10f, .90f) + n * V(.012f), q(.17f, .93f) + n * V(.012f), q(.90f, .12f) + n * V(.012f),
            q(.83f, .08f) + n * V(.012f)},
           n * V(.022f), PAINT, cBK, .005f);
  }
  // door: black surround, window with cut corners, joints, latch, grab bar
  {
    auto sd = [](float z, float y, float o) {
      return V(1.62f - (y - 2.76f) * (y > 2.76f ? .0411f : 0) + o, y, z);
    };
    V n = norm(V(1, .041f, 0));
    plate2(P,
           {sd(4.42f, 2.80f, -.01f), sd(3.40f, 2.80f, -.01f), sd(2.86f, 3.06f, -.01f),
            sd(2.86f, 3.98f, -.01f), sd(3.0f, 4.12f, -.01f), sd(4.30f, 4.12f, -.01f)},
           n * V(.03f), PAINT, cBK, .008f);
    plate2(P,
           {sd(4.20f, 2.93f, .022f), sd(3.46f, 2.93f, .022f), sd(3.02f, 3.16f, .022f),
            sd(3.02f, 3.90f, .022f), sd(3.10f, 3.99f, .022f), sd(4.12f, 3.99f, .022f)},
           n * V(.014f), GLASS, V(1), .004f);
    seam({sd(4.36f, 2.80f, 0), sd(3.74f, 2.06f, 0), sd(2.86f, 2.06f, 0), sd(2.74f, 2.18f, 0),
          sd(2.74f, 4.14f, 0)},
         V(1, 0, 0), .02f, false);
    plate2(P, {sd(3.16f, 2.44f, 0), sd(2.98f, 2.44f, 0), sd(2.98f, 2.66f, 0), sd(3.16f, 2.66f, 0)},
           n * V(.012f), PAINT, cBK, .004f);
    for (float y : {2.36f, 2.62f})
      plate2(P, {sd(3.62f, y, 0), sd(3.50f, y, 0), sd(3.50f, y + .05f, 0), sd(3.62f, y + .05f, 0)},
             n * V(.02f), PAINT, cDK, .004f);
    for (float y : {2.30f, 3.35f})
      plate2(P, {sd(2.80f, y, 0), sd(2.68f, y, 0), sd(2.68f, y + .07f, 0), sd(2.80f, y + .07f, 0)},
             n * V(.025f), PAINT, cOR * V(.8f), .004f);
    seam({sd(2.58f, 2.10f, 0), sd(1.74f, 2.10f, 0), sd(1.74f, 3.0f, 0), sd(2.58f, 3.0f, 0)}, V(1, 0, 0),
         .014f);
    seam({sd(2.58f, 3.08f, 0), sd(1.74f, 3.08f, 0), sd(1.74f, 4.06f, 0), sd(2.58f, 4.06f, 0)}, V(1, 0, 0),
         .014f);
    plate2(P, {sd(2.46f, 3.66f, 0), sd(1.88f, 3.66f, 0), sd(1.88f, 3.98f, 0), sd(2.46f, 3.98f, 0)},
           n * V(.012f), PAINT, cGR, .004f);
    for (int k = 0; k < 5; k++)
      plate2(P,
             {sd(2.42f, 3.69f + k * .055f, .012f), sd(1.92f, 3.69f + k * .055f, .012f),
              sd(1.92f, 3.715f + k * .055f, .012f), sd(2.42f, 3.715f + k * .055f, .012f)},
             n * V(.016f), PAINT, cDK, 0);
    for (float s : {-1.f, 1.f}) {
      auto f = [&](V p) { return s < 0 ? flip(p) : p; };
      tube(P,
           {f(sd(2.50f, 2.62f, 0)), f(sd(2.50f, 2.62f, .09f)), f(sd(2.50f, 3.42f, .09f)),
            f(sd(2.50f, 3.42f, 0))},
           .022f, 8, PAINT, cOR);
      led(f(sd(4.02f, 4.075f, .03f)), f(sd(3.80f, 4.075f, .03f)), .013f, V(1, .33f, .04f) * V(4.2f));
      led(f(sd(3.36f, 2.90f, .03f)), f(sd(3.22f, 2.96f, .03f)), .013f, V(1, .33f, .04f) * V(4.2f));
      led(f(sd(2.93f, 3.18f, .03f)), f(sd(2.93f, 3.40f, .03f)), .013f, V(1, .33f, .04f) * V(4.2f));
      led(f(sd(2.62f, 4.13f, .03f)), f(sd(2.54f, 4.13f, .03f)), .022f, V(1, .33f, .04f) * V(4.2f));
    }
  }
  // light strips around the windscreen
  {
    auto q = [&](float x, float y) { return V(x, y, 5.10f - (y - 2.70f) * .118f + .02f); };
    for (float s : {-1.f, 1.f}) {
      led(q(s * .955f, 2.95f), q(s * .955f, 3.30f), .017f, V(1, .33f, .04f) * V(4.6f));
      led(q(s * .955f, 3.46f), q(s * .955f, 3.86f), .017f, V(1, .33f, .04f) * V(4.6f));
      led(q(s * .42f, 4.155f), q(s * .80f, 4.155f), .017f, V(1, .33f, .04f) * V(4.6f));
      led(q(s * .40f, 2.775f), q(s * .72f, 2.775f), .017f, V(1, .33f, .04f) * V(4.6f));
    }
    shine(V(0, 3.2f, 6.4f), V(1, .30f, .05f), 4, 8);
  }
  // wipers
  for (float x : {-.35f, .42f}) {
    auto q = [&](float a, float y, float o) { return V(a, y, 5.10f - (y - 2.70f) * .118f + o); };
    tube(P, {q(x + .30f, 2.76f, .05f), q(x - .12f, 3.32f, .035f)}, .012f, 6, PAINT, cBK);
    tube(P, {q(x + .06f, 2.90f, .028f), q(x - .26f, 3.62f, .028f)}, .009f, 6, PAINT, cBK);
    lathe(P, q(x + .30f, 2.76f, .0f), V(0, 0, 1), {{.04f, 0}, {.035f, .06f}, {0, .065f}}, 10, PAINT, cDK);
  }
  // mirrors on tube frames
  for (float s : {-1.f, 1.f}) {
    auto f = [&](V p) { return s < 0 ? flip(p) : p; };
    tube(P,
         {f(V(1.50f, 4.02f, 4.45f)), f(V(1.74f, 4.04f, 4.62f)), f(V(1.98f, 3.98f, 4.70f)),
          f(V(2.02f, 3.86f, 4.70f)), f(V(2.02f, 3.02f, 4.70f)), f(V(1.96f, 2.92f, 4.70f)),
          f(V(1.74f, 2.90f, 4.62f)), f(V(1.54f, 2.92f, 4.50f))},
         .022f, 8, PAINT, cBK);
    for (int k = 0; k < 2; k++) {
      float y0 = k ? 3.04f : 3.40f, h = k ? .27f : .40f;
      vector<V> q;
      for (float y : {y0, y0 + h})
        for (float z : {4.60f, 4.76f}) {
          float i = z > 4.7f ? .035f : 0;
          q.push_back(f(V(1.90f + i, y + (y > y0 ? -i : i), z)));
          q.push_back(f(V(2.14f - i, y + (y > y0 ? -i : i), z)));
        }
      hull(P, q, PAINT, cBK * V(1.6f), .02f);
      facet(P,
            {f(V(1.93f, y0 + .03f, 4.597f)), f(V(2.11f, y0 + .03f, 4.597f)),
             f(V(2.11f, y0 + h - .03f, 4.597f)), f(V(1.93f, y0 + h - .03f, 4.597f))},
            V(0, 0, -1), PAINT, cFR);
    }
  }
  // ---- roof with sloping rims
  hull(P,
       {V(-1.06f, 4.20f, 5.06f), V(1.06f, 4.20f, 5.06f), V(-1.66f, 4.20f, 4.46f), V(1.66f, 4.20f, 4.46f),
        V(-1.66f, 4.20f, 1.58f), V(1.66f, 4.20f, 1.58f), V(-1.05f, 4.30f, 5.02f), V(1.05f, 4.30f, 5.02f),
        V(-1.63f, 4.30f, 4.44f), V(1.63f, 4.30f, 4.44f), V(-1.63f, 4.30f, 1.58f), V(1.63f, 4.30f, 1.58f),
        V(-.88f, 4.66f, 4.10f), V(.88f, 4.66f, 4.10f), V(-1.12f, 4.66f, 3.7f), V(1.12f, 4.66f, 3.7f),
        V(-1.12f, 4.66f, 1.62f), V(1.12f, 4.66f, 1.62f)},
       PAINT, cWH, .02f);
  {
    V n = norm(V(0, .92f, .36f));
    auto q = [&](float x, float t) { return V(x, 4.30f + .36f * t, 5.02f - .92f * t) + n * V(.002f); };
    plate(P, {q(-.56f, .20f), q(.56f, .20f), q(.50f, .74f), q(-.50f, .74f)}, n * V(.02f), PAINT, cGR, .01f);
    plate(P, {q(-.50f, .25f), q(.50f, .25f), q(.45f, .69f), q(-.45f, .69f)}, n * V(.03f), GLASS, V(1), .006f);
    for (float x : {-.98f, .98f}) {
      block(P, V(x - .09f, 4.33f, 4.86f), V(x + .09f, 4.40f, 4.97f), PAINT, cDK, .01f);
      led(V(x - .05f, 4.37f, 4.975f), V(x + .05f, 4.37f, 4.975f), .024f, V(1, .33f, .04f) * V(4.6f));
    }
    led(V(-.06f, 4.335f, 5.02f), V(.06f, 4.335f, 5.02f), .017f, V(1, .33f, .04f) * V(4));
    for (float s : {-1.f, 1.f})
      led(V(s * 1.655f, 4.26f, 4.20f), V(s * 1.655f, 4.26f, 4.10f), .02f, V(1, .33f, .04f) * V(4.2f));
    led(V(-.30f, 4.235f, 5.075f), V(-.12f, 4.235f, 5.075f), .010f, V(1, .95f, .85f) * V(1.8f));
    led(V(.12f, 4.235f, 5.075f), V(.30f, 4.235f, 5.075f), .010f, V(1, .95f, .85f) * V(1.8f));
    // panel and hatch on top
    block(P, V(-.52f, 4.655f, 3.05f), V(.52f, 4.70f, 3.80f), PAINT, cGR, .012f);
    facet(P,
          {V(-.46f, 4.704f, 3.11f), V(.46f, 4.704f, 3.11f), V(.46f, 4.704f, 3.74f), V(-.46f, 4.704f, 3.74f)},
          V(0, 1, 0), PAINT, V(.05f, .06f, .075f));
    block(P, V(-.98f, 4.655f, 2.0f), V(-.62f, 4.74f, 2.7f), PAINT, cGM, .015f);
    block(P, V(.60f, 4.655f, 2.3f), V(.98f, 4.76f, 2.9f), PAINT, cGR * V(1.4f), .015f);
  }
  for (float s : {-1.f, 1.f}) {
    lathe(P, V(s * 1.28f, 4.52f, 3.0f), V(0, 1, 0),
          {{.035f, 0}, {.03f, .08f}, {.012f, .14f}, {.007f, 1.25f}, {0, 1.25f}}, 6, PAINT, cBK);
    // steps and guard over the tracks
    hull2(P,
          {V(1.30f, 1.86f, 3.2f), V(1.84f, 1.80f, 3.0f), V(1.84f, 1.80f, 1.75f), V(1.30f, 1.86f, 1.6f),
           V(1.30f, 1.95f, 3.2f), V(1.84f, 1.86f, 3.0f), V(1.84f, 1.86f, 1.75f), V(1.30f, 1.95f, 1.6f)},
          PAINT, cGR * V(1.2f), .012f);
    break;
  }
  // ladder to the ledge below the door, between the track units
  for (float s : {-1.f, 1.f}) {
    for (float z : {1.94f, 2.40f})
      tube(P, {V(s * 1.62f, 2.02f, z), V(s * 1.86f, 1.90f, z), V(s * 1.90f, 1.74f, z), V(s * 1.90f, .62f, z)},
           .020f, 6, PAINT, cOR * V(.8f));
    for (int i = 0; i < 4; i++)
      block(P, V(s * 1.865f, .66f + i * .31f, 1.94f), V(s * 1.935f, .69f + i * .31f, 2.40f), PAINT, cGM,
            .005f);
  }
  lathe(P, V(-1.28f, 4.52f, 3.0f), V(0, 1, 0),
        {{.035f, 0}, {.03f, .08f}, {.012f, .14f}, {.007f, 1.25f}, {0, 1.25f}}, 6, PAINT, cBK);
}

void Crawler::box() {
  // cross-section of the container: upright sides, broken roof edges
  auto sec = [](float z, float g) {
    vector<V> q;
    for (float s : {-1.f, 1.f}) {
      q.push_back(V(s * (1.60f + g), 2.02f - g, z));
      q.push_back(V(s * (1.60f + g), 3.92f + g * .4f, z));
      q.push_back(V(s * (1.20f + g * .4f), 4.42f + g, z));
    }
    return q;
  };
  auto run = [&](float z0, float z1, float g, V c, float b) {
    vector<V> q = sec(z0, g), p = sec(z1, g);
    q.insert(q.end(), p.begin(), p.end());
    hull(P, q, PAINT, c, b);
  };
  // folding joint to the cab, dark core, white modules, rust-red bands between them
  for (int i = 0; i < 4; i++)
    block(P, V(-1.38f + .04f * (i & 1), 2.05f, 1.30f + i * .08f),
          V(1.38f - .04f * (i & 1), 4.10f, 1.38f + i * .08f), PAINT, cDK, .015f);
  run(1.30f, -5.0f, -.05f, cDK, 0);
  run(1.32f, .72f, 0, cGM * V(1.5f), .02f);
  const float Z[] = {.66f, -.74f, -2.14f, -3.54f, -4.94f};
  R r{77031};
  for (int i = 0; i < 9; i++) r();
  for (int k = 0; k < 4; k++) {
    float a = Z[k] - .035f, b = Z[k + 1] + .035f;
    run(a, b, 0, cWH * V(.94f + .1f * r()), .02f);
    run(Z[k] + .035f, Z[k] - .03f, -.012f, cOR * V(.42f), 0);
    V n(1, 0, 0);
    auto sd = [&](float z, float y, float o) { return V(1.60f + o, y, z); };
    // clamps where band and sill meet, and at the roof edge
    plate2(P,
           {sd(Z[k] + .10f, 2.02f, 0), sd(Z[k] - .10f, 2.02f, 0), sd(Z[k] - .07f, 2.30f, 0),
            sd(Z[k] + .07f, 2.30f, 0)},
           n * V(.045f), PAINT, cOR * V(.75f), .01f);
    plate2(P,
           {sd(Z[k] + .06f, 3.62f, 0), sd(Z[k] - .06f, 3.62f, 0), sd(Z[k] - .06f, 3.88f, 0),
            sd(Z[k] + .06f, 3.88f, 0)},
           n * V(.03f), PAINT, cGM, .01f);
    tube(P, {V(1.63f, 2.3f, Z[k] + .02f), V(1.63f, 3.62f, Z[k] + .02f)}, .017f, 6, PAINT, cOR * V(.6f));
    tube(P, {V(-1.63f, 2.3f, Z[k] + .02f), V(-1.63f, 3.62f, Z[k] + .02f)}, .017f, 6, PAINT, cOR * V(.6f));
    float m = (a + b) * .5f;
    if (k == 0) {
      // access panel, small window, louvre
      seam({sd(m + .52f, 2.16f, 0), sd(m - .52f, 2.16f, 0), sd(m - .52f, 3.80f, 0), sd(m + .52f, 3.80f, 0)},
           n, .018f);
      plate2(P,
             {sd(m + .40f, 3.05f, 0), sd(m - .40f, 3.05f, 0), sd(m - .40f, 3.66f, 0), sd(m + .40f, 3.66f, 0)},
             n * V(.016f), PAINT, cGM * V(1.4f), .008f);
      plate2(P,
             {sd(m + .34f, 3.11f, .016f), sd(m - .34f, 3.11f, .016f), sd(m - .34f, 3.60f, .016f),
              sd(m + .34f, 3.60f, .016f)},
             n * V(.006f), PAINT, cFR, 0);
      plate2(P,
             {sd(m + .36f, 2.32f, 0), sd(m + .04f, 2.32f, 0), sd(m + .04f, 2.62f, 0), sd(m + .36f, 2.62f, 0)},
             n * V(.03f), PAINT, cGM, .008f);
      for (float s : {-1.f, 1.f})
        tube(P,
             {V(s * 1.60f, 2.72f, m - .44f), V(s * 1.67f, 2.72f, m - .44f), V(s * 1.67f, 2.96f, m - .44f),
              V(s * 1.60f, 2.96f, m - .44f)},
             .016f, 6, PAINT, cOR);
      continue;
    }
    // frosted windows: a raised frame, two by three panes
    plate2(P,
           {sd(m + .58f, 2.42f, 0), sd(m - .58f, 2.42f, 0), sd(m - .60f, 2.48f, 0), sd(m - .60f, 3.74f, 0),
            sd(m - .54f, 3.80f, 0), sd(m + .54f, 3.80f, 0), sd(m + .60f, 3.74f, 0), sd(m + .60f, 2.48f, 0)},
           n * V(.022f), PAINT, cWH * V(.82f), .010f);
    for (int i = 0; i < 2; i++)
      for (int j = 0; j < 3; j++) {
        float z1 = m + .545f - i * .56f, z0 = z1 - .53f, y0 = 2.475f + j * .435f, y1 = y0 + .40f;
        V c = cFR * V(.72f + .55f * r());
        plate2(P,
               {sd(z1 - .02f, y0, .022f), sd(z0 + .02f, y0, .022f), sd(z0, y0 + .02f, .022f),
                sd(z0, y1 - .02f, .022f), sd(z0 + .02f, y1, .022f), sd(z1 - .02f, y1, .022f),
                sd(z1, y1 - .02f, .022f), sd(z1, y0 + .02f, .022f)},
               n * V(.005f), PAINT, c, 0);
      }
    for (float z : {m + .30f, m - .30f})
      plate2(P,
             {sd(z + .07f, 2.14f, 0), sd(z - .07f, 2.14f, 0), sd(z - .07f, 2.26f, 0), sd(z + .07f, 2.26f, 0)},
             n * V(.02f), PAINT, cGM, .005f);
  }
  run(Z[4] + .035f, Z[4] - .03f, -.012f, cOR * V(.42f), 0);
  // tail: the corners draw in
  {
    vector<V> q = sec(-4.975f, 0), p = sec(-5.56f, 0);
    q.insert(q.end(), p.begin(), p.end());
    for (float s : {-1.f, 1.f}) {
      q.push_back(V(s * 1.28f, 2.02f, -5.86f));
      q.push_back(V(s * 1.28f, 3.80f, -5.86f));
      q.push_back(V(s * 1.0f, 4.16f, -5.86f));
    }
    hull(P, q, PAINT, cWH, .022f);
    auto sd = [&](float z, float y, float o) { return V(1.60f + o, y, z); };
    plate2(P, {sd(-5.12f, 2.6f, 0), sd(-5.46f, 2.6f, 0), sd(-5.46f, 3.1f, 0), sd(-5.12f, 3.1f, 0)},
           V(.02f, 0, 0), PAINT, cGR, .008f);
    seam({sd(-5.08f, 2.12f, 0), sd(-5.50f, 2.12f, 0), sd(-5.50f, 3.82f, 0), sd(-5.08f, 3.82f, 0)}, V(1, 0, 0),
         .014f);
    // doors: eight-sided frame, two big panes
    const float z = -5.862f;
    V n(0, 0, -.05f);
    plate(P,
          {V(-.92f, 2.10f, z), V(.92f, 2.10f, z), V(1.16f, 2.36f, z), V(1.16f, 3.58f, z), V(.90f, 3.92f, z),
           V(-.90f, 3.92f, z), V(-1.16f, 3.58f, z), V(-1.16f, 2.36f, z)},
          n, PAINT, cGR * V(1.5f), .02f);
    for (float s : {-1.f, 1.f}) {
      auto f = [&](float x, float y, float o) { return V(s * x, y, z - .05f - o); };
      plate(P,
            {f(.03f, 2.36f, 0), f(.03f, 3.70f, 0), f(.80f, 3.70f, 0), f(.92f, 3.56f, 0), f(.92f, 2.50f, 0),
             f(.80f, 2.36f, 0)},
            V(0, 0, -.03f), PAINT, cWH * V(.8f), .014f);
      plate(P,
            {f(.10f, 2.50f, .03f), f(.10f, 3.52f, .03f), f(.17f, 3.60f, .03f), f(.76f, 3.60f, .03f),
             f(.83f, 3.52f, .03f), f(.83f, 2.55f, .03f), f(.76f, 2.47f, .03f), f(.17f, 2.47f, .03f)},
            V(0, 0, -.012f), PAINT, cFR * V(1.25f), .004f);
      tube(P, {f(.07f, 2.80f, .02f), f(.07f, 2.80f, .10f), f(.07f, 3.2f, .10f), f(.07f, 3.2f, .02f)}, .014f,
           6, PAINT, cDK);
      V a[][2] = {{f(.30f, 3.84f, .01f), f(.62f, 3.84f, .01f)},
                  {f(.93f, 3.80f, .01f), f(1.05f, 3.65f, .01f)},
                  {f(1.09f, 3.40f, .01f), f(1.09f, 3.20f, .01f)},
                  {f(1.09f, 2.62f, .01f), f(1.09f, 2.46f, .01f)},
                  {f(1.04f, 2.31f, .01f), f(.94f, 2.20f, .01f)}};
      for (auto& q2 : a) led(q2[0], q2[1], .018f, V(1, .33f, .04f) * V(4.6f));
      led(V(s * 1.44f, 3.62f, -5.72f), V(s * 1.44f, 3.70f, -5.72f), .024f, V(1, .33f, .04f) * V(4.4f));
    }
    shine(V(0, 2.9f, -7.2f), V(1, .30f, .05f), 5, 12);
  }
  // ---- sill with steps
  hull(P,
       {V(-1.52f, 1.76f, 1.30f), V(1.52f, 1.76f, 1.30f), V(-1.62f, 2.03f, 1.34f), V(1.62f, 2.03f, 1.34f),
        V(-1.52f, 1.76f, -5.72f), V(1.52f, 1.76f, -5.72f), V(-1.62f, 2.03f, -5.62f), V(1.62f, 2.03f, -5.62f)},
       PAINT, cGR * V(1.1f), .02f);
  for (float z : {-.05f, -1.44f, -2.84f, -4.24f})
    hull2(P,
          {V(1.50f, 1.66f, z + .34f), V(1.50f, 1.66f, z - .34f), V(1.68f, 1.72f, z + .30f),
           V(1.68f, 1.72f, z - .30f), V(1.68f, 1.94f, z + .30f), V(1.68f, 1.94f, z - .30f),
           V(1.50f, 2.0f, z + .34f), V(1.50f, 2.0f, z - .34f)},
          PAINT, cGM, .012f);
  for (float s : {-1.f, 1.f}) {
    for (float z : {-.74f, -3.54f})
      led(V(s * 1.69f, 1.90f, z + .12f), V(s * 1.69f, 1.90f, z - .12f), .014f, V(1, .33f, .04f) * V(4));
  }
  // rear bumper with bars
  hull(P,
       {V(-1.60f, 1.60f, -5.60f), V(1.60f, 1.60f, -5.60f), V(-1.60f, 2.0f, -5.60f), V(1.60f, 2.0f, -5.60f),
        V(-1.30f, 1.64f, -6.02f), V(1.30f, 1.64f, -6.02f), V(-1.30f, 1.98f, -6.02f), V(1.30f, 1.98f, -6.02f),
        V(-1.62f, 1.64f, -5.86f), V(1.62f, 1.64f, -5.86f), V(-1.62f, 1.98f, -5.86f), V(1.62f, 1.98f, -5.86f)},
       PAINT, cGR, .02f);
  plate(
      P,
      {V(-.72f, 1.68f, -6.022f), V(.72f, 1.68f, -6.022f), V(.72f, 1.93f, -6.022f), V(-.72f, 1.93f, -6.022f)},
      V(0, 0, -.01f), PAINT, cBK, 0);
  for (int k = 0; k < 3; k++)
    tube(P, {V(-.70f, 1.72f + k * .085f, -6.05f), V(.70f, 1.72f + k * .085f, -6.05f)}, .02f, 8, PAINT, cGM);
  for (float s : {-1.f, 1.f})
    led(V(s * 1.02f, 1.80f, -6.03f), V(s * 1.22f, 1.80f, -6.03f), .02f, V(1, .33f, .04f) * V(4));

  // ---- roof: fan, hatches, panels, boxes, rails
  const float Y = 4.42f;
  auto fan = [&](V c, float R0, int n) {
    lathe(P, c, V(0, 1, 0),
          {{R0 * 1.12f, 0},
           {R0 * 1.12f, .10f},
           {R0 * 1.02f, .17f},
           {R0 * .90f, .17f},
           {R0 * .86f, .07f},
           {0, .07f}},
          28, PAINT, cDK);
    for (int k = 0; k < n; k++) {
      float a = k * 6.2832f / n;
      V d(cosf(a), 0, sinf(a)), s(-d.z, 0, d.x);
      V b = c + V(0, .125f, 0);
      facet(P,
            {b + d * V(R0 * .2f) - s * V(.03f) - V(0, .02f, 0),
             b + d * V(R0 * .86f) - s * V(.085f) - V(0, .035f, 0), b + d * V(R0 * .86f) + s * V(.085f),
             b + d * V(R0 * .2f) + s * V(.03f)},
            norm(V(0, 1, 0) + s * V(.3f)), PAINT, cGM);
    }
    lathe(P, c + V(0, .06f, 0), V(0, 1, 0), {{R0 * .22f, 0}, {R0 * .22f, .08f}, {R0 * .12f, .11f}, {0, .11f}},
          14, PAINT, cST);
  };
  fan(V(.30f, Y, .02f), .50f, 11);
  fan(V(-.35f, Y, -5.0f), .36f, 9);
  block(P, V(-1.0f, Y - .01f, -.42f), V(-.52f, Y + .16f, .46f), PAINT, cGR, .02f);
  block(P, V(-.94f, Y + .15f, -.30f), V(-.58f, Y + .20f, .10f), PAINT, cDK, .015f);
  for (int k = 0; k < 2; k++)
    for (float s : {-1.f, 1.f}) {
      float z = -1.02f - k * 1.02f, x = s * .53f;
      block(P, V(x - .48f, Y - .01f, z - .92f), V(x + .48f, Y + .035f, z), PAINT, cGM, .012f);
      facet(P,
            {V(x - .43f, Y + .039f, z - .87f), V(x + .43f, Y + .039f, z - .87f),
             V(x + .43f, Y + .039f, z - .05f), V(x - .43f, Y + .039f, z - .05f)},
            V(0, 1, 0), PAINT, cGR * V(.9f + .4f * r()));
    }
  block(P, V(-.95f, Y - .01f, -4.30f), V(-.05f, Y + .26f, -3.42f), PAINT, cGM * V(1.2f), .035f);
  block(P, V(.10f, Y - .01f, -4.42f), V(.95f, Y + .24f, -3.55f), PAINT, cGM, .035f);
  for (float x : {-.5f, .52f})
    block(P, V(x - .28f, Y + .22f, -4.10f), V(x + .28f, Y + .275f, -3.75f), PAINT, cGR, .01f);
  block(P, V(.25f, Y - .01f, -5.25f), V(.95f, Y + .10f, -4.70f), PAINT, cGR, .015f);
  lathe(P, V(-1.0f, Y, -4.62f), V(0, 1, 0),
        {{.05f, 0}, {.045f, .10f}, {.014f, .2f}, {.008f, 1.7f}, {0, 1.7f}}, 8, PAINT, cBK);
  auto rail3 = [&](float x, float z0, float z1, float y, float h, int posts) {
    V a(x, y, z0), b(x, y, z1), d = (b - a) * V(.12f / fabsf(z1 - z0));
    tube(P,
         {a, a + V(0, h - .08f, 0), a + V(0, h, 0) + d * V(.7f), b + V(0, h, 0) - d * V(.7f),
          b + V(0, h - .08f, 0), b},
         .021f, 8, PAINT, cOR);
    tube(P, {a + V(0, h * .5f, 0), b + V(0, h * .5f, 0)}, .014f, 6, PAINT, cOR);
    for (int k = 1; k < posts; k++) {
      V p = a + (b - a) * V((float)k / posts);
      tube(P, {p, p + V(0, h, 0)}, .016f, 6, PAINT, cOR);
    }
  };
  for (float s : {-1.f, 1.f}) {
    rail3(s * 1.10f, .66f, -.66f, Y, .40f, 2);
    rail3(s * 1.10f, -1.0f, -2.9f, Y, .20f, 3);
    rail3(s * 1.10f, -3.25f, -4.55f, Y, .36f, 2);
    rail3(s * 1.02f, 2.35f, 1.72f, 4.65f, .30f, 1);
  }
  for (float z : {.66f, -5.42f}) {
    float h = z > 0 ? .40f : .26f;
    tube(P,
         {V(-.95f, Y, z), V(-.95f, Y + h - .05f, z), V(-.88f, Y + h, z), V(.88f, Y + h, z),
          V(.95f, Y + h - .05f, z), V(.95f, Y, z)},
         .021f, 8, PAINT, cOR);
    tube(P, {V(0, Y, z), V(0, Y + h, z)}, .016f, 6, PAINT, cOR);
  }
}

void Crawler::under() {
  // ladder frame, tanks and lockers between the track units
  block(P, V(-.60f, 1.02f, tail), V(.60f, 1.76f, 4.4f), PAINT, cDK, .02f);
  hull2(P,
        {V(.58f, 1.12f, tank0), V(.58f, 1.12f, tank1), V(1.12f, 1.22f, tank0 + .1f),
         V(1.12f, 1.22f, tank1 - .1f), V(1.30f, 1.40f, tank0 + .1f), V(1.30f, 1.40f, tank1 - .1f),
         V(1.30f, 1.78f, tank0), V(1.30f, 1.78f, tank1), V(.58f, 1.78f, tank0), V(.58f, 1.78f, tank1)},
        PAINT, cDK * V(1.5f), .02f);
  for (float z = tank0 + .6f; z < tank1 - .8f; z += .9f)
    plate2(P,
           {V(1.302f, 1.44f, z), V(1.302f, 1.44f, z + .78f), V(1.302f, 1.74f, z + .78f), V(1.302f, 1.74f, z)},
           V(.02f, 0, 0), PAINT, cGR, .008f);
  R r{4242};
  for (int i = 0; i < 9; i++) r();
  for (float zu : {3.95f, rear}) {
    for (float s : {-1.f, 1.f}) {
      auto f = [&](V p) { return V(s * p.x, p.y, zu + p.z); };
      // wishbones
      for (float dz : {-.42f, .42f}) {
        hull(P,
             {f(V(.55f, 1.05f, dz - .07f)), f(V(.55f, 1.05f, dz + .07f)), f(V(.55f, 1.22f, dz - .07f)),
              f(V(.55f, 1.22f, dz + .07f)), f(V(1.36f, .84f, dz * .45f - .06f)),
              f(V(1.36f, .84f, dz * .45f + .06f)), f(V(1.36f, .98f, dz * .45f - .06f)),
              f(V(1.36f, .98f, dz * .45f + .06f))},
             PAINT, cGR, .014f);
        tube(P, {f(V(.55f, 1.55f, dz * .8f)), f(V(1.32f, 1.16f, dz * .4f))}, .05f, 8, PAINT, cDK);
      }
      lathe(P, f(V(1.12f, .92f, 0)), V(s, 0, 0),
            {{.10f, 0}, {.10f, .30f}, {.19f, .34f}, {.19f, .62f}, {.10f, .66f}, {0, .66f}}, 16, PAINT, cGR);
      // coil springs, orange, on their dampers
      for (float dz : {-.24f, .24f}) {
        V a = f(V(1.14f, 1.04f, dz)), b = f(V(.78f, 1.80f, dz * 1.15f)), d = b - a;
        float l = len(d);
        lathe(P, a, d, {{0, 0}, {.05f, 0}, {.05f, l}, {0, l}}, 10, PAINT, cGR);
        vector<array<float, 2>> q;
        const int n = 6;
        for (int i = 0; i < n; i++)
          for (int k = 0; k < 4; k++) {
            float t = k * PI / 3;
            q.push_back({.082f + sinf(t) * .036f, .14f + (l - .26f) * (i + (1 - cosf(t)) * .36f) / n});
          }
        lathe(P, a, d, q, 10, PAINT, cOR * V(.72f));
        lathe(P, a, d, {{.12f, .10f}, {.12f, .14f}, {0, .14f}}, 12, PAINT, cDK);
        lathe(P, a, d, {{.12f, l - .13f}, {.12f, l - .08f}, {0, l - .08f}}, 12, PAINT, cDK);
      }
      // hoses
      for (int k = 0; k < 3; k++) {
        V a = f(V(.60f, 1.62f - k * .07f, -.75f + k * .1f)),
          b = f(V(1.18f + .06f * k, 1.12f, -.3f + .2f * k));
        vector<V> q;
        for (int i = 0; i <= 4; i++) {
          float u = i / 4.f;
          q.push_back(a + (b - a) * V(u) + V(0, .16f * sinf(u * PI), 0) +
                      V(s * .05f * sinf(u * PI * 2 + k), 0, 0));
        }
        tube(P, q, .018f + .008f * (k & 1), 6, PAINT, cBK * V(1.5f));
      }
    }
  }
}

void Crawler::bed() {
  const V n(1, 0, 0);
  // sill, deck, folding sides
  hull(P,
       {V(-1.52f, 1.76f, 1.40f), V(1.52f, 1.76f, 1.40f), V(-1.62f, 2.03f, 1.44f), V(1.62f, 2.03f, 1.44f),
        V(-1.52f, 1.76f, -3.40f), V(1.52f, 1.76f, -3.40f), V(-1.62f, 2.03f, -3.45f), V(1.62f, 2.03f, -3.45f)},
       PAINT, cGR * V(1.1f), .02f);
  block(P, V(-1.60f, 2.02f, -3.42f), V(1.60f, 2.09f, 1.40f), PAINT, cDK, .012f);
  for (int k = 0; k < 14; k++)
    block(P, V(-1.45f, 2.085f, 1.2f - k * .33f), V(1.45f, 2.105f, 1.12f - k * .33f), PAINT, cGR, 0);
  for (int k = 0; k < 3; k++) {
    float a = 1.36f - k * 1.6f, b = a - 1.54f;
    hull2(P,
          {V(1.58f, 2.05f, a), V(1.58f, 2.05f, b), V(1.64f, 2.05f, a), V(1.64f, 2.05f, b),
           V(1.58f, 2.52f, a - .02f), V(1.58f, 2.52f, b + .02f), V(1.64f, 2.50f, a - .02f),
           V(1.64f, 2.50f, b + .02f)},
          PAINT, cWH, .012f);
    seam({V(1.642f, 2.13f, a - .12f), V(1.642f, 2.13f, b + .12f), V(1.642f, 2.43f, b + .12f),
          V(1.642f, 2.43f, a - .12f)},
         n, .012f);
    plate2(P,
           {V(1.63f, 2.02f, b + .02f), V(1.63f, 2.02f, b - .10f), V(1.63f, 2.58f, b - .10f),
            V(1.63f, 2.58f, b + .02f)},
           V(.05f, 0, 0), PAINT, cOR * V(.8f), .01f);
    for (float s : {-1.f, 1.f})
      led(V(s * 1.655f, 1.92f, a - .65f), V(s * 1.655f, 1.92f, a - .90f), .014f, V(1, .33f, .04f) * V(4));
  }
  // frame behind the cab, beacons on top
  for (float s : {-1.f, 1.f}) {
    tube(P,
         {V(s * 1.35f, 2.08f, 1.34f), V(s * 1.35f, 4.25f, 1.34f), V(s * 1.15f, 4.50f, 1.34f),
          V(0, 4.50f, 1.34f)},
         .035f, 8, PAINT, cOR);
    tube(P, {V(s * 1.35f, 4.0f, 1.34f), V(s * 1.35f, 2.6f, .75f)}, .026f, 8, PAINT, cOR);
    for (float x : {.45f, .9f})
      tube(P, {V(s * x, 2.08f, 1.34f), V(s * x, 4.48f, 1.34f)}, .016f, 6, PAINT, cDK);
    lathe(P, V(s * .8f, 4.52f, 1.34f), V(0, 1, 0), {{.09f, 0}, {.09f, .05f}, {.07f, .06f}, {0, .06f}}, 12,
          PAINT, cDK);
    lathe(P, V(s * .8f, 4.58f, 1.34f), V(0, 1, 0), {{.062f, 0}, {.055f, .09f}, {.03f, .12f}, {0, .125f}}, 12,
          GLOW, V(1, .33f, .04f) * V(5 / 16.f));
  }
  for (float y : {2.7f, 3.3f, 3.9f}) tube(P, {V(-1.35f, y, 1.34f), V(1.35f, y, 1.34f)}, .016f, 6, PAINT, cDK);
  // lamp bar over the windscreen
  block(P, V(-.78f, 4.67f, 3.92f), V(.78f, 4.80f, 4.05f), PAINT, cDK, .015f);
  for (int k = 0; k < 6; k++) {
    float x = -.62f + k * .248f;
    lathe(P, V(x, 4.735f, 4.05f), V(0, 0, 1), {{.055f, 0}, {.055f, .025f}, {.045f, .03f}}, 12, PAINT, cST);
    lathe(P, V(x, 4.735f, 4.06f), V(0, 0, 1), {{.045f, 0}, {.03f, .014f}, {0, .018f}}, 12, GLOW,
          V(1, .93f, .80f) * V(3 / 16.f));
  }
  // loading crane, folded over the load
  auto bar = [&](V a, V b, float w0, float h0, float w1, float h1, V c) {
    V d = norm(b - a), x(1, 0, 0), u = cross(d, x);
    vector<V> q;
    for (float s : {-1.f, 1.f})
      for (float t : {-1.f, 1.f}) {
        q.push_back(a + x * V(s * w0) + u * V(t * h0));
        q.push_back(b + x * V(s * w1) + u * V(t * h1));
      }
    hull(P, q, PAINT, c, .014f);
  };
  const V A(0, 3.16f, .78f), B(0, 3.98f, -2.35f), C(0, 3.42f, -.55f);
  block(P, V(-.55f, 2.08f, .42f), V(.55f, 2.40f, 1.12f), PAINT, cGR * V(1.3f), .03f);
  lathe(P, V(0, 2.38f, .78f), V(0, 1, 0),
        {{.27f, 0}, {.27f, .10f}, {.20f, .16f}, {.18f, .62f}, {.24f, .66f}, {.24f, .86f}, {0, .88f}}, 18,
        PAINT, cOR * V(.9f));
  bar(A, B, .13f, .15f, .10f, .11f, cOR);
  bar(B + V(0, -.20f, .05f), C, .085f, .095f, .07f, .075f, cOR * V(.85f));
  for (V p : {A, B - V(0, .10f, 0)})
    lathe(P, p - V(.19f, 0, 0), V(1, 0, 0), {{.12f, 0}, {.12f, .38f}, {.05f, .40f}, {0, .40f}}, 14, PAINT,
          cGR);
  tube(P, {V(0, 2.95f, .45f), V(0, 3.38f, -.60f)}, .062f, 10, PAINT, cGR * V(1.4f));
  tube(P, {V(0, 3.38f, -.60f), V(0, 3.62f, -1.20f)}, .034f, 8, PAINT, V(.45f, .46f, .47f));
  tube(P, {C, C + V(0, -.22f, .03f)}, .02f, 6, PAINT, cDK);
  tube(P, {C + V(0, -.22f, .03f), C + V(0, -.30f, .09f), C + V(0, -.38f, .03f), C + V(0, -.34f, -.05f)},
       .025f, 8, PAINT, cOR * V(.8f));
  for (float s : {-1.f, 1.f}) {
    hull(P,
         {V(s * 1.10f, 1.86f, .62f), V(s * 1.10f, 1.86f, .94f), V(s * 1.72f, 1.86f, .62f),
          V(s * 1.72f, 1.86f, .94f), V(s * 1.10f, 2.02f, .62f), V(s * 1.10f, 2.02f, .94f),
          V(s * 1.72f, 2.02f, .62f), V(s * 1.72f, 2.02f, .94f)},
         PAINT, cOR * V(.8f), .015f);
  }
  // load: two cases under straps, a row of drums, a coil of hose
  auto chest = [&](float x0, float x1, float z0, float z1, float h, V c) {
    block(P, V(x0, 2.12f, z0), V(x1, 2.12f + h, z1), PAINT, c, .035f);
    block(P, V(x0 - .02f, 2.12f + h * .74f, z0 - .02f), V(x1 + .02f, 2.12f + h * .80f, z1 + .02f), PAINT, cGR,
          .01f);
    int m = (z1 - z0) / .42f;
    for (int k = 1; k < m; k++) {
      float z = z0 + (z1 - z0) * k / m;
      for (float x : {x0, x1})
        block(P, V(x - .022f, 2.14f, z - .03f), V(x + .022f, 2.10f + h * .72f, z + .03f), PAINT, c * V(.75f),
              .008f);
    }
    for (float u : {.24f, .76f}) {
      float z = z0 + (z1 - z0) * u;
      tube(P,
           {V(x0 - .06f, 2.10f, z), V(x0 - .03f, 2.14f + h, z), V(x1 + .03f, 2.14f + h, z),
            V(x1 + .06f, 2.10f, z)},
           .02f, 6, PAINT, cOR);
    }
  };
  chest(-1.38f, 1.38f, -1.75f, -.12f, .92f, cWH * V(.85f));
  chest(-1.38f, .18f, -3.28f, -1.92f, .78f, V(.12f, .16f, .15f));
  for (int k = 0; k < 4; k++) {
    V c((k & 1) ? 1.15f : .56f, 2.11f, -2.20f - (k / 2) * .66f);
    lathe(P, c, V(0, 1, 0),
          {{.26f, 0},
           {.27f, .02f},
           {.26f, .04f},
           {.26f, .28f},
           {.275f, .30f},
           {.26f, .32f},
           {.26f, .56f},
           {.275f, .58f},
           {.26f, .60f},
           {.26f, .84f},
           {.27f, .86f},
           {.24f, .87f},
           {.24f, .85f},
           {0, .85f}},
          16, PAINT, k == 2 ? cOR * V(.7f) : cGM);
  }
  // tail: board, bumper, lights, coupling
  hull(P,
       {V(-1.60f, 2.05f, -3.42f), V(1.60f, 2.05f, -3.42f), V(-1.60f, 2.50f, -3.42f), V(1.60f, 2.50f, -3.42f),
        V(-1.60f, 2.05f, -3.49f), V(1.60f, 2.05f, -3.49f), V(-1.60f, 2.50f, -3.49f), V(1.60f, 2.50f, -3.49f)},
       PAINT, cWH, .014f);
  hull(P,
       {V(-1.60f, 1.60f, -3.38f), V(1.60f, 1.60f, -3.38f), V(-1.60f, 2.0f, -3.38f), V(1.60f, 2.0f, -3.38f),
        V(-1.30f, 1.64f, -3.74f), V(1.30f, 1.64f, -3.74f), V(-1.30f, 1.98f, -3.74f), V(1.30f, 1.98f, -3.74f),
        V(-1.62f, 1.64f, -3.58f), V(1.62f, 1.64f, -3.58f), V(-1.62f, 1.98f, -3.58f), V(1.62f, 1.98f, -3.58f)},
       PAINT, cGR, .02f);
  for (float s : {-1.f, 1.f}) {
    led(V(s * .92f, 1.86f, -3.75f), V(s * 1.22f, 1.86f, -3.75f), .024f, V(1, .05f, .02f) * V(4));
    led(V(s * .92f, 1.77f, -3.75f), V(s * 1.10f, 1.77f, -3.75f), .016f, V(1, .33f, .04f) * V(4));
    for (int k = 0; k < 4; k++)
      facet(P,
            {V(s * (.10f + k * .36f), 2.12f, -3.494f), V(s * (.24f + k * .36f), 2.12f, -3.494f),
             V(s * (.40f + k * .36f), 2.43f, -3.494f), V(s * (.26f + k * .36f), 2.43f, -3.494f)},
            V(0, 0, -1), PAINT, cOR);
  }
  block(P, V(-.16f, 1.62f, -3.92f), V(.16f, 1.86f, -3.72f), PAINT, cDK, .02f);
  tube(P, {V(-.09f, 1.74f, -3.92f), V(-.07f, 1.74f, -4.06f), V(.07f, 1.74f, -4.06f), V(.09f, 1.74f, -3.92f)},
       .026f, 8, PAINT, cOR * V(.8f));
}

void crawler() {
  Crawler c;
  c.Z = CRAWLER_TO;
  c.X = V(c.Z.z, 0, -c.Z.x);
  c.yaw = atan2f(c.Z.x, c.Z.z);
  c.O = CRAWLER_AT;
  c.O.y = ground(CRAWLER_AT.x, CRAWLER_AT.z) - .05f;
  c.under();
  c.cab();
  c.box();
  int body = PARTS.size();
  PARTS.push_back(c.P);
  PARTS.push_back(trackUnit());
  INST.push_back({body, c.X, V(0, 1, 0), c.Z, c.O});
  const float TX = 1.79f;
  for (float zu : {3.95f, -3.90f})
    for (float s : {-1.f, 1.f})
      INST.push_back({body + 1, c.X * V(s), V(0, 1, 0), c.Z * V(zu > 0 ? 1 : -1), c.w(V(s * TX, 0, zu))});
  // plain boxes stand in for the light, for collisions and for clicks
  c.ghostBox(V(-1.60f, 2.0f, -5.8f), V(1.60f, 4.4f, 1.3f));
  c.ghostBox(V(-1.58f, 1.9f, 1.5f), V(1.58f, 4.5f, 4.85f));
  c.ghostBox(V(-1.40f, 1.75f, 4.8f), V(1.40f, 2.6f, 5.45f));
  c.ghostBox(V(-.70f, 1.0f, -5.3f), V(.70f, 1.95f, 4.6f));
  for (float zu : {3.95f, -3.90f})
    for (float s : {-1.f, 1.f})
      c.ghostBox(V(s * TX - .5f, .1f, zu - 1.35f), V(s * TX + .5f, 1.45f, zu + 1.35f));
  // its sister, placed by the page while it drives: origin between the axles
  Crawler k;
  k.O = V(0);
  k.X = V(1, 0, 0);
  k.Z = V(0, 0, 1);
  k.yaw = 0;
  k.moving = true;
  k.paint = cOR * V(.78f);
  k.rear = -1.95f;
  k.tail = -3.3f;
  k.tank0 = -.55f;
  k.tank1 = 2.35f;
  k.under();
  k.cab();
  k.bed();
  CAR_BODY = PARTS.size();
  CAR_UNIT = body + 1;
  PARTS.push_back(k.P);
}
