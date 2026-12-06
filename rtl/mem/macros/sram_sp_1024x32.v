// Single-port synchronous SRAM 1024 x 32 with byte write mask -- BEHAVIOURAL MODEL (simulation).
// Synthesis sees the blackbox in macros_bb.v (hard macro, e.g. OpenRAM / DFFRAM in Phase 9).
// One access per clock: CEN=0 enables; WEN[i]=0 writes byte i; WEN=4'hF reads (Q updates only on read).
module sram_sp_1024x32 (
  input  wire        CLK,
  input  wire        CEN,      // active low
  input  wire [3:0]  WEN,      // active low byte write enables
  input  wire [9:0]  A,
  input  wire [31:0] D,
  output reg  [31:0] Q
);
  reg [31:0] mem [0:1023];
  integer i;
  always @(posedge CLK)
    if (!CEN) begin
      if (&WEN) Q <= mem[A];
      else for (i = 0; i < 4; i = i + 1)
        if (!WEN[i]) mem[A][8*i +: 8] <= D[8*i +: 8];
    end
endmodule
