// Blackbox views of the hard macros (used by synthesis, LEC and STA).
(* blackbox *)
module sram_sp_1024x32 (
  input  wire        CLK,
  input  wire        CEN,
  input  wire [3:0]  WEN,
  input  wire [9:0]  A,
  input  wire [31:0] D,
  output wire [31:0] Q
);
endmodule

(* blackbox *)
module flash_rom_4096x32 #(parameter INIT_FILE = "") (
  input  wire        CLK,
  input  wire        CEN,
  input  wire [11:0] A,
  output wire [31:0] Q
);
endmodule

// Phase 6B: spare-column storage of one SRAM bank (instantiated inside ahb_sram_mb as u_scol).
(* blackbox *)
module sram_col_1024x1 (
  input  wire       CLK,
  input  wire       CEN,
  input  wire       WEN,
  input  wire [9:0] A,
  input  wire       D,
  output wire       Q
);
endmodule
