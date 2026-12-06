// VinaMCU Phase 6B -- AHB-Lite SRAM bank with MBIST access + spare-row/spare-column repair.
// Drop-in for ahb_sram (same AHB behaviour in mission mode, same macro sram_sp_1024x32, same instance name u_mem).
//  * MBIST port (tst_*): when tst_en=1 the macro is driven by the MBIST engine; AHB accesses to this bank get a 2-cycle
//    ERROR response (HREADYOUT=0,HRESP=1 then HREADYOUT=1,HRESP=1) and never reach the macro.
//  * Repair (rep_*): spare rows = NSR x (32+NSC) FLOPS in this module (scan-testable, no extra macro);
//    spare column = macro sram_col_1024x1 (NSC must be 1).  Row repair: an access to a repaired row address bypasses the main
//    macro and uses the spare row (highest matching spare row wins).  Column repair: bit rep_col_i of every read is
//    replaced by the spare-column bit; writes also write the spare-column bit (byte enable follows the byte of that bit).
//  * No repair valid -> identical to ahb_sram.  fi_bus is a SIMULATION-ONLY fault-injection input (ignored unless
//    compiled with -DMBIST_FI); tie to 0 in the product.
module ahb_sram_mb #(
  parameter NSR = 2, NSC = 1, NF = 6
) (
  input  wire        HCLK, HRESETn,
  input  wire        HSEL, HREADY,
  input  wire [31:0] HADDR,
  input  wire [1:0]  HTRANS,
  input  wire        HWRITE,
  input  wire [2:0]  HSIZE,
  input  wire [31:0] HWDATA,
  output wire [31:0] HRDATA,
  output wire        HREADYOUT,
  output wire        HRESP,
  // MBIST port
  input  wire        tst_en,
  input  wire        tst_cen,
  input  wire [3:0]  tst_wen,
  input  wire [9:0]  tst_a,
  input  wire [31:0] tst_d,
  output wire [31:0] tst_q,
  // repair configuration
  input  wire [NSR-1:0]    rep_row_v,
  input  wire [NSR*10-1:0] rep_row_a,
  input  wire [NSC-1:0]    rep_col_v,
  input  wire [NSC*5-1:0]  rep_col_i,
  // simulation-only fault injection (see tb/mbist/fi_func.vh)
  input  wire [NF*32-1:0]  fi_bus
);
  // ---------------- functional (AHB) path: identical to ahb_sram ----------------
  wire       act    = HSEL & HREADY & HTRANS[1] & ~tst_en;
  wire       act_er = HSEL & HREADY & HTRANS[1] &  tst_en;
  wire [9:0] aidx   = HADDR[11:2];

  reg [3:0] be;
  always @(*) begin
    case (HSIZE)
      3'd0:    be = 4'b0001 << HADDR[1:0];
      3'd1:    be = HADDR[1] ? 4'b1100 : 4'b0011;
      default: be = 4'b1111;
    endcase
  end

  reg       wr_pend, rd_defer, err1, err2;
  reg [9:0] wr_addr, rd_addr;
  reg [3:0] wr_be;
  wire      rd_now = act & ~HWRITE & ~wr_pend;
  wire      coll   = act & ~HWRITE &  wr_pend;

  always @(posedge HCLK or negedge HRESETn)
    if (!HRESETn) begin
      wr_pend <= 1'b0; wr_addr <= 10'd0; wr_be <= 4'h0; rd_defer <= 1'b0; rd_addr <= 10'd0; err1 <= 1'b0; err2 <= 1'b0;
    end else begin
      wr_pend  <= act & HWRITE;
      if (act & HWRITE) begin wr_addr <= aidx; wr_be <= be; end
      rd_defer <= coll;
      if (coll) rd_addr <= aidx;
      err1 <= act_er; err2 <= err1;
    end

  wire        f_cen = ~(wr_pend | rd_now | rd_defer);
  wire [3:0]  f_wen = wr_pend ? ~wr_be : 4'hF;
  wire [9:0]  f_a   = wr_pend ? wr_addr : rd_defer ? rd_addr : aidx;

  // ---------------- MBIST / functional mux ----------------
  wire        l_cen = tst_en ? tst_cen : f_cen;
  wire [3:0]  l_wen = tst_en ? tst_wen : f_wen;
  wire [9:0]  l_a   = tst_en ? tst_a   : f_a;
  wire [31:0] l_d   = tst_en ? tst_d   : HWDATA;
  wire        l_rd  = (l_wen == 4'hF);

  // ---------------- repair: row match (highest k wins), column byte enables ----------------
  reg            rhit;
  reg  [3:0]     rsel;
  reg  [NSC-1:0] swen, sd;
  integer        k;
  always @(*) begin
    rhit = 1'b0; rsel = 4'd0;
    for (k = 0; k < NSR; k = k + 1)
      if (rep_row_v[k] && l_a == rep_row_a[k*10 +: 10]) begin rhit = 1'b1; rsel = k[3:0]; end
    for (k = 0; k < NSC; k = k + 1) begin
      sd[k]   = l_d[rep_col_i[k*5 +: 5]];
      swen[k] = rep_col_v[k] ? l_wen[rep_col_i[k*5 + 3 +: 2]] : 1'b1;
    end
  end

  // ---------------- storage ----------------
  wire [31:0]    m_q;
  wire [NSC-1:0] c_q;
  wire           m_cen = l_cen | rhit;          // repaired row: main macro and spare column macro are not accessed
`ifdef MBIST_FI
  sram_sp_1024x32_fi #(.NF(NF)) u_mem (.CLK(HCLK), .CEN(m_cen), .WEN(l_wen), .A(l_a), .D(l_d), .Q(m_q), .fi(fi_bus));
`else
  sram_sp_1024x32 u_mem (.CLK(HCLK), .CEN(m_cen), .WEN(l_wen), .A(l_a), .D(l_d), .Q(m_q));
`endif
  generate if (NSC != 1) begin : g_nsc_err
    ahb_sram_mb_requires_NSC_equal_1 u_err ();        // undefined module -> elaboration error on purpose
  end endgenerate
  sram_col_1024x1 u_scol (.CLK(HCLK), .CEN(m_cen), .WEN(swen[0]), .A(l_a), .D(sd[0]), .Q(c_q[0]));

  // spare rows (flops): word + spare-column bits
  reg [NSR*32-1:0]  sr_d;
  reg [NSR*NSC-1:0] sr_c;
  reg [31:0]        sr_q;
  reg [NSC-1:0]     sr_cq;
  reg               rd_sp_q;
  wire [31:0]       sr_word  = sr_d[rsel*32 +: 32];
  wire [NSC-1:0]    sr_cword = sr_c[rsel*NSC +: NSC];
`ifdef MBIST_FI
  `include "fi_func.vh"
  wire [31:0] sr_word_f = fi_apply(sr_word, 11'd1024 + {7'd0, rsel});
`else
  wire [31:0] sr_word_f = sr_word;
`endif
  integer b, j;
  always @(posedge HCLK or negedge HRESETn)
    if (!HRESETn) begin
      sr_d <= {NSR*32{1'b0}}; sr_c <= {NSR*NSC{1'b0}}; sr_q <= 32'd0; sr_cq <= {NSC{1'b0}}; rd_sp_q <= 1'b0;
    end else if (!l_cen && rhit) begin
      if (l_rd) begin sr_q <= sr_word_f; sr_cq <= sr_cword; rd_sp_q <= 1'b1; end
      else begin
        for (b = 0; b < 4; b = b + 1)
          if (!l_wen[b]) sr_d[rsel*32 + b*8 +: 8] <= l_d[b*8 +: 8];
        for (j = 0; j < NSC; j = j + 1)
          if (!swen[j]) sr_c[rsel*NSC + j] <= sd[j];
      end
    end else if (!l_cen && l_rd) rd_sp_q <= 1'b0;

  // ---------------- read data: spare row or main, then spare-column substitution ----------------
  reg [31:0]    q_m;
  reg [NSC-1:0] cb;
  always @(*) begin
    q_m = rd_sp_q ? sr_q  : m_q;
    cb  = rd_sp_q ? sr_cq : c_q;
    for (k = 0; k < NSC; k = k + 1)
      if (rep_col_v[k]) q_m[rep_col_i[k*5 +: 5]] = cb[k];
  end

  assign HRDATA    = q_m;
  assign tst_q     = q_m;
  assign HREADYOUT = ~rd_defer & ~err1;
  assign HRESP     = err1 | err2;
endmodule
