// Bakes the light volume of one scene: lamps, sky and glow from below plus two gathers of bounced light.
// Writes raw RGB (tools/pack.py turns it into light.png). Six pictures lie above each other, each an atlas of
// horizontal slices, 13 to a row: lamp colour, lamp direction, sky direction, sky and glow strength,
// the three strongest lamps per cell and their shares (so that single lamps can be switched off).
// The scene file (-DSCENE_FILE) provides the grid, ray counts and albedo().
#include SCENE_FILE
struct C {
  V l;
  V ld;
  float f;
  V fd;
  float g;
  V amb;
  bool ok;
  uint8_t id[3], fq[3];
};
bool inside(V p) {
  for (auto& q : S) {
    V l = p - q.a;
    if (q.t == 2) {
      V X, Y, Z;
      if (dot(l, l) > dot(q.b, q.b)) continue;
      ax(q, X, Y, Z);
      if (fabsf(dot(l, X)) < q.b.x && fabsf(dot(l, Y)) < q.b.y && fabsf(dot(l, Z)) < q.b.z) return true;
    } else if (q.r > .8f) {
      V u = q.b - q.a;
      V w = l - u * V(cl(dot(l, u) / dot(u, u)));
      if (dot(w, w) < q.r * q.r) return true;
    }
  }
  return false;
}
float lum(V c) {
  return c.x * .3f + c.y * .6f + c.z * .1f;
}
int main(int argc, char** argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: bake <light.rgb>\n");
    return 1;
  }
  scene();
  bakeOnly();
  const int THREADS = max(1u, thread::hardware_concurrency());
  bld(0, S.size());
  vector<C> G(NX * NY * NZ);
  atomic<int> r0{0};
  auto run = [&](auto fn) {
    r0 = 0;
    vector<thread> t;
    for (int i = 0; i < THREADS; i++)
      t.emplace_back([&] {
        int y;
        while ((y = r0++) < NY)
          for (int z = 0; z < NZ; z++)
            for (int x = 0; x < NX; x++) {
              R r{(uint32_t)((y * NZ + z) * NX + x) * 2654435761u | 1u};
              r();
              r();
              r();
              fn(x, y, z, G[(y * NZ + z) * NX + x], r);
            }
      });
    for (auto& q : t) q.join();
  };
  auto fr = [](int i, float o) {
    float a = o + i * .61803399f;
    return a - floorf(a);
  };
  run([&](int x, int y, int z, C& c, R& r) {
    c = C{};
    c.ok = false;
    int n = 0;
    float ac[256] = {0};
    for (int s = 0; s < 6; s++) {
      V p = toWorld(x + .1f + .8f * fr(s, .1f), y + .1f + .8f * ((s + .5f) / 6),
                    z + .1f + .8f * fr(s * 2, .4f));
      if (inside(p)) continue;
      n++;
      for (auto& q : Ls) {
        V l = q.p - p;
        float d2 = dot(l, l), d = sqrtf(d2);
        float k = q.k / (d2 + LAMP_SOFT);
        if (k < .012f) continue;
        l = l * V(1 / d);
        bool sp = dot(q.d, q.d) > .5f;
        if (sp) {
          k *= ss(.80f, .96f, -dot(l, q.d));
          if (k <= 0) continue;
        }
        H h;
        if (d > .06f && tr(p, l, d - .05f, h, true)) continue;
        k *= expf(-d * .004f);
        V e = q.c * V(k / max(q.k, 1e-6f));
        if (q.k == 1700)
          c.g += k;
        else if (sp) {
          c.f += k;
          c.fd = c.fd + l * V(k);
        } else {
          c.l = c.l + e;
          c.ld = c.ld + l * V(lum(e));
          ac[&q - &Ls[0]] += lum(e);
        }
      }
    }
    if (n) {
      V pc = toWorld(x + .5f, y + .5f, z + .5f);
      float sm = 0;
      for (int i = 0; i < 256; i++) sm += ac[i];
      if (sm < .02f)
        for (size_t i = 0; i + 1 < Ls.size(); i++) {
          V l = Ls[i].p - pc;
          ac[i] += 1e-3f * Ls[i].k / (dot(l, l) + 1);
        }
      float tp[3], ts = 0;
      for (int j = 0; j < 3; j++) {
        int m = 0;
        for (int i = 1; i < 256; i++)
          if (ac[i] > ac[m]) m = i;
        c.id[j] = m;
        tp[j] = ac[m];
        ts += ac[m];
        ac[m] = -1;
      }
      for (int j = 0; j < 3; j++) {
        int f = roundf(max(tp[j], 0.f) / max(ts, 1e-12f) * 24);
        c.fq[j] = f * 10;
      }
      V p = toWorld(x + .5f, y + .5f, z + .5f);
      if (inside(p)) p = p + V(0, .6f, 0);
      const int K = SKY_RAYS;
      float o = r();
      for (int i = 0; i < K; i++) {
        float u = (i + .5f) / K;
        float cy = .05f + .95f * u, ph = (i + o) * 2.39996f, sn = sqrtf(1 - cy * cy);
        V d(sn * cosf(ph), cy, sn * sinf(ph));
        H h;
        if (tr(p, d, SKY_DIST, h, true)) continue;
        V sd = norm(V(-.28f, .88f, -.36f));
        float L = 8;
        float k = L * 6.283f * .95f / K * n;
        c.f += k;
        c.fd = c.fd + d * V(k);
      }
      c.ok = true;
      V k(1.f / n);
      c.l = c.l * k;
      c.ld = c.ld * k;
      c.f /= n;
      c.fd = c.fd * k;
      c.g /= n;
    }
  });
  // two gathers of bounced light
  for (int b = 0; b < 2; b++) {
    vector<C> P0 = G;
    run([&](int x, int y, int z, C& c, R& r) {
      if (!c.ok) return;
      V p = toWorld(x + .5f, y + .5f, z + .5f);
      if (inside(p)) return;
      V a(0);
      float f = 0, g = 0;
      const int K = BOUNCE_RAYS;
      for (int i = 0; i < K; i++) {
        float u = 1 - 2 * (i + .5f) / K, ph = i * 2.39996f + x * 1.3f + z * .7f, s = sqrtf(1 - u * u);
        V d(s * cosf(ph), u, s * sinf(ph));
        H h;
        if (!tr(p, d, 200, h, false)) continue;
        V q = p + d * V(h.t) + h.n * V(1.f);
        q = toGrid(q);
        if (q.x < 0 || q.y < 0 || q.z < 0) continue;
        int X = q.x, Y = q.y, Z = q.z;
        if (X < 0 || Y < 0 || Z < 0 || X >= NX || Y >= NY || Z >= NZ) continue;
        C& o = P0[(Y * NZ + Z) * NX + X];
        if (!o.ok) continue;
        float A = albedo(S[h.i].m);
        a = a + (b ? o.amb : o.l * V(.6f)) * V(A);
        if (!b) {
          f += o.f * .6f * A;
          g += o.g * .6f * A;
        }
      }
      V m = a * V(2.f / K);
      if (b)
        c.l = c.l + m + c.amb;
      else {
        c.amb = m;
        c.f += f * 2 / K;
        c.g += g * 2 / K;
      }
    });
  }
  for (int it = 0; it < 3; it++) {
    vector<C> P0 = G;
    run([&](int x, int y, int z, C& c, R&) {
      if (c.ok) return;
      int n = 0;
      C o{};
      for (int a = -1; a < 2; a++)
        for (int b = -1; b < 2; b++)
          for (int d = -1; d < 2; d++) {
            int X = x + a, Y = y + b, Z = z + d;
            if (X < 0 || Y < 0 || Z < 0 || X >= NX || Y >= NY || Z >= NZ) continue;
            C& q = P0[(Y * NZ + Z) * NX + X];
            if (!q.ok) continue;
            n++;
            memcpy(o.id, q.id, 6);
            o.l = o.l + q.l;
            o.ld = o.ld + q.ld;
            o.f += q.f;
            o.fd = o.fd + q.fd;
            o.g += q.g;
          }
      if (n) {
        V k(1.f / n);
        o.l = o.l * k;
        o.ld = o.ld * k;
        o.f /= n;
        o.fd = o.fd * k;
        o.g /= n;
        o.ok = true;
        c = o;
      }
    });
  }
  const int TC = 13, TR = (NY + 12) / 13, W = NX * TC, Ht = NZ * TR;
  vector<uint8_t> im(W * Ht * 6 * 3, 0);
  auto en = [](float v) { return (uint8_t)(cl(log2f(1 + v * 64) / 13) * 255 + .5f); };
  auto ed = [](float v) { return (uint8_t)(cl(v * .5f + .5f) * 255 + .5f); };
  for (int y = 0; y < NY; y++)
    for (int z = 0; z < NZ; z++)
      for (int x = 0; x < NX; x++) {
        C& c = G[(y * NZ + z) * NX + x];
        int px = (y % TC) * NX + x, py = (y / TC) * NZ + z;
        auto at = [&](int k) { return &im[((py + k * Ht) * W + px) * 3]; };
        float L = max(lum(c.l), 1e-6f), F = max(c.f, 1e-6f);
        uint8_t* p = at(0);
        p[0] = en(c.l.x);
        p[1] = en(c.l.y);
        p[2] = en(c.l.z);
        p = at(1);
        p[0] = ed(c.ld.x / L);
        p[1] = ed(c.ld.y / L);
        p[2] = ed(c.ld.z / L);
        p = at(2);
        p[0] = ed(c.fd.x / F);
        p[1] = ed(c.fd.y / F);
        p[2] = ed(c.fd.z / F);
        p = at(3);
        p[0] = en(c.f);
        p[1] = en(c.g);
        p[2] = 0;
        p = at(4);
        memcpy(p, c.id, 3);
        p = at(5);
        memcpy(p, c.fq, 3);
      }
  FILE* g = fopen(argv[1], "wb");
  if (!g) {
    perror(argv[1]);
    return 1;
  }
  fwrite(im.data(), 1, im.size(), g);
  fclose(g);
  printf("%d %d\n", W, Ht * 6);
  printf("%zu lamps\n", Ls.size());
}
