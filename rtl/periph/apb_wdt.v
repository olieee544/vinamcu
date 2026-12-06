// APB watchdog (core domain). Once enabled it can only be stopped by reset.
// 0x0 LOAD  reload value   0x4 CTRL [0]=EN (write-1-only)   0x8 KICK: write 0x5A5AA5A5 reloads
// 0xC COUNT (R)   timeout -> 1-cycle wdt_timeout pulse to the AON reset controller
module apb_wdt (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  output reg         wdt_timeout
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  wire wr = PSEL & PENABLE & PWRITE;
  reg [31:0] load, count; reg en;
  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin load <= 32'h000F_FFFF; count <= 32'h000F_FFFF; en <= 1'b0; wdt_timeout <= 1'b0; end
    else begin
      wdt_timeout <= 1'b0;
      if (wr && PADDR[3:0] == 4'h0) load <= PWDATA;
      if (wr && PADDR[3:0] == 4'h4 && PWDATA[0]) begin en <= 1'b1; count <= load; end
      else if (wr && PADDR[3:0] == 4'h8 && PWDATA == 32'h5A5A_A5A5) count <= load;
      else if (en) begin
        if (count == 32'd0) begin wdt_timeout <= 1'b1; count <= load; end
        else count <= count - 32'd1;
      end
    end
  always @(*) begin
    case (PADDR[3:0])
      4'h0:    PRDATA = load;
      4'h4:    PRDATA = {31'h0, en};
      4'hC:    PRDATA = count;
      default: PRDATA = 32'h0;
    endcase
  end
endmodule
