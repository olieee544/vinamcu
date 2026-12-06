// Phase 7A harness: drives the REAL RTL of lbist_engine (Yosys write_cxxrtl) around a C++ scan-chain model + synthetic design,
// and compares every session with the independent python model (scripts/70_lbist_model.py).  usage: lbist_sim <vectors.txt>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <string>
#include ENG

static cxxrtl_design::p_lbist__engine top;
struct Gate { int t, a, b, c, d; };
static std::vector<Gate> tab; static std::vector<uint8_t> cells;
static int NCH, CHLEN, W, NPW, NCELL;
static int n_chk = 0, n_fail = 0;
#define CHECK(cond, ...) do { n_chk++; if (!(cond)) { n_fail++; if (n_fail <= 12) { printf("  [FAIL] "); printf(__VA_ARGS__); printf("  (line %d)\n", __LINE__); } } } while (0)

static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint64_t rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }

static void capture(int fc, int fv) {
  std::vector<uint8_t> o(NCELL);
  for (int i = 0; i < NCELL; i++) {
    const Gate &g = tab[i]; uint8_t v;
    switch (g.t) {
      case 0: v = cells[g.a] ^ cells[g.b]; break;
      case 1: v = cells[g.a] & cells[g.b]; break;
      case 2: v = (cells[g.a] & cells[g.b]) ^ cells[g.c]; break;
      default: v = cells[g.a] | cells[g.b] | (cells[g.c] & cells[g.d]); break;
    }
    o[i] = v;
  }
  if (fc >= 0) o[fc] = fv;
  cells = o;
}
static void shift(uint64_t in) {
  for (int ch = 0; ch < NCH; ch++) {
    int b = ch * CHLEN;
    for (int p = CHLEN - 1; p > 0; p--) cells[b + p] = cells[b + p - 1];
    cells[b] = (in >> ch) & 1;
  }
}
struct Res { bool done = false, pass = false, err = false; uint64_t sig = 0; long cyc = 0; uint64_t patdone = 0; long n_shift = 0, n_cap = 0; bool both = false, busy_after = false; };

static Res session(uint64_t seed, uint64_t npat, uint64_t golden, int fc, int fv, bool busy_pulse) {
  Res r; const long maxc = 4000000;
  top.p_cfg__seed.set<uint64_t>(seed); top.p_cfg__npat.set<uint64_t>(npat); top.p_cfg__golden.set<uint64_t>(golden);
  top.p_start.set<bool>(true);
  for (long c = 0; c < maxc; c++) {
    top.p_clk.set<bool>(false);
    uint64_t co = 0; for (int ch = 0; ch < NCH; ch++) if (cells[ch * CHLEN + CHLEN - 1]) co |= 1ull << ch;
    top.p_chain__out.set<uint64_t>(co); top.step();
    bool se = top.p_scan__en.get<bool>(), cp = top.p_cap__pulse.get<bool>(); uint64_t ci = top.p_chain__in.get<uint64_t>();
    if (se && cp) r.both = true;
    top.p_clk.set<bool>(true); top.step();
    if (se) { shift(ci); r.n_shift++; } else if (cp) { capture(fc, fv); r.n_cap++; }
    top.p_start.set<bool>(false);
    if (busy_pulse && c == 10) { top.p_start.set<bool>(true); top.p_cfg__seed.set<uint64_t>(seed ^ 0x5555ull); }   // start while busy must be ignored
    if (busy_pulse && c == 11) { top.p_cfg__seed.set<uint64_t>(seed); }
    if (top.p_done.get<bool>()) {
      r.done = true; r.pass = top.p_pass.get<bool>(); r.err = top.p_err.get<bool>(); r.sig = top.p_signature.get<uint64_t>();
      r.patdone = top.p_pat__done.get<uint64_t>(); r.cyc = c + 1; top.p_clk.set<bool>(false); top.step(); r.busy_after = top.p_busy.get<bool>(); return r;
    }
  }
  return r;
}

int main(int argc, char **argv) {
  setvbuf(stdout, NULL, _IONBF, 0);
  if (argc < 2) { printf("usage: %s vectors.txt\n", argv[0]); return 2; }
  FILE *fp = fopen(argv[1], "r"); if (!fp) { printf("cannot open %s\n", argv[1]); return 2; }
  char tag[8];
  if (fscanf(fp, "%7s %d %d %d %d %d", tag, &NCH, &CHLEN, &W, &NPW, &NCELL) != 6) { printf("bad header\n"); return 2; }
  tab.resize(NCELL); cells.assign(NCELL, 0);
  for (int i = 0; i < NCELL; i++) { int idx; fscanf(fp, "%7s %d %d %d %d %d %d", tag, &idx, &tab[i].t, &tab[i].a, &tab[i].b, &tab[i].c, &tab[i].d); }
  top.p_rst__n.set<bool>(false); top.p_clk.set<bool>(false); top.p_start.set<bool>(false); top.step();
  for (int i = 0; i < 3; i++) { top.p_clk.set<bool>(true); top.step(); top.p_clk.set<bool>(false); top.step(); }
  top.p_rst__n.set<bool>(true); top.step();

  int nv = 0, ne = 0, n_alias = 0, n_det = 0, n_diff = 0;
  unsigned long long seed, gold, sig, ff; int npat, fc, fv, pass, diff; long cyc;
  while (fscanf(fp, "%7s", tag) == 1) {
    if (tag[0] == 'V') {
      fscanf(fp, "%llx %d %d %d %llx %llx %llx %d %d %ld", &seed, &npat, &fc, &fv, &gold, &sig, &ff, &pass, &diff, &cyc);
      for (int rep = 0; rep < 2; rep++) {                         // second session back-to-back without reset, from the garbage the first left in the chains
        if (rep == 0) for (int i = 0; i < NCELL; i++) cells[i] = rnd() & 1;
        Res r = session(seed, npat, gold, fc, fv, (nv % 7 == 3) && rep == 0);
        bool ok = r.done && !r.err && r.sig == sig && r.pass == (bool)pass && r.cyc == cyc && r.patdone == (uint64_t)npat
                  && r.n_cap == npat && r.n_shift == (long)(npat + 1) * CHLEN && !r.both && !r.busy_after;
        CHECK(ok, "vec %d rep %d: seed=%llx npat=%d fault=(%d,%d) rtl{done=%d err=%d sig=%llx pass=%d cyc=%ld pat=%llu cap=%ld shift=%ld both=%d busy=%d} exp{sig=%llx pass=%d cyc=%ld}",
              nv, rep, seed, npat, fc, fv, r.done, r.err, (unsigned long long)r.sig, r.pass, r.cyc, (unsigned long long)r.patdone, r.n_cap, r.n_shift, r.both, r.busy_after, sig, pass, cyc);
        if (rep == 0 && fc >= 0) {
          n_diff += diff; n_det += (r.sig != ff);
          bool detected_rtl = (r.sig != ff);
          if ((bool)diff != detected_rtl) { n_alias++; CHECK(false, "vec %d: response difference=%d but RTL signature differs=%d (aliasing or MISR bug)", nv, diff, detected_rtl); }
        }
      }
      nv++;
    } else if (tag[0] == 'E') {
      fscanf(fp, "%llx %d", &seed, &npat);
      Res r = session(seed, npat, 0, -1, 0, false);
      CHECK(r.done && r.err && !r.pass && r.cyc == 1 && !r.busy_after, "bad config (seed=%llx npat=%d): done=%d err=%d pass=%d cyc=%ld", seed, npat, r.done, r.err, r.pass, r.cyc);
      ne++;
    }
  }
  fclose(fp);
  printf("sessions: %d vectors x2 + %d bad-config; faults with response difference %d, RTL signature differs %d, mismatches %d\n", nv, ne, n_diff, n_det, n_alias);
  printf("checks: %d, failures: %d\n", n_chk, n_fail);
  printf("=== LBIST ENGINE RTL vs MODEL (nch=%d chlen=%d W=%d): %s ===\n", NCH, CHLEN, W, n_fail ? "FAILED" : "PASSED");
  return n_fail ? 1 : 0;
}
