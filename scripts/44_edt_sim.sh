#!/usr/bin/env bash
# Phase 5E: apply the EDT patterns to the CHIP gate netlist (PLL + OCC + EDT + 32-chain DFT core) through the chip pins only.
# Env: NPAT (default 16), CORE (default syn/vinamcu_top.dft32.v), DATA (default atpg32/edt), REF_PERIOD (500), INJECT, LOG
set -eo pipefail; cd "$(dirname "$0")/.."
DATA=${DATA:-atpg32/edt}; LIB=$(cat syn/liberty.txt); CORE=${CORE:-syn/vinamcu_top.dft32.v}; LOG=${LOG:-$DATA/44_edt_sim.log}
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
[ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ] || { echo "ERROR: PDK verilog models not found next to $LIB"; exit 1; }
[ -f syn/vinamcu_chip_edt.syn.v ] || { echo "ERROR: run scripts/43_edt_chip_synth.sh first"; exit 1; }
[ -f $DATA/tb_meta.json ] || { echo "ERROR: $DATA/tb_meta.json missing (run scripts/run_phase5e.sh / edt_atpg.py first)"; exit 1; }
python3 scripts/gen_edt_tb.py syn/vinamcu_chip_edt.syn.v $DATA tb/tb_edt.v
iverilog -g2012 -s tb_edt -DFUNCTIONAL -DUNIT_DELAY=#1 -o $DATA/tb_edt.out "$PDKV/primitives.v" "$PDKV/sky130_fd_sc_hd.v" \
  rtl/chip/vinamcu_pll.v syn/vinamcu_chip_edt.syn.v "$CORE" rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v tb/tb_edt.v
vvp $DATA/tb_edt.out | tee "$LOG"
grep -q "EDT PATTERN SIM (CHIP, OCC+EDT): PASSED" "$LOG"
