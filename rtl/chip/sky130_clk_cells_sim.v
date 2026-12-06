// RTL-simulation models of the sky130 cells instantiated in the clock path (OCC).
// NOT used in gate-level simulation (the PDK verilog models are used there) and NOT used by synthesis.
module sky130_fd_sc_hd__dlclkp_1 (input CLK, input GATE, output GCLK);
  reg en;
  always @(CLK or GATE) if (!CLK) en = GATE;     // latch transparent while CLK is low
  assign GCLK = CLK & en;
endmodule
module sky130_fd_sc_hd__mux2_4 (input A0, input A1, input S, output X);
  assign X = S ? A1 : A0;
endmodule
