// VinaMCU chip top = PLL + OCC + core (vinamcu_top).
// The core is unchanged: its sys_clk port is now driven by the OCC, so every core flow (synthesis, LEC,
// scan insertion, DRC/CDC, ATPG model) keeps seeing sys_clk as its clock root.
//   ref_clk   : 10 MHz reference (crystal / tester), free running   -> PLL x5 -> 50 MHz
//   test_clk  : tester clock for scan shift and slow capture (only used when test_mode = 1)
//   occ_atspeed: 1 = at-speed capture (2 PLL pulses), 0 = slow capture from test_clk
//                (Phase 7: moved into an IJTAG test data register)
// Reset: in mission mode the core is held in reset until the PLL is locked.
// Build: RTL core (default) or the scan/DFT gate netlist of the core (+define+DFT_CORE).
module vinamcu_chip #(parameter FW_HEX = "fw/firmware.hex") (
  input  wire        ref_clk,
  input  wire        test_clk,
  input  wire        rtc_clk,
  input  wire        por_n,
  input  wire        test_mode,
  input  wire        occ_atspeed,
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
  input  wire        scan_en
`ifdef DFT_CORE
  ,
  input  wire [7:0]  scan_in_sys,
  input  wire        scan_in_rtc,
  input  wire        scan_in_tck,
  output wire [7:0]  scan_out_sys,
  output wire        scan_out_rtc,
  output wire        scan_out_tck
`endif
);
  // defaults: PLL MULT=5 (10 -> 50 MHz), lock after 16 ref cycles; OCC NPULSE=2 (launch + capture).
  // (parameters not overridden on purpose: keeps plain module names in the gate netlist)
  wire pll_clk, clk_core, occ_busy;
  vinamcu_pll u_pll (.ref_clk(ref_clk), .pd(1'b0), .clk_out(pll_clk), .lock(pll_lock));
  vinamcu_occ u_occ (.rst_n(por_n), .pll_clk(pll_clk), .test_clk(test_clk), .test_mode(test_mode),
    .scan_en(scan_en), .atspeed_en(occ_atspeed), .clk_out(clk_core), .busy(occ_busy));
  wire core_por_n = por_n & (pll_lock | test_mode);

`ifdef DFT_CORE
  vinamcu_top u_core (
`else
  vinamcu_top #(.FW_HEX(FW_HEX)) u_core (
`endif
    .sys_clk(clk_core), .rtc_clk(rtc_clk), .por_n(core_por_n), .test_mode(test_mode), .wkup_pin(wkup_pin),
    .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n), .tdo(tdo), .tdo_oe(tdo_oe),
    .uart_tx(uart_tx), .uart_rx(uart_rx), .gpio_out(gpio_out), .gpio_oe(gpio_oe), .gpio_in(gpio_in),
    .spi_sclk(spi_sclk), .spi_mosi(spi_mosi), .spi_cs_n(spi_cs_n), .spi_miso(spi_miso),
    .i2c_scl_oe(i2c_scl_oe), .i2c_sda_oe(i2c_sda_oe), .i2c_scl_i(i2c_scl_i), .i2c_sda_i(i2c_sda_i),
    .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en), .cpu_trap(cpu_trap), .test_status(test_status)
`ifdef DFT_CORE
    , .scan_en(scan_en), .scan_in_sys(scan_in_sys), .scan_in_rtc(scan_in_rtc), .scan_in_tck(scan_in_tck),
    .scan_out_sys(scan_out_sys), .scan_out_rtc(scan_out_rtc), .scan_out_tck(scan_out_tck)
`endif
  );
endmodule
