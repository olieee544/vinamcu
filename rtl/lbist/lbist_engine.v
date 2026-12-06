// VinaMCU Phase 7A -- LBIST engine (STUMPS): PRPG -> NCH scan chains of CHLEN cells -> MISR, with sequencer.
//
// One session (start pulse, cfg_* sampled at start):
//   phase p = 0 .. NPAT :  SHIFT CHLEN cycles (scan_en=1): PRPG advances, chain_in <- PRPG channels,
//                          MISR absorbs chain_out for p >= 1 (phase 0 unloads the unknown power-up state: masked)
//                          then, for p < NPAT, one CAP cycle (scan_en=0, cap_pulse=1 = capture clock edge).
//   FIN (1 cycle): done<=1, pass <= (MISR == cfg_golden).    Phase NPAT is the final unload (no capture after it).
//   Cycles from the start edge to done: (NPAT+1)*CHLEN + NPAT + 2.
// Errors: cfg_seed == 0 (LFSR lock-up) or cfg_npat == 0 -> err=1, done=1, pass=0 immediately, nothing runs.
// start is ignored while busy.  Everything is re-initialised by start, so sessions can follow each other without reset.
// Integration notes (7B): scan_en/cap_pulse gate the scan/capture clocks (OCC / ICG), chain_in/chain_out go to the 32 chains,
// all primary inputs are held, X sources must be bounded (existing X-bound muxes), only sys_clk-domain flops are on the chains.
module lbist_engine #(
  parameter NCH = 32, CHLEN = 144, MISR_W = 32, NPW = 24
) (
  input  wire              clk, rst_n,
  input  wire              start,
  input  wire [63:0]       cfg_seed,
  input  wire [NPW-1:0]    cfg_npat,
  input  wire [MISR_W-1:0] cfg_golden,
  output wire              scan_en,
  output wire              cap_pulse,
  output wire [NCH-1:0]    chain_in,
  input  wire [NCH-1:0]    chain_out,
  output wire              busy,
  output reg               done, pass, err,
  output wire [MISR_W-1:0] signature,
  output wire [NPW-1:0]    pat_done
);
  localparam CW = (CHLEN > 1) ? $clog2(CHLEN) : 1;
  localparam [2:0] S_IDLE = 3'd0, S_SHIFT = 3'd1, S_CAP = 3'd2, S_FIN = 3'd3, S_DONE = 3'd4;
  reg [2:0]        st;
  reg [CW-1:0]     cnt;
  reg [NPW-1:0]    ph, npat_r;
  reg [MISR_W-1:0] gold_r;

  wire accept = start & ((st == S_IDLE) | (st == S_DONE));
  wire bad    = (cfg_seed == 64'd0) | (cfg_npat == {NPW{1'b0}});
  wire go     = accept & ~bad;
  wire shifting = (st == S_SHIFT);

  lbist_prpg #(.NCH(NCH)) u_prpg (.clk(clk), .rst_n(rst_n), .load(go), .seed(cfg_seed), .adv(shifting),
                                  .ch(chain_in), .state());
  lbist_misr #(.W(MISR_W), .NIN(NCH)) u_misr (.clk(clk), .rst_n(rst_n), .clr(go), .en(shifting & (ph != {NPW{1'b0}})),
                                              .din(chain_out), .sig(signature));

  assign scan_en   = shifting;
  assign cap_pulse = (st == S_CAP);
  assign busy      = (st == S_SHIFT) | (st == S_CAP) | (st == S_FIN);
  assign pat_done  = ph;

  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin
      st <= S_IDLE; cnt <= {CW{1'b0}}; ph <= {NPW{1'b0}}; npat_r <= {NPW{1'b0}}; gold_r <= {MISR_W{1'b0}};
      done <= 1'b0; pass <= 1'b0; err <= 1'b0;
    end else begin
      case (st)
        S_IDLE, S_DONE: if (accept) begin
          done <= 1'b0; pass <= 1'b0; err <= 1'b0; cnt <= {CW{1'b0}}; ph <= {NPW{1'b0}};
          npat_r <= cfg_npat; gold_r <= cfg_golden;
          if (bad) begin err <= 1'b1; done <= 1'b1; st <= S_DONE; end
          else st <= S_SHIFT;
        end
        S_SHIFT: begin
          if (cnt == CHLEN - 1) begin
            cnt <= {CW{1'b0}};
            st  <= (ph == npat_r) ? S_FIN : S_CAP;
          end else cnt <= cnt + 1'b1;
        end
        S_CAP: begin ph <= ph + 1'b1; st <= S_SHIFT; end
        S_FIN: begin done <= 1'b1; pass <= (signature == gold_r); st <= S_DONE; end
        default: st <= S_IDLE;
      endcase
    end
endmodule
