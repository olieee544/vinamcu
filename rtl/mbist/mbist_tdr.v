// VinaMCU Phase 8B -- mbist_tdr is now a THIN WRAPPER around the two power-domain halves (kept so that the Phase 6B / 7 benches and anything that instantiates
// `mbist_tdr` keep working; the chip top vinamcu_top instantiates the two halves DIRECTLY as u_mbtdr (PD_AON) and u_mbtdr_c (PD_CORE) so that the UPF can place them).
// Port change w.r.t. Phase 6C: new input core_na_d (STAT bit 70 CORE_NA); tie it to 0 in a bench without power control.  The signal stat_c between the halves is the
// isolated crossing; in this wrapper (no power model) it is a plain wire.
module mbist_tdr #(parameter STW = 72) (
  input  wire           tck, trst_n,
  input  wire           sys_clk, sys_rst_n,
  input  wire           core_na_d,
  input  wire           sel_ctl, sel_stat, st_cdr, st_shdr, st_udr, tdi,
  output wire           tdo_mb,
  output wire [11:0]    cfg_sys,
  output wire           go_sys,
  input  wire [STW-1:0] stat_sys
);
  wire [11:0] cfg_t; wire go_tog; wire [STW-1:0] stat_c;
  mbist_tdr_aon  #(.STW(STW)) u_a (.tck(tck), .trst_n(trst_n), .sys_clk(sys_clk), .sys_rst_n(sys_rst_n), .core_na_d(core_na_d),
    .sel_ctl(sel_ctl), .sel_stat(sel_stat), .st_cdr(st_cdr), .st_shdr(st_shdr), .st_udr(st_udr), .tdi(tdi), .tdo_mb(tdo_mb),
    .cfg_t_o(cfg_t), .go_tog_o(go_tog), .stat_c(stat_c));
  mbist_tdr_core #(.STW(STW)) u_c (.sys_clk(sys_clk), .sys_rst_n(sys_rst_n), .cfg_t(cfg_t), .go_tog(go_tog), .stat_sys(stat_sys),
    .cfg_sys(cfg_sys), .go_sys(go_sys), .stat_c(stat_c));
endmodule
