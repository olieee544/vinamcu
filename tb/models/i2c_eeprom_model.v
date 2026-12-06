// TB model (synthesizable, sys_clk oversampling): I2C EEPROM slave, 7-bit address 0x50,
// 256 bytes, 1-byte word address, auto-increment. Drives SDA low only (open drain).
// bitn counts SCL rising edges inside a byte: 1..8 = data bits, 9 = ACK clock.
module i2c_eeprom_model #(parameter [6:0] ADDR = 7'h50) (
  input  wire clk, rst_n,
  input  wire scl, sda,
  output reg  sda_low
);
  localparam IDLE = 3'd0, A = 3'd1, REG = 3'd2, WR = 3'd3, RD = 3'd4;
  reg [7:0] mem [0:255];
  reg [2:0] st; reg [3:0] bitn; reg [7:0] sh, ptr, txb; reg rw, mack, scl_d, sda_d;
  wire start = scl && scl_d && sda_d && !sda;
  wire stop  = scl && scl_d && !sda_d && sda;
  wire rise  = scl && !scl_d;
  wire fall  = !scl && scl_d;
  wire rx_st = (st == A) || (st == REG) || (st == WR);
  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin
      st <= IDLE; bitn <= 0; sh <= 0; ptr <= 0; txb <= 0; rw <= 0; mack <= 1; sda_low <= 0;
      scl_d <= 1; sda_d <= 1;
    end else begin
      scl_d <= scl; sda_d <= sda;
      if (start) begin st <= A; bitn <= 0; sh <= 0; sda_low <= 0; end
      else if (stop) begin st <= IDLE; bitn <= 0; sda_low <= 0; end
      else if (rise && st != IDLE) begin
        if (bitn < 8) begin
          bitn <= bitn + 1;
          if (rx_st) sh <= {sh[6:0], sda};
        end else begin
          bitn <= 9;
          if (st == RD) mack <= sda;
        end
      end else if (fall && st != IDLE) begin
        if (rx_st) begin
          if (bitn == 8) begin                               // 8 bits received -> ACK?
            case (st)
              A:   if (sh[7:1] == ADDR) begin sda_low <= 1; rw <= sh[0]; end else st <= IDLE;
              REG: begin ptr <= sh; sda_low <= 1; end
              default: begin mem[ptr] <= sh; ptr <= ptr + 1; sda_low <= 1; end
            endcase
          end else if (bitn == 9) begin                      // end of ACK clock
            sda_low <= 0; bitn <= 0; sh <= 0;
            if (st == A) begin
              if (rw) begin st <= RD; txb <= mem[ptr]; sda_low <= ~mem[ptr][7]; end
              else st <= REG;
            end else if (st == REG) st <= WR;
          end
        end else begin                                       // RD: slave transmits
          if (bitn >= 1 && bitn <= 7) sda_low <= ~txb[7 - bitn[2:0]];
          else if (bitn == 8) sda_low <= 0;                  // release for master ACK
          else if (bitn == 9) begin
            bitn <= 0;
            if (!mack) begin ptr <= ptr + 1; txb <= mem[ptr + 8'd1]; sda_low <= ~mem[ptr + 8'd1][7]; end
            else begin st <= IDLE; sda_low <= 0; end
          end
        end
      end
    end
endmodule
