// Phase 8B power-aware chip test (Yosys CXXRTL, 2-state).  DUT = pa_top (vinamcu_top, optionally the generated power-aware model) running the program of
// scripts/84_mk_pwr_fw.py on the real PicoRV32.  The bench drives chip PINS only, like a tester.
//   A  first boot: the firmware writes the MBIST repair registers, saves them in BKP0/1, requests STANDBY            -> PD_CORE power OFF
//   B  core OFF, 400 clocks: every crossing output must sit at its UPF clamp (cpu_trap 0, gpio_out/oe 0, spi_cs_n 1, uart_tx 1, test_status 0 ...)
//      JTAG while the core is off: IDCODE works, MBIST_STAT shows CORE_NA (bit 70) = 1 with all other fields 0; an MBIST start request with the right key is issued
//   C  wake (WKUP pin pulse): the firmware sees RST_CAUSE.STBY_WAKE, finds the repair registers LOST (0), restores them from BKP, compares with the ORIGINAL values -> 0x600D
//      after the wake: MBIST_STAT shows CORE_NA = 0, BUSY = 0 and GO_REJ = 0 (the start request issued while the core was off must NOT show up as a spurious start)
//   usage: pa_sim [maxcycles]
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include "pa_top.cpp"

static cxxrtl_design::p_pa__top top;
static long cyc = 0; static int n_chk = 0, n_fail = 0;
#define CHECK(c, ...) do { n_chk++; if (!(c)) { n_fail++; if (n_fail <= 14) { printf("  [FAIL] "); printf(__VA_ARGS__); printf("  (line %d, cycle %ld)\n", __LINE__, cyc); } } } while (0)

static bool rtc = false;
static void clk() {
  if (cyc % 32 == 0) { rtc = !rtc; top.p_rtc__clk.set<bool>(rtc); }
  top.p_sys__clk.set<bool>(false); top.step(); top.p_sys__clk.set<bool>(true); top.step(); cyc++;
}
static void clks(int n) { while (n-- > 0) clk(); }
static bool pwr() { return top.p_core__pwr__en.get<bool>(); }
static bool iso() { return top.p_core__iso__en.get<bool>(); }

// ---- JTAG (same helpers as the 6B top bench)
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
struct Stat { uint64_t lo40, hi; bool na, busy, gorej; std::vector<int> raw; };
static Stat read_stat() {
  jt_ir(3); auto v = jt_dr(72, {}); Stat s; s.raw = v; s.busy = v[0]; s.gorej = v[6]; s.na = v[70];
  s.lo40 = b2u(v, 0, 40); s.hi = b2u(v, 40, 32); return s;
}
static bool all_zero_except_na(const Stat &s) { for (int i = 0; i < 72; i++) if (i != 70 && s.raw[i]) return false; return true; }

static int outputs_at_clamp(char *why) {
  uint32_t go = top.p_gpio__out.get<uint32_t>(), ge = top.p_gpio__oe.get<uint32_t>(), ts = top.p_test__status.get<uint32_t>();
  if (top.p_cpu__trap.get<bool>())    { sprintf(why, "cpu_trap=1"); return 0; }
  if (go) { sprintf(why, "gpio_out=%04x", go); return 0; }   if (ge) { sprintf(why, "gpio_oe=%04x", ge); return 0; }
  if (top.p_i2c__scl__oe.get<bool>() || top.p_i2c__sda__oe.get<bool>()) { sprintf(why, "i2c oe=1"); return 0; }
  if (top.p_spi__sclk.get<bool>() || top.p_spi__mosi.get<bool>()) { sprintf(why, "spi sclk/mosi=1"); return 0; }
  if (!top.p_spi__cs__n.get<bool>())  { sprintf(why, "spi_cs_n=0 (clamp is 1)"); return 0; }
  if (!top.p_uart__tx.get<bool>())    { sprintf(why, "uart_tx=0 (clamp is 1)"); return 0; }
  if (ts)                             { sprintf(why, "test_status=%08x", ts); return 0; }
  return 1;
}

int main(int argc, char **argv) {
  setvbuf(stdout, NULL, _IONBF, 0);
  long maxc = argc > 1 ? atol(argv[1]) : 120000;
  top.p_test__mode.set<bool>(false); top.p_wkup__pin.set<bool>(false); top.p_uart__rx.set<bool>(true); top.p_spi__miso.set<bool>(false);
  top.p_i2c__scl__i.set<bool>(true); top.p_i2c__sda__i.set<bool>(true); top.p_gpio__in.set<uint32_t>(0); top.p_tms.set<bool>(true); top.p_tdi.set<bool>(false);
  top.p_tck.set<bool>(false); top.p_por__n.set<bool>(false); top.p_trst__n.set<bool>(false); clks(10);
  top.p_por__n.set<bool>(true); top.p_trst__n.set<bool>(true); clks(2);

  // ---------------- A: first boot until the core powers off ----------------
  printf("A: first boot\n");
  bool marker = false, trap_seen = false; long t_off = -1;
  while (cyc < maxc) {
    clk(); if (top.p_test__status.get<uint32_t>() == 0x1111u) marker = true; if (top.p_cpu__trap.get<bool>()) trap_seen = true;
    if (!pwr()) { t_off = cyc; break; }
  }
  CHECK(t_off > 0, "the core never powered off (firmware did not reach the STANDBY request)"); if (t_off < 0) { printf("=== LBIST... PWR-AWARE CHIP TEST: FAILED (no power-off) ===\n"); return 1; }
  CHECK(marker, "bench marker TEST_STATUS=0x1111 not seen before STANDBY (first-boot path did not run)");
  CHECK(iso(), "isolation must be enabled when the power switch opens");
  printf("   PD_CORE power OFF at cycle %ld\n", t_off);

  // ---------------- B: core off ----------------
  printf("B: core OFF\n");
  char why[64];
  for (int i = 0; i < 400; i++) { clk(); if (pwr()) break; if (!outputs_at_clamp(why)) { CHECK(false, "output not at its clamp while PD_CORE is off: %s", why); break; } }
  CHECK(!pwr() && iso(), "core stays off with isolation enabled during the window");
  jt_reset();
  jt_ir(1); { auto v = jt_dr(32, {}); CHECK(b2u(v, 0, 32) == 0x1564E001u, "IDCODE works while PD_CORE is off (%08llx)", (unsigned long long)b2u(v, 0, 32)); }
  Stat s0 = read_stat();
  CHECK(s0.na, "MBIST_STAT bit 70 CORE_NA must be 1 while the core is off");
  CHECK(all_zero_except_na(s0), "every other MBIST_STAT field must be 0 (clamped) while the core is off: hi=%llx lo=%llx", (unsigned long long)s0.hi, (unsigned long long)s0.lo40);
  CHECK(!pwr(), "still off after the JTAG reads");
  uint32_t ctl = (0xA5u << 24) | (1u << 11) | (1u << 5) | (1u << 1) | 1u;                       // GO + key, March C-, BIRA, REP_EN: a start request while the core is off
  jt_ir(2); jt_dr(32, u32b(ctl)); clks(20);
  CHECK(!pwr(), "core still off after the start request");
  Stat s1 = read_stat(); CHECK(s1.na && all_zero_except_na(s1), "STAT unchanged (CORE_NA only) after a start request issued while the core is off");
  CHECK(outputs_at_clamp(why), "outputs at clamp after the JTAG activity: %s", why);

  // ---------------- C: wake ----------------
  printf("C: wake\n");
  top.p_wkup__pin.set<bool>(true); clks(30); top.p_wkup__pin.set<bool>(false);
  long t_on = -1; for (long i = 0; i < 4000; i++) { clk(); if (pwr()) { t_on = cyc; break; } }
  CHECK(t_on > 0, "the core never powered on after the WKUP pulse"); if (t_on < 0) { printf("=== PWR-AWARE CHIP TEST: FAILED (no wake) ===\n"); return 1; }
  printf("   PD_CORE power ON at cycle %ld\n", t_on);
  uint32_t ts = 0; for (long i = 0; i < 60000 && cyc < maxc + 200000; i++) { clk(); ts = top.p_test__status.get<uint32_t>(); if (ts == 0x600Du || (ts & 0xFFF0u) == 0xBAD0u) break; if (top.p_cpu__trap.get<bool>()) trap_seen = true; }
  CHECK(ts == 0x600Du, "firmware: repair registers lost + restored from BKP == original (TEST_STATUS=%08x, 0x600D expected; 0xBAD1/2 = not lost, 0xBAD3/4 = restore wrong)", ts);
  CHECK(!trap_seen, "the CPU must never trap");
  CHECK(!iso(), "isolation released after the wake");
  Stat s2 = read_stat();
  CHECK(!s2.na, "CORE_NA must be 0 once the core is back");
  CHECK(!s2.busy, "MBIST BUSY must be 0 after the wake");
  CHECK(!s2.gorej, "GO_REJ must be 0: the start request issued while the core was off must not become a spurious start (STAT=%llx)", (unsigned long long)s2.lo40);

  printf("checks: %d, failures: %d, clocks: %ld\n", n_chk, n_fail, cyc);
  printf("=== PWR-AWARE CHIP TEST: %s ===\n", n_fail ? "FAILED" : "PASSED");
  return n_fail ? 1 : 0;
}
