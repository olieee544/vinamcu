// VinaMCU Phase 8B -- JTAG test-data registers for MBIST, SWITCHABLE half (PD_CORE, sys_clk, reset by rst_core_n).
//   stat_r : registered copy of the MBIST status word (mbist_subsys.stat_o); its output stat_c crosses to PD_AON (mbist_tdr_aon) and is ISOLATED there (clamp 0).
//   cfg_s1/s2 : 2-FF synchronisers of the always-on configuration cfg_t;   tog_s1..3 : synchroniser + edge detector of the always-on start toggle go_tog.
// Phase 8B fix (found while analysing the power states): after a core reset the synchroniser flops start at 0 while go_tog (always on) may already be 1 -> the
// edge detector would raise a SPURIOUS start pulse at wake from STANDBY or after a WDT reset (then go_rej is set).  `arm` masks the detector until the synchroniser
// has loaded the current toggle value (3 clocks after reset); a genuine toggle that arrives later passes.
module mbist_tdr_core #(parameter STW = 72) (
  input  wire           sys_clk, sys_rst_n,           // sys_clk with rst_core_n
  input  wire [11:0]    cfg_t,                         // from PD_AON (always on)
  input  wire           go_tog,                        // from PD_AON
  input  wire [STW-1:0] stat_sys,                      // from mbist_subsys (PD_CORE)
  output wire [11:0]    cfg_sys,
  output wire           go_sys,
  output wire [STW-1:0] stat_c                         // to PD_AON (isolated)
);
  localparam [11:0] CFG_RST = 12'b0100_0000_0001;
  reg [STW-1:0] stat_r;
  reg [11:0]    cfg_s1, cfg_s2;
  reg           tog_s1, tog_s2, tog_s3;
  reg [2:0]     arm;
  always @(posedge sys_clk or negedge sys_rst_n)
    if (!sys_rst_n) begin
      stat_r <= {STW{1'b0}}; cfg_s1 <= CFG_RST; cfg_s2 <= CFG_RST; tog_s1 <= 1'b0; tog_s2 <= 1'b0; tog_s3 <= 1'b0; arm <= 3'b000;
    end else begin
      stat_r <= stat_sys;
      cfg_s1 <= cfg_t; cfg_s2 <= cfg_s1; tog_s1 <= go_tog; tog_s2 <= tog_s1; tog_s3 <= tog_s2; arm <= {arm[1:0], 1'b1};
    end
  assign cfg_sys = cfg_s2;
  assign go_sys  = (tog_s2 ^ tog_s3) & arm[2];
  assign stat_c  = stat_r;
endmodule
