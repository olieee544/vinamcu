// VinaMCU chip top with LOGIC BIST (LBIST):  PLL + OCC + LBIST controller / engine (STUMPS) + DFT core.
// Same structure as vinamcu_chip_edt: the core is the 32-chain scan netlist (syn/vinamcu_top.dft32tp.v: MBIST + 128 LBIST observation points),
// its 32 sys chains are driven by the PRPG and observed by the MISR; the engine is OUTSIDE the core and clocked by the core clock (OCC output).
//   test mode, stuck-at LBIST only:  clk_core = test_clk (OCC, atspeed_en tied 0).  The engine drives scan_en (core + OCC) itself.
//   rtc (2) and tck (1) chains are NOT used: their scan inputs are tied 0, the tester must hold rtc_clk and tck LOW for the whole session.
// Pins: lb_cfg_en / lb_si / lb_start in, lb_so / lb_busy / lb_done / lb_pass out (7 pins = the 7 pins of the EDT variant's scan_en + edt_in + edt_out).
// Test protocol (see docs/README_phase7B3.md): test_mode = 1; pulse por_n and trst_n low (all 317 rtc / tck flops have an async reset or set, so they take their
// reset values; the engine and TAP are reset); then por_n = trst_n = 1, rtc_clk = tck = 0, quiet inputs held; shift the configuration with lb_cfg_en;
// lb_start = 1 for one test_clk cycle; wait for lb_done (or count (npat+1)*133 + npat + 2 test_clk cycles); lb_pass = signature == golden.
module vinamcu_chip_lbist (
  input  wire        ref_clk,
  input  wire        test_clk,
  input  wire        rtc_clk,
  input  wire        por_n,
  input  wire        test_mode,
  input  wire        wkup_pin,
  input  wire        tck, tms, tdi, trst_n,
  output wire        tdo, tdo_oe,
  output wire        uart_tx,
  input  wire        uart_rx,
  output wire [15:0] gpio_out,
  output wire [15:0] gpio_oe,
  input  wire [15:0] gpio_in,
  output wire        spi_sclk, spi_mosi, spi_cs_n,
  input  wire        spi_miso,
  output wire        i2c_scl_oe, i2c_sda_oe,
  input  wire        i2c_scl_i, i2c_sda_i,
  output wire        core_pwr_en, core_iso_en,
  output wire        cpu_trap,
  output wire [31:0] test_status,
  output wire        pll_lock,
  // LBIST control / status
  input  wire        lb_cfg_en, lb_si, lb_start,
  output wire        lb_so, lb_busy, lb_done, lb_pass
);
  wire pll_clk, clk_core, occ_busy, lb_scan_en, lb_err;
  wire [31:0] chain_in, chain_out;
  wire [1:0]  so_rtc_unused; wire so_tck_unused;
  vinamcu_pll u_pll (.ref_clk(ref_clk), .pd(1'b0), .clk_out(pll_clk), .lock(pll_lock));
  vinamcu_occ u_occ (.rst_n(por_n), .pll_clk(pll_clk), .test_clk(test_clk), .test_mode(test_mode),
    .scan_en(lb_scan_en), .atspeed_en(1'b0), .clk_out(clk_core), .busy(occ_busy));
  wire core_por_n = por_n & (pll_lock | test_mode);

  // parameters NOT overridden on purpose (defaults NCH=32, CHLEN=133, MISR_W=32, NPW=24): keeps the plain module name in the gate netlist (like vinamcu_chip.v)
  lbist_chip_ctrl u_lbist (
    .clk(clk_core), .rst_n(por_n), .test_mode(test_mode), .cfg_en(lb_cfg_en), .si(lb_si), .start(lb_start),
    .so(lb_so), .busy(lb_busy), .done(lb_done), .pass(lb_pass), .err(lb_err),
    .scan_en(lb_scan_en), .chain_in(chain_in), .chain_out(chain_out));

  vinamcu_top u_core (
    .sys_clk(clk_core), .rtc_clk(rtc_clk), .por_n(core_por_n), .test_mode(test_mode), .wkup_pin(wkup_pin),
    .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n), .tdo(tdo), .tdo_oe(tdo_oe),
    .uart_tx(uart_tx), .uart_rx(uart_rx), .gpio_out(gpio_out), .gpio_oe(gpio_oe), .gpio_in(gpio_in),
    .spi_sclk(spi_sclk), .spi_mosi(spi_mosi), .spi_cs_n(spi_cs_n), .spi_miso(spi_miso),
    .i2c_scl_oe(i2c_scl_oe), .i2c_sda_oe(i2c_sda_oe), .i2c_scl_i(i2c_scl_i), .i2c_sda_i(i2c_sda_i),
    .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en), .cpu_trap(cpu_trap), .test_status(test_status),
    .scan_en(lb_scan_en), .scan_in_sys(chain_in), .scan_in_rtc(2'b00), .scan_in_tck(1'b0),
    .scan_out_sys(chain_out), .scan_out_rtc(so_rtc_unused), .scan_out_tck(so_tck_unused));
endmodule
