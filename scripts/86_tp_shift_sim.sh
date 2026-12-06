#!/usr/bin/env bash
# Phase 7B-2: gate-level scan SHIFT simulation (iverilog) of the netlist WITH observation flops.  Same as 15_scan_shift_sim.sh but uses
# scan_tp/vinamcu_top.chains and writes scan_tp/tb_scan_shift.v (the Phase 4 testbench tb/tb_scan_shift.v is not touched).
#   NET=syn/vinamcu_top.dft_tp.v bash scripts/86_tp_shift_sim.sh
set -e; cd "$(dirname "$0")/.."; mkdir -p reports scan_tp
LIB=$(cat syn/liberty.txt); NET=${NET:-syn/vinamcu_top.dft_tp.v}; CH=${CHAINS:-scan_tp/vinamcu_top.chains}
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
if [ -n "$PDKV" ] && [ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ]; then
  CELLS="-DFUNCTIONAL -DUNIT_DELAY=#1 $PDKV/primitives.v $PDKV/sky130_fd_sc_hd.v"
else echo "ERROR: PDK verilog models not found next to $LIB (scan cells need real models)"; exit 1; fi
python3 scripts/gen_shift_tb.py $CH scan_tp/tb_scan_shift.v
iverilog -g2012 -o reports/scan_shift_tp.out $CELLS $NET \
  rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v scan_tp/tb_scan_shift.v
vvp reports/scan_shift_tp.out | tee reports/86_scan_shift_tp.log
grep -q "SCAN SHIFT SIM: PASSED" reports/86_scan_shift_tp.log
