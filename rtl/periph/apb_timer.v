// APB 32-bit timer. 0x0 CTRL [0]=en [1]=auto_reload  0x4 COUNT (R/W)
// 0x8 CMP  0xC STATUS [0]=match (write 1 to clear). irq = match
module apb_timer (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  output wire        irq
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  reg [1:0] ctrl; reg [31:0] cnt, cmp; reg match;
  wire wr = PSEL & PENABLE & PWRITE;
  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin ctrl <= 0; cnt <= 0; cmp <= 32'hFFFF_FFFF; match <= 0; end
    else begin
      if (wr && PADDR[3:0] == 4'h0) ctrl <= PWDATA[1:0];
      if (wr && PADDR[3:0] == 4'h8) cmp  <= PWDATA;
      if (wr && PADDR[3:0] == 4'hC && PWDATA[0]) match <= 1'b0;
      if (wr && PADDR[3:0] == 4'h4) cnt <= PWDATA;
      else if (ctrl[0]) begin
        if (cnt == cmp) begin match <= 1'b1; cnt <= ctrl[1] ? 32'h0 : cnt + 1; end
        else cnt <= cnt + 1;
      end
    end
  assign irq = match;
  always @(*) case (PADDR[3:0])
    4'h0: PRDATA = {30'h0, ctrl};
    4'h4: PRDATA = cnt;
    4'h8: PRDATA = cmp;
    4'hC: PRDATA = {31'h0, match};
    default: PRDATA = 32'h0;
  endcase
endmodule
