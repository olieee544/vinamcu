`timescale 1ns/1ps
// VinaMCU PLL -- BEHAVIOURAL MODEL (simulation only). Synthesis/LEC/STA see rtl/chip/vinamcu_pll_bb.v.
// Integer-N PLL: clk_out = MULT x ref_clk, phase-aligned to the rising edge of ref_clk.
// lock rises after LOCK_CYCLES stable reference periods. No jitter / no analog behaviour.
module vinamcu_pll #(parameter integer MULT = 5, parameter integer LOCK_CYCLES = 16) (
  input  wire ref_clk,
  input  wire pd,           // power-down (1 = off, clk_out low, lock low)
  output reg  clk_out,
  output reg  lock
);
  real t_last, period, half;
  integer n;
  event tick;
  initial begin clk_out = 1'b0; lock = 1'b0; n = 0; t_last = -1.0; period = 0.0; half = 0.0; end
  always @(posedge ref_clk) begin
    if (pd) begin n = 0; lock <= 1'b0; t_last = -1.0; end
    else begin
      if (t_last >= 0.0) begin
        if (n > 0 && ($realtime - t_last > 1.01 * period || $realtime - t_last < 0.99 * period)) begin
          n = 0; lock <= 1'b0;                       // reference frequency changed -> relock
        end
        period = $realtime - t_last; n = n + 1;
      end
      t_last = $realtime;
      if (n >= LOCK_CYCLES) lock <= 1'b1;
      if (n >= 2) begin half = period / (2.0 * MULT); -> tick; end
    end
  end
  // MULT pulses per reference period; the last low phase is shortened by half a period so the
  // generator is always waiting when the next reference edge fires (no missed pulse train).
  always @(tick) begin : gen
    integer i;
    for (i = 0; i < MULT; i = i + 1) begin
      clk_out = 1'b1; #(half);
      clk_out = 1'b0; if (i < MULT - 1) #(half);
    end
  end
endmodule
