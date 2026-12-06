// CXXRTL harness for tb/sim_top.v (Yosys write_cxxrtl). Same pass criteria as tb_vinamcu.v.
#include <cstdio>
#include <cstdlib>
#include "sim_top.cpp"
int main(int argc, char **argv) {
  long max_cyc = argc > 1 ? atol(argv[1]) : 3000000;
  const int RTC_HALF = 32;                       // rtc_clk period = 64 sys_clk (scaled for sim)
  cxxrtl_design::p_sim__top top;
  bool rtc = false; long jtag_cyc = -1, wake = -1; bool pwr_prev = true;
  top.p_por__n.set<bool>(false); top.p_trst__n__i.set<bool>(false);
  for (long cyc = 0; cyc < max_cyc; cyc++) {
    if (cyc == 10) top.p_por__n.set<bool>(true);
    if (cyc % RTC_HALF == 0) { rtc = !rtc; top.p_rtc__clk.set<bool>(rtc); }
    top.p_sys__clk.set<bool>(false); top.step();
    top.p_sys__clk.set<bool>(true);  top.step();
    top.p_tck__i.set<bool>(top.p_tck__o.get<bool>());          // JTAG loopback
    top.p_trst__n__i.set<bool>(top.p_trst__n__o.get<bool>());
    top.step();
    if (top.p_uart__valid.get<bool>()) { putchar(top.p_uart__ch.get<uint32_t>()); fflush(stdout); }
    if (jtag_cyc < 0 && top.p_jtag__done.get<bool>()) jtag_cyc = cyc;
    bool pwr = top.p_core__pwr__en.get<bool>();
    if (pwr_prev && !pwr) printf("   [harness] cycle %ld: PD_CORE power OFF\n", cyc);
    if (!pwr_prev && pwr) printf("   [harness] cycle %ld: PD_CORE power ON (wake)\n", cyc);
    pwr_prev = pwr;
    if (top.p_cpu__trap.get<bool>()) {
      unsigned ts = top.p_test__status.get<uint32_t>();
      unsigned spi = top.p_spi__ok.get<uint32_t>();
      bool jok = top.p_jtag__ok.get<bool>();
      printf("\n---------------------------------------------\n");
      printf("cpu_trap at cycle %ld\n", cyc);
      printf("TEST_STATUS        = 0x%08X (expect 0x0000600D)\n", ts);
      printf("SPI slave ok_mask  = 0x%X (expect 0xF, master->slave bytes, 4 modes)\n", spi);
      printf("JTAG IDCODE        = 0x%08X, done@%ld, ok=%d\n", top.p_jtag__idcode.get<uint32_t>(), jtag_cyc, jok);
      bool pass = ts == 0x600D && spi == 0xF && jok;
      printf("=== SYSTEM SIM (CXXRTL): %s ===\n", pass ? "PASSED" : "FAILED");
      return pass ? 0 : 1;
    }
  }
  printf("\n=== SYSTEM SIM (CXXRTL): TIMEOUT ===\n"); return 2;
}
