`timescale 1ns/1ps
module x_probe;
  reg seen = 0;
  always @(posedge tb_vinamcu.sys_clk) if (!seen && tb_vinamcu.por_n) begin
    if (tb_vinamcu.u_sim.dut.u_cpu.mem_valid === 1'bx || ^tb_vinamcu.u_sim.dut.u_cpu.mem_addr === 1'bx ||
        ^tb_vinamcu.u_sim.dut.u_cpu.mem_rdata === 1'bx || tb_vinamcu.core_pwr_en === 1'bx) begin
      seen = 1;
      $display("[xprobe] %0t: FIRST X  valid=%b addr=%h wdata=%h rdata=%h pwr_en=%b", $time,
        tb_vinamcu.u_sim.dut.u_cpu.mem_valid, tb_vinamcu.u_sim.dut.u_cpu.mem_addr,
        tb_vinamcu.u_sim.dut.u_cpu.mem_wdata, tb_vinamcu.u_sim.dut.u_cpu.mem_rdata, tb_vinamcu.core_pwr_en);
      #20000 $finish;
    end
  end
endmodule
