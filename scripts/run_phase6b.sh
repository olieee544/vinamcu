#!/usr/bin/env bash
# Phase 6B: ONE command, stops at the first failing step.  Needs python3, yosys, g++ (same as Phase 6A / 02b).  Does not touch Phase 1-5E results.
#   bash scripts/run_phase6b.sh 2>&1 | tee reports/run_phase6b.log
# Optional (slow, ~2 min per mutation):  bash scripts/57_mb_mutation_check.sh
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports build_mbist
run() { echo; echo "======== $* ========"; "$@" || { echo "######## PHASE 6B FAILED at $* ########"; exit 1; }; }
run bash scripts/run_phase6a.sh                                         # 6A must still be green (algorithm ROM is now a module)
run bash scripts/54_mb_build.sh                                         # CXXRTL bench of subsystem + banks + TAP
run python3 scripts/61_mb_gen_vectors.py 60 7 build_mbist/repair_vectors.txt
run bash -c './build_mbist/mb_sim build_mbist/repair_vectors.txt | tee reports/54_mb_subsystem.log; grep -q "SUBSYSTEM TEST: PASSED" reports/54_mb_subsystem.log'
run bash scripts/55_mb_system_regress.sh                                # Phase-2 firmware regression + firmware/JTAG MBIST on the real top
run bash scripts/56_mb_synth_check.sh                                   # synthesis sanity of every new/changed block
run bash scripts/58_mb_lint.sh                                          # verilator lint (skipped if verilator is not installed)
echo; echo "######## PHASE 6B DONE ########"
