#!/usr/bin/env bash
# Phase 5D.1 (stuck-at): classify the faults left undetected by the Phase 5A (quaigh) patterns:
# UNOBSERVABLE / TIED / REDUNDANT (SAT proof) / TESTABLE (new top-up pattern) / ABORTED  ->  FC and TC.
# Needs: atpg/vinamcu.bench, atpg/vinamcu.map.json, atpg/tb_pi.mem, atpg/tb_ld.mem (Phase 5A) and python-sat.
# Env: CONF_BUDGET (SAT conflicts/fault, default 20000)  MAX_SAT (0=all)  TIME_BUDGET (s, 0=unlimited)  OUT
set -eo pipefail; cd "$(dirname "$0")/.."
python3 -c "import pysat" 2>/dev/null || { echo "ERROR: python-sat missing -> pip install python-sat"; exit 1; }
for f in atpg/vinamcu.bench atpg/vinamcu.map.json atpg/tb_pi.mem atpg/tb_ld.mem; do [ -f $f ] || { echo "ERROR: $f missing (run Phase 5A: scripts/run_phase5.sh)"; exit 1; }; done
OUT=${OUT:-atpg_5d/sa}; mkdir -p "$OUT"
python3 scripts/fault_classify.py --mode sa --bench atpg/vinamcu.bench --map atpg/vinamcu.map.json --patterns atpg --out "$OUT" \
  --conf-budget ${CONF_BUDGET:-20000} --max-sat ${MAX_SAT:-0} --time-budget ${TIME_BUDGET:-0} | tee "$OUT/run.log"
grep -q "FAULT CLASSIFY \[sa\]: DONE" "$OUT/run.log"
