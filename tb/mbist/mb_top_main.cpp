// Phase 6B top-level integration test: the REAL vinamcu_top (PicoRV32 + AHB + APB + TAP + MBIST).
//  S1  mission mode: firmware reads the MBIST ID and starts March C- + BIRA on bank 0 through APB slot 9 -> TEST_STATUS=0x600D
//  S2  test mode: CPU idles, JTAG MBIST_CTL/MBIST_STAT run March C- + BIRA on bank 1, status read back through the TAP
//  S3  unused APB slots still answer with SLVERR path (slot 10 not decoded as MBIST) -- checked indirectly: no trap in S1
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include "mb_top.cpp"

static cxxrtl_design::p_mb__top top;
static long cyc = 0; static int n_chk = 0, n_fail = 0;
#define CHECK(cond, ...) do { n_chk++; if (!(cond)) { n_fail++; printf("  [FAIL] "); printf(__VA_ARGS__); printf("  (%s:%d)\n", __FILE__, __LINE__); } } while (0)

static bool rtc = false;
static void clk() {
  if (cyc % 32 == 0) { rtc = !rtc; top.p_rtc__clk.set<bool>(rtc); }
  top.p_sys__clk.set<bool>(false); top.step(); top.p_sys__clk.set<bool>(true); top.step(); cyc++;
}
static void clks(int n) { while (n-- > 0) clk(); }
static int jt_bit(int tms, int tdi) {
  int out = top.p_tdo.get<bool>();
  top.p_tms.set<bool>(tms); top.p_tdi.set<bool>(tdi); top.p_tck.set<bool>(false); top.step(); clks(2);
  top.p_tck.set<bool>(true); top.step(); clks(2); top.p_tck.set<bool>(false); top.step();
  return out;
}
static void jt_reset() { for (int i = 0; i < 6; i++) jt_bit(1, 0); jt_bit(0, 0); }
static void jt_ir(unsigned code) { jt_bit(1, 0); jt_bit(1, 0); jt_bit(0, 0); jt_bit(0, 0); for (int i = 0; i < 4; i++) jt_bit(i == 3, (code >> i) & 1); jt_bit(1, 0); jt_bit(0, 0); }
static std::vector<int> jt_dr(int n, const std::vector<int> &in) {
  std::vector<int> out(n); jt_bit(1, 0); jt_bit(0, 0); jt_bit(0, 0);
  for (int i = 0; i < n; i++) out[i] = jt_bit(i == n - 1, i < (int)in.size() ? in[i] : 0);
  jt_bit(1, 0); jt_bit(0, 0); for (int i = 0; i < 4; i++) jt_bit(0, 0); return out;
}
static uint64_t b2u(const std::vector<int> &v, int lo, int n) { uint64_t x = 0; for (int i = 0; i < n; i++) x |= (uint64_t)v[lo + i] << i; return x; }
static std::vector<int> u32b(uint32_t x) { std::vector<int> v(32); for (int i = 0; i < 32; i++) v[i] = (x >> i) & 1; return v; }

static void power_up(bool mbist_fw, bool test_mode) {
  top.p_por__n.set<bool>(false); top.p_test__mode.set<bool>(test_mode); top.p_trst__n.set<bool>(false);
  top.p_gpio__in.set<uint32_t>(mbist_fw ? 1u : 0u); top.p_tck.set<bool>(false); top.p_tms.set<bool>(true); top.p_tdi.set<bool>(false);
  clks(10); top.p_por__n.set<bool>(true); top.p_trst__n.set<bool>(true); clks(10);
}

int main() {
  setvbuf(stdout, NULL, _IONBF, 0);
  // ---------------- S1: firmware-driven APB ----------------
  printf("S1 mission mode: firmware starts MBIST through APB\n");
  power_up(true, false);
  bool seen_id = false; long t_id = -1, t_done = -1;
  for (long i = 0; i < 200000; i++) {
    clk(); uint32_t ts = top.p_test__status.get<uint32_t>();
    if (ts == 0x4D420002u && !seen_id) { seen_id = true; t_id = cyc; }
    if (ts == 0x600Du || ts == 0xBAD0u) { t_done = cyc; break; }
    if (top.p_cpu__trap.get<bool>()) break;
  }
  uint32_t ts = top.p_test__status.get<uint32_t>();
  CHECK(seen_id, "firmware read the MBIST ID register through APB slot 9 (0x4D420002)");
  CHECK(ts == 0x600Du, "firmware-driven March C- + BIRA on bank 0 finished with PASS (TEST_STATUS=%08x)", ts);
  CHECK(!top.p_cpu__trap.get<bool>(), "CPU did not trap");
  if (t_done > 0) printf("  ID seen @%ld, MBIST done @%ld (session ~%ld clocks)\n", t_id, t_done, t_done - t_id);
  CHECK(t_done - t_id > 20000, "session took a plausible number of clocks for March C- (%ld)", t_done - t_id);

  // ---------------- S2: JTAG path in test mode ----------------
  printf("S2 test mode: JTAG MBIST_CTL / MBIST_STAT\n");
  power_up(false, true); clks(50);
  CHECK(top.p_core__pwr__en.get<bool>() && !top.p_core__iso__en.get<bool>(), "test_mode forces core power ON / isolation OFF");
  jt_reset();
  jt_ir(1); { auto v = jt_dr(32, {}); CHECK(b2u(v, 0, 32) == 0x1564E001u, "IDCODE through the real top (%08llx)", (unsigned long long)b2u(v, 0, 32)); }
  jt_ir(2);
  uint32_t ctl = (0xA5u << 24) | (1u << 12) | (1u << 11) | (1u << 7) | (1u << 5) | (1u << 1) | 1u;   // bank1, BIRA, March C-, REP_CLR, GO
  jt_dr(32, u32b(ctl));
  bool started = false; for (int i = 0; i < 200; i++) { clk(); }
  jt_ir(3); auto st0 = jt_dr(72, {}); started = (b2u(st0, 0, 1) == 1);
  CHECK(started, "STAT.BUSY=1 right after the TAP start (status=%08x)", (uint32_t)b2u(st0, 0, 32));
  clks(60000);
  jt_ir(3); auto st = jt_dr(72, {}); uint32_t s = (uint32_t)b2u(st, 0, 32);
  CHECK((s & 0x2) && (s & 0x4) && !(s & 0x1) && !(s & 0x10) && ((s >> 12) & 1) && ((s >> 8) & 0xF) == 1,
        "TAP STAT after the run: DONE, PASS, not busy, nothing repaired, bank 1, 1 run (status=%08x)", s);
  CHECK((s >> 16) == 0, "no mismatches (FAIL_CNT=%u)", s >> 16);

  printf("checks: %d, failures: %d, clocks: %ld\n", n_chk, n_fail, cyc);
  printf("=== MBIST 6B TOP-LEVEL INTEGRATION: %s ===\n", n_fail ? "FAILED" : "PASSED");
  return n_fail ? 1 : 0;
}
