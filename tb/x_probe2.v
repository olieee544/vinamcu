`timescale 1ns/1ps
module x_probe2;
  `define CPU tb_vinamcu.u_sim.dut.u_cpu
  reg seen = 0; reg [31:0] last_pc = 0; integer nfetch = 0;
  always @(posedge tb_vinamcu.sys_clk) if (!seen && `CPU.resetn === 1'b1) begin
    if (`CPU.mem_valid === 1'b1 && `CPU.mem_instr === 1'b1 && `CPU.mem_ready === 1'b1) begin
      last_pc = `CPU.mem_addr; nfetch = nfetch + 1;
    end
    if (`CPU.mem_valid === 1'bx ||
        (`CPU.mem_valid === 1'b1 && ^`CPU.mem_addr  === 1'bx) ||
        (`CPU.mem_valid === 1'b1 && `CPU.mem_ready === 1'b1 && `CPU.mem_wstrb === 4'b0000 && ^`CPU.mem_rdata === 1'bx) ||
        (`CPU.mem_valid === 1'b1 && |`CPU.mem_wstrb === 1'b1 && ^`CPU.mem_wdata === 1'bx) ||
        tb_vinamcu.core_pwr_en === 1'bx || tb_vinamcu.cpu_trap === 1'bx) begin
      seen = 1;
      $display("[xprobe2] t=%0t ps: FIRST REAL X  fetches=%0d last_pc=%h | valid=%b instr=%b ready=%b addr=%h wstrb=%b wdata=%h rdata=%h pwr_en=%b trap=%b",
        $time, nfetch, last_pc, `CPU.mem_valid, `CPU.mem_instr, `CPU.mem_ready, `CPU.mem_addr,
        `CPU.mem_wstrb, `CPU.mem_wdata, `CPU.mem_rdata, tb_vinamcu.core_pwr_en, tb_vinamcu.cpu_trap);
      #20000 $finish;
    end
  end
endmodule
