#!/usr/bin/env bash
# Phase 7B-1: pseudo-random (LBIST) coverage of the REAL VinaMCU design: tools, self-tests, measurement, fault classification.
# Does NOT modify any RTL / netlist / Phase 1-7A result.  Inside the nix devshell + venv (needs pysat like Phase 5D, yosys + g++ for the load check).
#   bash scripts/run_phase7b1.sh 2>&1 | tee reports/run_phase7b1.log | grep -E "^=====|PASSED|FAILED|DONE|STAGE|LBIST [0-9]|coverage now|Ceiling|  [ABCD]  "
# Env: NPAT (default 8192), SAMPLE (default 600).  Time on one core: about 10 minutes.
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports build_l7
run() { echo; echo "======== $* ========"; "$@" || { echo "######## PHASE 7B-1 FAILED at $* ########"; exit 1; }; }
for f in atpg/vinamcu.bench atpg/vinamcu.map.json atpg32/vinamcu.bench; do [ -f $f ] || { echo "ERROR: $f missing"; exit 1; }; done
grep -q "4426 " atpg/18_model.rpt 2>/dev/null || echo "WARNING: atpg/18_model.rpt does not show 4426 scan cells: atpg/ is NOT the MBIST model (rerun Phase 6C p5a stage 18 first)"
run python3 scripts/77_lbist_cov_selftest.py        # coverage engine == bit-serial reference, fault by fault
run python3 scripts/79_lbist_classify_selftest.py   # SAT classifier == exhaustive truth
run bash scripts/76b_build_load_check.sh
run python3 scripts/76_lbist_load_check.py          # chain-loading model == real lbist_engine RTL with 128/129-cell chains
run python3 scripts/75_lbist_coverage.py --npat ${NPAT:-8192} --out reports/75_lbist_coverage.rpt
run python3 scripts/78_lbist_classify.py --npat ${NPAT:-8192} --sample ${SAMPLE:-600} --out reports/78_lbist_classify.rpt
echo; echo "######## PHASE 7B-1 DONE ########"
