// Spare-column storage of one SRAM bank: single-port synchronous 1024 x 1 -- BEHAVIOURAL MODEL (simulation).
// Synthesis sees the blackbox in macros_bb.v (hard macro, same treatment as sram_sp_1024x32).
// NOT parameterised on purpose: Yosys renames parameterised black boxes ($paramod\...), which would hide them from the
// per-type macro handling of xbound_insert / LEC expose / ATPG model scripts.
// CEN=0 enables; WEN=0 writes D; WEN=1 reads (Q updates only on read).
module sram_col_1024x1 (
  input  wire       CLK,
  input  wire       CEN,      // active low
  input  wire       WEN,      // active low
  input  wire [9:0] A,
  input  wire       D,
  output reg        Q
);
  reg mem [0:1023];
  always @(posedge CLK)
    if (!CEN) begin
      if (WEN) Q <= mem[A];
      else     mem[A] <= D;
    end
endmodule
