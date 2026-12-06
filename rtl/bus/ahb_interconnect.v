// AHB-Lite 1 master -> 4 slaves: decoder + response mux (+ default slave)
// S0 FLASH 0x0000_0000-0x0000_3FFF  S1 SRAM0 0x2000_0000-0x2000_0FFF
// S2 SRAM1 0x2000_1000-0x2000_1FFF  S3 APB  0x4000_0000-0x4000_FFFF
module ahb_interconnect (
  input  wire        clk, rst_n,
  input  wire [31:0] HADDR,
  input  wire [1:0]  HTRANS,
  output reg  [31:0] HRDATA,
  output reg         HREADY,
  output reg         HRESP,
  output wire [3:0]  HSEL,
  input  wire [31:0] HRDATA_S0, HRDATA_S1, HRDATA_S2, HRDATA_S3,
  input  wire [3:0]  HREADYOUT_S,
  input  wire [3:0]  HRESP_S
);
  wire s0 = (HADDR[31:14] == 18'h00000);
  wire s1 = (HADDR[31:12] == 20'h20000);
  wire s2 = (HADDR[31:12] == 20'h20001);
  wire s3 = (HADDR[31:16] == 16'h4000);
  assign HSEL = {s3, s2, s1, s0};
  wire sdef = ~|HSEL;

  // default slave: 2-cycle ERROR response for unmapped NONSEQ
  reg [1:0] def_st;
  always @(posedge clk or negedge rst_n)
    if (!rst_n) def_st <= 2'd0;
    else case (def_st)
      2'd0: if (HREADY && sdef && HTRANS[1]) def_st <= 2'd1;
      2'd1: def_st <= 2'd2;
      default: def_st <= 2'd0;
    endcase

  // data-phase select register
  reg [4:0] dsel;
  always @(posedge clk or negedge rst_n)
    if (!rst_n)       dsel <= 5'b00000;
    else if (HREADY)  dsel <= {sdef, HSEL};

  always @(*) begin
    HRDATA = 32'h0; HREADY = 1'b1; HRESP = 1'b0;
    case (1'b1)
      dsel[0]: begin HRDATA = HRDATA_S0; HREADY = HREADYOUT_S[0]; HRESP = HRESP_S[0]; end
      dsel[1]: begin HRDATA = HRDATA_S1; HREADY = HREADYOUT_S[1]; HRESP = HRESP_S[1]; end
      dsel[2]: begin HRDATA = HRDATA_S2; HREADY = HREADYOUT_S[2]; HRESP = HRESP_S[2]; end
      dsel[3]: begin HRDATA = HRDATA_S3; HREADY = HREADYOUT_S[3]; HRESP = HRESP_S[3]; end
      dsel[4]: begin HRDATA = 32'hDEADBEEF; HREADY = (def_st == 2'd2); HRESP = (def_st != 2'd0); end
      default: ;
    endcase
  end
endmodule
