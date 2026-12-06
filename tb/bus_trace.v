`timescale 1ns/1ps
// Trace every completed PicoRV32 bus transfer. Same format for RTL and gate-level runs.
module bus_trace;
  `define TCPU tb_vinamcu.u_sim.dut.u_cpu
  integer fd, cyc, n;
  initial begin
`ifdef GATE_SIM
    fd = $fopen("reports/trace_gate.txt", "w");
`else
    fd = $fopen("reports/trace_rtl.txt", "w");
`endif
    cyc = 0; n = 0;
  end
  always @(posedge tb_vinamcu.sys_clk) begin
    if (`TCPU.resetn === 1'b1) cyc = cyc + 1; else cyc = 0;
    if (`TCPU.mem_valid === 1'b1 && `TCPU.mem_ready === 1'b1) begin
      n = n + 1;
      $fdisplay(fd, "%0d %0d %b %h %b %h %h", n, cyc, `TCPU.mem_instr, `TCPU.mem_addr, `TCPU.mem_wstrb,
                (`TCPU.mem_wstrb != 4'b0000) ? `TCPU.mem_wdata : 32'h0,
                (`TCPU.mem_wstrb == 4'b0000) ? `TCPU.mem_rdata : 32'h0);
      if (n % 1000 == 0) $fflush(fd);
    end
  end
endmodule
