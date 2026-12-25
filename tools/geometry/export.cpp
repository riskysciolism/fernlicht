// Writes the geometry of one scene as scene.json: "p" primitives, "s" turned solids, "g" height map (if the scene has open ground).
#include SCENE_FILE
#ifndef PRIM_STEP
#define PRIM_STEP 100
#endif
int main(int argc, char** argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: export <scene.json>\n");
    return 1;
  }
  scene();
  FILE* j = fopen(argv[1], "w");
  if (!j) {
    perror(argv[1]);
    return 1;
  }
  fprintf(j, "{\"p\":[");
  bool f1 = true;
  for (auto& p : S) {
    int m = p.m;
    if (m == GLOW && p.e.y < p.e.x * .2f) m = 7;
    auto n = [](float v) { return roundf(v * PRIM_STEP) / PRIM_STEP; };
    auto n3 = [](float v) { return roundf(v * 1000) / 1000; };
    bool e = p.e.x + p.e.z > 0;
    V c = e ? p.e : p.c;
    fprintf(j, "%s[%d,%d,%g,%g,%g,%g,%g,%g,%g,%g,%g,%g,%g,%g%s]", f1 ? "" : ",\n", p.t, m, n(p.a.x), n(p.a.y),
            n(p.a.z), n(p.b.x), n(p.b.y), n(p.b.z), n3(p.r), n3(c.x), n3(c.y), n3(c.z), n3(p.yw), n3(p.tl),
            ("," + to_string(p.li) + (p.gh ? ",1" : "")).c_str());
    f1 = false;
  }
  fprintf(j, "],\n\"s\":[");
  f1 = true;
  auto v = [&](V a) {
    fprintf(j, "[%g,%g,%g],", roundf(a.x * 1e4) / 1e4, roundf(a.y * 1e4) / 1e4, roundf(a.z * 1e4) / 1e4);
  };
  for (auto& q : SOL) {
    fprintf(j, "%s[", f1 ? "" : ",\n");
    f1 = false;
    v(q.c);
    v(q.d);
    v(q.e);
    fprintf(j, "[");
    for (size_t k = 0; k < q.p.size(); k++)
      fprintf(j, "%s[%g,%g,%g]", k ? "," : "", q.p[k].r, q.p[k].h, q.p[k].f);
    fprintf(j, "],%d,%g,%g,%d,%d,%d,", q.cl, q.a0, q.a1, q.seg, q.pan, q.m);
    v(q.col);
    fprintf(j, "%g,%g]", q.var, q.rim);
  }
  fprintf(j, "]");
#ifdef HAS_GROUND
  // height map of the ground, 16 bit, base64
  {
    const float X0 = -300, Z0 = -130, ST = 1.5f;
    const int W = 354, H = 374;
    static const char* B = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    vector<uint8_t> d;
    for (int z = 0; z < H; z++)
      for (int x = 0; x < W; x++) {
        int v = roundf((ground(X0 + x * ST, Z0 + z * ST) + 16) / .0008f);
        v = max(0, min(65535, v));
        d.push_back(v & 255);
        d.push_back(v >> 8);
      }
    string o;
    for (size_t i = 0; i < d.size(); i += 3) {
      uint32_t v = d[i] << 16 | (i + 1 < d.size() ? d[i + 1] : 0) << 8 | (i + 2 < d.size() ? d[i + 2] : 0);
      o += B[v >> 18];
      o += B[v >> 12 & 63];
      o += i + 1 < d.size() ? B[v >> 6 & 63] : '=';
      o += i + 2 < d.size() ? B[v & 63] : '=';
    }
    fprintf(j, ",\n\"g\":{\"x\":%g,\"z\":%g,\"s\":%g,\"w\":%d,\"h\":%d,\"q\":0.0008,\"o\":-16,\"d\":\"%s\"}",
            X0, Z0, ST, W, H, o.c_str());
  }
#endif
#ifdef HAS_ROOM
  // panes of the windows, pictures (screens, papers, dials), the two moving parts of the telescope
  {
    auto q3 = [&](V a) { fprintf(j, "%.4g,%.4g,%.4g", a.x, a.y, a.z); };
    fprintf(j, ",\n\"w\":[");
    for (size_t k = 0; k < PANES.size(); k++) {
      fprintf(j, "%s{\"n\":[", k ? "," : "");
      q3(PANES[k].n);
      fprintf(j, "],\"q\":[");
      for (size_t i = 0; i < PANES[k].q.size(); i++) {
        if (i) fprintf(j, ",");
        q3(PANES[k].q[i]);
      }
      fprintf(j, "]}");
    }
    fprintf(j, "],\n\"d\":[");
    for (size_t k = 0; k < DISP.size(); k++) {
      auto& d = DISP[k];
      fprintf(j, "%s[%d,%d,", k ? "," : "", d.kind, d.cell);
      q3(d.c);
      fprintf(j, ",");
      q3(d.u);
      fprintf(j, ",");
      q3(d.v);
      fprintf(j, "]");
    }
    fprintf(j, "],\n\"dish\":[%d,%d]", DISH_AZ, DISH_EL);
  }
#endif
#ifdef HAS_MESHES
  // faceted parts, 35 bytes a triangle: material, colour, tag, then three times position (mm), normal, edge distance (4 mm)
  {
    static const char* B = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    fprintf(j, ",\n\"m\":{\"parts\":[");
    size_t total = 0;
    for (size_t k = 0; k < PARTS.size(); k++) {
      vector<uint8_t> d;
      auto u8 = [&](float v) { d.push_back((uint8_t)max(0.f, min(255.f, roundf(v)))); };
      auto s16 = [&](float v) {
        int q = max(-32767.f, min(32767.f, roundf(v)));
        d.push_back(q & 255);
        d.push_back(q >> 8 & 255);
      };
      for (auto& t : PARTS[k]) {
        u8(t.m);
        for (float c : {t.col.x, t.col.y, t.col.z}) u8(sqrtf(max(0.f, c)) * 255);
        u8(t.tag);
        for (const MV* v : {&t.a, &t.b, &t.c}) {
          for (float c : {v->p.x, v->p.y, v->p.z}) s16(c * 1000);
          for (float c : {v->n.x, v->n.y, v->n.z}) d.push_back((uint8_t)(int8_t)roundf(c * 127));
          u8(v->d * 250);
        }
      }
      total += PARTS[k].size();
      while (d.size() % 3) d.push_back(0);
      string o;
      for (size_t i = 0; i < d.size(); i += 3) {
        uint32_t v = d[i] << 16 | d[i + 1] << 8 | d[i + 2];
        for (int q = 18; q >= 0; q -= 6) o += B[v >> q & 63];
      }
      fprintf(j, "%s{\"n\":%zu,\"d\":\"%s\"}", k ? "," : "", PARTS[k].size(), o.c_str());
    }
    fprintf(j, "],\"at\":[");
    for (size_t k = 0; k < INST.size(); k++) {
      auto& q = INST[k];
      fprintf(j, "%s[%d", k ? "," : "", q.part);
      for (V v : {q.x, q.y, q.z, q.o}) fprintf(j, ",%.5g,%.5g,%.5g", v.x, v.y, v.z);
      fprintf(j, "]");
    }
    fprintf(j, "],\"pitch\":%.5g,\"belt\":[", PITCH);
    for (size_t k = 0; k < BELT.size(); k++)
      fprintf(j, "%s[%.4g,%.4g,%.4g,%.4g]", k ? "," : "", BELT[k][0], BELT[k][1], BELT[k][2], BELT[k][3]);
    fprintf(j, "],\"wheels\":[");
    for (size_t k = 0; k < WHEEL.size(); k++)
      fprintf(j, "%s[%.4g,%.4g,%.4g]", k ? "," : "", WHEEL[k][0], WHEEL[k][1], WHEEL[k][2]);
    fprintf(j, "],\"car\":[%d,%d]", CAR_BODY, CAR_UNIT);
#ifdef HAS_PEOPLE
    fprintf(j, ",\"crew\":[");
    for (size_t k = 0; k < CREW.size(); k++) fprintf(j, "%s%d", k ? "," : "", CREW[k]);
    fprintf(j, "],\"hatch\":[%d,%d],\"doors\":[%d,%d,%d],\"yard\":%d", HATCH, HATCH + 1, LEAF, GATE, LOBBY, YARD);
#endif
    fprintf(j, "}");
    printf("belt %zu shoes, %zu wheels\n", BELT.size(), WHEEL.size());
    printf("%zu triangles in %zu parts, placed %zu times\n", total, PARTS.size(), INST.size());
  }
#endif
  fprintf(j, "}");
  fclose(j);
  printf("%zu prims %zu lamps %zu solids\n", S.size(), Ls.size(), SOL.size());
}
