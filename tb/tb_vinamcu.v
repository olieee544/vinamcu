`timescale 1ns/1ps
`ifdef GATE_SIM
  `define SIMKIND "GATE"
`else
  `define SIMKIND "RTL"
`endif
// System testbench (Icarus Verilog), RTL or gate netlist (+define+GATE_SIM). All models live in tb/sim_top.v (shared with CXXRTL).
module tb_vinamcu;
  reg sys_clk = 0, rtc_clk = 0, por_n = 1;  // real 1->0 POR edge below
  always #10  sys_clk = ~sys_clk;          // 50 MHz
  always #640 rtc_clk = ~rtc_clk;          // 781 kHz: 32.768 kHz scaled x24 for simulation speed

  wire cpu_trap, uart_valid, jtag_done, jtag_ok, core_pwr_en, core_iso_en, tck, trst_n;
  wire [31:0] test_status, jtag_idcode; wire [7:0] uart_ch; wire [3:0] spi_ok;

  sim_top #(.FW_HEX("fw/firmware.hex")) u_sim (
    .sys_clk(sys_clk), .rtc_clk(rtc_clk), .por_n(por_n),
    .tck_o(tck), .trst_n_o(trst_n), .tck_i(tck), .trst_n_i(trst_n),
    .cpu_trap(cpu_trap), .test_status(test_status), .uart_valid(uart_valid), .uart_ch(uart_ch),
    .spi_ok(spi_ok), .jtag_done(jtag_done), .jtag_ok(jtag_ok), .jtag_idcode(jtag_idcode),
    .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en));

  always @(posedge sys_clk) if (uart_valid) $write("%c", uart_ch);
  always @(negedge core_pwr_en) if (por_n) $display("   [tb] %0t ns: PD_CORE power OFF", $time);
  always @(posedge core_pwr_en) if (por_n) $display("   [tb] %0t ns: PD_CORE power ON (wake)", $time);

  initial begin
    if ($test$plusargs("vcd")) begin $dumpfile("reports/tb_vinamcu.vcd"); $dumpvars(0, tb_vinamcu); end
    #5 por_n = 0;                     // negedge -> async reset every domain
    repeat (3) @(posedge rtc_clk);    // hold POR across slow rtc_clk domain
    repeat (10) @(posedge sys_clk); por_n = 1;
    wait (cpu_trap);
    repeat (5) @(posedge sys_clk);
    $display("\n---------------------------------------------");
    $display("cpu_trap at %0t ns", $time);
    $display("TEST_STATUS        = 0x%08h (expect 0x0000600d)", test_status);
    $display("SPI slave ok_mask  = 0x%h (expect 0xf)", spi_ok);
    $display("JTAG IDCODE        = 0x%08h, ok=%0d", jtag_idcode, jtag_ok);
    if (test_status == 32'h600D && spi_ok == 4'hF && jtag_ok)
      $display("=== SYSTEM SIM [%0s]: PASSED ===", `SIMKIND);
    else
      $display("=== SYSTEM SIM [%0s]: FAILED ===", `SIMKIND);
    $finish;
  end
  initial begin #60_000_000; $display("\n=== SYSTEM SIM [%0s]: TIMEOUT ===", `SIMKIND); $finish; end
endmodule
