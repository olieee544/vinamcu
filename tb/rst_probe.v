`timescale 1ns/1ps
// Reset / power-control signals around the gate-level hang (counter independent of CPU reset).
module rst_probe;
  `define D tb_vinamcu.u_sim.dut
  integer fd, cyc, armed, left;
  initial begin
`ifdef GATE_SIM
    fd = $fopen("reports/rst_gate.txt", "w");
`else
    fd = $fopen("reports/rst_rtl.txt", "w");
`endif
    cyc = 0; armed = 0; left = 60;
  end
  always @(posedge tb_vinamcu.sys_clk) begin
    if (`D.u_cpu.resetn === 1'b1 && !armed) cyc = cyc + 1;
    if (cyc >= 50270) armed = 1;
    if (armed && left > 0) begin
      left = left - 1;
      $fdisplay(fd, "%0d cpu_rstn=%b rst_core_n=%b mv=%b mw=%b | psel=%h pen=%b pwr=%b pwdata=%h | stby_req=%b pmu_rst=%b pwr_en=%b iso=%b wdt_to=%b",
        cyc + (60 - left - 1), `D.u_cpu.resetn, `D.rst_core_n, `D.u_cpu.mem_valid, `D.u_cpu.mem_wstrb,
        `D.PSEL, `D.PENABLE, `D.PWRITE, `D.PWDATA,
        `D.stby_req, `D.pmu_core_rst, `D.pmu_pwr_en, `D.pmu_iso_en, `D.wdt_timeout);
      if (left == 0) $fflush(fd);
    end
  end
endmodule
