#!/usr/bin/env bash
# Self-test of the OCC unit test: 4 mutants of vinamcu_occ.v, the unit test MUST fail on each.
set -eo pipefail; cd "$(dirname "$0")/.."; D=reports/occ_mutants; mkdir -p $D
mut() {  # name sed-expression
  sed "$2" rtl/chip/vinamcu_occ.v > $D/$1.v
  cmp -s $D/$1.v rtl/chip/vinamcu_occ.v && { echo "[FAIL] $1: sed pattern did not apply"; return 1; }
  iverilog -g2012 -s tb_occ -o $D/$1.out rtl/chip/sky130_clk_cells_sim.v $D/$1.v tb/tb_occ.v
  if vvp $D/$1.out > $D/$1.log 2>&1 && grep -q "OCC UNIT TEST: PASSED" $D/$1.log; then
    echo "[FAIL] $1 NOT caught"; return 1
  fi
  echo "[PASS] $1 caught: $(grep -m1 'FAIL' $D/$1.log | sed 's/^\[occ\] //')"
}
F=0
mut M1_trigger_ignores_atspeed 's/if (trig \&\& test_mode \&\& atspeed_en)/if (trig \&\& test_mode)/' || F=1
mut M2_select_ignores_atspeed  's/wire sel_slow = test_mode \& (scan_en | ~atspeed_en);/wire sel_slow = test_mode \& scan_en;/' || F=1
mut M3_three_pulses            's/parameter integer NPULSE = 2/parameter integer NPULSE = 3/' || F=1
mut M4_icg_always_on           's/.GATE(pulses\[0\])/.GATE(1'"'"'b1)/' || F=1
[ $F = 0 ] && echo "=== OCC SELF-TEST: PASSED (4/4) ===" || { echo "=== OCC SELF-TEST: FAILED ==="; exit 1; }
