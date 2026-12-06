#!/usr/bin/env bash
# Phase 6C: independent front-end check of the whole RTL with Verilator (a second parser/elaborator besides Yosys + iverilog).
# FAIL only on real errors (%Error) and on latch / multi-driver / combinational-loop warnings in the 6B files.
#   bash scripts/58_mb_lint.sh 2>&1 | tee reports/58_mb_lint.log
cd "$(dirname "$0")/.."; mkdir -p reports
command -v verilator > /dev/null || { echo "[58] verilator not found (nix develop shell has it?) -> step skipped"; exit 0; }
verilator --lint-only -Wall -Wno-fatal -DSYNTHESIS --top-module vinamcu_top $(tr '\n' ' ' < rtl/filelist.f) > reports/58_lint_all.txt 2>&1
rc=$?
NERR=$(grep -c '^%Error' reports/58_lint_all.txt)
MINE='rtl/mbist/|rtl/mem/ahb_sram_mb|rtl/mem/macros/sram_col|rtl/dft/jtag_tap|rtl/top/vinamcu_top'
grep -E '^%Warning' reports/58_lint_all.txt | grep -E "$MINE" > reports/58_lint_6b_files.txt
BAD=$(grep -E 'LATCH|MULTIDRIVEN|UNOPTFLAT|COMBDLY|CASEINCOMPLETE|IMPLICIT' reports/58_lint_6b_files.txt | wc -l)
echo "[58] verilator exit=$rc  errors=$NERR  warnings in 6B files=$(wc -l < reports/58_lint_6b_files.txt)  (latch/multidriver/comb-loop class: $BAD)"
[ "$NERR" = 0 ] && [ "$BAD" = 0 ] && echo "=== MBIST LINT: PASSED ===" || { grep -E '^%Error' reports/58_lint_all.txt | head; grep -E 'LATCH|MULTIDRIVEN|UNOPTFLAT|COMBDLY' reports/58_lint_6b_files.txt | head; echo "=== MBIST LINT: FAILED ==="; exit 1; }
