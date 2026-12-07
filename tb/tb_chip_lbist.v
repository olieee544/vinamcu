`timescale 1ns/1ps
// Phase 7B-3: full-chip LBIST test bench.  DUT = vinamcu_chip_lbist (RTL wrapper or its synthesised netlist) + the 32-chain MBIST/OP core NETLIST (+ macro models).
// Pure Verilog, only chip pins are driven / observed (like a tester).  Runs under iverilog (user flow, PDK cell models, 4-state: power-up X is REAL) and under
// (tool: Verilator --binary --timing; sandbox, generated cell models, 2-state).
//   plusargs: +NPAT=<n> (default 16)  +SEEDA=<hex>  +SEEDB=<hex>  +EXPA=<hex> +EXPB=<hex>  (expected signatures from scripts/89_lbist_chip_model.py; optional)
// Checks:
//   M  mission mode (test_mode = 0): lb_start / lb_cfg_en ignored
//   1  session A with golden 0: done after EXACTLY (npat+1)*133 + npat + 2 test_clk cycles, pass = 0; the configuration read back in the documented order
//   2  golden = measured signature -> pass; wrong golden -> fail; repeat without reset -> same signature (all-flop garbage left by the previous session)
//   3  session B after A (no reset) == session B on a freshly reset chip
//   4  signature == expected (independent bench model) when +EXPA / +EXPB are given;  the signature never contains X / Z  (4-state simulators)
//   5  bad configuration (seed 0, npat 0): done at once, nothing runs;  configuration shift while busy is ignored;  start while busy is ignored
`ifdef VERILATOR
  `define KNOWN(v) 1'b1          // 2-state simulator: X cannot exist (the INIT=0 / INIT=1 experiment replaces this check)
`else
  `define KNOWN(v) (((^(v)) !== 1'bx) && ((^(v)) !== 1'bz))
`endif
module tb_chip_lbist;
  reg ref_clk = 0, test_clk = 0, rtc_clk = 0, por_n = 0, test_mode = 0, wkup_pin = 0;
  reg tck = 0, tms = 0, tdi = 0, trst_n = 0, uart_rx = 1, spi_miso = 0, i2c_scl_i = 1, i2c_sda_i = 1;
  reg [15:0] gpio_in = 0; reg lb_cfg_en = 0, lb_si = 0, lb_start = 0;
  wire tdo, tdo_oe, uart_tx, spi_sclk, spi_mosi, spi_cs_n, i2c_scl_oe, i2c_sda_oe, core_pwr_en, core_iso_en, cpu_trap, pll_lock;
  wire [15:0] gpio_out, gpio_oe; wire [31:0] test_status; wire lb_so, lb_busy, lb_done, lb_pass;
  always #50 ref_clk = ~ref_clk;                       // free-running reference (unused in test mode: the OCC passes test_clk)

  vinamcu_chip_lbist dut (.ref_clk(ref_clk), .test_clk(test_clk), .rtc_clk(rtc_clk), .por_n(por_n), .test_mode(test_mode), .wkup_pin(wkup_pin),
    .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n), .tdo(tdo), .tdo_oe(tdo_oe), .uart_tx(uart_tx), .uart_rx(uart_rx), .gpio_out(gpio_out), .gpio_oe(gpio_oe),
    .gpio_in(gpio_in), .spi_sclk(spi_sclk), .spi_mosi(spi_mosi), .spi_cs_n(spi_cs_n), .spi_miso(spi_miso), .i2c_scl_oe(i2c_scl_oe), .i2c_sda_oe(i2c_sda_oe),
    .i2c_scl_i(i2c_scl_i), .i2c_sda_i(i2c_sda_i), .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en), .cpu_trap(cpu_trap), .test_status(test_status),
    .pll_lock(pll_lock), .lb_cfg_en(lb_cfg_en), .lb_si(lb_si), .lb_start(lb_start), .lb_so(lb_so), .lb_busy(lb_busy), .lb_done(lb_done), .lb_pass(lb_pass));

  integer nchk = 0, nfail = 0, npat, expect_cyc;
  reg [63:0] seedA, seedB; reg [31:0] expA, expB; reg haveA, haveB;
  reg [151:0] ow; reg [31:0] sigA, sigA2, sigB1, sigB2, sigA_dis;
  integer run_cyc; reg run_done, run_pass;
  task check(input ok, input [8*60-1:0] what); begin nchk = nchk + 1; if (!ok) begin nfail = nfail + 1; $display("  [FAIL] %0s", what); end end endtask
  task cyc; begin #40 test_clk = 1; #50 test_clk = 0; #10; end endtask
  task cycs(input integer n); integer i; begin for (i = 0; i < n; i = i + 1) cyc; end endtask
  task reset_chip(input tm); begin
    test_mode = tm; lb_cfg_en = 0; lb_start = 0; lb_si = 0; por_n = 0; trst_n = 0; cycs(6); por_n = 1; trst_n = 1; cycs(3); end endtask
  // shift a 152-bit word in (MSB first); ow = what came out (MSB first) = [seed | npat | golden | signature] of the PREVIOUS register content
  task shift_cfg(input [63:0] seed, input [23:0] np, input [31:0] gold); reg [151:0] inw; integer i; begin
    inw = {seed, np, gold, 32'd0}; lb_cfg_en = 1;
    for (i = 151; i >= 0; i = i - 1) begin lb_si = inw[i]; #1; ow[i] = lb_so;
`ifdef PEEK
      if (i > 148) $display("t=%0t i=%0d lb_so=%b sr[151:150]=%b%b busy=%b", $time, i, lb_so, dut.u_lbist.sr[151], dut.u_lbist.sr[150], lb_busy);
`endif
      cyc; end
`ifdef PEEK
    $display("t=%0t after shift_cfg: sr=%h (loaded %h)", $time, dut.u_lbist.sr, inw);
`endif
    lb_cfg_en = 0; lb_si = 0; end endtask
  task session(input integer maxc, input poke); integer c; reg stop; begin
    lb_start = 1; run_done = 0; run_cyc = 0; stop = 0;
    for (c = 0; c < maxc && !stop; c = c + 1) begin
      cyc; lb_start = (poke && c > 5 && c < 9);
      if (lb_done === 1'b1) begin run_done = 1; run_cyc = c + 1; stop = 1; end
    end
`ifdef PEEK
    $display("t=%0t after session: sr=%h done=%b", $time, dut.u_lbist.sr, lb_done);
`endif
    lb_start = 0; run_pass = (lb_pass === 1'b1); end endtask
  task read_sig(input [63:0] seed, input [23:0] np, input [31:0] gold, output [31:0] sig); begin shift_cfg(seed, np, gold); sig = ow[31:0]; end endtask

  initial begin : main
    if (!$value$plusargs("NPAT=%d", npat)) npat = 16;
    haveA = $value$plusargs("EXPA=%h", expA); haveB = $value$plusargs("EXPB=%h", expB);
    if (!$value$plusargs("SEEDA=%h", seedA)) seedA = 64'hDEADBEEFCAFE1234;
    if (!$value$plusargs("SEEDB=%h", seedB)) seedB = 64'h123456789ABCDEF1;
    expect_cyc = (npat + 1) * 133 + npat + 2;
    $display("npat %0d  expected cycles to done %0d", npat, expect_cyc);
    // ---- M: mission mode
    reset_chip(0); lb_start = 1; cycs(20); lb_start = 0;
    check(lb_busy === 1'b0 && lb_done === 1'b0, "M: mission mode: lb_start must be ignored");
    // ---- 1: fresh chip, seed A, golden 0
    reset_chip(1);
    check(lb_busy === 1'b0 && lb_done === 1'b0 && lb_pass === 1'b0, "idle after reset: busy / done / pass low (known values)");
    shift_cfg(seedA, npat, 32'd0);
    session(expect_cyc + 50, 1);
    check(run_done && run_cyc == expect_cyc, "1: session A done after exactly (npat+1)*133+npat+2 cycles");
    $display("session A: done=%0d cycles=%0d (expected %0d)", run_done, run_cyc, expect_cyc);
    check(!run_pass, "1: golden 0 != signature -> lb_pass = 0");
    read_sig(seedA, npat, 32'd0, sigA);
    check(ow[151:88] === seedA && ow[87:64] === npat[23:0] && ow[63:32] === 32'd0, "1: read-back order seed | npat | golden");
    $display("read-back after session A: %h  (expected seed %h npat %h golden 0)", ow, seedA, npat[23:0]);
    $display("SIG A %h", sigA);
    check(`KNOWN(sigA), "4: signature A contains no X / Z");
    check(sigA !== 32'd0, "1: signature non-trivial");
    if (haveA) check(sigA === expA, "4: signature A == independent bench model");
    // ---- 2: golden compare
    shift_cfg(seedA, npat, sigA); session(expect_cyc + 50, 0);
    check(run_done && run_pass && run_cyc == expect_cyc, "2: golden = measured signature -> lb_pass");
    $display("golden=sig session: done=%0d pass=%0d cycles=%0d (sig used %h)", run_done, run_pass, run_cyc, sigA);
    read_sig(seedA, npat, sigA, sigA2); check(sigA2 === sigA, "2: repeat of session A without reset gives the same signature");
    shift_cfg(seedA, npat, sigA ^ 32'h00010000); session(expect_cyc + 50, 0);
    check(run_done && !run_pass, "2: wrong golden (one bit flipped) -> lb_pass = 0");
    begin : bitflip integer bf; for (bf = 0; bf < 32; bf = bf + 1) begin
      shift_cfg(seedA, npat, sigA ^ (32'd1 << bf));
      if (bf > 0) begin
        check(ow[151:88] === seedA && ow[87:64] === npat[23:0] && ow[63:32] === (sigA ^ (32'd1 << (bf-1))) && ow[31:0] === sigA, "2c: register holds after the session");
        if (!(ow[63:32] === (sigA ^ (32'd1 << (bf-1))))) $display("  [FAIL] after the session with golden bit %0d flipped: golden field read back %h, expected %h", bf-1, ow[63:32], sigA ^ (32'd1 << (bf-1)));
      end
      session(expect_cyc + 50, 0);
      if (!(run_done && !run_pass)) $display("  [FAIL] golden bit %0d flipped but lb_pass=%b", bf, run_pass);
      check(run_done && !run_pass, "2b: every golden bit is compared");
    end end
    // ---- 3: state independence
    shift_cfg(seedB, npat, 32'd0); session(expect_cyc + 50, 0); read_sig(seedB, npat, 32'd0, sigB1);
    reset_chip(1); shift_cfg(seedB, npat, 32'd0); session(expect_cyc + 50, 0); read_sig(seedB, npat, 32'd0, sigB2);
    $display("SIG B %h", sigB2);
    check(sigB1 === sigB2, "3: session B after another session == session B after reset");
    $display("session B: after-A %h  fresh %h", sigB1, sigB2);
    check(sigB2 !== sigA, "3: different seed -> different signature");
    check(`KNOWN(sigB2), "4: signature B contains no X / Z");
    if (haveB) check(sigB2 === expB, "4: signature B == independent bench model");
    // ---- 5: bad configurations, cfg while busy
    shift_cfg(64'd0, npat, 32'd0); lb_start = 1; cyc; lb_start = 0;
    check(lb_done === 1'b1 && lb_busy === 1'b0 && lb_pass === 1'b0, "5: seed 0 -> done at once, nothing runs");
    shift_cfg(seedA, 24'd0, 32'd0); lb_start = 1; cyc; lb_start = 0;
    check(lb_done === 1'b1 && lb_busy === 1'b0 && lb_pass === 1'b0, "5: npat 0 -> done at once, nothing runs");
    reset_chip(1); shift_cfg(seedA, npat, 32'd0); lb_start = 1; cyc; lb_start = 0; cycs(20);
    check(lb_busy === 1'b1, "5: busy during the session");
    lb_cfg_en = 1; lb_si = 1; cycs(40); lb_cfg_en = 0; lb_si = 0;
    begin : waitdone integer c; for (c = 0; c < expect_cyc + 50 && lb_done !== 1'b1; c = c + 1) cyc; end
    read_sig(seedA, npat, 32'd0, sigA_dis); check(sigA_dis === sigA, "5: configuration shifting while busy does not disturb the session");
    $display("checks: %0d, failures: %0d", nchk, nfail);
    $display("=== LBIST FULL-CHIP SIM (npat %0d): %0s ===", npat, nfail ? "FAILED" : "PASSED");
    $finish;
  end
  initial begin #(500000000) $display("[tb] TIMEOUT"); $display("=== LBIST FULL-CHIP SIM (npat %0d): FAILED ===", npat); $finish; end
endmodule
