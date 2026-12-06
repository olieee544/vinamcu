#!/usr/bin/env bash
# Phase 5.3: apply the ATPG patterns to the gate-level DFT netlist through the scan pins (iverilog).
# Env: NPAT (default 32), NET (default syn/vinamcu_top.dft.v), INJECT="<cell>:<0|1>" (self-test only),
#      LOG (default atpg/20_atpg_sim.log)
set -eo pipefail; cd "$(dirname "$0")/.."
LIB=$(cat syn/liberty.txt); NET=${NET:-syn/vinamcu_top.dft.v}; LOG=${LOG:-atpg/20_atpg_sim.log}
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
[ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ] || { echo "ERROR: PDK verilog models not found"; exit 1; }
python3 scripts/gen_atpg_tb.py "$NET" atpg tb/tb_atpg.v
iverilog -g2012 -DFUNCTIONAL -DUNIT_DELAY=#1 -o atpg/tb_atpg.out "$PDKV/primitives.v" "$PDKV/sky130_fd_sc_hd.v" "$NET" \
  rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v tb/tb_atpg.v
vvp atpg/tb_atpg.out | tee "$LOG"
grep -q "ATPG PATTERN SIM: PASSED" "$LOG"
