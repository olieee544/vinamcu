// APB I2C master (byte-command level), open-drain, supports clock stretching.
// 0x0 DIV    [15:0] quarter-bit period in clk cycles (min 4)
// 0x4 CMD    W (one per write, ignored if busy): [0]=START [1]=STOP [2]=WRITE [3]=READ [4]=NACK (for READ)
// 0x8 DATA   W: byte for WRITE   R: byte received by READ
// 0xC STATUS [0]=busy [1]=rx_nack (ack bit seen after WRITE was 1)
// Pads: *_oe=1 pulls line low; *_i = line level (asynchronous -> 2-FF sync).
module apb_i2c (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  output wire        scl_oe, sda_oe,
  input  wire        scl_i, sda_i
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  wire wr = PSEL & PENABLE & PWRITE;

  localparam S_IDLE = 2'd0, S_START = 2'd1, S_STOP = 2'd2, S_XFER = 2'd3;
  reg [1:0]  st, q;
  reg [15:0] div, cnt;
  reg [7:0]  tx_byte, rx_data;
  reg [8:0]  sh, rxsh;
  reg [3:0]  bitn;
  reg        rd_mode, rx_nack, scl_o, sda_o;
  reg [1:0]  scl_s, sda_s;                                     // 2-FF synchronizers

  assign scl_oe = ~scl_o;
  assign sda_oe = ~sda_o;
  wire busy = (st != S_IDLE);
  wire tick = (cnt == div);

  always @(posedge PCLK or negedge PRESETn) begin
    if (!PRESETn) begin
      st <= S_IDLE; q <= 2'd0; div <= 16'd63; cnt <= 16'd0; tx_byte <= 8'd0; rx_data <= 8'd0;
      sh <= 9'h1FF; rxsh <= 9'd0; bitn <= 4'd0; rd_mode <= 1'b0; rx_nack <= 1'b0;
      scl_o <= 1'b1; sda_o <= 1'b1; scl_s <= 2'b11; sda_s <= 2'b11;
    end else begin
      scl_s <= {scl_s[0], scl_i};
      sda_s <= {sda_s[0], sda_i};
      if (wr && PADDR[3:0] == 4'h0) div <= (PWDATA[15:0] < 16'd4) ? 16'd4 : PWDATA[15:0];
      if (wr && PADDR[3:0] == 4'h8) tx_byte <= PWDATA[7:0];
      if (st == S_IDLE) begin
        cnt <= 16'd0; q <= 2'd0; bitn <= 4'd0;
        if (wr && PADDR[3:0] == 4'h4) begin
          if      (PWDATA[0]) st <= S_START;
          else if (PWDATA[1]) st <= S_STOP;
          else if (PWDATA[2]) begin st <= S_XFER; rd_mode <= 1'b0; sh <= {tx_byte, 1'b1}; end
          else if (PWDATA[3]) begin st <= S_XFER; rd_mode <= 1'b1; sh <= {8'hFF, PWDATA[4]}; end
        end
      end else if (!tick) begin
        cnt <= cnt + 16'd1;
      end else if (q == 2'd2 && !scl_s[1]) begin
        // clock stretching: slave holds SCL low -> wait
      end else begin
        cnt <= 16'd0;
        q   <= q + 2'd1;
        case (st)
          S_START: case (q)
            2'd0: sda_o <= 1'b1;
            2'd1: scl_o <= 1'b1;
            2'd2: sda_o <= 1'b0;
            default: begin scl_o <= 1'b0; st <= S_IDLE; end
          endcase
          S_STOP: case (q)
            2'd0: sda_o <= 1'b0;
            2'd1: scl_o <= 1'b1;
            2'd2: sda_o <= 1'b1;
            default: st <= S_IDLE;
          endcase
          default: case (q)                                    // S_XFER: 9 bit slots
            2'd0: sda_o <= sh[8];
            2'd1: scl_o <= 1'b1;
            2'd2: rxsh  <= {rxsh[7:0], sda_s[1]};
            default: begin
              scl_o <= 1'b0;
              sh    <= {sh[7:0], 1'b1};
              if (bitn == 4'd8) begin
                st <= S_IDLE; sda_o <= 1'b1;
                if (rd_mode) rx_data <= rxsh[8:1];
                else         rx_nack <= rxsh[0];
              end else bitn <= bitn + 4'd1;
            end
          endcase
        endcase
      end
    end
  end

  always @(*) begin
    case (PADDR[3:0])
      4'h0:    PRDATA = {16'h0, div};
      4'h8:    PRDATA = {24'h0, rx_data};
      4'hC:    PRDATA = {30'h0, rx_nack, busy};
      default: PRDATA = 32'h0;
    endcase
  end
endmodule
