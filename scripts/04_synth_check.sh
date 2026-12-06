#!/usr/bin/env bash
# Generic structural synth check: no latch, no comb loop, no multi-driver.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}
$YOSYS -q -l reports/04_synth.log -p "read_verilog -DSYNTHESIS $(tr '\n' ' ' < rtl/filelist.f); \
  hierarchy -check -top vinamcu_top; proc; select -assert-none t:\$dlatch t:\$adlatch t:\$dlatchsr; \
  flatten; synth -top vinamcu_top -run coarse; check -assert; tee -q -o reports/04_synth_stat.rpt stat"
echo "=== SYNTH CHECK: PASSED (no latch, no comb loop, no multi-driver) ==="
grep -E "cells$|cells " reports/04_synth_stat.rpt | head -3
