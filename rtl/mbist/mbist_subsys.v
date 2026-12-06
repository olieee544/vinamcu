// VinaMCU Phase 6B -- MBIST subsystem: ONE engine + ONE BIRA shared by SRAM bank 0/1, APB slave (slot 9) and the
// JTAG-TDR control path (arbitrated by test_mode).  Lives in PD_CORE (sys_clk / rst_core_n).
//
// Ownership:  test_mode=1 -> the TAP (via mbist_tdr) owns control, APB START is rejected (GO_REJ);
//             test_mode=0 -> APB owns control, TAP go requests are ignored.  STATUS / signature are readable from both.
//             test_mode is a static pin (same use as in vinamcu_top / rst_ctrl).
// Destructive-test guard: START needs KEY=0xA5 in CTRL[31:24] and BUSY=0, otherwise GO_REJ is set and nothing runs.
//   March tests overwrite the whole bank: run on a bank holding no live data / stack (see docs/README_phase6B.md).
// Session (one START): latch config -> [START: clear BIRA, run engine] -> (BIRA_EN and fails) ANALYSE -> apply repair ->
//   re-run, up to MAXIT runs.  Final PASS means the LAST run was clean, i.e. memory is good AFTER repair.
//   The bank under test is blocked for AHB (ERROR response) for the whole session.
//
// APB map (word offsets):
//  0x00 CTRL    RW  [0]GO(w) [3:1]ALGO [4]STOP [5]BIRA_EN [6]APAR [7]BANK [10:8]BG_SEL [11]REP_EN [12]REP_CLR [31:24]KEY(w)
//  0x04 STATUS  R   [0]BUSY [1]DONE [2]PASS [3]CFG_ERR [4]REPAIRED [5]UNREP [6]GO_REJ(w1c) [7]REP_ANY [11:8]ITER [12]SESS_BANK [31:16]FAIL_CNT
//  0x08 FF_ADDR R   [9:0] first failing address of the last run   [12:10] march element
//  0x0C FF_EXP  R   expected data of that first mismatch
//  0x10 FF_ACT  R   actual data
//  0x14 RAW     R   [9:0] first failing address of run #1 (before any repair)  [31:16] mismatches of run #1
//  0x18 REP_ROW0 RW [9:0]addr [31]valid  (window = CTRL.BANK, writable when idle)
//  0x1C REP_ROW1 RW
//  0x20 REP_COL0 RW [4:0]bit  [31]valid
//  0x24 ID      R   0x4D42_0002
module mbist_subsys #(
  parameter NSR = 2, NSC = 1, CAP = 8, MAXIT = 4
) (
  input  wire        clk, rst_n,
  input  wire        test_mode,
  // APB slave
  input  wire        PSEL, PENABLE, PWRITE,
  input  wire [11:0] PADDR,
  input  wire [31:0] PWDATA,
  output reg  [31:0] PRDATA,
  output wire        PREADY, PSLVERR,
  // TAP side (already synchronised to clk by mbist_tdr)
  input  wire [11:0] tap_cfg,
  input  wire        tap_go,
  output wire [71:0] stat_o,
  // banks
  output wire [1:0]  tst_en,
  output wire        tst_cen,
  output wire [3:0]  tst_wen,
  output wire [9:0]  tst_a,
  output wire [31:0] tst_d,
  input  wire [31:0] tst_q0, tst_q1,
  output wire [NSR-1:0]    rep0_row_v, rep1_row_v,
  output wire [NSR*10-1:0] rep0_row_a, rep1_row_a,
  output wire [NSC-1:0]    rep0_col_v, rep1_col_v,
  output wire [NSC*5-1:0]  rep0_col_i, rep1_col_i
);
  assign PREADY = 1'b1; assign PSLVERR = 1'b0;
  localparam [11:0] CFG_RST = 12'b0100_0000_0001;      // algo=1, rep_en=1
  localparam [2:0] Q_IDLE = 3'd0, Q_START = 3'd1, Q_RUN = 3'd2, Q_ANA0 = 3'd3, Q_ANA = 3'd4;
  localparam [31:0] ID_VAL = 32'h4D42_0002;

  // ---------------- APB configuration ----------------
  reg [11:0] apb_cfg;                                    // CTRL[12:1]
  reg        go_rej;
  wire       apb_wr  = PSEL & PENABLE & PWRITE;
  wire       apb_wd  = apb_wr & (PADDR[7:2] == 6'h00);
  wire       key_ok  = (PWDATA[31:24] == 8'hA5);
  reg [2:0]  q_st;
  wire       busy    = (q_st != Q_IDLE);
  wire       apb_go  = apb_wd & PWDATA[0] & key_ok & ~busy & ~test_mode;
  wire       tap_go_ok = tap_go & ~busy & test_mode;
  wire       go      = apb_go | tap_go_ok;
  wire       go_bad  = (apb_wd & PWDATA[0] & ~(key_ok & ~busy & ~test_mode)) | (tap_go & ~(~busy & test_mode));

  // configuration seen by a session starting NOW: for an APB start it is the word being written this very cycle
  // (apb_cfg itself only updates at the end of the cycle), for a TAP start the synchronised TDR configuration.
  wire [11:0] cfg_eff = test_mode ? tap_cfg : (apb_wd ? PWDATA[12:1] : apb_cfg);

  // ---------------- session state ----------------
  reg [11:0] sess_cfg;
  wire [2:0] s_algo = sess_cfg[2:0];
  wire       s_stop = sess_cfg[3], s_bira = sess_cfg[4], s_apar = sess_cfg[5], s_bank = sess_cfg[6];
  wire [2:0] s_bgs  = sess_cfg[9:7];
  reg        done_r, pass_r, repaired_r, unrep_r, cfg_err_r, rep_applied;
  reg [3:0]  iter;
  reg [9:0]  raw_addr; reg [15:0] raw_cnt;

  reg [31:0] bg;
  always @(*) begin
    case (s_bgs)
      3'd0: bg = 32'h0000_0000;  3'd1: bg = 32'hAAAA_AAAA;  3'd2: bg = 32'hCCCC_CCCC;  3'd3: bg = 32'hF0F0_F0F0;
      3'd4: bg = 32'hFF00_FF00;  3'd5: bg = 32'hFFFF_0000;  3'd6: bg = 32'h5555_5555;  default: bg = 32'hFFFF_FFFF;
    endcase
  end

  // ---------------- engine + BIRA ----------------
  wire eng_start = (q_st == Q_START);
  wire eng_busy, eng_done, eng_pass, eng_cfg_err, fvld;
  wire [15:0] fcnt; wire [9:0] ffa; wire [31:0] ffe, ffact; wire [2:0] ffel;
  wire [9:0] faddr; wire [31:0] fxor;
  wire        mcen; wire [3:0] mwen; wire [9:0] ma; wire [31:0] md;
  wire [31:0] mq = s_bank ? tst_q1 : tst_q0;

  mbist_ctrl #(.ADDR_W(10), .DATA_W(32)) u_eng (
    .clk(clk), .rst_n(rst_n), .start(eng_start), .cfg_algo(s_algo), .cfg_bg(bg), .cfg_apar(s_apar),
    .cfg_stop(s_stop & ~s_bira), .busy(eng_busy), .done(eng_done), .pass(eng_pass), .cfg_err(eng_cfg_err),
    .fail_cnt(fcnt), .ff_addr(ffa), .ff_exp(ffe), .ff_act(ffact), .ff_elem(ffel),
    .fail_vld(fvld), .fail_addr(faddr), .fail_xor(fxor),
    .mem_cen(mcen), .mem_wen(mwen), .mem_a(ma), .mem_d(md), .mem_q(mq));

  // per-bank repair state
  // per-bank repair state, flat vectors: bank b occupies slice [b*N +: N]
  reg [2*NSR-1:0]    rrv;
  reg [2*NSR*10-1:0] rra;
  reg [2*NSC-1:0]    rcv;
  reg [2*NSC*5-1:0]  rci;

  wire [NSR-1:0]    cur_row_v = rrv[s_bank*NSR +: NSR];
  wire [NSR*10-1:0] cur_row_a = rra[s_bank*NSR*10 +: NSR*10];
  wire [NSC-1:0]    cur_col_v = rcv[s_bank*NSC +: NSC];
  wire [NSC*5-1:0]  cur_col_i = rci[s_bank*NSC*5 +: NSC*5];
  wire ana_done, ana_unrep, bira_ovf; wire [3:0] cam_cnt;
  wire [NSR-1:0] n_row_v; wire [NSR*10-1:0] n_row_a; wire [NSC-1:0] n_col_v; wire [NSC*5-1:0] n_col_i;

  mbist_bira #(.CAP(CAP), .NSR(NSR), .NSC(NSC), .AW(10), .DW(32)) u_bira (
    .clk(clk), .rst_n(rst_n), .clr(eng_start), .fail_vld(fvld & s_bira), .fail_addr(faddr), .fail_xor(fxor),
    .ana_start(q_st == Q_ANA0), .cur_row_v(cur_row_v), .cur_row_a(cur_row_a), .cur_col_v(cur_col_v), .cur_col_i(cur_col_i),
    .ana_done(ana_done), .ana_unrep(ana_unrep), .new_row_v(n_row_v), .new_row_a(n_row_a), .new_col_v(n_col_v),
    .new_col_i(n_col_i), .ovf(bira_ovf), .cam_cnt(cam_cnt));

  // ---------------- bank port ----------------
  assign tst_en[0] = busy & ~s_bank;
  assign tst_en[1] = busy &  s_bank;
  assign tst_cen = mcen; assign tst_wen = mwen; assign tst_a = ma; assign tst_d = md;

  wire rep_en_eff = busy ? (sess_cfg[10] | s_bira) : (test_mode ? tap_cfg[10] : apb_cfg[10]);
  assign rep0_row_v = rrv[NSR-1:0]         & {NSR{rep_en_eff}};  assign rep1_row_v = rrv[2*NSR-1:NSR]       & {NSR{rep_en_eff}};
  assign rep0_row_a = rra[NSR*10-1:0];                           assign rep1_row_a = rra[2*NSR*10-1:NSR*10];
  assign rep0_col_v = rcv[NSC-1:0]         & {NSC{rep_en_eff}};  assign rep1_col_v = rcv[2*NSC-1:NSC]       & {NSC{rep_en_eff}};
  assign rep0_col_i = rci[NSC*5-1:0];                            assign rep1_col_i = rci[2*NSC*5-1:NSC*5];

  // ---------------- sequencer + registers ----------------
  wire apb_bank = apb_cfg[6];
  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin
      apb_cfg <= CFG_RST; go_rej <= 1'b0; q_st <= Q_IDLE; sess_cfg <= CFG_RST;
      done_r <= 1'b0; pass_r <= 1'b0; repaired_r <= 1'b0; unrep_r <= 1'b0; cfg_err_r <= 1'b0; rep_applied <= 1'b0;
      iter <= 4'd0; raw_addr <= 10'd0; raw_cnt <= 16'd0;
      rrv <= {2*NSR{1'b0}}; rra <= {2*NSR*10{1'b0}}; rcv <= {2*NSC{1'b0}}; rci <= {2*NSC*5{1'b0}};
    end else begin
      // ---- APB writes ----
      if (apb_wr) begin
        case (PADDR[7:2])
          6'h00: apb_cfg <= PWDATA[12:1];
          6'h01: if (PWDATA[6]) go_rej <= 1'b0;
          6'h06: if (!busy) begin rrv[apb_bank*NSR] <= PWDATA[31]; rra[apb_bank*NSR*10 +: 10] <= PWDATA[9:0]; end
          6'h07: if (!busy && NSR > 1) begin rrv[apb_bank*NSR + NSR-1] <= PWDATA[31]; rra[(apb_bank*NSR + NSR-1)*10 +: 10] <= PWDATA[9:0]; end
          6'h08: if (!busy) begin rcv[apb_bank*NSC] <= PWDATA[31]; rci[apb_bank*NSC*5 +: 5] <= PWDATA[4:0]; end
          default: ;
        endcase
      end
      if (go_bad) go_rej <= 1'b1;

      case (q_st)
        Q_IDLE: if (go) begin
          sess_cfg <= cfg_eff;
          done_r <= 1'b0; pass_r <= 1'b0; repaired_r <= 1'b0; unrep_r <= 1'b0; cfg_err_r <= 1'b0; rep_applied <= 1'b0;
          iter <= 4'd0; raw_addr <= 10'd0; raw_cnt <= 16'd0;
          if (cfg_eff[11]) begin                              // REP_CLR: clear the repair state of the selected bank
            rrv[cfg_eff[6]*NSR +: NSR] <= {NSR{1'b0}}; rcv[cfg_eff[6]*NSC +: NSC] <= {NSC{1'b0}};
          end
          if (cfg_eff[2:0] > 3'd4) begin cfg_err_r <= 1'b1; done_r <= 1'b1; end   // stays idle
          else q_st <= Q_START;
        end
        Q_START: begin iter <= iter + 4'd1; q_st <= Q_RUN; end
        Q_RUN: if (eng_done) begin
          if (!s_bira) begin done_r <= 1'b1; pass_r <= eng_pass; q_st <= Q_IDLE; end
          else if (eng_pass) begin done_r <= 1'b1; pass_r <= 1'b1; repaired_r <= rep_applied; q_st <= Q_IDLE; end
          else begin
            if (iter == 4'd1) begin raw_addr <= ffa; raw_cnt <= fcnt; end
            q_st <= Q_ANA0;
          end
        end
        Q_ANA0: q_st <= Q_ANA;
        Q_ANA: if (ana_done) begin
          if (ana_unrep) begin done_r <= 1'b1; pass_r <= 1'b0; unrep_r <= 1'b1; q_st <= Q_IDLE; end
          else begin
            rrv[s_bank*NSR +: NSR] <= n_row_v; rra[s_bank*NSR*10 +: NSR*10] <= n_row_a;
            rcv[s_bank*NSC +: NSC] <= n_col_v; rci[s_bank*NSC*5 +: NSC*5] <= n_col_i;
            rep_applied <= 1'b1;
            if (iter >= MAXIT) begin done_r <= 1'b1; pass_r <= 1'b0; unrep_r <= 1'b1; q_st <= Q_IDLE; end
            else q_st <= Q_START;
          end
        end
        default: q_st <= Q_IDLE;
      endcase
    end

  // ---------------- status / read mux ----------------
  wire        rep_any = (|cur_row_v) | (|cur_col_v);
  wire [31:0] status  = {fcnt, 3'b000, s_bank, iter, rep_any, go_rej, unrep_r, repaired_r, cfg_err_r, pass_r, done_r, busy};
  wire [NSR*10-1:0] wra = rra[apb_bank*NSR*10 +: NSR*10];
  wire [NSR-1:0]    wrv = rrv[apb_bank*NSR +: NSR];
  wire [NSC-1:0]    wcv = rcv[apb_bank*NSC +: NSC];
  wire [NSC*5-1:0]  wci = rci[apb_bank*NSC*5 +: NSC*5];
  always @(*) begin
    case (PADDR[7:2])
      6'h00: PRDATA = {19'd0, apb_cfg, 1'b0};
      6'h01: PRDATA = status;
      6'h02: PRDATA = {19'd0, ffel, ffa};
      6'h03: PRDATA = ffe;
      6'h04: PRDATA = ffact;
      6'h05: PRDATA = {raw_cnt, 6'd0, raw_addr};
      6'h06: PRDATA = {wrv[0], 21'd0, wra[9:0]};
      6'h07: PRDATA = {wrv[NSR-1], 21'd0, wra[(NSR-1)*10 +: 10]};
      6'h08: PRDATA = {wcv[0], 26'd0, wci[4:0]};
      6'h09: PRDATA = ID_VAL;
      default: PRDATA = 32'd0;
    endcase
  end

  // TAP status word: [31:0] STATUS, [41:32] FF_ADDR, [52:42] row0 {v,a}, [63:53] row1 {v,a}, [69:64] col {v,idx}
  assign stat_o = {2'b00, cur_col_v[0], cur_col_i[4:0],
                   cur_row_v[NSR-1], cur_row_a[(NSR-1)*10 +: 10], cur_row_v[0], cur_row_a[9:0], ffa, status};
endmodule
