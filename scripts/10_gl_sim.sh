#!/usr/bin/env bash
# Phase 3.6: gate-level simulation (zero-delay functional) of the sky130 netlist running firmware.
# Cell models: PDK verilog (primitives.v + sky130_fd_sc_hd.v) if available,
#              else Verilog generated from the liberty used for mapping.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}
LIB=$(cat syn/liberty.txt); NET=${NET:-syn/vinamcu_top.syn.v}   # NET=syn/vinamcu_top.dft.v for the DFT netlist
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
if [ -n "$PDKV" ] && [ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ]; then
  CELLS="-DFUNCTIONAL -DUNIT_DELAY=#1 $PDKV/primitives.v $PDKV/sky130_fd_sc_hd.v"; MODEL="PDK verilog ($PDKV)"
else
  CELLS="techlib/sky130_fd_sc_hd_func_cells.v"; MODEL="functional models (techlib, zero delay)"
fi
echo "cell models: $MODEL   netlist: $NET"
# non-reset FFs start at X; gate models are X-pessimistic -> init them during POR (like +initreg)
python3 scripts/gen_gl_init.py $NET tb/gl_init.v ${GL_INIT:-0}
iverilog -g2012 -DGATE_SIM -o reports/gl_sim.out $CELLS $NET \
  rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v \
  $(tr '\n' ' ' < tb/filelist_tb.f) tb/tb_vinamcu.v tb/gl_init.v
vvp reports/gl_sim.out | tee reports/10_gl_sim.log
grep -q "SYSTEM SIM \[GATE\]: PASSED" reports/10_gl_sim.log
