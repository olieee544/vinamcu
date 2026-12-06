#!/usr/bin/env bash
# Phase 6A: mbist_ctrl must elaborate/synthesise cleanly (no latch, no check problems). Generic gates; sky130 mapping is Phase 6C.
# v2: works with old (Yosys 0.33: "Number of cells: N") and new ("N cells") stat formats; no silent exit.
cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}
$YOSYS -p "read_verilog rtl/mbist/mbist_algo_rom.v rtl/mbist/mbist_ctrl.v; hierarchy -check -top mbist_ctrl; proc; opt; check -assert; synth -top mbist_ctrl -flatten; check -assert; tee -o reports/53_mbist_synth_stat.rpt stat" > reports/53_mbist_synth.log 2>&1
rc=$?
if [ $rc -ne 0 ]; then echo "[53] yosys FAILED (exit $rc). Last lines:"; tail -15 reports/53_mbist_synth.log; exit $rc; fi
# a real latch cell or an inferred-latch message (the 'No latch inferred' line is the harmless one)
if grep -E "Latch inferred|DLATCH|\\\$dlatch" reports/53_mbist_synth.log reports/53_mbist_synth_stat.rpt | grep -vi "no latch inferred" | grep -v "Executing PROC_DLATCH" | grep -q .; then
  echo "[53] SYNTH CHECK: FAILED (latch found)"; grep -E "Latch inferred|DLATCH|dlatch" reports/53_mbist_synth.log | grep -vi "no latch inferred" | grep -v "Executing PROC_DLATCH" | head; exit 1; fi
if ! grep -q "Found and reported 0 problems" reports/53_mbist_synth.log; then echo "[53] SYNTH CHECK: FAILED (check did not report 0 problems)"; exit 1; fi
echo "[53] cells: $(grep -iE 'number of cells|^ +[0-9]+ +cells' reports/53_mbist_synth_stat.rpt | head -1 | tr -s ' ')"
echo "=== MBIST_CTRL SYNTH CHECK: PASSED ==="
