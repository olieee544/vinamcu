// APB GPIO 16-bit. 0x0 OUT, 0x4 DIR (1=output), 0x8 IN (2-FF synchronized)
module apb_gpio (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  output reg  [15:0] gpio_out,
  output reg  [15:0] gpio_oe,
  input  wire [15:0] gpio_in
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  reg [15:0] s1, s2;
  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin gpio_out <= 0; gpio_oe <= 0; s1 <= 0; s2 <= 0; end
    else begin
      s1 <= gpio_in; s2 <= s1;
      if (PSEL & PENABLE & PWRITE & (PADDR[3:0] == 4'h0)) gpio_out <= PWDATA[15:0];
      if (PSEL & PENABLE & PWRITE & (PADDR[3:0] == 4'h4)) gpio_oe  <= PWDATA[15:0];
    end
  always @(*) case (PADDR[3:0])
    4'h0: PRDATA = {16'h0, gpio_out};
    4'h4: PRDATA = {16'h0, gpio_oe};
    4'h8: PRDATA = {16'h0, s2};
    default: PRDATA = 32'h0;
  endcase
endmodule
