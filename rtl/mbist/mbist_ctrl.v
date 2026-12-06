// VinaMCU Phase 6A -- MBIST engine for a single-port synchronous SRAM (macro interface of sram_sp_1024x32).
//
//  * Algorithms (cfg_algo): 0 MATS+, 1 March C-, 2 March A, 3 March B, 4 Checkerboard. Table is generated
//    from scripts/mbist_algo.py (rtl/mbist/mbist_algo_rom.v) -- single source of truth with the python model.
//  * Data background: d0 = cfg_bg ^ ({DATA_W{cfg_apar}} & addr[0]),  d1 = ~d0.
//    Several runs with different cfg_bg expose intra-word coupling faults (solid background cannot).
//  * Memory port is the macro port: active-low CEN / WEN[3:0] / A / D, Q valid 1 cycle after a read is issued.
//    Every march operation takes 2 cycles (S_ISSUE, S_CMP): functional, NOT at-speed (at-speed = later phase).
//  * Fail reporting: first-fail capture, saturating fail counter, and a 1-cycle fail strobe (fail_vld/addr/xor)
//    that the Phase 6B BIRA consumes. cfg_stop makes the run stop at the first mismatch.
//  * cfg_* must be stable while busy. start is level-sampled in S_IDLE/S_DONE (pulse of >= 1 clk is enough).
module mbist_ctrl #(
  parameter ADDR_W = 10,
  parameter DATA_W = 32
) (
  input  wire              clk,
  input  wire              rst_n,
  // control
  input  wire              start,
  input  wire [2:0]        cfg_algo,
  input  wire [DATA_W-1:0] cfg_bg,
  input  wire              cfg_apar,
  input  wire              cfg_stop,
  // status
  output wire              busy,
  output reg               done,
  output wire              pass,          // valid when done: no mismatch and no cfg_err
  output reg               cfg_err,       // illegal algorithm code
  output reg  [15:0]       fail_cnt,      // saturating
  output reg  [ADDR_W-1:0] ff_addr,       // first failing address
  output reg  [DATA_W-1:0] ff_exp,
  output reg  [DATA_W-1:0] ff_act,
  output reg  [2:0]        ff_elem,
  // per-mismatch strobe for BIRA (registered, 1 clk)
  output reg               fail_vld,
  output reg  [ADDR_W-1:0] fail_addr,
  output reg  [DATA_W-1:0] fail_xor,      // exp ^ act : failing bit map
  // memory port (macro polarity)
  output wire              mem_cen,
  output wire [3:0]        mem_wen,
  output wire [ADDR_W-1:0] mem_a,
  output wire [DATA_W-1:0] mem_d,
  input  wire [DATA_W-1:0] mem_q
);
  localparam [ADDR_W-1:0] LAST = {ADDR_W{1'b1}};
  localparam [2:0] S_IDLE = 3'd0, S_ELEM = 3'd1, S_ISSUE = 3'd2, S_CMP = 3'd3, S_DONE = 3'd4;
  localparam [2:0] OP_W0 = 3'd1, OP_W1 = 3'd2, OP_R0 = 3'd3, OP_R1 = 3'd4;

  reg [2:0]        st;
  reg [2:0]        elem, opi;
  reg [ADDR_W-1:0] addr;

  wire [18:0] ew;
  mbist_algo_rom u_rom (.algo(cfg_algo), .idx(elem), .word(ew));
  wire        dir_dn  = ew[18];
  wire [17:0] ops     = ew[17:0];
  wire [2:0]  op_cur  = ops[opi*3 +: 3];
  wire [2:0]  op_nxt  = (opi == 3'd5) ? 3'd0 : ops[(opi+3'd1)*3 +: 3];
  wire        op_is_w = (op_cur == OP_W0) | (op_cur == OP_W1);
  wire        op_is_1 = (op_cur == OP_W1) | (op_cur == OP_R1);
  wire [DATA_W-1:0] d0   = cfg_bg ^ {DATA_W{cfg_apar & addr[0]}};
  wire [DATA_W-1:0] dat  = op_is_1 ? ~d0 : d0;
  wire        at_end  = dir_dn ? (addr == {ADDR_W{1'b0}}) : (addr == LAST);
  wire [DATA_W-1:0] xr   = mem_q ^ dat;
  wire        mism   = (st == S_CMP) & ~op_is_w & (|xr);

  assign busy    = (st != S_IDLE) & (st != S_DONE);
  assign pass    = done & ~cfg_err & (fail_cnt == 16'd0);
  assign mem_cen = ~(st == S_ISSUE);
  assign mem_wen = (st == S_ISSUE && op_is_w) ? 4'b0000 : 4'b1111;
  assign mem_a   = addr;
  assign mem_d   = dat;

  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin
      st <= S_IDLE; elem <= 3'd0; opi <= 3'd0; addr <= {ADDR_W{1'b0}};
      done <= 1'b0; cfg_err <= 1'b0; fail_cnt <= 16'd0;
      ff_addr <= {ADDR_W{1'b0}}; ff_exp <= {DATA_W{1'b0}}; ff_act <= {DATA_W{1'b0}}; ff_elem <= 3'd0;
      fail_vld <= 1'b0; fail_addr <= {ADDR_W{1'b0}}; fail_xor <= {DATA_W{1'b0}};
    end else begin
      fail_vld <= 1'b0;
      case (st)
        S_IDLE, S_DONE: if (start) begin
          done <= 1'b0; cfg_err <= 1'b0; fail_cnt <= 16'd0;
          ff_addr <= {ADDR_W{1'b0}}; ff_exp <= {DATA_W{1'b0}}; ff_act <= {DATA_W{1'b0}}; ff_elem <= 3'd0;
          elem <= 3'd0; opi <= 3'd0;
          if (cfg_algo > 3'd4) begin cfg_err <= 1'b1; done <= 1'b1; st <= S_DONE; end
          else st <= S_ELEM;
        end
        S_ELEM: begin                               // start of a march element: load address by direction
          opi  <= 3'd0;
          addr <= dir_dn ? LAST : {ADDR_W{1'b0}};
          if (ops[2:0] == 3'd0) begin done <= 1'b1; st <= S_DONE; end   // end marker: algorithm finished
          else st <= S_ISSUE;
        end
        S_ISSUE: st <= S_CMP;                       // macro samples CEN/WEN/A/D at the end of this cycle
        S_CMP: begin                                // Q (read data) is valid now
          if (mism) begin
            fail_vld  <= 1'b1; fail_addr <= addr; fail_xor <= xr;
            if (fail_cnt != 16'hFFFF) fail_cnt <= fail_cnt + 16'd1;
            if (fail_cnt == 16'd0) begin ff_addr <= addr; ff_exp <= dat; ff_act <= mem_q; ff_elem <= elem; end
          end
          if (mism & cfg_stop) begin done <= 1'b1; st <= S_DONE; end
          else if (op_nxt != 3'd0) begin opi <= opi + 3'd1; st <= S_ISSUE; end       // next op, same address
          else if (at_end) begin elem <= elem + 3'd1; st <= S_ELEM; end             // next element
          else begin addr <= dir_dn ? addr - 1'b1 : addr + 1'b1; opi <= 3'd0; st <= S_ISSUE; end
        end
        default: st <= S_IDLE;
      endcase
    end
endmodule
