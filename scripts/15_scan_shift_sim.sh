#!/usr/bin/env bash
# Phase 4: gate-level scan SHIFT simulation (iverilog). Flushes a pseudo-random stream through every
# chain (test_mode=1, scan_en=1) and checks scan_out == scan_in delayed by the chain latency.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
LIB=$(cat syn/liberty.txt); NET=${NET:-syn/vinamcu_top.scan.v}
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
if [ -n "$PDKV" ] && [ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ]; then
  CELLS="-DFUNCTIONAL -DUNIT_DELAY=#1 $PDKV/primitives.v $PDKV/sky130_fd_sc_hd.v"
else echo "ERROR: PDK verilog models not found next to $LIB (scan cells need real models)"; exit 1; fi
python3 scripts/gen_shift_tb.py scan/vinamcu_top.chains tb/tb_scan_shift.v
iverilog -g2012 -o reports/scan_shift.out $CELLS $NET \
  rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v tb/tb_scan_shift.v
vvp reports/scan_shift.out | tee reports/15_scan_shift.log
grep -q "SCAN SHIFT SIM: PASSED" reports/15_scan_shift.log
