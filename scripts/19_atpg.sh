#!/usr/bin/env bash
# Phase 5.2: stuck-at ATPG with quaigh on the full-scan model, then expected responses + tester data.
# Env: QUAIGH_OPTS (e.g. "-r 2000 --seed 3"), FSIM (sampled faults for the independent coverage, default 3000)
set -eo pipefail; cd "$(dirname "$0")/.."
command -v quaigh > /dev/null || { echo "ERROR: quaigh not found (run inside nix develop)"; exit 1; }
[ -f atpg/vinamcu.bench ] || { echo "ERROR: run 18_atpg_model.sh first"; exit 1; }
echo "quaigh atpg atpg/vinamcu.bench -o atpg/vinamcu.test ${QUAIGH_OPTS:-}"
( time quaigh atpg atpg/vinamcu.bench -o atpg/vinamcu.test ${QUAIGH_OPTS:-} ) 2>&1 | tr '\r' '\n' | grep -v '^\s*$' | tail -25 | tee atpg/19_quaigh.log
python3 scripts/atpg_patterns.py atpg/vinamcu.test atpg/vinamcu.bench atpg/vinamcu.map.json atpg --fsim ${FSIM:-3000} \
  | tee atpg/19_patterns.rpt
