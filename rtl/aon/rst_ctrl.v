// Reset controller (PD_AON, sys_clk).
//   rst_aon_n  : POR only                       -> AON logic (RST_CAUSE, BKP, PMU, RTC bus side)
//   rst_core_n : POR | WDT (held 16 clk) | PMU  -> PD_CORE
//   rtc_rst_n  : POR synchronized to rtc_clk    -> RTC counter domain
// DFT rule: internally generated reset sources (WDT, PMU) are registered (glitch-free) and
// blocked by test_mode, so every async reset pin is driven from por_n in test mode.
module rst_ctrl (
  input  wire sys_clk, rtc_clk, por_n, test_mode,
  input  wire wdt_timeout,      // 1-cycle pulse from core WDT
  input  wire pmu_core_rst,     // level from PMU
  output wire rst_aon_n, rst_core_n, rtc_rst_n,
  output reg  wdt_reset_evt     // 1-cycle pulse -> RST_CAUSE.WDT
);
  rst_sync u_sync_aon (.clk(sys_clk), .rst_n_in(por_n), .test_mode(test_mode), .rst_n_out(rst_aon_n));
  rst_sync u_sync_rtc (.clk(rtc_clk), .rst_n_in(por_n), .test_mode(test_mode), .rst_n_out(rtc_rst_n));

  reg [3:0] hold;
  reg       core_rst_req;
  always @(posedge sys_clk or negedge rst_aon_n)
    if (!rst_aon_n) begin hold <= 4'd0; core_rst_req <= 1'b0; wdt_reset_evt <= 1'b0; end
    else begin
      wdt_reset_evt <= wdt_timeout & (hold == 4'd0);
      if (wdt_timeout)        hold <= 4'd15;
      else if (hold != 4'd0)  hold <= hold - 4'd1;
      core_rst_req <= (hold != 4'd0) | wdt_timeout | pmu_core_rst;
    end

  wire core_src_n = por_n & ~(core_rst_req & ~test_mode);
  rst_sync u_sync_core (.clk(sys_clk), .rst_n_in(core_src_n), .test_mode(test_mode), .rst_n_out(rst_core_n));
endmodule
