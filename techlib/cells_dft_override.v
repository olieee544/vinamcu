// Structural override of the sky130 mux cells for gate-level DFT/CDC analysis only:
// written as ternaries so Yosys sees a real multiplexer ($_MUX_) and can fold
// mux-feedback hold logic back into flip-flop enables (opt_dff). Same function as the liberty.
module sky130_fd_sc_hd__mux2_1  (input A0, A1, S, output X); assign X = S ? A1 : A0;    endmodule
module sky130_fd_sc_hd__mux2i_1 (input A0, A1, S, output Y); assign Y = ~(S ? A1 : A0); endmodule
