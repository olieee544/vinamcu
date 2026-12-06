// APB SPI master, 8-bit, MSB first, modes 0..3, software-controlled CS.
// 0x0 CTRL [1:0]=MODE (bit1=CPOL, bit0=CPHA, standard numbering) [15:8]=HALFDIV (SCLK half period = HALFDIV+1 clk, min 1)
// 0x4 DATA  W: start transfer (ignored if busy)  R: last received byte
// 0x8 STATUS [0]=busy
// 0xC CS    [0]=1 -> cs_n low (asserted)
// DFT: SCLK is a registered DATA output; never used as an internal clock.
//      MISO is source-synchronous to SCLK (generated from sys_clk) -> sys_clk domain.
module apb_spi (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  output reg         sclk,
  output reg         mosi,
  output wire        cs_n,
  input  wire        miso
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  wire wr = PSEL & PENABLE & PWRITE;

  reg       cpol, cpha, cs_r, busy;
  reg [7:0] halfdiv, div_cnt, sh_tx, sh_rx, rx_data;
  reg [3:0] edge_cnt;
  assign cs_n = ~cs_r;

  wire leading = ~edge_cnt[0];                 // even edge index = leading edge
  wire sample  = cpha ? ~leading : leading;
  wire last    = (edge_cnt == 4'd15);

  always @(posedge PCLK or negedge PRESETn) begin
    if (!PRESETn) begin
      cpol <= 1'b0; cpha <= 1'b0; cs_r <= 1'b0; busy <= 1'b0; halfdiv <= 8'd3;
      div_cnt <= 8'd0; sh_tx <= 8'd0; sh_rx <= 8'd0; rx_data <= 8'd0; edge_cnt <= 4'd0;
      sclk <= 1'b0; mosi <= 1'b0;
    end else begin
      if (wr && PADDR[3:0] == 4'h0 && !busy) begin
        cpha <= PWDATA[0]; cpol <= PWDATA[1];
        halfdiv <= (PWDATA[15:8] == 8'd0) ? 8'd1 : PWDATA[15:8];
        sclk <= PWDATA[1];                                    // idle level = CPOL
      end
      if (wr && PADDR[3:0] == 4'hC) cs_r <= PWDATA[0];
      if (wr && PADDR[3:0] == 4'h4 && !busy) begin
        busy <= 1'b1; edge_cnt <= 4'd0; div_cnt <= 8'd0; sh_tx <= PWDATA[7:0]; sclk <= cpol;
        if (!cpha) mosi <= PWDATA[7];                         // CPHA=0: data valid before 1st edge
      end else if (busy) begin
        if (div_cnt == halfdiv) begin
          div_cnt <= 8'd0;
          sclk    <= ~sclk;
          if (last) rx_data <= sample ? {sh_rx[6:0], miso} : sh_rx;
          if (sample) begin
            sh_rx <= {sh_rx[6:0], miso};
          end else if (cpha) begin                            // CPHA=1: drive on leading edge
            mosi <= sh_tx[7]; sh_tx <= {sh_tx[6:0], 1'b0};
          end else if (!last) begin                           // CPHA=0: drive on trailing edge
            mosi <= sh_tx[6]; sh_tx <= {sh_tx[6:0], 1'b0};
          end
          if (last) busy <= 1'b0;
          edge_cnt <= edge_cnt + 4'd1;
        end else div_cnt <= div_cnt + 8'd1;
      end
    end
  end

  always @(*) begin
    case (PADDR[3:0])
      4'h0:    PRDATA = {16'h0, halfdiv, 6'h0, cpol, cpha};
      4'h4:    PRDATA = {24'h0, rx_data};
      4'h8:    PRDATA = {31'h0, busy};
      4'hC:    PRDATA = {31'h0, cs_r};
      default: PRDATA = 32'h0;
    endcase
  end
endmodule
