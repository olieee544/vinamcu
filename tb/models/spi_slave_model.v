// TB model (synthesizable, sys_clk oversampling): SPI slave, all 4 modes.
// Mode is taken from a "strap" (firmware writes it to GPIO[3:2] before each transfer).
// Response byte = 0x96 ^ mode. Expected master byte = 0x3A + mode -> ok_mask[mode].
module spi_slave_model (
  input  wire clk, rst_n,
  input  wire sclk, mosi, cs_n,
  input  wire [1:0] mode,
  output reg  miso,
  output reg  [3:0] ok_mask,
  output reg  [7:0] last_rx
);
  wire cpol = mode[1], cpha = mode[0];
  reg sclk_d, cs_d; reg [7:0] tx, rx;
  wire edge_ = (sclk != sclk_d) && !cs_n;
  wire lead  = edge_ && (sclk != cpol);
  wire trail = edge_ && (sclk == cpol);
  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin sclk_d <= 0; cs_d <= 1; tx <= 0; rx <= 0; miso <= 0; ok_mask <= 0; last_rx <= 0; end
    else begin
      sclk_d <= sclk; cs_d <= cs_n;
      if (cs_d && !cs_n) begin                       // CS falling
        tx <= 8'h96 ^ {6'b0, mode}; rx <= 8'h00;
        if (!cpha) miso <= 1'b1;                           // bit7 of (0x96^mode) = 1
      end else if (!cs_d && cs_n) begin              // CS rising -> check
        last_rx <= rx;
        if (rx == 8'h3A + {6'b0, mode}) ok_mask[mode] <= 1'b1;
      end else if (!cpha) begin
        if (lead)  rx <= {rx[6:0], mosi};
        if (trail) begin miso <= tx[6]; tx <= {tx[6:0], 1'b0}; end
      end else begin
        if (lead)  begin miso <= tx[7]; tx <= {tx[6:0], 1'b0}; end
        if (trail) rx <= {rx[6:0], mosi};
      end
    end
endmodule
