#!/usr/bin/env bash
# Phase 5A flow: stuck-at ATPG (full scan) -> expected responses -> tester simulation on the DFT netlist.
# Prerequisite: Phase 4 done (syn/vinamcu_top.dft.v, scan/vinamcu_top.chains).
set -eo pipefail; cd "$(dirname "$0")"
run() { echo "======== $* ========"; "$@" || { echo "######## PHASE 5 FAILED at $* ########"; exit 1; }; }
run python3 gen_test_protocol.py
run bash 18_atpg_model.sh
run bash 19_atpg.sh
run bash 20_atpg_sim.sh
run bash 20b_atpg_selftest.sh
echo; echo "######## PHASE 5A DONE ########"
