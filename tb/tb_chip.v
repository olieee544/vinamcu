`timescale 1ns/1ps
// Chip-level RTL system test: PLL (10 -> 50 MHz) + OCC + RTL core run the Phase 2/3 firmware in
// mission mode. TB models (tb/models/*) are clocked by the internal core clock (dut.clk_core).
module tb_chip;
  reg ref_clk = 0, rtc_clk = 0, por_n = 1;
  always #50  ref_clk = ~ref_clk;          // 10 MHz reference
  always #640 rtc_clk = ~rtc_clk;          // scaled RTC clock (same as tb_vinamcu.v)
  wire clk_core = dut.clk_core;

  wire uart_tx; wire [15:0] gpio_out, gpio_oe; wire sclk, mosi, cs_n, miso;
  wire scl_oe, sda_oe, eep_low; wire scl = ~scl_oe; wire sda = ~(sda_oe | eep_low);
  wire tck, tms, tdi, trst_n, tdo, tdo_oe; wire [3:0] ir_cap; wire [7:0] byp;
  wire cpu_trap, core_pwr_en, core_iso_en, pll_lock, uart_valid, jtag_done, jtag_ok;
  wire [31:0] test_status, jtag_idcode; wire [7:0] uart_ch; wire [3:0] spi_ok;

  vinamcu_chip #(.FW_HEX("fw/firmware.hex")) dut (
    .ref_clk(ref_clk), .test_clk(1'b0), .rtc_clk(rtc_clk), .por_n(por_n), .test_mode(1'b0), .occ_atspeed(1'b0),
    .scan_en(1'b0), .wkup_pin(1'b0),
    .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n), .tdo(tdo), .tdo_oe(tdo_oe),
    .uart_tx(uart_tx), .uart_rx(uart_tx), .gpio_out(gpio_out), .gpio_oe(gpio_oe), .gpio_in(gpio_out),
    .spi_sclk(sclk), .spi_mosi(mosi), .spi_cs_n(cs_n), .spi_miso(miso),
    .i2c_scl_oe(scl_oe), .i2c_sda_oe(sda_oe), .i2c_scl_i(scl), .i2c_sda_i(sda),
    .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en), .cpu_trap(cpu_trap), .test_status(test_status),
    .pll_lock(pll_lock));

  uart_monitor #(.DIV(16)) u_mon (.clk(clk_core), .rst_n(por_n), .rx(uart_tx), .valid(uart_valid), .ch(uart_ch));
  spi_slave_model u_spis (.clk(clk_core), .rst_n(por_n), .sclk(sclk), .mosi(mosi), .cs_n(cs_n),
    .mode(gpio_out[3:2]), .miso(miso), .ok_mask(spi_ok), .last_rx());
  i2c_eeprom_model u_eep (.clk(clk_core), .rst_n(por_n), .scl(scl), .sda(sda), .sda_low(eep_low));
  jtag_driver u_jtag (.clk(clk_core), .rst_n(dut.core_por_n), .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n),
    .tdo(tdo), .done(jtag_done), .idcode(jtag_idcode), .ir_cap(ir_cap), .byp(byp), .ok(jtag_ok));

  always @(posedge clk_core) if (uart_valid) $write("%c", uart_ch);
  real t1 = 0, t2 = 0; integer nk = 0;
  always @(posedge clk_core) begin nk = nk + 1; if (nk == 100) t1 = $realtime; if (nk == 200) t2 = $realtime; end
  always @(posedge pll_lock) $display("[chip] PLL locked at %0t ns", $time);

  initial begin
    if ($test$plusargs("vcd")) begin $dumpfile("reports/tb_chip.vcd"); $dumpvars(0, tb_chip); end
    #5 por_n = 0;
    repeat (3) @(posedge rtc_clk);
    repeat (10) @(posedge ref_clk); por_n = 1;
    wait (cpu_trap === 1'b1);
    repeat (5) @(posedge clk_core);
    $display("\n---------------------------------------------");
    $display("core clock period  = %0.2f ns (expect 20.00 = 10 MHz ref x 5)", (t2 - t1) / 100.0);
    $display("TEST_STATUS        = 0x%08h (expect 0x0000600d)", test_status);
    $display("SPI slave ok_mask  = 0x%h (expect 0xf)", spi_ok);
    $display("JTAG IDCODE        = 0x%08h, ok=%0d", jtag_idcode, jtag_ok);
    if (test_status == 32'h600D && spi_ok == 4'hF && jtag_ok && (t2 - t1) > 1999.0 && (t2 - t1) < 2001.0)
      $display("=== CHIP SYSTEM SIM [RTL, PLL+OCC]: PASSED ===");
    else
      $display("=== CHIP SYSTEM SIM [RTL, PLL+OCC]: FAILED ===");
    $finish;
  end
  initial begin #80_000_000; $display("\n=== CHIP SYSTEM SIM [RTL, PLL+OCC]: TIMEOUT ==="); $finish; end
endmodule
