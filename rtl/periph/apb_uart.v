// APB UART 8N1. Regs: 0x0 DATA (W: tx byte, R: rx byte & clear rx_valid)
// 0x4 STATUS [0]=tx_busy [1]=rx_valid [2]=rx_overrun   0x8 BAUDDIV (clk/baud, >=4)
module apb_uart (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  output reg         uart_tx,
  input  wire        uart_rx
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  wire wr = PSEL & PENABLE & PWRITE;
  wire rd = PSEL & PENABLE & ~PWRITE;

  reg [15:0] div;
  // ---------------- TX ----------------
  reg [9:0] tx_sh; reg [3:0] tx_bit; reg [15:0] tx_cnt; reg tx_busy;
  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin
      div <= 16'd434; tx_sh <= 10'h3FF; tx_bit <= 0; tx_cnt <= 0; tx_busy <= 1'b0; uart_tx <= 1'b1;
    end else begin
      if (wr && PADDR[3:0] == 4'h8) div <= (PWDATA[15:0] < 16'd4) ? 16'd4 : PWDATA[15:0];
      if (wr && PADDR[3:0] == 4'h0 && !tx_busy) begin
        tx_sh <= {1'b1, PWDATA[7:0], 1'b0}; tx_bit <= 4'd0; tx_cnt <= 16'd0; tx_busy <= 1'b1;
      end else if (tx_busy) begin
        uart_tx <= tx_sh[0];
        if (tx_cnt == div - 1) begin
          tx_cnt <= 0; tx_sh <= {1'b1, tx_sh[9:1]};
          if (tx_bit == 4'd9) tx_busy <= 1'b0; else tx_bit <= tx_bit + 1'b1;
        end else tx_cnt <= tx_cnt + 1'b1;
      end else uart_tx <= 1'b1;
    end
  // ---------------- RX ----------------
  reg [1:0] rx_sync; reg [7:0] rx_sh, rx_data; reg [3:0] rx_bit; reg [15:0] rx_cnt;
  reg rx_act, rx_valid, rx_ovr;
  wire rxd = rx_sync[1];
  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin
      rx_sync <= 2'b11; rx_sh <= 0; rx_data <= 0; rx_bit <= 0; rx_cnt <= 0;
      rx_act <= 0; rx_valid <= 0; rx_ovr <= 0;
    end else begin
      rx_sync <= {rx_sync[0], uart_rx};
      if (rd && PADDR[3:0] == 4'h0) begin rx_valid <= 1'b0; rx_ovr <= 1'b0; end
      if (!rx_act) begin
        if (!rxd) begin rx_act <= 1'b1; rx_cnt <= {1'b0, div[15:1]}; rx_bit <= 0; end // mid start bit
      end else if (rx_cnt == div - 1) begin
        rx_cnt <= 0;
        if (rx_bit == 0 && rxd) rx_act <= 1'b0;                 // false start
        else if (rx_bit == 4'd9) begin
          rx_act <= 1'b0;
          if (rxd) begin rx_data <= rx_sh; rx_ovr <= rx_valid; rx_valid <= 1'b1; end
        end else begin
          if (rx_bit != 0) rx_sh <= {rxd, rx_sh[7:1]};
          rx_bit <= rx_bit + 1'b1;
        end
      end else rx_cnt <= rx_cnt + 1'b1;
    end

  always @(*) case (PADDR[3:0])
    4'h0: PRDATA = {24'h0, rx_data};
    4'h4: PRDATA = {29'h0, rx_ovr, rx_valid, tx_busy};
    4'h8: PRDATA = {16'h0, div};
    default: PRDATA = 32'h0;
  endcase
endmodule
