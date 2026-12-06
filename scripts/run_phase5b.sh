#!/usr/bin/env bash
# Phase 5B flow: LOC transition-delay test (model -> patterns + fault grading -> tester sim -> self-test).
# Prerequisite: Phase 5A done (atpg/vinamcu.bench, atpg/vinamcu.map.json).
set -eo pipefail; cd "$(dirname "$0")"
run() { echo "======== $* ========"; "$@" || { echo "######## PHASE 5B FAILED at $* ########"; exit 1; }; }
run python3 22b_tdf_fsim_selftest.py
run bash 22_tdf.sh
run bash 23_tdf_sim.sh
run bash 23b_tdf_selftest.sh
echo; echo "######## PHASE 5B DONE ########"
