// Blackbox view of the PLL hard macro (synthesis, LEC, STA).
(* blackbox *)
module vinamcu_pll #(parameter integer MULT = 5, parameter integer LOCK_CYCLES = 16) (
  input  wire ref_clk,
  input  wire pd,
  output wire clk_out,
  output wire lock
);
endmodule
