`timescale 1ns/1ps
// Cycle-by-cycle PicoRV32 <-> pcpi_mul handshake around the first MUL (first boot only).
module mul_probe;
  `define PC tb_vinamcu.u_sim.dut.u_cpu
  integer fd, cyc; reg done;
  initial begin
`ifdef GATE_SIM
    fd = $fopen("reports/mul_gate.txt", "w");
`else
    fd = $fopen("reports/mul_rtl.txt", "w");
`endif
    cyc = 0; done = 0;
  end
  always @(posedge tb_vinamcu.sys_clk) if (!done) begin
    if (`PC.resetn === 1'b1) cyc = cyc + 1; else cyc = 0;
    if (cyc >= 50255 && cyc <= 50330)
      $fdisplay(fd, "%0d st=%h pv=%b mwait=%b mready=%b mwr=%b mrd=%h",
        cyc, `PC.cpu_state, `PC.pcpi_valid, `PC.pcpi_mul_wait, `PC.pcpi_mul_ready,
        `PC.pcpi_mul_wr, `PC.pcpi_mul_rd);
    if (cyc == 50331) begin $fflush(fd); done = 1; end
  end
endmodule
