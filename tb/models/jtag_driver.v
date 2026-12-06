// TB model (synthesizable, sys_clk based): JTAG master running a fixed test sequence:
//  1) TLR, read IDCODE (32 bits)  2) load IR=BYPASS, capture IR value  3) shift 8 bits via BYPASS
// TCK period = 8 sys_clk. TMS/TDI change on TCK falling, TDO sampled on TCK rising.
module jtag_driver #(parameter [31:0] EXP_ID = 32'h1564_E001) (
  input  wire clk, rst_n,
  output reg  tck, tms, tdi, trst_n,
  input  wire tdo,
  output reg  done,
  output reg  [31:0] idcode,
  output reg  [3:0]  ir_cap,
  output reg  [7:0]  byp,
  output wire ok
);
  localparam [7:0] PAT = 8'hA5;
  reg [2:0] ph; reg [6:0] i; reg smp; reg [1:0] grp; reg [3:0] wait_c;
  assign ok = done && (idcode == EXP_ID) && (ir_cap == 4'b0001) && (byp == {PAT[6:0], 1'b0});
  // step table: {tms, tdi, sample, group}
  reg n_tms, n_tdi, n_smp; reg [1:0] n_grp;
  always @(*) begin
    n_tms = 0; n_tdi = 0; n_smp = 0; n_grp = 0;
    if      (i <= 4)  n_tms = 1;                                  // Test-Logic-Reset
    else if (i == 5)  n_tms = 0;                                  // RTI
    else if (i == 6)  n_tms = 1;                                  // Select-DR
    else if (i <= 8)  n_tms = 0;                                  // Capture-DR, Shift-DR
    else if (i <= 40) begin n_tms = (i == 40); n_smp = 1; n_grp = 0; end   // 32 bits IDCODE
    else if (i == 41) n_tms = 1;                                  // Update-DR
    else if (i == 42) n_tms = 0;                                  // RTI
    else if (i <= 44) n_tms = 1;                                  // Select-DR, Select-IR
    else if (i <= 46) n_tms = 0;                                  // Capture-IR, Shift-IR
    else if (i <= 50) begin n_tms = (i == 50); n_tdi = 1; n_smp = 1; n_grp = 1; end // IR=1111
    else if (i == 51) n_tms = 1;                                  // Update-IR
    else if (i == 52) n_tms = 0;                                  // RTI
    else if (i == 53) n_tms = 1;                                  // Select-DR
    else if (i <= 55) n_tms = 0;                                  // Capture-DR, Shift-DR
    else if (i <= 63) begin n_tms = (i == 63); n_tdi = PAT[i - 56]; n_smp = 1; n_grp = 2; end
    else if (i == 64) n_tms = 1;                                  // Update-DR
    else              n_tms = 0;                                  // RTI
  end
  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin
      tck <= 0; tms <= 1; tdi <= 0; trst_n <= 0; done <= 0; idcode <= 0; ir_cap <= 0; byp <= 0;
      ph <= 0; i <= 0; smp <= 0; grp <= 0; wait_c <= 0;
    end else if (wait_c != 4'hF) begin
      wait_c <= wait_c + 1; if (wait_c == 4'h8) trst_n <= 1;
    end else if (!done) begin
      ph <= ph + 1;
      if (ph == 0) begin tck <= 0; tms <= n_tms; tdi <= n_tdi; smp <= n_smp; grp <= n_grp; end
      if (ph == 4) begin
        tck <= 1;
        if (smp) case (grp)
          2'd0: idcode <= {tdo, idcode[31:1]};
          2'd1: ir_cap <= {tdo, ir_cap[3:1]};
          default: byp <= {tdo, byp[7:1]};
        endcase
      end
      if (ph == 7) begin if (i == 65) done <= 1; else i <= i + 1; end
    end
endmodule
