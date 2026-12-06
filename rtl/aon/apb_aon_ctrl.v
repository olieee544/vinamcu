// APB AON control (PD_AON, reset by POR only -> survives WDT/standby).
// 0x00 RST_CAUSE [0]=POR [1]=WDT [2]=STBY_WAKE   (W1C)
// 0x04 PMU_CTRL  W: 0x5AFE0001 -> enter STANDBY  R: {pwr_en, iso_en}
// 0x08 WAKE_EN   [0]=RTC alarm [1]=WKUP pin
// 0x10..0x1C BKP0..BKP3 backup registers
module apb_aon_ctrl (
  input  wire        PCLK, PRESETn,
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  input  wire        evt_wdt, evt_stby,
  input  wire        pwr_en_sts, iso_en_sts,
  output reg         stby_req,
  output reg  [1:0]  wake_en
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  wire wr = PSEL & PENABLE & PWRITE;
  reg [2:0] cause; reg [31:0] bkp0, bkp1, bkp2, bkp3;
  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin
      cause <= 3'b001; stby_req <= 1'b0; wake_en <= 2'b00;
      bkp0 <= 32'h0; bkp1 <= 32'h0; bkp2 <= 32'h0; bkp3 <= 32'h0;
    end else begin
      stby_req <= wr && (PADDR[4:0] == 5'h04) && (PWDATA == 32'h5AFE_0001);
      cause <= (cause & ~((wr && PADDR[4:0] == 5'h00) ? PWDATA[2:0] : 3'b000))
               | {evt_stby, evt_wdt, 1'b0};
      if (wr && PADDR[4:0] == 5'h08) wake_en <= PWDATA[1:0];
      if (wr && PADDR[4:0] == 5'h10) bkp0 <= PWDATA;
      if (wr && PADDR[4:0] == 5'h14) bkp1 <= PWDATA;
      if (wr && PADDR[4:0] == 5'h18) bkp2 <= PWDATA;
      if (wr && PADDR[4:0] == 5'h1C) bkp3 <= PWDATA;
    end
  always @(*) begin
    case (PADDR[4:0])
      5'h00:   PRDATA = {29'h0, cause};
      5'h04:   PRDATA = {30'h0, pwr_en_sts, iso_en_sts};
      5'h08:   PRDATA = {30'h0, wake_en};
      5'h10:   PRDATA = bkp0;
      5'h14:   PRDATA = bkp1;
      5'h18:   PRDATA = bkp2;
      5'h1C:   PRDATA = bkp3;
      default: PRDATA = 32'h0;
    endcase
  end
endmodule
