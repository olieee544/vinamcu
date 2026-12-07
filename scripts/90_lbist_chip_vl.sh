#!/usr/bin/env bash
# Phase 7B-3 (sandbox / CI): full-chip LBIST simulation with Verilator (2-state, --timing) using tb/tb_chip_lbist.v and cell models generated from the
# functional liberty.  The user flow runs the SAME testbench with iverilog and the PDK cell models (scripts/91_lbist_chip_sim.sh).
#   CORE=syn/vinamcu_top.dft32tp.v  WRAP=rtl|gate  INIT=0|1  NPAT=16  bash scripts/90_lbist_chip_vl.sh
#   INIT = power-up value of every flip-flop without reset: the signature must NOT depend on it
cd "$(dirname "$0")/.."; mkdir -p build_l7c; LIB=$(cat syn/liberty.txt); CORE=${CORE:-syn/vinamcu_top.dft32tp.v}; WRAP=${WRAP:-rtl}; INIT=${INIT:-0}; NPAT=${NPAT:-16}
VL=${VERILATOR:-verilator}; D=build_l7c/vl_i${INIT}_${WRAP}
stage() { echo "[90] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[90] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
stage "cell models (INIT=$INIT)" python3 scripts/87_gen_cell_models.py "$LIB" build_l7c/cells_i$INIT.v $INIT
MAC="rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v"
LB="rtl/lbist/lbist_phase_shifter.v rtl/lbist/lbist_prpg.v rtl/lbist/lbist_misr.v rtl/lbist/lbist_engine.v rtl/lbist/lbist_chip_ctrl.v"
if [ "$WRAP" = gate ]; then W="syn/vinamcu_chip_lbist.syn.v rtl/chip/sky130_clk_cells_sim.v"; else W="$LB rtl/chip/vinamcu_occ.v rtl/chip/vinamcu_chip_lbist.v rtl/chip/sky130_clk_cells_sim.v"; fi
PLL=${PLL:-rtl/chip/vinamcu_pll.v}
rm -rf $D
stage "verilate" $VL --binary --timing -Wno-fatal -Wno-lint -Wno-style -Wno-TIMESCALEMOD -Wno-UNOPTFLAT -Wno-MULTIDRIVEN --top-module tb_chip_lbist \
  --output-split 3000 --output-split-cfuncs 600 -Mdir $D -o sim -j 1 -CFLAGS "-std=c++20 -fcoroutines -O0" -MAKEFLAGS "CFG_CXXFLAGS_PCH_I=-include" \
  build_l7c/cells_i$INIT.v $PLL $MAC $W $CORE tb/tb_chip_lbist.v
EXP=""; [ -f build_l7c/expected.txt ] && EXP=$(awk -v n=$NPAT '$1=="MODEL" && $4==n {k++; printf "+EXP%s=%s ", (k==1?"A":"B"), $5}' build_l7c/expected.txt)
echo "[90] running ./$D/sim +NPAT=$NPAT $EXP"
./$D/sim +NPAT=$NPAT $EXP 2>&1 | tee reports/90_lbist_chip_vl_i${INIT}_${WRAP}.log
grep -q "LBIST FULL-CHIP SIM (npat $NPAT): PASSED" reports/90_lbist_chip_vl_i${INIT}_${WRAP}.log
