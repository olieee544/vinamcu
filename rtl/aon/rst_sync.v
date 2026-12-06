// Reset synchronizer: async assert, sync de-assert.
// DFT: test_mode=1 -> output driven directly by the input pin path (controllable in scan).
module rst_sync (
  input  wire clk, rst_n_in, test_mode,
  output wire rst_n_out
);
  reg [1:0] q;
  always @(posedge clk or negedge rst_n_in)
    if (!rst_n_in) q <= 2'b00; else q <= {q[0], 1'b1};
  assign rst_n_out = test_mode ? rst_n_in : q[1];
endmodule
