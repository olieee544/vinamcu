// VinaMCU Phase 6B -- BIRA (built-in redundancy analysis) for one SRAM bank with NSR spare rows + NSC spare columns.
//
// Fault collection (during a march run, driven by mbist_ctrl's fail_vld/fail_addr/fail_xor strobe):
//   a CAP-entry CAM of failing rows, each with the OR of its failing-bit masks.  A CAP+1-th distinct failing row sets 'ovf'.
// Analysis (after the run, ana_start):
//   free_rows / free_cols = spares not yet used (cur_*).  Rows already repaired are not accessed any more and columns
//   already repaired no longer fail, so every CAM entry is a NEW fault.
//   * ovf == 0 (CAM holds ALL failing rows): exact.  Enumerate all 2^CAP subsets S of CAM entries to repair with spare
//     rows; the entries NOT in S must be covered by spare columns: U = OR of their masks.  Feasible when |S| <= free_rows
//     and popcount(U) <= free_cols.  Pick the feasible S with the smallest |S|+popcount(U) (ties -> smallest index).
//   * ovf == 1 (more failing rows than CAP): only the must-repair rule is sound: a column that fails in more than
//     free_rows CAM rows cannot be covered by rows -> it needs a spare column.  Assign those columns, return, and the
//     sequencer re-runs the test (the repaired column no longer fails, so the CAM is no longer overflowing).
//     If no must-repair column exists, or too many -> unrepairable.
// Allocation: new spare rows/cols fill the lowest free slot.  The bank gives the HIGHEST matching spare row priority,
// so a freshly allocated row overrides an older mapping of the same address (used when a spare row itself is bad).
module mbist_bira #(
  parameter CAP = 8, NSR = 2, NSC = 1, AW = 10, DW = 32
) (
  input  wire                clk,
  input  wire                rst_n,
  input  wire                clr,            // clear collected faults (start of every run)
  input  wire                fail_vld,
  input  wire [AW-1:0]       fail_addr,
  input  wire [DW-1:0]       fail_xor,
  input  wire                ana_start,      // 1-clk pulse, only when the CAM holds data of a failing run
  input  wire [NSR-1:0]      cur_row_v,
  input  wire [NSR*AW-1:0]   cur_row_a,
  input  wire [NSC-1:0]      cur_col_v,
  input  wire [NSC*5-1:0]    cur_col_i,
  output reg                 ana_done,       // 1-clk pulse
  output reg                 ana_unrep,      // valid with ana_done
  output reg  [NSR-1:0]      new_row_v,
  output reg  [NSR*AW-1:0]   new_row_a,
  output reg  [NSC-1:0]      new_col_v,
  output reg  [NSC*5-1:0]    new_col_i,
  output reg                 ovf,
  output wire [3:0]          cam_cnt
);
  localparam [2:0] ST_COL = 3'd0, ST_MUST = 3'd1, ST_ENUM = 3'd2, ST_AROW = 3'd3, ST_ACOL = 3'd4, ST_DONE = 3'd5;
  localparam CW = 3;                                  // log2(CAP) -- CAP must be 8

  function [5:0] pc32;  input [31:0] x; integer k; begin pc32 = 6'd0; for (k = 0; k < 32; k = k + 1) pc32 = pc32 + x[k]; end endfunction
  function [3:0] pc8;   input [7:0]  x; integer k; begin pc8  = 4'd0; for (k = 0; k < 8;  k = k + 1) pc8  = pc8  + x[k]; end endfunction

  reg  [CAP-1:0]    cam_v;
  reg  [CAP*AW-1:0] cam_a;
  reg  [CAP*DW-1:0] cam_m;
  reg  [2:0]        st;
  reg  [CAP:0]      s_cnt;                            // subset counter, one extra bit = terminal
  reg  [CAP-1:0]    best_s, alloc_s;
  reg  [DW-1:0]     best_u, alloc_u;
  reg  [6:0]        best_cost;
  reg               best_ok, unrep_f;
  reg  [5:0]        c_cnt;
  integer i, k;

  assign cam_cnt = pc8(cam_v);

  // ---------------- collect ----------------
  reg hit, has_free; reg [CW-1:0] hit_i, free_i;
  always @(*) begin
    hit = 1'b0; hit_i = {CW{1'b0}}; has_free = 1'b0; free_i = {CW{1'b0}};
    for (i = 0; i < CAP; i = i + 1) if (cam_v[i] && cam_a[i*AW +: AW] == fail_addr) begin hit = 1'b1; hit_i = i[CW-1:0]; end
    for (i = CAP-1; i >= 0; i = i - 1) if (!cam_v[i]) begin has_free = 1'b1; free_i = i[CW-1:0]; end
  end

  // ---------------- helpers (combinational on CAM + current repair state) ----------------
  wire [3:0] used_rows = pc8({{(8-NSR){1'b0}}, cur_row_v});
  wire [3:0] used_cols = pc8({{(8-NSC){1'b0}}, cur_col_v});
  wire [3:0] free_rows = NSR - used_rows;
  wire [3:0] free_cols = NSC - used_cols;

  reg [DW-1:0] must_col;                              // columns failing in more than free_rows CAM rows
  reg [3:0]    mc_n;
  always @(*) begin
    must_col = {DW{1'b0}};
    for (k = 0; k < DW; k = k + 1) begin
      mc_n = 4'd0;
      for (i = 0; i < CAP; i = i + 1) mc_n = mc_n + (cam_v[i] & cam_m[i*DW + k]);
      must_col[k] = (mc_n > free_rows);
    end
  end

  wire [CAP-1:0] s_sub    = s_cnt[CAP-1:0];
  wire           s_valid  = ~s_cnt[CAP] & ((s_sub & ~cam_v) == {CAP{1'b0}});
  reg  [DW-1:0]  u_set;
  always @(*) begin
    u_set = {DW{1'b0}};
    for (i = 0; i < CAP; i = i + 1) if (cam_v[i] && !s_sub[i]) u_set = u_set | cam_m[i*DW +: DW];
  end
  wire [3:0] r_cnt  = pc8(s_sub);
  wire [5:0] u_cnt  = pc32(u_set);
  wire       s_ok   = s_valid && (r_cnt <= free_rows) && (u_cnt <= {2'b00, free_cols});
  wire [6:0] s_cost = {3'b000, r_cnt} + {1'b0, u_cnt};

  // first free slot of the new repair state
  reg [NSR-1:0] rf_hit; reg [3:0] rf_k; reg [NSC-1:0] cf_hit; reg [3:0] cf_k;
  always @(*) begin
    rf_hit = {NSR{1'b0}}; rf_k = 4'd0;
    for (k = NSR-1; k >= 0; k = k - 1) if (!new_row_v[k]) begin rf_hit[k] = 1'b1; rf_k = k[3:0]; end
    cf_hit = {NSC{1'b0}}; cf_k = 4'd0;
    for (k = NSC-1; k >= 0; k = k - 1) if (!new_col_v[k]) begin cf_hit[k] = 1'b1; cf_k = k[3:0]; end
  end

  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin
      cam_v <= {CAP{1'b0}}; cam_a <= {CAP*AW{1'b0}}; cam_m <= {CAP*DW{1'b0}}; ovf <= 1'b0;
      st <= ST_COL; s_cnt <= {(CAP+1){1'b0}}; best_s <= {CAP{1'b0}}; alloc_s <= {CAP{1'b0}};
      best_u <= {DW{1'b0}}; alloc_u <= {DW{1'b0}}; best_cost <= 7'd0; best_ok <= 1'b0; unrep_f <= 1'b0; c_cnt <= 6'd0;
      ana_done <= 1'b0; ana_unrep <= 1'b0;
      new_row_v <= {NSR{1'b0}}; new_row_a <= {NSR*AW{1'b0}}; new_col_v <= {NSC{1'b0}}; new_col_i <= {NSC*5{1'b0}};
    end else begin
      ana_done <= 1'b0;
      case (st)
        ST_COL: begin
          if (clr) begin cam_v <= {CAP{1'b0}}; cam_a <= {CAP*AW{1'b0}}; cam_m <= {CAP*DW{1'b0}}; ovf <= 1'b0; end
          else if (fail_vld) begin
            if (hit) cam_m[hit_i*DW +: DW] <= cam_m[hit_i*DW +: DW] | fail_xor;
            else if (has_free) begin cam_v[free_i] <= 1'b1; cam_a[free_i*AW +: AW] <= fail_addr; cam_m[free_i*DW +: DW] <= fail_xor; end
            else ovf <= 1'b1;
          end
          if (ana_start) begin
            new_row_v <= cur_row_v; new_row_a <= cur_row_a; new_col_v <= cur_col_v; new_col_i <= cur_col_i;
            unrep_f <= 1'b0; alloc_s <= {CAP{1'b0}}; alloc_u <= {DW{1'b0}};
            st <= ST_MUST;
          end
        end
        ST_MUST: begin
          if (ovf) begin
            alloc_u <= must_col;
            if (pc32(must_col) == 6'd0 || pc32(must_col) > {2'b00, free_cols}) begin unrep_f <= 1'b1; st <= ST_DONE; end
            else begin c_cnt <= 6'd0; st <= ST_ACOL; end
          end else begin
            s_cnt <= {(CAP+1){1'b0}}; best_ok <= 1'b0; best_cost <= 7'h7F; st <= ST_ENUM;
          end
        end
        ST_ENUM: begin
          if (s_cnt[CAP]) begin                        // all subsets evaluated
            if (!best_ok) begin unrep_f <= 1'b1; st <= ST_DONE; end
            else begin alloc_s <= best_s; alloc_u <= best_u; s_cnt <= {(CAP+1){1'b0}}; st <= ST_AROW; end
          end else begin
            if (s_ok && (!best_ok || s_cost < best_cost)) begin best_ok <= 1'b1; best_cost <= s_cost; best_s <= s_sub; best_u <= u_set; end
            s_cnt <= s_cnt + 1'b1;
          end
        end
        ST_AROW: begin                                 // one CAM entry per clock
          if (s_cnt == CAP) begin c_cnt <= 6'd0; st <= ST_ACOL; end
          else begin
            if (alloc_s[s_cnt[CW-1:0]] && cam_v[s_cnt[CW-1:0]] && (|rf_hit)) begin
              new_row_v[rf_k] <= 1'b1; new_row_a[rf_k*AW +: AW] <= cam_a[s_cnt[CW-1:0]*AW +: AW];
            end
            s_cnt <= s_cnt + 1'b1;
          end
        end
        ST_ACOL: begin                                 // one column per clock
          if (c_cnt == 6'd32) st <= ST_DONE;
          else begin
            if (alloc_u[c_cnt[4:0]] && (|cf_hit)) begin new_col_v[cf_k] <= 1'b1; new_col_i[cf_k*5 +: 5] <= c_cnt[4:0]; end
            c_cnt <= c_cnt + 1'b1;
          end
        end
        default: begin                                 // ST_DONE
          ana_done <= 1'b1; ana_unrep <= unrep_f; st <= ST_COL;
        end
      endcase
    end
endmodule
