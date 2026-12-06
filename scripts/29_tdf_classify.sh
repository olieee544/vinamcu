#!/usr/bin/env bash
# Phase 5D.1 (transition, LOC): classify the transition faults left undetected by the Phase 5B random patterns and
# generate deterministic top-up patterns with SAT-ATPG (launch-on-capture constraints are inside the model).
# Needs: atpg_tdf/vinamcu_loc.bench + .map.json + tb_pi.mem + tb_ld.mem (Phase 5B) and python-sat.
# Env: CONF_BUDGET (default 20000)  MAX_SAT (0=all)  TIME_BUDGET (s)  OUT
set -eo pipefail; cd "$(dirname "$0")/.."
python3 -c "import pysat" 2>/dev/null || { echo "ERROR: python-sat missing -> pip install python-sat"; exit 1; }
for f in atpg_tdf/vinamcu_loc.bench atpg_tdf/vinamcu_loc.map.json atpg_tdf/tb_pi.mem atpg_tdf/tb_ld.mem; do [ -f $f ] || { echo "ERROR: $f missing (run Phase 5B: scripts/run_phase5b.sh)"; exit 1; }; done
OUT=${OUT:-atpg_5d/tdf}; mkdir -p "$OUT"
python3 scripts/fault_classify.py --mode tdf --bench atpg_tdf/vinamcu_loc.bench --map atpg_tdf/vinamcu_loc.map.json --patterns atpg_tdf --out "$OUT" \
  --conf-budget ${CONF_BUDGET:-20000} --max-sat ${MAX_SAT:-0} --time-budget ${TIME_BUDGET:-0} | tee "$OUT/run.log"
grep -q "FAULT CLASSIFY \[tdf\]: DONE" "$OUT/run.log"
