// Phase 6A harness: drives the REAL RTL (mbist_ctrl via Yosys write_cxxrtl) against a C++ SRAM macro model with
// fault injection, and compares each run with golden results from the independent python fault model.
//   usage: mbist_sim <vectors.txt>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <string>
#include "mbist_ctrl.cpp"

static const int W = 1024, B = 32;
struct Fault { int t=0, a1=0, b1=0, a2=0, b2=0, v=0; };
struct Sram {                       // mirrors macro sram_sp_1024x32 + injected fault (same semantics as python FMem)
  std::vector<uint32_t> m; Fault f; uint32_t q = 0;
  void init(uint32_t fill, Fault ff) { m.assign(W, fill); f = ff; if (f.t == 1) saf(); }
  void saf() { uint32_t bit = 1u << f.b1; if (f.v) m[f.a1] |= bit; else m[f.a1] &= ~bit; }
  std::vector<int> tg(int a) {
    if (f.t == 5 && f.a1 == a) return {};
    if (f.t == 6 && f.a1 == a) return {f.a2};
    if (f.t == 7 && f.a1 == a) return {a, f.a2};
    return {a};
  }
  void write(int a, uint32_t val) {
    for (int t : tg(a)) {
      uint32_t old = m[t], nw = val;
      if (f.t == 2 && f.a1 == t) { uint32_t bit = 1u << f.b1;
        if (f.v == 0 && !(old & bit) && (nw & bit)) nw &= ~bit;      // cannot rise
        if (f.v == 1 && (old & bit) && !(nw & bit)) nw |= bit; }     // cannot fall
      m[t] = nw;
      if (f.t == 1) saf();
      if ((f.t == 3 || f.t == 4) && f.a1 == t) {
        uint32_t ab = 1u << f.b1; bool rose = !(old & ab) && (nw & ab), fell = (old & ab) && !(nw & ab);
        int tr = (f.t == 3) ? f.v : (f.v >> 1);
        if ((tr == 0 && rose) || (tr == 1 && fell)) {
          uint32_t vb = 1u << f.b2;
          if (f.t == 3) m[f.a2] ^= vb; else { if (f.v & 1) m[f.a2] |= vb; else m[f.a2] &= ~vb; }
        }
      }
    }
  }
  uint32_t read(int a) { uint32_t r = 0; for (int t : tg(a)) r |= m[t]; return r; }
  void clock_edge(bool cen, unsigned wen, int a, uint32_t d) {           // macro behaviour at posedge
    if (cen) return;
    if (wen == 0xF) q = read(a);
    else if (wen == 0x0) write(a, d);
    else { printf("HARNESS ERROR: MBIST drove partial WEN=%x\n", wen); exit(3); }
  }
};

struct Res { bool done=false, pass=false, err=false; unsigned cnt=0, ffa=0; long cyc=0; unsigned strobes=0; };
static cxxrtl_design::p_mbist__ctrl top;
static Sram ram;

static Res run_one(unsigned algo, uint32_t bg, int apar, int stop, long maxc) {
  Res r; top.p_start.set<bool>(true); top.p_cfg__algo.set<uint32_t>(algo); top.p_cfg__bg.set<uint32_t>(bg);
  top.p_cfg__apar.set<bool>(apar); top.p_cfg__stop.set<bool>(stop);
  for (long c = 0; c < maxc; c++) {
    top.p_clk.set<bool>(false); top.step();
    bool cen = top.p_mem__cen.get<bool>(); unsigned wen = top.p_mem__wen.get<uint32_t>();
    int a = top.p_mem__a.get<uint32_t>(); uint32_t d = top.p_mem__d.get<uint32_t>();
    top.p_clk.set<bool>(true); top.step();
    ram.clock_edge(cen, wen, a, d); top.p_mem__q.set<uint32_t>(ram.q); top.step();
    top.p_start.set<bool>(false);
    if (top.p_fail__vld.get<bool>()) r.strobes++;
    if (top.p_done.get<bool>()) {
      // let any last strobe settle: done is set together with the last compare; strobe is registered same edge
      r.done = true; r.pass = top.p_pass.get<bool>(); r.err = top.p_cfg__err.get<bool>();
      r.cnt = top.p_fail__cnt.get<uint32_t>(); r.ffa = top.p_ff__addr.get<uint32_t>(); r.cyc = c + 1; return r;
    }
  }
  return r;
}

int main(int argc, char **argv) {
  setvbuf(stdout, NULL, _IONBF, 0);
  if (argc < 2) { printf("usage: %s vectors.txt\n", argv[0]); return 2; }
  top.p_rst__n.set<bool>(false); top.p_clk.set<bool>(false); top.p_start.set<bool>(false); top.step();
  for (int i = 0; i < 3; i++) { top.p_clk.set<bool>(true); top.step(); top.p_clk.set<bool>(false); top.step(); }
  top.p_rst__n.set<bool>(true); top.step();

  FILE *fp = fopen(argv[1], "r"); if (!fp) { printf("cannot open %s\n", argv[1]); return 2; }
  unsigned algo; unsigned long long bg; int apar, stop, init, exp_det, nm; long first; Fault f;
  int n = 0, bad = 0, detected = 0, strobe_bad = 0; long lat_ok = 0, lat_bad = 0;
  static const int nel[5] = {3, 6, 5, 5, 4}, cx[5] = {5, 10, 15, 17, 4};
  while (fscanf(fp, "%u %llu %d %d %d %d %d %d %d %d %d %d %ld %d", &algo, &bg, &apar, &stop, &init, &f.t, &f.a1, &f.b1,
                &f.a2, &f.b2, &f.v, &exp_det, &first, &nm) == 14) {
    ram.init(init ? 0xFFFFFFFFu : 0u, f);
    Res r = run_one(algo, (uint32_t)bg, apar, stop, 200000);
    bool det = !r.pass, ok = r.done;
    if (det != (bool)exp_det) ok = false;
    unsigned exp_cnt = nm > 65535 ? 65535 : nm; if (stop && nm > 0) exp_cnt = 1;
    if (ok && r.cnt != exp_cnt) ok = false;
    if (ok && exp_det && (long)r.ffa != first) ok = false;
    if (ok && r.strobes != r.cnt) { ok = false; strobe_bad++; }
    if (!stop && !exp_det) {                                       // run-to-end latency check (fault-free)
      long exp_lat = 2L * cx[algo] * W + nel[algo] + 2;            // IDLE->ELEM + (nel+1) ELEM states + 2 cyc per op
      if (r.cyc == exp_lat) lat_ok++; else lat_bad++;
    }
    n++; detected += det; if (!ok) { bad++; if (bad <= 10)
      printf("MISMATCH vec#%d algo=%u bg=%llx apar=%d stop=%d init=%d fault(t=%d a1=%d b1=%d a2=%d b2=%d v=%d): rtl{done=%d pass=%d cnt=%u ffa=%u strobes=%u} exp{det=%d cnt=%u first=%ld}\n",
             n, algo, bg, apar, stop, init, f.t, f.a1, f.b1, f.a2, f.b2, f.v, r.done, r.pass, r.cnt, r.ffa, r.strobes, exp_det, exp_cnt, first); }
  }
  fclose(fp);
  printf("vectors: %d, RTL detected: %d, mismatches vs python model: %d (strobe!=cnt: %d)\n", n, detected, bad, strobe_bad);
  printf("fault-free latency = 2*ops*1024 + elems + 2 : %ld ok, %ld bad\n", lat_ok, lat_bad);

  // --- directed: illegal algo, restart after done, stop-on-first-fail address ---
  ram.init(0, Fault());
  int dbad = 0;
  for (unsigned a = 5; a < 8; a++) { Res r = run_one(a, 0, 0, 0, 100); if (!(r.done && r.err && !r.pass)) { dbad++; printf("directed: algo %u must give cfg_err & !pass\n", a); } }
  ram.init(0, Fault()); Res r1 = run_one(1, 0, 0, 0, 100000); Res r2 = run_one(1, 0x55555555, 0, 0, 100000);
  if (!(r1.pass && r2.pass)) { dbad++; printf("directed: back-to-back restart failed\n"); }
  Fault sf; sf.t = 1; sf.a1 = 777; sf.b1 = 5; sf.v = 1; ram.init(0, sf); Res r3 = run_one(1, 0, 0, 1, 100000);
  if (!(r3.done && !r3.pass && r3.ffa == 777 && r3.cnt == 1)) { dbad++; printf("directed: stop-on-fail ffa=%u cnt=%u\n", r3.ffa, r3.cnt); }
  printf("directed checks: %s\n", dbad ? "FAILED" : "ok");
  bool pass = bad == 0 && lat_bad == 0 && dbad == 0 && n > 0;
  printf("=== MBIST ENGINE RTL vs MODEL: %s ===\n", pass ? "PASSED" : "FAILED");
  return pass ? 0 : 1;
}
