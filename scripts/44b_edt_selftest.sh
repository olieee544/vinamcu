#!/usr/bin/env bash
# Self-test of the chip-level EDT pattern simulation: stuck-at on the D pin of an EDT scan cell (taken from
# inject_candidates.txt: its response toggles over the first patterns) -> the simulation MUST fail.
set -eo pipefail; cd "$(dirname "$0")/.."
DATA=${DATA:-atpg32/edt}; NP=${NPAT:-8}
SEL=$(grep -v '^#' $DATA/inject_candidates.txt | head -1 | awk '{print $1 ":" $2}')
[ -n "$SEL" ] || { echo "ERROR: no inject candidate in $DATA/inject_candidates.txt"; exit 1; }
echo "inject stuck-at on $SEL (first $NP EDT patterns, chip level)"
if NPAT=$NP INJECT="$SEL" LOG=$DATA/44b_selftest.log bash scripts/44_edt_sim.sh > /dev/null 2>&1; then
  echo "[FAIL] injected defect NOT detected"; echo "=== EDT SELF-TEST: FAILED ==="; exit 1
fi
grep -q "EDT PATTERN SIM (CHIP, OCC+EDT): FAILED" $DATA/44b_selftest.log || { echo "[FAIL] simulation did not run (see $DATA/44b_selftest.log)"; exit 1; }
echo "[PASS] detected: $(grep -m1 '\[edt\] pattern' $DATA/44b_selftest.log)"
echo "=== EDT SELF-TEST: PASSED ==="
