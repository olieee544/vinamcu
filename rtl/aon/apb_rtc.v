// RTC (PD_AON). Counter runs on rtc_clk (32.768 kHz); APB registers on sys_clk.
// CDC scheme (both directions): toggle request/ack, 2-FF synchronized; multi-bit data is held
// stable by the sender and captured by the receiver with an enable from the synchronized toggle
// (recognised by the CDC checker as QUALIFIED capture).
// 0x0 WDATA   data for the next write command
// 0x4 WCMD    W: [1:0] target 0=CNT 1=ALARM 2=CTRL{[0]=EN,[1]=ALARM_CLR}  (ignored if busy)
// 0x8 STATUS  [0]=busy [1]=alarm (synchronized)
// 0xC SNAP    W: any value -> request counter snapshot
// 0x10 CNT    snapshot value (valid when busy=0)
module apb_rtc (
  input  wire        PCLK, PRESETn,         // sys_clk, AON reset
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  input  wire        rtc_clk, rtc_rst_n,
  output wire        alarm_sys              // alarm flag synchronized to sys_clk
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  wire wr = PSEL & PENABLE & PWRITE;

  // ---------------- sys_clk side ----------------
  reg [31:0] wdata_h, cnt_sys;
  reg [1:0]  wsel_h;
  reg        wreq_t, sreq_t;
  reg [1:0]  wack_s, sack_s, alarm_s;
  reg        sack_d;
  wire       wbusy = wreq_t ^ wack_s[1];
  wire       sbusy = sreq_t ^ sack_s[1];
  assign alarm_sys = alarm_s[1];

  // ---------------- rtc_clk side ----------------
  reg [31:0] cnt, alarm, wdata_r, snap;
  reg [1:0]  wsel_r;
  reg [1:0]  wreq_s, sreq_s;
  reg        wreq_d, sreq_d, wapply, wack_t, sack_t, en, alarm_flag;
  wire       wpulse = wreq_s[1] ^ wreq_d;
  wire       spulse = sreq_s[1] ^ sreq_d;

  always @(posedge PCLK or negedge PRESETn)
    if (!PRESETn) begin
      wdata_h <= 32'h0; wsel_h <= 2'd0; wreq_t <= 1'b0; sreq_t <= 1'b0; cnt_sys <= 32'h0;
      wack_s <= 2'b00; sack_s <= 2'b00; sack_d <= 1'b0; alarm_s <= 2'b00;
    end else begin
      wack_s  <= {wack_s[0], wack_t};                         // sync rtc -> sys
      sack_s  <= {sack_s[0], sack_t};
      alarm_s <= {alarm_s[0], alarm_flag};
      sack_d  <= sack_s[1];
      if (sack_s[1] ^ sack_d) cnt_sys <= snap;                // qualified capture
      if (wr && PADDR[4:0] == 5'h00 && !wbusy) wdata_h <= PWDATA;
      if (wr && PADDR[4:0] == 5'h04 && !wbusy) begin wsel_h <= PWDATA[1:0]; wreq_t <= ~wreq_t; end
      if (wr && PADDR[4:0] == 5'h0C && !sbusy) sreq_t <= ~sreq_t;
    end

  always @(posedge rtc_clk or negedge rtc_rst_n)
    if (!rtc_rst_n) begin
      cnt <= 32'h0; alarm <= 32'hFFFF_FFFF; wdata_r <= 32'h0; snap <= 32'h0; wsel_r <= 2'd0;
      wreq_s <= 2'b00; sreq_s <= 2'b00; wreq_d <= 1'b0; sreq_d <= 1'b0; wapply <= 1'b0;
      wack_t <= 1'b0; sack_t <= 1'b0; en <= 1'b0; alarm_flag <= 1'b0;
    end else begin
      wreq_s <= {wreq_s[0], wreq_t};                          // sync sys -> rtc
      sreq_s <= {sreq_s[0], sreq_t};
      wreq_d <= wreq_s[1];
      sreq_d <= sreq_s[1];
      wapply <= wpulse;
      if (wpulse) begin wdata_r <= wdata_h; wsel_r <= wsel_h; end   // qualified capture
      if (spulse) begin snap <= cnt; sack_t <= ~sack_t; end
      if (wapply && wsel_r == 2'd0)      cnt <= wdata_r;
      else if (en)                       cnt <= cnt + 32'd1;
      if (wapply && wsel_r == 2'd1)      alarm <= wdata_r;
      if (wapply && wsel_r == 2'd2)      en <= wdata_r[0];
      if (wapply && wsel_r == 2'd2 && wdata_r[1]) alarm_flag <= 1'b0;
      else if (en && cnt == alarm)       alarm_flag <= 1'b1;
      if (wapply) wack_t <= ~wack_t;
    end

  always @(*) begin
    case (PADDR[4:0])
      5'h00:   PRDATA = wdata_h;
      5'h08:   PRDATA = {30'h0, alarm_sys, wbusy | sbusy};
      5'h10:   PRDATA = cnt_sys;
      default: PRDATA = 32'h0;
    endcase
  end
endmodule
