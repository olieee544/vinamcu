// VinaMCU chip top with scan COMPRESSION (EDT):  PLL + OCC + EDT (decompressor / compactor) + DFT core.
// The core is the 32-chain scan netlist (syn/vinamcu_top.dft32.v); its 32 sys scan chains are driven / observed by the
// EDT logic, so the chip needs only edt_in[1:0] / edt_out[3:0] for the sys domain (instead of 8 + 8 pins).
// rtc (2 chains) and tck (1 chain) are NOT compressed (direct scan pins).
// Clock of the EDT logic = the core clock (OCC output): shift -> test_clk, at-speed capture -> 2 PLL pulses.
// The LFSR is cleared synchronously whenever scan_en = 0 (capture pulses clear it).
module vinamcu_chip_edt (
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
  input  wire        scan_en,
  // EDT channels (sys_clk domain, 32 chains)
  input  wire [1:0]  edt_in,
  output wire [3:0]  edt_out,
  // direct scan chains
  input  wire [1:0]  scan_in_rtc,
  input  wire        scan_in_tck,
  output wire [1:0]  scan_out_rtc,
  output wire        scan_out_tck
);
  wire pll_clk, clk_core, occ_busy;
  wire [31:0] chain_in, chain_out;
  vinamcu_pll u_pll (.ref_clk(ref_clk), .pd(1'b0), .clk_out(pll_clk), .lock(pll_lock));
  vinamcu_occ u_occ (.rst_n(por_n), .pll_clk(pll_clk), .test_clk(test_clk), .test_mode(test_mode),
    .scan_en(scan_en), .atspeed_en(occ_atspeed), .clk_out(clk_core), .busy(occ_busy));
  wire core_por_n = por_n & (pll_lock | test_mode);

  edt_top u_edt (.clk(clk_core), .scan_en(scan_en), .edt_in(edt_in), .edt_out(edt_out),
                 .chain_in(chain_in), .chain_out(chain_out));

  vinamcu_top u_core (
    .sys_clk(clk_core), .rtc_clk(rtc_clk), .por_n(core_por_n), .test_mode(test_mode), .wkup_pin(wkup_pin),
    .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n), .tdo(tdo), .tdo_oe(tdo_oe),
    .uart_tx(uart_tx), .uart_rx(uart_rx), .gpio_out(gpio_out), .gpio_oe(gpio_oe), .gpio_in(gpio_in),
    .spi_sclk(spi_sclk), .spi_mosi(spi_mosi), .spi_cs_n(spi_cs_n), .spi_miso(spi_miso),
    .i2c_scl_oe(i2c_scl_oe), .i2c_sda_oe(i2c_sda_oe), .i2c_scl_i(i2c_scl_i), .i2c_sda_i(i2c_sda_i),
    .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en), .cpu_trap(cpu_trap), .test_status(test_status),
    .scan_en(scan_en), .scan_in_sys(chain_in), .scan_in_rtc(scan_in_rtc), .scan_in_tck(scan_in_tck),
    .scan_out_sys(chain_out), .scan_out_rtc(scan_out_rtc), .scan_out_tck(scan_out_tck));
endmodule
