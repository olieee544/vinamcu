// Embedded flash array 4096 x 32, synchronous read -- BEHAVIOURAL MODEL (simulation only).
// Sky130 has no open flash macro: synthesis sees the blackbox in macros_bb.v.
module flash_rom_4096x32 #(parameter INIT_FILE = "fw/firmware.hex") (
  input  wire        CLK,
  input  wire        CEN,      // active low
  input  wire [11:0] A,
  output reg  [31:0] Q
);
  reg [31:0] mem [0:4095];
  initial $readmemh(INIT_FILE, mem);
  always @(posedge CLK) if (!CEN) Q <= mem[A];
endmodule
