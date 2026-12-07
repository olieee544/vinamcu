// Phase 6B test bench top (CXXRTL): TAP + MBIST TDR + subsystem + 2 SRAM banks (fault-injecting macro models).
// Compile with -DMBIST_FI -I tb/mbist.  The AHB/APB/JTAG masters are in C++ (tb/mbist/mb_sys_main.cpp).
module mb_sys (
  input  wire        sys_clk, rst_n, test_mode,
  input  wire        tck, trst_n, tms, tdi,
  output wire        tdo,
  // AHB (one master, two bank slaves selected by HSEL)
  input  wire [1:0]  HSEL,
  input  wire [31:0] HADDR,
  input  wire [1:0]  HTRANS,
  input  wire        HWRITE,
  input  wire [2:0]  HSIZE,
  input  wire [31:0] HWDATA,
  output wire [31:0] HRDATA0, HRDATA1,
  output wire        HREADYOUT0, HREADYOUT1, HRESP0, HRESP1,
  // APB
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output wire [31:0] PRDATA,
  // fault injection
  input  wire [191:0] fi0, fi1,
  // visibility
  output wire        busy_o
);
  wire HREADY = HREADYOUT0 & HREADYOUT1;
  wire [11:0] cfg; wire go; wire [71:0] stat;
  wire mb_sel_ctl, mb_sel_stat, mb_cdr, mb_shdr, mb_udr, mb_tdo, tdo_oe;
  jtag_tap u_tap (.tck(tck), .trst_n(trst_n), .tms(tms), .tdi(tdi), .tdo(tdo), .tdo_oe(tdo_oe),
    .mb_sel_ctl(mb_sel_ctl), .mb_sel_stat(mb_sel_stat), .mb_cdr(mb_cdr), .mb_shdr(mb_shdr), .mb_udr(mb_udr), .mb_tdo(mb_tdo));
  mbist_tdr u_tdr (.tck(tck), .trst_n(trst_n), .sys_clk(sys_clk), .sys_rst_n(rst_n), .core_na_d(1'b0),
    .sel_ctl(mb_sel_ctl), .sel_stat(mb_sel_stat), .st_cdr(mb_cdr), .st_shdr(mb_shdr), .st_udr(mb_udr), .tdi(tdi),
    .tdo_mb(mb_tdo), .cfg_sys(cfg), .go_sys(go), .stat_sys(stat));

  wire [1:0] tst_en; wire tst_cen; wire [3:0] tst_wen; wire [9:0] tst_a; wire [31:0] tst_d, q0, q1;
  wire [1:0] r0v, r1v; wire [19:0] r0a, r1a; wire r0cv, r1cv; wire [4:0] r0ci, r1ci;
  wire PREADY, PSLVERR;
  mbist_subsys u_ss (.clk(sys_clk), .rst_n(rst_n), .test_mode(test_mode),
    .PSEL(PSEL), .PENABLE(PENABLE), .PWRITE(PWRITE), .PADDR(PADDR), .PWDATA(PWDATA), .PRDATA(PRDATA), .PREADY(PREADY), .PSLVERR(PSLVERR),
    .tap_cfg(cfg), .tap_go(go), .stat_o(stat),
    .tst_en(tst_en), .tst_cen(tst_cen), .tst_wen(tst_wen), .tst_a(tst_a), .tst_d(tst_d), .tst_q0(q0), .tst_q1(q1),
    .rep0_row_v(r0v), .rep1_row_v(r1v), .rep0_row_a(r0a), .rep1_row_a(r1a),
    .rep0_col_v(r0cv), .rep1_col_v(r1cv), .rep0_col_i(r0ci), .rep1_col_i(r1ci));
  assign busy_o = |tst_en;

  ahb_sram_mb u_b0 (.HCLK(sys_clk), .HRESETn(rst_n), .HSEL(HSEL[0]), .HREADY(HREADY), .HADDR(HADDR), .HTRANS(HTRANS),
    .HWRITE(HWRITE), .HSIZE(HSIZE), .HWDATA(HWDATA), .HRDATA(HRDATA0), .HREADYOUT(HREADYOUT0), .HRESP(HRESP0),
    .tst_en(tst_en[0]), .tst_cen(tst_cen), .tst_wen(tst_wen), .tst_a(tst_a), .tst_d(tst_d), .tst_q(q0),
    .rep_row_v(r0v), .rep_row_a(r0a), .rep_col_v(r0cv), .rep_col_i(r0ci), .fi_bus(fi0));
  ahb_sram_mb u_b1 (.HCLK(sys_clk), .HRESETn(rst_n), .HSEL(HSEL[1]), .HREADY(HREADY), .HADDR(HADDR), .HTRANS(HTRANS),
    .HWRITE(HWRITE), .HSIZE(HSIZE), .HWDATA(HWDATA), .HRDATA(HRDATA1), .HREADYOUT(HREADYOUT1), .HRESP(HRESP1),
    .tst_en(tst_en[1]), .tst_cen(tst_cen), .tst_wen(tst_wen), .tst_a(tst_a), .tst_d(tst_d), .tst_q(q1),
    .rep_row_v(r1v), .rep_row_a(r1a), .rep_col_v(r1cv), .rep_col_i(r1ci), .fi_bus(fi1));
endmodule
