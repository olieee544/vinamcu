#!/usr/bin/env bash
# Phase 4 flow: scan insertion -> chain trace -> memory X-bound -> LEC -> DRC -> shift sim -> GL sim.
# Stops at the first failing step. Final DFT netlist: syn/vinamcu_top.dft.v
set -e; cd "$(dirname "$0")"
run() { echo "======== $* ========"; "$@" || { echo "######## PHASE 4 FAILED at $* ########"; exit 1; }; }
run bash 12_scan_insert.sh
run bash 13_scan_chain_check.sh
run python3 13b_scan_chain_selftest.py
run bash 16_xbound.sh
run bash 16b_xbound_selftest.sh
run python3 gen_test_protocol.py
run bash 17_lec_dft.sh
run env NET=syn/vinamcu_top.dft.v bash 11_gl_drc.sh
run env NET=syn/vinamcu_top.dft.v bash 15_scan_shift_sim.sh
run env NET=syn/vinamcu_top.dft.v bash 10_gl_sim.sh
echo; echo "######## PHASE 4 DONE ########"
