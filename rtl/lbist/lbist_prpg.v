// VinaMCU Phase 7A -- LBIST pseudo-random pattern generator: 64-bit Galois LFSR + XOR phase shifter.
//   p(x) = x^64 + x^63 + x^61 + x^60 + 1 (primitive, checked by scripts/lbist_gen.py).  S' = x*S mod p.
//   load : parallel seed load (priority over adv); adv : advance one step; a zero state would lock up -> controller rejects seed 0.
//   ch   : NCH phase-shifted channels (first NCH of the generated 64), one per scan chain input.
module lbist_prpg #(parameter NCH = 32) (
  input  wire           clk, rst_n,
  input  wire           load,
  input  wire [63:0]    seed,
  input  wire           adv,
  output wire [NCH-1:0] ch,
  output wire [63:0]    state
);
  localparam [63:0] LOW = 64'h0000_0000_0000_0000 | (64'd1 << 63) | (64'd1 << 61) | (64'd1 << 60) | 64'd1;
  reg [63:0] s;
  always @(posedge clk or negedge rst_n)
    if (!rst_n)    s <= 64'd1;
    else if (load) s <= seed;
    else if (adv)  s <= {s[62:0], 1'b0} ^ (s[63] ? LOW : 64'd0);
  wire [63:0] ps;
  lbist_phase_shifter u_ps (.s(s), .ch(ps));
  assign ch = ps[NCH-1:0];
  assign state = s;
endmodule
