// Power management unit (PD_AON, sys_clk). STANDBY mode: PD_CORE powered off, wake = reboot.
// Sequence  sleep: ISO on -> core reset on -> power off
//           wake : power on -> wait power-good -> ISO off -> core reset off -> RST_CAUSE.STBY
module pmu (
  input  wire clk, rst_n,
  input  wire stby_req,          // 1-cycle pulse (AON_CTRL key write)
  input  wire [1:0] wake_en,     // [0]=RTC alarm [1]=WKUP pin
  input  wire rtc_alarm,         // already synchronized to sys_clk
  input  wire wkup_pin,          // asynchronous pad
  output reg  core_pwr_en,
  output reg  core_iso_en,
  output reg  core_rst,
  output reg  stby_wake_evt
);
  localparam RUN = 3'd0, ISO_ON = 3'd1, RST_ON = 3'd2, OFF = 3'd3, PWR_ON = 3'd4, ISO_OFF = 3'd5;
  reg [2:0] st; reg [3:0] cnt; reg [1:0] wk_s;
  wire wake = (wake_en[0] & rtc_alarm) | (wake_en[1] & wk_s[1]);

  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin
      st <= RUN; cnt <= 4'd0; wk_s <= 2'b00;
      core_pwr_en <= 1'b1; core_iso_en <= 1'b0; core_rst <= 1'b0; stby_wake_evt <= 1'b0;
    end else begin
      wk_s <= {wk_s[0], wkup_pin};
      stby_wake_evt <= 1'b0;
      cnt <= cnt + 4'd1;
      case (st)
        RUN:     begin cnt <= 4'd0; if (stby_req) st <= ISO_ON; end
        ISO_ON:  begin core_iso_en <= 1'b1; if (cnt == 4'd3) begin cnt <= 4'd0; st <= RST_ON; end end
        RST_ON:  begin core_rst <= 1'b1;    if (cnt == 4'd3) begin cnt <= 4'd0; st <= OFF; end end
        OFF:     begin core_pwr_en <= 1'b0; cnt <= 4'd0; if (wake) st <= PWR_ON; end
        PWR_ON:  begin core_pwr_en <= 1'b1; if (cnt == 4'd15) begin cnt <= 4'd0; st <= ISO_OFF; end end
        ISO_OFF: begin core_iso_en <= 1'b0;
                       if (cnt == 4'd3) begin core_rst <= 1'b0; stby_wake_evt <= 1'b1; st <= RUN; end end
        default: st <= RUN;
      endcase
    end
endmodule
