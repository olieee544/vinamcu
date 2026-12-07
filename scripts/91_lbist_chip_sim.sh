#!/usr/bin/env bash
# Phase 7B-3 (user flow): full-chip LBIST simulation with iverilog + the PDK cell models, testbench tb/tb_chip_lbist.v (chip pins only).
# 4-STATE: flip-flops without reset start as X (nothing initialises them, unlike 10_gl_sim.sh which uses gen_gl_init.py).  The test therefore PROVES that no X
# reaches the MISR: the signatures must be known AND equal to the expected values from the independent bench model (89_lbist_chip_model.py).
#   bash scripts/91_lbist_chip_sim.sh                                   NPAT=16 (about 2.3k clocks per session, 7 sessions)
#   NPAT=32 WRAP=gate bash scripts/91_lbist_chip_sim.sh                 WRAP=gate: simulate the synthesised wrapper syn/vinamcu_chip_lbist.syn.v (87_lbist_chip_synth.sh)
# Needs atpg32tp/ (stage 'mdl32' of run_phase7c.sh) for the expected signatures, and the PDK Verilog models next to the liberty (like 10_gl_sim.sh).
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
LIB=$(cat syn/liberty.txt); CORE=${CORE:-syn/vinamcu_top.dft32tp.v}; WRAP=${WRAP:-rtl}; NPAT=${NPAT:-16}
PDKV=$(cd "$(dirname "$LIB")/../verilog" 2>/dev/null && pwd || true)
if [ -n "$PDKV" ] && [ -f "$PDKV/primitives.v" ] && [ -f "$PDKV/sky130_fd_sc_hd.v" ]; then
  CELLS="-DFUNCTIONAL -DUNIT_DELAY=#1 $PDKV/primitives.v $PDKV/sky130_fd_sc_hd.v"; echo "cell models: PDK verilog ($PDKV)"
else echo "ERROR: PDK verilog models not found next to $LIB"; exit 1; fi
MAC="rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v"
LB="rtl/lbist/lbist_phase_shifter.v rtl/lbist/lbist_prpg.v rtl/lbist/lbist_misr.v rtl/lbist/lbist_engine.v rtl/lbist/lbist_chip_ctrl.v"
# the clock cells (ICG, clock muxes) come from the PDK models here: rtl/chip/sky130_clk_cells_sim.v is NOT read (duplicate module definitions)
if [ "$WRAP" = gate ]; then W="syn/vinamcu_chip_lbist.syn.v"; else W="$LB rtl/chip/vinamcu_occ.v rtl/chip/vinamcu_chip_lbist.v"; fi
EXP=""
if [ -d atpg32tp ]; then
  python3 scripts/89_lbist_chip_model.py --dir atpg32tp --pre-flat scan_tp/pre_flat.json --npat $NPAT --out reports/89_expected_$NPAT.txt
  EXP=$(awk '$1=="MODEL" {k++; printf "+EXP%s=%s ", (k==1?"A":"B"), $5}' reports/89_expected_$NPAT.txt)
else echo "WARNING: atpg32tp/ missing: running WITHOUT the expected-signature comparison (run stage mdl32 first)"; fi
iverilog -g2012 -DGATE_SIM -o reports/lbist_chip.out $CELLS rtl/chip/vinamcu_pll.v $MAC $W $CORE tb/tb_chip_lbist.v
vvp reports/lbist_chip.out +NPAT=$NPAT $EXP | tee reports/91_lbist_chip_sim_${WRAP}_$NPAT.log
grep -q "LBIST FULL-CHIP SIM (npat $NPAT): PASSED" reports/91_lbist_chip_sim_${WRAP}_$NPAT.log
