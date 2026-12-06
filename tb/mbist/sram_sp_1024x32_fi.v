// Fault-injecting model of the SRAM macro sram_sp_1024x32 (SIMULATION ONLY, same port behaviour + fi bus).
module sram_sp_1024x32_fi #(parameter NF = 6) (
  input  wire        CLK,
  input  wire        CEN,
  input  wire [3:0]  WEN,
  input  wire [9:0]  A,
  input  wire [31:0] D,
  output reg  [31:0] Q,
  input  wire [NF*32-1:0] fi
);
  wire [NF*32-1:0] fi_bus = fi;
  `include "fi_func.vh"
  reg [31:0] mem [0:1023];
  reg [31:0] nw; integer i;
  always @(posedge CLK)
    if (!CEN) begin
      if (&WEN) Q <= fi_apply(mem[A], {1'b0, A});
      else begin
        nw = mem[A];
        for (i = 0; i < 4; i = i + 1) if (!WEN[i]) nw[8*i +: 8] = D[8*i +: 8];
        mem[A] <= fi_tf(mem[A], nw, {1'b0, A});
      end
    end
endmodule
