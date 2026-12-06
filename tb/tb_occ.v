`timescale 1ns/1ps
// OCC unit test (RTL: rtl/chip/vinamcu_occ.v + sky130_clk_cells_sim.v | gate: vinamcu_occ from
// syn/vinamcu_chip.syn.v + PDK models). Checks the 4 modes of the clock table, the exact number and
// spacing of at-speed pulses, one-shot behaviour, and glitches (min pulse width) on clk_out.
module tb_occ;
  reg rst_n = 0, pll_clk = 0, test_clk = 0, test_mode = 0, scan_en = 1, atspeed_en = 0;
  wire clk_out, busy;
  vinamcu_occ dut (.rst_n(rst_n), .pll_clk(pll_clk), .test_clk(test_clk), .test_mode(test_mode),
                   .scan_en(scan_en), .atspeed_en(atspeed_en), .clk_out(clk_out), .busy(busy));
  always #10 pll_clk = ~pll_clk;                                   // 50 MHz
  integer errors = 0, n_out = 0, n_pll = 0, n_tc = 0;
  real t_rise = -1, t_fall = -1, last_rise = -1, min_hi = 1e9, min_lo = 1e9, last_gap = 0;
  always @(posedge clk_out) begin
    n_out = n_out + 1;
    if (t_fall >= 0 && $realtime - t_fall < min_lo) min_lo = $realtime - t_fall;
    if (last_rise >= 0) last_gap = $realtime - last_rise;
    last_rise = $realtime; t_rise = $realtime;
  end
  always @(negedge clk_out) begin
    if (t_rise >= 0 && $realtime - t_rise < min_hi) min_hi = $realtime - t_rise;
    t_fall = $realtime;
  end
  always @(posedge pll_clk) n_pll = n_pll + 1;
  integer busy_seen = 0; always @(posedge busy) busy_seen = busy_seen + 1;
  always @(posedge test_clk) n_tc = n_tc + 1;
  task tc_pulse; begin test_clk = 1; #50 test_clk = 0; #50; end endtask
  task check(input [8*48-1:0] what, input integer got, input integer exp);
    begin
      if (got !== exp) begin errors = errors + 1; $display("[occ] FAIL %0s: got %0d exp %0d", what, got, exp); end
      else $display("[occ] PASS %0s = %0d", what, got);
    end
  endtask
  integer o0, p0, k;
  real gap1;
  initial begin
    #95 rst_n = 1; #100;
    // 1) mission: clk_out = pll_clk
    test_mode = 0; #100; @(negedge pll_clk); o0 = n_out; p0 = n_pll; repeat (20) @(negedge pll_clk);
    check("mission: clk_out edges == pll edges", n_out - o0, n_pll - p0);
    // 2) shift: clk_out = test_clk (pll edges must not appear)
    test_mode = 1; scan_en = 1; atspeed_en = 1; #200;
    @(negedge pll_clk); o0 = n_out; for (k = 0; k < 5; k = k + 1) tc_pulse;
    check("shift: clk_out edges == 5 test_clk pulses", n_out - o0, 5);
    // 3) slow capture (atspeed_en = 0): one test_clk pulse, no pll pulse
    atspeed_en = 0; #20; k = busy_seen; scan_en = 0; #300; o0 = n_out; tc_pulse; #300;
    check("slow capture: exactly 1 pulse", n_out - o0, 1);
    check("slow capture: fast pulse train not started", busy_seen - k, 0);
    scan_en = 1; #200;
    // 4) at-speed capture: exactly 2 pll pulses, 20 ns apart, then quiet
    atspeed_en = 1; #20;
    for (k = 0; k < 3; k = k + 1) begin
      o0 = n_out; min_hi = 1e9; min_lo = 1e9; last_rise = -1;
      scan_en = 0; #600;
      check("at-speed capture: exactly 2 pulses", n_out - o0, 2);
      gap1 = last_gap;
      if (gap1 < 19.9 || gap1 > 20.1) begin errors = errors + 1; $display("[occ] FAIL launch->capture %0.2f ns (exp 20)", gap1); end
      else $display("[occ] PASS launch->capture = %0.2f ns", gap1);
      if (min_hi < 9.9) begin errors = errors + 1; $display("[occ] FAIL glitch: high pulse %0.2f ns", min_hi); end
      check("busy cleared after the pulse train", busy, 0);
      scan_en = 1; #150; o0 = n_out; tc_pulse; tc_pulse;          // shift again between captures
      check("shift after capture: 2 test_clk pulses", n_out - o0, 2);
    end
    // 5) scan_en falls while atspeed disabled in mission mode -> no effect
    test_mode = 0; scan_en = 0; #200; @(negedge pll_clk); o0 = n_out; p0 = n_pll; repeat (20) @(negedge pll_clk);
    check("mission ignores scan_en", n_out - o0, n_pll - p0);
    if (errors == 0) $display("=== OCC UNIT TEST: PASSED ==="); else $display("=== OCC UNIT TEST: FAILED (%0d) ===", errors);
    $finish;
  end
endmodule
