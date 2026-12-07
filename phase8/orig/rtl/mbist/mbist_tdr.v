// VinaMCU Phase 6B/6C -- JTAG test-data registers for MBIST (instructions MBIST_CTL=4'b0010, MBIST_STAT=4'b0011).
// tck domain: 32-bit CTL shift register (same layout as APB CTRL) and a 72-bit STAT capture register.
//   CTL : Capture-DR loads the current configuration (GO and KEY read 0); Update-DR latches the configuration.
//         If CTL[0]=GO and CTL[31:24]==8'hA5 a start request is raised ONE tck AFTER the configuration was latched
//         (so the quasi-static configuration is stable before the start toggle crosses into sys_clk).
//   STAT: read only; Capture-DR copies the sys_clk-registered status word (stat_r) into st_cap, Shift-DR then streams it
//         out LSB first through a bit counter (no shift register -> every tck flop is either a pure-tck value or a
//         "qualified capture" of a sys_clk flop with an enable from tck-domain control, which is what the project's CDC
//         checker (CDC-02) accepts).  BUSY (bit 0) goes through its own 2-FF synchroniser.
//         The other STAT bits are multi-bit and NOT synchronised individually: they are coherent only when BUSY=0
//         -> read STAT, require BUSY=0, otherwise read again.  (BUSY lags the data by >= 2 tck, so BUSY=0 means stable.)
// CDC: cfg (12 b, quasi-static) 2-FF per bit into sys_clk; start: toggle + 2-FF + edge detect (1-clk pulse);
//      BUSY: 2-FF into tck.  Assumption: a new Update-DR is >= ~5 tck after the previous one (always true for a JTAG master).
module mbist_tdr #(parameter STW = 72) (
  input  wire           tck, trst_n,
  input  wire           sys_clk, sys_rst_n,
  // TAP hooks (tck domain)
  input  wire           sel_ctl, sel_stat, st_cdr, st_shdr, st_udr, tdi,
  output wire           tdo_mb,
  // to subsystem (sys_clk domain)
  output wire [11:0]    cfg_sys,
  output wire           go_sys,
  // from subsystem (sys_clk domain, raw / combinational)
  input  wire [STW-1:0] stat_sys
);
  localparam [11:0] CFG_RST = 12'b0100_0000_0001;      // algo=1 (March C-), rep_en=1
  // ---------------- sys_clk domain: register the status word ----------------
  reg [STW-1:0] stat_r;
  always @(posedge sys_clk or negedge sys_rst_n)
    if (!sys_rst_n) stat_r <= {STW{1'b0}}; else stat_r <= stat_sys;

  // ---------------- tck domain ----------------
  reg [31:0]    ctl_sh;
  reg [STW-1:0] st_cap;
  reg [6:0]     st_cnt;
  reg           busy_s1, busy_s2;
  reg [11:0]    cfg_t;
  reg           go_pend, go_tog;
  always @(posedge tck or negedge trst_n)
    if (!trst_n) begin
      ctl_sh <= 32'd0; st_cap <= {STW{1'b0}}; st_cnt <= 7'd0; busy_s1 <= 1'b0; busy_s2 <= 1'b0;
      cfg_t <= CFG_RST; go_pend <= 1'b0; go_tog <= 1'b0;
    end else begin
      busy_s1 <= stat_r[0]; busy_s2 <= busy_s1;
      if (st_cdr) begin
        ctl_sh <= {19'd0, cfg_t, 1'b0};
        st_cap <= {stat_r[STW-1:1], busy_s2};
        st_cnt <= 7'd0;
      end
      if (st_shdr) begin
        if (sel_ctl)  ctl_sh <= {tdi, ctl_sh[31:1]};
        if (sel_stat && st_cnt != 7'd127) st_cnt <= st_cnt + 7'd1;
      end
      if (st_udr && sel_ctl) begin
        cfg_t <= ctl_sh[12:1];
        if (ctl_sh[0] && ctl_sh[31:24] == 8'hA5) go_pend <= 1'b1;
      end
      if (go_pend) begin go_tog <= ~go_tog; go_pend <= 1'b0; end
    end
  wire [127:0] st_ext = {{(128-STW){1'b0}}, st_cap};
  assign tdo_mb = sel_ctl ? ctl_sh[0] : st_ext[st_cnt];

  // ---------------- tck -> sys_clk ----------------
  reg [11:0] cfg_s1, cfg_s2;
  reg        tog_s1, tog_s2, tog_s3;
  always @(posedge sys_clk or negedge sys_rst_n)
    if (!sys_rst_n) begin cfg_s1 <= CFG_RST; cfg_s2 <= CFG_RST; tog_s1 <= 1'b0; tog_s2 <= 1'b0; tog_s3 <= 1'b0; end
    else begin cfg_s1 <= cfg_t; cfg_s2 <= cfg_s1; tog_s1 <= go_tog; tog_s2 <= tog_s1; tog_s3 <= tog_s2; end
  assign cfg_sys = cfg_s2;
  assign go_sys  = tog_s2 ^ tog_s3;
endmodule
