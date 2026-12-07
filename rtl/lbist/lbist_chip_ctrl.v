// VinaMCU Phase 7B-3 -- LBIST chip-level controller: configuration / result shift register + lbist_engine (STUMPS).
// Lives in the CHIP wrapper (outside the core, like the EDT logic) so its flip-flops are never on the scan chains it drives.
//
// Pin protocol (3 inputs, 4 outputs = the pins the EDT variant used for edt_in / scan_en / edt_out):
//   cfg_en  : 1 = shift the configuration register on every clk edge (ignored while busy and when test_mode = 0)
//   si      : serial data in           so : serial data out (MSB of the register)
//   start   : level sampled on every clk edge while idle; start = 1 launches one session (ignored while busy, test_mode = 0)
//   busy / done / pass : session status (done and pass stay set until the next start; err = bad configuration, nothing runs)
// Register (SRW = 64 + NPW + MISR_W + MISR_W bits, shifted MSB first, shift left):   [SRW-1:SRW-64] seed | npat | golden | signature
//   First bit shifted OUT = seed[63], last bit out = signature[0].  The signature field is loaded in parallel in the engine's FIN state (the same clock edge on
//   which lb_done rises; busy = 1 there, so it can never collide with a configuration shift): the tester may start shifting in the very next clock after lb_done
//   and reads out seed, npat, golden and the measured signature while the next configuration is shifted in.  Config bits are stable while busy; the engine
//   latches them at start.  (7B-3 bug fix: the first version loaded the signature one clock AFTER done and gave that load priority over the shift, so a shift
//   started right after done lost its first bit.)
// Clock: clk = the core clock (OCC output) = test_clk in test mode.  A session needs (npat+1)*CHLEN + npat + 2 clock edges.
module lbist_chip_ctrl #(
  parameter NCH = 32, CHLEN = 133, MISR_W = 32, NPW = 24
) (
  input  wire           clk, rst_n, test_mode,
  input  wire           cfg_en, si, start,
  output wire           so, busy, done, pass, err,
  output wire           scan_en,
  output wire [NCH-1:0] chain_in,
  input  wire [NCH-1:0] chain_out
);
  localparam SRW = 64 + NPW + MISR_W + MISR_W;
  reg  [SRW-1:0] sr;
  wire [MISR_W-1:0] sig;
  wire           cap_pulse;
  wire           fin     = busy & ~scan_en & ~cap_pulse;       // engine FIN state (busy states are SHIFT, CAP, FIN)
  wire           sh      = cfg_en & test_mode & ~busy;
  wire           start_g = start & test_mode;

  lbist_engine #(.NCH(NCH), .CHLEN(CHLEN), .MISR_W(MISR_W), .NPW(NPW)) u_eng (
    .clk(clk), .rst_n(rst_n), .start(start_g),
    .cfg_seed(sr[SRW-1 -: 64]), .cfg_npat(sr[SRW-65 -: NPW]), .cfg_golden(sr[MISR_W + MISR_W - 1 -: MISR_W]),
    .scan_en(scan_en), .cap_pulse(cap_pulse), .chain_in(chain_in), .chain_out(chain_out),
    .busy(busy), .done(done), .pass(pass), .err(err), .signature(sig), .pat_done());

  always @(posedge clk or negedge rst_n)
    if (!rst_n) sr <= {SRW{1'b0}};
    else if (fin) sr[MISR_W-1:0] <= sig;                         // result capture (FIN state: MISR final, busy = 1 so no shift can happen)
    else if (sh)  sr <= {sr[SRW-2:0], si};
  assign so = sr[SRW-1];
endmodule
