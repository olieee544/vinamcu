#!/usr/bin/env bash
# Phase 6A: MBIST engine + march algorithms + fault model. ONE command; stops at the first failing step.
#   bash scripts/run_phase6a.sh 2>&1 | tee reports/run_phase6a.log
# Needs: python3, yosys, g++ (same as 02b_sim_cxxrtl.sh). Does NOT touch Phase 1-5E files.
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports
run() { echo; echo "======== $* ========"; "$@" || { echo "######## PHASE 6A FAILED at $* ########"; exit 1; }; }
run python3 scripts/mbist_algo.py --check-rom
run python3 scripts/50_mbist_faultmodel.py
run bash scripts/52_mbist_engine_sim.sh
run bash scripts/53_mbist_synth_check.sh
echo; echo "######## PHASE 6A DONE ########"
