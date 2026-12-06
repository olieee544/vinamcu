`timescale 1ns/1ps
module mulint_probe;
  integer fd, cyc; reg done;
`ifndef RTL_MUL
  `define RTL_MUL genblk1.pcpi_mul
`endif
`ifdef GATE_SIM
  wire       wt  = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .pcpi_wait;
  wire       wtq = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .pcpi_wait_q;
  wire       mwg = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .mul_waiting;
  wire [6:0] mc  = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .mul_counter;
  wire       mf  = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .mul_finish;
  wire       im  = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .instr_mul;
  wire       rdy = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .pcpi_ready;
  wire [31:0] r1 = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .pcpi_rs1;
  wire [31:0] r2 = tb_vinamcu.u_sim.dut.u_cpu.\genblk1.genblk1.pcpi_mul .pcpi_rs2;
  initial fd = $fopen("reports/mulint_gate.txt", "w");
`else
  wire       wt  = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.pcpi_wait;
  wire       wtq = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.pcpi_wait_q;
  wire       mwg = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.mul_waiting;
  wire [6:0] mc  = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.mul_counter;
  wire       mf  = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.mul_finish;
  wire       im  = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.instr_mul;
  wire       rdy = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.pcpi_ready;
  wire [31:0] r1 = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.pcpi_rs1;
  wire [31:0] r2 = tb_vinamcu.u_sim.dut.u_cpu.`RTL_MUL.pcpi_rs2;
  initial fd = $fopen("reports/mulint_rtl.txt", "w");
`endif
  initial begin cyc = 0; done = 0; end
  always @(posedge tb_vinamcu.sys_clk) if (!done) begin
    if (tb_vinamcu.u_sim.dut.u_cpu.resetn === 1'b1) cyc = cyc + 1; else cyc = 0;
    if (cyc >= 50262 && cyc <= 50284)
      $fdisplay(fd, "%0d wait=%b wait_q=%b waiting=%b cnt=%b fin=%b imul=%b rdy=%b rs1=%h rs2=%h",
                cyc, wt, wtq, mwg, mc, mf, im, rdy, r1, r2);
    if (cyc == 50285) begin $fflush(fd); done = 1; end
  end
endmodule
