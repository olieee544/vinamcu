#!/usr/bin/env bash
# Phase 3.6: gate-level simulation (zero-delay functional) of the sky130 netlist running firmware.
# Cell models: PDK verilog (primitives.v + sky130_fd_sc_hd.v) if available,
#              else Verilog generated from the liberty used for mapping.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}
LIB=$(cat syn/liberty.txt)
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
if [ -n "$PDKV" ] && [ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ]; then
  CELLS="-DFUNCTIONAL -DUNIT_DELAY=#1 $PDKV/primitives.v $PDKV/sky130_fd_sc_hd.v"; MODEL="PDK verilog ($PDKV)"
else
  CELLS="techlib/sky130_fd_sc_hd_func_cells.v"; MODEL="functional models (techlib, zero delay)"
fi
echo "cell models: $MODEL"
iverilog -g2012 -DGATE_SIM -o reports/gl_sim_g.out $CELLS syn/vinamcu_top.syn.v \
  rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v \
  $(tr '\n' ' ' < tb/filelist_tb.f) tb/tb_vinamcu.v tb/gl_init.v tb/bus_trace.v
vvp reports/gl_sim_g.out | tee reports/10_gl_sim_g.log
grep -q "SYSTEM SIM \[GATE\]: PASSED" reports/10_gl_sim_g.log
