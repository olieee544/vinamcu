// APB system control. 0x0 CHIP_ID (R) = 0x56_4E_01_00 ("VN" rev 1.0)
// 0x4 SCRATCH (RW)  0x8 TEST_STATUS (RW): firmware writes 0x600D=pass / 0xBAD0|n=fail
module apb_sysctrl (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  output reg  [31:0] test_status
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  reg [31:0] scratch;
  wire wr = PSEL & PENABLE & PWRITE;
  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin scratch <= 0; test_status <= 0; end
    else begin
      if (wr && PADDR[3:0] == 4'h4) scratch     <= PWDATA;
      if (wr && PADDR[3:0] == 4'h8) test_status <= PWDATA;
    end
  always @(*) case (PADDR[3:0])
    4'h0: PRDATA = 32'h564E_0100;
    4'h4: PRDATA = scratch;
    4'h8: PRDATA = test_status;
    default: PRDATA = 32'h0;
  endcase
endmodule
