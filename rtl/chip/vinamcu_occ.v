// VinaMCU On-Chip Clock controller (OCC) for the sys_clk domain.
//
//   test_mode scan_en atspeed_en | core clock (clk_out)
//   ---------------------------- + ---------------------------------------------------------------
//       0        x        x      | pll_clk                       mission mode
//       1        1        x      | test_clk                      scan shift (slow, from tester)
//       1        0        0      | test_clk                      slow capture  (stuck-at)
//       1        0        1      | NPULSE pulses of pll_clk      at-speed capture (LOC: launch+capture)
//
// At-speed sequence: scan_en falls -> 2-FF synchronizer in the pll_clk domain -> edge detect loads a
// shift register with NPULSE ones -> its LSB enables the clock gate (ICG, latch based, glitch free)
// for exactly NPULSE pll_clk cycles -> idle until scan_en rises again (one shot per capture).
// Clock-path cells are instantiated explicitly (ICG + muxes) so synthesis cannot restructure them.
// Protocol (tester): test_clk must be LOW while scan_en toggles; the gated fast clock is LOW then too,
// so every mux select change happens with both mux inputs low -> no glitch.
module vinamcu_occ #(parameter integer NPULSE = 2) (
  input  wire rst_n,        // asynchronous, from por_n
  input  wire pll_clk,
  input  wire test_clk,
  input  wire test_mode,
  input  wire scan_en,
  input  wire atspeed_en,
  output wire clk_out,
  output wire busy          // at-speed pulse train in progress (observability)
);
  // ---------------- pll_clk domain: trigger + pulse counter ----------------
  reg  [2:0]        se_s;                  // [0],[1] synchronizer, [2] previous value
  reg  [NPULSE-1:0] pulses;
  wire              trig = se_s[2] & ~se_s[1];       // synchronized falling edge of scan_en
  always @(posedge pll_clk or negedge rst_n)
    if (!rst_n) begin se_s <= 3'b111; pulses <= {NPULSE{1'b0}}; end
    else begin
      se_s <= {se_s[1:0], scan_en};
      if (trig && test_mode && atspeed_en) pulses <= {NPULSE{1'b1}};
      else                                 pulses <= {1'b0, pulses[NPULSE-1:1]};
    end
  assign busy = |pulses;

  // ---------------- clock path (explicit cells) ----------------
  wire fclk, fast_src;
  wire sel_slow = test_mode & (scan_en | ~atspeed_en);
  sky130_fd_sc_hd__dlclkp_1 u_icg      (.CLK(pll_clk), .GATE(pulses[0]), .GCLK(fclk));
  sky130_fd_sc_hd__mux2_4   u_cmux_fast (.A0(pll_clk),  .A1(fclk),     .S(test_mode), .X(fast_src));
  sky130_fd_sc_hd__mux2_4   u_cmux_out  (.A0(fast_src), .A1(test_clk), .S(sel_slow),  .X(clk_out));
endmodule
