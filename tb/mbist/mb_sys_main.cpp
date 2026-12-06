// Phase 6B CXXRTL test bench: AHB / APB / JTAG masters around mb_sys (real RTL of mbist_ctrl, mbist_bira, mbist_subsys,
// mbist_tdr, jtag_tap, ahb_sram_mb) with fault-injecting SRAM macro models.
//   usage: mb_sim [repair_vectors.txt]
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <string>
#include "mb_sys.cpp"

static cxxrtl_design::p_mb__sys top;
static int n_chk = 0, n_fail = 0;
static long total_clk = 0;

#define CHECK(cond, ...) do { n_chk++; if (!(cond)) { n_fail++; printf("  [FAIL] "); printf(__VA_ARGS__); printf("  (%s:%d)\n", __FILE__, __LINE__); } } while (0)

// ------------------------------------------------------------------ clocks / buses
static void clk() { top.p_sys__clk.set<bool>(false); top.step(); top.p_sys__clk.set<bool>(true); top.step(); total_clk++; }
static void clks(int n) { while (n-- > 0) clk(); }
static uint32_t BANK_BASE[2] = {0x20000000u, 0x20001000u};

static void apb_write(uint32_t addr, uint32_t data) {
  top.p_PSEL.set<bool>(true); top.p_PENABLE.set<bool>(false); top.p_PWRITE.set<bool>(true);
  top.p_PADDR.set<uint32_t>(addr); top.p_PWDATA.set<uint32_t>(data); clk();
  top.p_PENABLE.set<bool>(true); clk();
  top.p_PSEL.set<bool>(false); top.p_PENABLE.set<bool>(false); top.p_PWRITE.set<bool>(false); clk();
}
static uint32_t apb_read(uint32_t addr) {
  top.p_PSEL.set<bool>(true); top.p_PENABLE.set<bool>(false); top.p_PWRITE.set<bool>(false); top.p_PADDR.set<uint32_t>(addr); clk();
  top.p_PENABLE.set<bool>(true); top.step();
  uint32_t d = top.p_PRDATA.get<uint32_t>(); clk();
  top.p_PSEL.set<bool>(false); top.p_PENABLE.set<bool>(false); clk();
  return d;
}
struct Ahb { uint32_t data = 0; bool err = false; int waits = 0; bool other_err = false; };
static Ahb ahb_xfer(int bank, uint32_t off, bool wr, uint32_t wdata, int size) {
  Ahb r;
  top.p_HSEL.set<uint32_t>(1u << bank); top.p_HADDR.set<uint32_t>(BANK_BASE[bank] | off); top.p_HTRANS.set<uint32_t>(2);
  top.p_HWRITE.set<bool>(wr); top.p_HSIZE.set<uint32_t>(size); clk();
  top.p_HSEL.set<uint32_t>(0); top.p_HTRANS.set<uint32_t>(0); top.p_HWDATA.set<uint32_t>(wdata); top.step();
  for (int guard = 0; guard < 8; guard++) {
    bool rdy  = bank ? top.p_HREADYOUT1.get<bool>() : top.p_HREADYOUT0.get<bool>();
    bool resp = bank ? top.p_HRESP1.get<bool>()     : top.p_HRESP0.get<bool>();
    bool oresp = bank ? top.p_HRESP0.get<bool>()    : top.p_HRESP1.get<bool>();
    if (resp) r.err = true; if (oresp) r.other_err = true;
    if (rdy) { r.data = bank ? top.p_HRDATA1.get<uint32_t>() : top.p_HRDATA0.get<uint32_t>(); break; }
    r.waits++; clk();
  }
  clk();
  return r;
}
static void     ahb_w32(int b, uint32_t off, uint32_t d) { ahb_xfer(b, off, true, d, 2); }
static uint32_t ahb_r32(int b, uint32_t off) { return ahb_xfer(b, off, false, 0, 2).data; }

// ------------------------------------------------------------------ fault injection
static void fi_clear() { for (int i = 0; i < 6; i++) { top.p_fi0.data[i] = 0; top.p_fi1.data[i] = 0; } top.step(); }
static void fi_set(int bank, int slot, int typ, int val, int row, int col) {
  uint32_t w = 1u | ((uint32_t)typ << 1) | ((uint32_t)val << 4) | ((uint32_t)row << 5) | ((uint32_t)col << 16);
  if (bank) top.p_fi1.data[slot] = w; else top.p_fi0.data[slot] = w;
  top.step();
}

// ------------------------------------------------------------------ MBIST via APB
enum { ST_BUSY = 1 << 0, ST_DONE = 1 << 1, ST_PASS = 1 << 2, ST_CFGERR = 1 << 3, ST_REPAIRED = 1 << 4, ST_UNREP = 1 << 5, ST_GOREJ = 1 << 6, ST_REPANY = 1 << 7 };
static uint32_t ctrl_word(int bank, int algo, int bira, int stop, int bg, int apar, int rep_en, int rep_clr, int go, int key) {
  return ((uint32_t)key << 24) | (rep_clr << 12) | (rep_en << 11) | (bg << 8) | (bank << 7) | (apar << 6) | (bira << 5) | (stop << 4) | (algo << 1) | go;
}
static bool wait_idle(long maxc) { while (maxc-- > 0) { if (!top.p_busy__o.get<bool>()) return true; clk(); } return false; }
static uint32_t run_apb(int bank, int algo, int bira, int stop = 0, int bg = 0, int apar = 0, int rep_clr = 0, long *cyc = nullptr) {
  apb_write(0x00, ctrl_word(bank, algo, bira, stop, bg, apar, 1, rep_clr, 1, 0xA5));
  long t0 = total_clk; clks(2);
  bool ok = wait_idle(3000000);
  if (cyc) *cyc = total_clk - t0;
  CHECK(ok, "MBIST session did not finish");
  return apb_read(0x04);
}
static unsigned st_iter(uint32_t s) { return (s >> 8) & 0xF; }
static unsigned st_fcnt(uint32_t s) { return s >> 16; }

// ------------------------------------------------------------------ JTAG
static int jt_bit(int tms, int tdi) {                 // returns TDO as seen before the rising edge
  int out = top.p_tdo.get<bool>();
  top.p_tms.set<bool>(tms); top.p_tdi.set<bool>(tdi); top.p_tck.set<bool>(false); top.step(); clks(2);
  top.p_tck.set<bool>(true); top.step(); clks(2); top.p_tck.set<bool>(false); top.step();
  return out;
}
static void jt_reset() { for (int i = 0; i < 6; i++) jt_bit(1, 0); jt_bit(0, 0); }            // -> Run-Test/Idle
static void jt_ir(unsigned code) {
  jt_bit(1, 0); jt_bit(1, 0); jt_bit(0, 0); jt_bit(0, 0);                                  // SDR SIR CIR SHIR
  for (int i = 0; i < 4; i++) jt_bit(i == 3, (code >> i) & 1);
  jt_bit(1, 0); jt_bit(0, 0);                                                              // UIR RTI
}
static std::vector<int> jt_dr(int n, const std::vector<int> &in) {
  std::vector<int> out(n);
  jt_bit(1, 0); jt_bit(0, 0); jt_bit(0, 0);                                                // SDR CDR SHDR
  for (int i = 0; i < n; i++) out[i] = jt_bit(i == n - 1, i < (int)in.size() ? in[i] : 0);
  jt_bit(1, 0); jt_bit(0, 0);                                                              // UDR RTI
  for (int i = 0; i < 4; i++) jt_bit(0, 0);                                                // idle: let go_pend / sync settle
  return out;
}
static uint64_t bits_to_u64(const std::vector<int> &v, int lo, int n) { uint64_t x = 0; for (int i = 0; i < n; i++) x |= (uint64_t)v[lo + i] << i; return x; }
static std::vector<int> u32_bits(uint32_t x) { std::vector<int> v(32); for (int i = 0; i < 32; i++) v[i] = (x >> i) & 1; return v; }
enum { IR_IDCODE = 1, IR_MBCTL = 2, IR_MBSTAT = 3, IR_BYPASS = 15 };

// ------------------------------------------------------------------ helpers
static uint32_t lfsr = 0x1234ABCD;
static uint32_t rnd32() { lfsr ^= lfsr << 13; lfsr ^= lfsr >> 17; lfsr ^= lfsr << 5; return lfsr; }
// functional integrity: write random data to every word (+ byte/halfword updates), read back, return #mismatches
static int ahb_integrity(int bank) {
  static uint32_t ref[1024]; int bad = 0;
  for (int a = 0; a < 1024; a++) { ref[a] = rnd32(); ahb_w32(bank, a * 4, ref[a]); }
  for (int i = 0; i < 96; i++) {
    int a = rnd32() & 1023; uint32_t d = rnd32();
    if (i & 1) { int lane = rnd32() & 3; uint32_t m = 0xFFu << (8 * lane); ahb_xfer(bank, a * 4 + lane, true, d << (8 * lane), 0); ref[a] = (ref[a] & ~m) | ((d << (8 * lane)) & m); }
    else { int hw = (rnd32() & 1) * 2; uint32_t m = 0xFFFFu << (8 * hw); ahb_xfer(bank, a * 4 + hw, true, d << (8 * hw), 1); ref[a] = (ref[a] & ~m) | ((d << (8 * hw)) & m); }
  }
  for (int a = 0; a < 1024; a++) if (ahb_r32(bank, a * 4) != ref[a]) bad++;
  return bad;
}
static void reset_all() {
  top.p_rst__n.set<bool>(false); top.p_trst__n.set<bool>(false); clks(3);
  top.p_rst__n.set<bool>(true); top.p_trst__n.set<bool>(true); clks(2);
}

int main(int argc, char **argv) {
  setvbuf(stdout, NULL, _IONBF, 0);
  top.p_test__mode.set<bool>(false); top.p_tck.set<bool>(false); top.p_tms.set<bool>(true); top.p_tdi.set<bool>(false);
  fi_clear(); reset_all();

  // ============ T1: reset values / ID ============
  printf("T1 reset values\n");
  CHECK(apb_read(0x24) == 0x4D420002u, "ID reg = %08x", apb_read(0x24));
  CHECK(apb_read(0x00) == 0x00000802u, "CTRL reset = %08x (algo=1, rep_en=1)", apb_read(0x00));
  CHECK(apb_read(0x04) == 0u, "STATUS reset = %08x", apb_read(0x04));

  // ============ T2: destructive-test guard ============
  printf("T2 guard (key / busy)\n");
  apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 1, 0, 1, 0x00));            // wrong key
  clks(20);
  CHECK(!top.p_busy__o.get<bool>(), "wrong key must not start a session");
  uint32_t s = apb_read(0x04);
  CHECK((s & ST_GOREJ) && !(s & ST_BUSY), "GO_REJ must be set after wrong key (status=%08x)", s);
  apb_write(0x04, 1u << 6); CHECK(!(apb_read(0x04) & ST_GOREJ), "GO_REJ write-1-to-clear");

  // ============ T3: fault-free, every algorithm, both banks ============
  printf("T3 fault-free algorithms\n");
  static const int OPS[5] = {5, 10, 15, 17, 4}, NEL[5] = {3, 6, 5, 5, 4};
  for (int b = 0; b < 2; b++) for (int a = 0; a < 5; a++) {
    long cyc = 0; s = run_apb(b, a, 0, 0, a == 4 ? 6 : 0, a == 4 ? 1 : 0, 0, &cyc);
    CHECK((s & ST_DONE) && (s & ST_PASS) && !(s & ST_BUSY) && st_fcnt(s) == 0 && st_iter(s) == 1,
          "bank%d algo%d fault-free: status=%08x", b, a, s);
    long exp = 2L * OPS[a] * 1024 + NEL[a] + 2;
    CHECK(cyc >= exp && cyc <= exp + 12, "bank%d algo%d latency %ld, expected ~%ld", b, a, cyc, exp);
  }
  { long c; s = run_apb(0, 7, 0, 0, 0, 0, 0, &c); CHECK((s & ST_CFGERR) && (s & ST_DONE) && !(s & ST_PASS), "illegal algo -> CFG_ERR (%08x)", s); }

  // ============ T4: AHB blocking while a bank is under test ============
  printf("T4 AHB behaviour during MBIST\n");
  ahb_w32(1, 0x10, 0xCAFEF00Du);
  apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 1, 0, 1, 0xA5)); clks(40);
  CHECK(top.p_busy__o.get<bool>(), "session should be running");
  Ahb e = ahb_xfer(0, 0x20, false, 0, 2);
  CHECK(e.err && e.waits == 1 && !e.other_err, "bank0 access during its test: ERROR response (err=%d waits=%d)", e.err, e.waits);
  Ahb w = ahb_xfer(1, 0x10, false, 0, 2);
  CHECK(!w.err && w.data == 0xCAFEF00Du, "bank1 untouched and readable during bank0 test (data=%08x err=%d)", w.data, w.err);
  CHECK(wait_idle(100000), "bank0 session end");
  Ahb ok0 = ahb_xfer(0, 0x20, false, 0, 2); CHECK(!ok0.err, "bank0 accessible again after the session");
  CHECK(ahb_r32(1, 0x10) == 0xCAFEF00Du, "bank1 data intact after bank0 MBIST");
  apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 1, 0, 1, 0xA5)); clks(10);                // START while busy -> rejected
  apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 1, 0, 1, 0xA5)); clks(10);
  CHECK(apb_read(0x04) & ST_GOREJ, "START while BUSY must set GO_REJ");
  CHECK(wait_idle(100000), "end"); apb_write(0x04, 1u << 6);

  // ============ T5: detection without repair ============
  printf("T5 detection (no BIRA)\n");
  fi_clear(); fi_set(0, 0, 1, 1, 777, 5);                                    // SAF1 at row 777 bit 5
  s = run_apb(0, 1, 0);
  CHECK((s & ST_DONE) && !(s & ST_PASS) && st_fcnt(s) >= 1, "SAF1 detected (status=%08x)", s);
  CHECK((apb_read(0x08) & 0x3FF) == 777, "first fail address = 777 (got %u)", apb_read(0x08) & 0x3FF);
  CHECK((apb_read(0x0C) ^ apb_read(0x10)) == (1u << 5), "expected^actual = bit5 mask (%08x)", apb_read(0x0C) ^ apb_read(0x10));
  s = run_apb(0, 1, 0, 1);
  CHECK(st_fcnt(s) == 1, "stop-on-first-fail: FAIL_CNT=1 (got %u)", st_fcnt(s));

  // ============ T6: BIRA repair of a single cell ============
  printf("T6 BIRA single cell\n");
  s = run_apb(0, 1, 1);
  CHECK((s & ST_PASS) && (s & ST_REPAIRED) && !(s & ST_UNREP) && (s & ST_REPANY) && st_iter(s) == 2, "repaired in 2 runs (status=%08x)", s);
  CHECK(apb_read(0x14) >> 16 >= 1 && (apb_read(0x14) & 0x3FF) == 777, "RAW info keeps the pre-repair failure (%08x)", apb_read(0x14));
  uint32_t rr0 = apb_read(0x18), rr1 = apb_read(0x1C), rc0 = apb_read(0x20);
  CHECK(((rr0 >> 31) && (rr0 & 0x3FF) == 777) || ((rr1 >> 31) && (rr1 & 0x3FF) == 777) || ((rc0 >> 31) && (rc0 & 31) == 5),
        "repair signature covers the fault (row0=%08x row1=%08x col=%08x)", rr0, rr1, rc0);
  CHECK(ahb_integrity(0) == 0, "AHB read/write integrity with the fault present AFTER repair");
  s = run_apb(0, 1, 0); CHECK((s & ST_PASS) && st_iter(s) == 1, "plain March C- passes after repair (%08x)", s);
  s = run_apb(0, 1, 1); CHECK((s & ST_PASS) && !(s & ST_REPAIRED) && st_iter(s) == 1, "BIRA on a repaired bank: nothing new to repair (%08x)", s);
  apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 0 /*rep_en=0*/, 0, 0, 0));
  ahb_w32(0, 777 * 4, 0u); CHECK(ahb_r32(0, 777 * 4) == (1u << 5), "REP_EN=0: the SAF1 at row 777 bit 5 is visible again (got %08x)", ahb_r32(0, 777 * 4));
  apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 1, 0, 0, 0));
  ahb_w32(0, 777 * 4, 0u); CHECK(ahb_r32(0, 777 * 4) == 0u, "REP_EN=1: repaired view, row 777 reads 0 (got %08x)", ahb_r32(0, 777 * 4));
  CHECK(ahb_integrity(0) == 0, "REP_EN=1 restores the repaired view (full sweep)");
  // software-loaded repair signature (e.g. from OTP) instead of BIRA:  clear, fail, load rows, pass
  s = run_apb(0, 1, 0, 0, 0, 0, 1); CHECK(!(s & ST_PASS), "after REP_CLR the fault is back (%08x)", s);
  apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 1, 0, 0, 0));
  apb_write(0x18, (1u << 31) | 777);
  s = run_apb(0, 1, 0); CHECK((s & ST_PASS), "software-loaded REP_ROW0 repairs the bank (%08x)", s);

  // ============ T7: column / row / spare-row faults, overflow path ============
  printf("T7 column, row, bad spare row, CAM overflow\n");
  fi_clear(); run_apb(0, 1, 0, 0, 0, 0, 1);
  fi_set(0, 0, 4, 0, 0, 9);                                                  // column 9 stuck-at-0 in every main row
  s = run_apb(0, 1, 1, 0, 0, 0, 1);
  CHECK((s & ST_PASS) && (s & ST_REPAIRED) && st_iter(s) == 2, "column fault -> spare column (overflow path), status=%08x", s);
  CHECK(((apb_read(0x20) >> 31) & 1) && (apb_read(0x20) & 31) == 9, "REP_COL0 = column 9 (%08x)", apb_read(0x20));
  CHECK(ahb_integrity(0) == 0, "integrity with a repaired column fault");
  fi_clear(); fi_set(0, 0, 5, 1, 300, 0);                                    // row 300 stuck-at-1 (all bits)
  s = run_apb(0, 1, 1, 0, 0, 0, 1);
  CHECK((s & ST_PASS) && (s & ST_REPAIRED), "row fault -> spare row (%08x)", s);
  CHECK(((apb_read(0x18) >> 31) && (apb_read(0x18) & 0x3FF) == 300) || ((apb_read(0x1C) >> 31) && (apb_read(0x1C) & 0x3FF) == 300), "row 300 mapped to a spare row");
  CHECK(ahb_integrity(0) == 0, "integrity with a repaired row fault");
  fi_clear(); fi_set(0, 0, 5, 0, 300, 0); fi_set(0, 1, 5, 1, 1024, 0);       // row 300 bad AND spare row 0 bad
  s = run_apb(0, 1, 1, 0, 0, 0, 1);
  CHECK((s & ST_PASS) && (s & ST_REPAIRED) && st_iter(s) == 3, "bad spare row -> 2nd spare row takes over, 3 runs (status=%08x)", s);
  CHECK(ahb_integrity(0) == 0, "integrity after retargeting to the 2nd spare row");
  fi_clear(); fi_set(0, 0, 4, 1, 0, 3); fi_set(0, 1, 1, 0, 500, 20); fi_set(0, 2, 1, 1, 700, 21);  // column + 2 cells
  s = run_apb(0, 1, 1, 0, 0, 0, 1);
  CHECK((s & ST_PASS) && (s & ST_REPAIRED) && st_iter(s) == 3, "column + 2 cell faults: col spare + 2 row spares (status=%08x)", s);
  CHECK(ahb_integrity(0) == 0, "integrity with column + 2 rows repaired");
  fi_clear(); for (int i = 0; i < 4; i++) fi_set(0, i, 1, i & 1, 100 + 50 * i, 2 * i);             // 4 cells in 4 rows / 4 columns
  s = run_apb(0, 1, 1, 0, 0, 0, 1);
  CHECK(!(s & ST_PASS) && (s & ST_UNREP) && (s & ST_DONE), "4 scattered faults exceed 2 rows + 1 column -> UNREPAIRABLE (%08x)", s);
  fi_clear(); fi_set(0, 0, 4, 0, 0, 4); fi_set(0, 1, 4, 1, 0, 11);                                  // two column faults
  s = run_apb(0, 1, 1, 0, 0, 0, 1);
  CHECK(!(s & ST_PASS) && (s & ST_UNREP), "2 column faults but 1 spare column -> UNREPAIRABLE (%08x)", s);

  // ============ T8: JTAG path (test_mode=1) ============
  printf("T8 JTAG TDR path\n");
  fi_clear(); fi_set(1, 0, 1, 0, 900, 17);                                   // bank1: SAF0 at row 900 bit 17
  top.p_test__mode.set<bool>(true); clks(4);
  jt_reset();
  jt_ir(IR_IDCODE); { auto v = jt_dr(32, {}); CHECK(bits_to_u64(v, 0, 32) == 0x1564E001u, "IDCODE still works (%08llx)", (unsigned long long)bits_to_u64(v, 0, 32)); }
  jt_ir(IR_BYPASS); { std::vector<int> in = {1, 0, 1, 1, 0}; auto v = jt_dr(5, in);
    CHECK(v[1] == 1 && v[2] == 0 && v[3] == 1 && v[4] == 1, "BYPASS: 1-bit delay still correct"); }
  jt_ir(8);         { std::vector<int> in = {1, 0, 1}; auto v = jt_dr(3, in); CHECK(v[1] == 1 && v[2] == 0, "unused IR code behaves as BYPASS"); }
  s = apb_read(0x00); apb_write(0x00, ctrl_word(0, 1, 0, 0, 0, 0, 1, 0, 1, 0xA5)); clks(10);
  CHECK((apb_read(0x04) & ST_GOREJ) && !top.p_busy__o.get<bool>(), "APB START rejected while test_mode=1");
  apb_write(0x04, 1u << 6);
  // wrong key through the TAP: no start
  jt_ir(IR_MBCTL); jt_dr(32, u32_bits(ctrl_word(1, 1, 1, 0, 0, 0, 1, 1, 1, 0x00))); clks(30);
  CHECK(!top.p_busy__o.get<bool>(), "TAP start with wrong key must not run");
  // start with the right key: bank1, March C-, BIRA, REP_CLR
  jt_dr(32, u32_bits(ctrl_word(1, 1, 1, 0, 0, 0, 1, 1, 1, 0xA5)));
  clks(10); CHECK(top.p_busy__o.get<bool>(), "TAP start accepted");
  CHECK(wait_idle(3000000), "TAP session finished");
  jt_ir(IR_MBSTAT); auto st = jt_dr(72, {});
  uint32_t ts = (uint32_t)bits_to_u64(st, 0, 32);
  CHECK((ts & ST_DONE) && (ts & ST_PASS) && (ts & ST_REPAIRED) && !(ts & ST_BUSY) && ((ts >> 12) & 1) == 1, "TAP STAT: done/pass/repaired, session bank=1 (%08x)", ts);
  unsigned r0 = bits_to_u64(st, 42, 11), r1 = bits_to_u64(st, 53, 11), cc = bits_to_u64(st, 64, 6);
  CHECK(((r0 >> 10) && (r0 & 0x3FF) == 900) || ((r1 >> 10) && (r1 & 0x3FF) == 900) || ((cc >> 5) && (cc & 31) == 17),
        "TAP STAT repair signature covers the fault (r0=%x r1=%x col=%x)", r0, r1, cc);
  jt_ir(IR_MBCTL); { auto c = jt_dr(32, u32_bits(ctrl_word(1, 1, 1, 0, 0, 0, 1, 0, 0, 0))); unsigned cw = bits_to_u64(c, 0, 32);
    CHECK(((cw >> 1) & 7) == 1 && ((cw >> 5) & 1) == 1 && ((cw >> 7) & 1) == 1, "CTL read-back shows the configuration (%08x)", cw); }
  top.p_test__mode.set<bool>(false); clks(4);
  CHECK(ahb_integrity(1) == 0, "bank1 integrity after JTAG-driven repair, back in mission mode");
  { uint32_t sa = apb_read(0x04); CHECK((sa & ST_DONE) && (sa & ST_PASS), "APB sees the same STATUS (%08x)", sa); }

  // ============ T9: random fault sets vs independent oracle ============
  const char *vf = argc > 1 ? argv[1] : "build_mbist/repair_vectors.txt";
  FILE *fp = fopen(vf, "r");
  if (!fp) printf("T9 skipped: no vector file %s\n", vf);
  else {
    printf("T9 random fault sets vs set-cover oracle\n");
    int bank, nf, nv = 0, n_rep = 0, n_unrep = 0, bad = 0, nint = 0;
    while (fscanf(fp, "%d %d", &bank, &nf) == 2) {
      int ft[6][4]; for (int i = 0; i < nf; i++) fscanf(fp, "%d %d %d %d", &ft[i][0], &ft[i][1], &ft[i][2], &ft[i][3]);
      int exp; fscanf(fp, "%d", &exp);
      reset_all(); fi_clear(); for (int i = 0; i < nf; i++) fi_set(bank, i, ft[i][0], ft[i][1], ft[i][2], ft[i][3]);
      s = run_apb(bank, 1, 1, 0, 0, 0, 1);
      bool rep = (s & ST_PASS) && (s & ST_REPAIRED), unrep = (s & ST_UNREP) && !(s & ST_PASS);
      bool okv = (exp == 1) ? rep : unrep;
      if (okv && exp) { int mm = ahb_integrity(bank); nint++; if (mm) okv = false; }
      if (okv && exp) { uint32_t s2 = run_apb(bank, 1, 0); if (!(s2 & ST_PASS)) okv = false; }
      if (!okv) { bad++; printf("  [FAIL] vec %d: bank%d nf=%d exp_repairable=%d status=%08x faults:", nv, bank, nf, exp, s);
                  for (int i = 0; i < nf; i++) printf(" (t%d v%d r%d c%d)", ft[i][0], ft[i][1], ft[i][2], ft[i][3]); printf("\n"); }
      nv++; exp ? n_rep++ : n_unrep++;
    }
    fclose(fp);
    n_chk += nv; n_fail += bad;
    printf("  %d vectors (%d repairable, %d unrepairable), %d integrity sweeps, %d wrong\n", nv, n_rep, n_unrep, nint, bad);
  }

  printf("checks: %d, failures: %d, sim clocks: %ld\n", n_chk, n_fail, total_clk);
  printf("=== MBIST 6B SUBSYSTEM TEST: %s ===\n", n_fail ? "FAILED" : "PASSED");
  return n_fail ? 1 : 0;
}
