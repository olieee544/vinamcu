// VinaMCU Phase 8B -- JTAG test-data registers for MBIST, ALWAYS-ON half (PD_AON).  tck domain + 2-FF synchronisers of the core status.
// Split of the Phase 6B/6C mbist_tdr (which mixed tck flops reset by trst_n with sys_clk flops reset by rst_core_n in ONE module): this half has NO PD_CORE state.
//   MBIST_CTL  : 32-bit shift register, same layout as the APB CTRL register; Capture-DR loads the configuration, Update-DR latches it, GO with KEY 0xA5 raises a
//                start toggle ONE tck after the configuration was latched.  The configuration cfg_t and the toggle live HERE (always on): they survive STANDBY.
//   MBIST_STAT : 72-bit read-only, captured at Capture-DR from the PD_CORE status register (mbist_tdr_core.stat_c, isolated, clamp 0 while the core is off) and
//                streamed LSB first.  Bit 0 (BUSY) has its own 2-FF synchroniser.
//                Phase 8B: bit 70 = CORE_NA ("core not available": PD_CORE unpowered, isolated, or in reset).  While CORE_NA = 1 every other STAT field is 0
//                (clamped) and must be ignored.  Bit 71 stays reserved (0).
//   CORE_NA    : core_na_d (combinational in the top, from the always-on PMU / reset signals) is registered on sys_clk by core_na_r (reset by the always-on reset, reset value 1)
//                and then goes through a 2-FF synchroniser into tck (same pattern as BUSY, so the CDC checker accepts it).
// Behaviour with the core powered is identical to mbist_tdr of Phase 6B (bit 70 = 0).
module mbist_tdr_aon #(parameter STW = 72) (
  input  wire           tck, trst_n,
  input  wire           sys_clk, sys_rst_n,          // sys_clk with the ALWAYS-ON reset (rst_aon_n)
  input  wire           core_na_d,                    // 1 = PD_CORE not available (from PMU / reset controller, sys_clk domain)
  // TAP hooks (tck domain)
  input  wire           sel_ctl, sel_stat, st_cdr, st_shdr, st_udr, tdi,
  output wire           tdo_mb,
  // to PD_CORE half (AON -> CORE: no isolation needed)
  output wire [11:0]    cfg_t_o,
  output wire           go_tog_o,
  // from PD_CORE half (CORE -> AON: ISOLATED, clamp 0)
  input  wire [STW-1:0] stat_c
);
  localparam [11:0] CFG_RST = 12'b0100_0000_0001;      // algo=1 (March C-), rep_en=1
  // ---------------- always-on sys_clk flop: core availability ----------------
  reg core_na_r;
  always @(posedge sys_clk or negedge sys_rst_n)
    if (!sys_rst_n) core_na_r <= 1'b1; else core_na_r <= core_na_d;

  // ---------------- tck domain ----------------
  reg [31:0]    ctl_sh;
  reg [STW-1:0] st_cap;
  reg [6:0]     st_cnt;
  reg           busy_s1, busy_s2, na_s1, na_s2;
  reg [11:0]    cfg_t;
  reg           go_pend, go_tog;
  always @(posedge tck or negedge trst_n)
    if (!trst_n) begin
      ctl_sh <= 32'd0; st_cap <= {STW{1'b0}}; st_cnt <= 7'd0; busy_s1 <= 1'b0; busy_s2 <= 1'b0; na_s1 <= 1'b1; na_s2 <= 1'b1;
      cfg_t <= CFG_RST; go_pend <= 1'b0; go_tog <= 1'b0;
    end else begin
      busy_s1 <= stat_c[0]; busy_s2 <= busy_s1;
      na_s1   <= core_na_r; na_s2   <= na_s1;
      if (st_cdr) begin
        ctl_sh <= {19'd0, cfg_t, 1'b0};
        st_cap <= {stat_c[STW-1], na_s2, stat_c[STW-3:1], busy_s2};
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
  assign tdo_mb   = sel_ctl ? ctl_sh[0] : st_ext[st_cnt];
  assign cfg_t_o  = cfg_t;
  assign go_tog_o = go_tog;
endmodule
