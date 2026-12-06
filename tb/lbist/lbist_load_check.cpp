// Phase 7B: what does the REAL lbist_engine RTL leave in the scan chains right before the first capture?
// Chains have UNEQUAL lengths (like the real 4109 sys cells split over 32 chains).  The engine shifts CHLEN = longest chain cycles.
// Prints one line per chain: "<chain> <len> <bits, position 0 = nearest scan-in>" for patterns 0 and 1 (before capture 1 and 2).
#include <cstdio>
#include <cstdint>
#include <vector>
#include ENG
static cxxrtl_design::p_lbist__engine top;
int main(int argc, char **argv) {
  int NCH = 32, LMAX = atoi(argv[1]); int nbase = atoi(argv[2]); int nextra = atoi(argv[3]); uint64_t seed = strtoull(argv[4], 0, 16);
  std::vector<int> len(NCH); for (int i = 0; i < NCH; i++) len[i] = nbase + (i < nextra ? 1 : 0);
  std::vector<std::vector<uint8_t>> ch(NCH); for (int i = 0; i < NCH; i++) ch[i].assign(len[i], 0);
  top.p_rst__n.set<bool>(false); top.p_clk.set<bool>(false); top.p_start.set<bool>(false); top.step();
  for (int i = 0; i < 3; i++) { top.p_clk.set<bool>(true); top.step(); top.p_clk.set<bool>(false); top.step(); }
  top.p_rst__n.set<bool>(true); top.step();
  top.p_cfg__seed.set<uint64_t>(seed); top.p_cfg__npat.set<uint64_t>(3); top.p_cfg__golden.set<uint64_t>(0); top.p_start.set<bool>(true);
  int ncap = 0;
  for (long c = 0; c < 100000 && ncap < 2; c++) {
    top.p_clk.set<bool>(false); top.p_chain__out.set<uint64_t>(0); top.step();
    bool se = top.p_scan__en.get<bool>(), cp = top.p_cap__pulse.get<bool>(); uint64_t ci = top.p_chain__in.get<uint64_t>();
    if (cp) {                                   // state of every chain BEFORE this capture edge
      for (int i = 0; i < NCH; i++) { printf("P%d %d %d ", ncap, i, len[i]); for (int p = 0; p < len[i]; p++) printf("%d", ch[i][p]); printf("\n"); }
      ncap++;
    }
    top.p_clk.set<bool>(true); top.step(); top.p_start.set<bool>(false);
    if (se) for (int i = 0; i < NCH; i++) { for (int p = len[i] - 1; p > 0; p--) ch[i][p] = ch[i][p - 1]; ch[i][0] = (ci >> i) & 1; }
  }
  return 0;
}
