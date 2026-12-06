#!/usr/bin/env bash
# Phase 7A: lbist_engine must elaborate/synthesise cleanly (Yosys check -assert = 0 problems, no latch) at the default size.
# Generic gates here; Sky130 mapping + LEC are Phase 7B/7C.   bash scripts/72_lbist_synth_check.sh 2>&1 | tee reports/72_lbist_synth_check.log
cd "$(dirname "$0")/.."; mkdir -p reports; YOSYS=${YOSYS:-yosys}
RTL="rtl/lbist/lbist_phase_shifter.v rtl/lbist/lbist_prpg.v rtl/lbist/lbist_misr.v rtl/lbist/lbist_engine.v"
for P in "-set NCH 32 -set CHLEN 144 -set MISR_W 32" "-set NCH 16 -set CHLEN 10 -set MISR_W 16"; do
  tag=$(echo "$P" | tr -d ' -' | sed 's/set//g')
  $YOSYS -p "read_verilog -DSYNTHESIS $RTL; chparam $P lbist_engine; hierarchy -check -top lbist_engine; proc; opt; check -assert; synth -top lbist_engine -flatten; check -assert; tee -o reports/72_$tag.stat stat" > reports/72_$tag.log 2>&1
  rc=$?
  if [ $rc -ne 0 ]; then echo "[72] yosys FAILED (exit $rc) for $P"; tail -15 reports/72_$tag.log; exit $rc; fi
  grep -q "Found and reported 0 problems" reports/72_$tag.log || { echo "[72] check did not report 0 problems ($P)"; exit 1; }
  if grep -E "Latch inferred|DLATCH|dlatch" reports/72_$tag.log reports/72_$tag.stat | grep -vi "no latch inferred" | grep -v "Executing PROC_DLATCH" | grep -q .; then echo "[72] LATCH found ($P)"; exit 1; fi
  cells=$(grep -iE 'number of cells|^ +[0-9]+ +cells' reports/72_$tag.stat | head -1 | tr -s ' ')
  ff=$(grep -E 'DFF' reports/72_$tag.stat | awk '{s+=$1} END{print s+0}')
  echo "[72] $P :$cells, flops $ff"
done
echo "=== LBIST_ENGINE SYNTH CHECK: PASSED ==="
