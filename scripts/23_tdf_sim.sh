#!/usr/bin/env bash
# Phase 5B: apply LOC patterns to the gate-level DFT netlist through the scan pins (iverilog).
# Env: NPAT (default 16), NET (default syn/vinamcu_top.dft.v), INJECT (self-test), LOG
set -eo pipefail; cd "$(dirname "$0")/.."
LIB=$(cat syn/liberty.txt); NET=${NET:-syn/vinamcu_top.dft.v}; LOG=${LOG:-atpg_tdf/23_tdf_sim.log}
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
[ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ] || { echo "ERROR: PDK verilog models not found"; exit 1; }
python3 scripts/gen_tdf_tb.py "$NET" atpg_tdf tb/tb_tdf.v
iverilog -g2012 -DFUNCTIONAL -DUNIT_DELAY=#1 -o atpg_tdf/tb_tdf.out "$PDKV/primitives.v" "$PDKV/sky130_fd_sc_hd.v" "$NET" \
  rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v tb/tb_tdf.v
vvp atpg_tdf/tb_tdf.out | tee "$LOG"
grep -q "TDF PATTERN SIM: PASSED" "$LOG"
