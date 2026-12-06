// VinaMCU Phase 7A -- multiple-input signature register (Galois), W in {8,16,32,64}, NIN <= W inputs (input i -> stage i).
//   M' = (M << 1) ^ (M[W-1] ? POLY : 0) ^ din.   Aliasing probability of an error stream ~ 2^-W (single-bit errors never alias).
//   clr has priority over en.  Polynomials are verified primitive by scripts/lbist_gen.py.
module lbist_misr #(parameter W = 32, NIN = 32) (
  input  wire           clk, rst_n,
  input  wire           clr, en,
  input  wire [NIN-1:0] din,
  output wire [W-1:0]   sig
);
  localparam [W-1:0] POLY = (W == 8)  ? 8'h1D :
                            (W == 16) ? 16'hA011 :
                            (W == 32) ? 32'h0040_0007 :
                                        ((64'd1 << 63) | (64'd1 << 61) | (64'd1 << 60) | 64'd1);
  reg [W-1:0] m;
  wire [W-1:0] din_x = {{(W-NIN){1'b0}}, din};
  always @(posedge clk or negedge rst_n)
    if (!rst_n)   m <= {W{1'b0}};
    else if (clr) m <= {W{1'b0}};
    else if (en)  m <= {m[W-2:0], 1'b0} ^ (m[W-1] ? POLY : {W{1'b0}}) ^ din_x;
  assign sig = m;
endmodule
