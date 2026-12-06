#!/usr/bin/env bash
# Phase 5C (PLL + OCC) flow. Prerequisites: Phase 4 (syn/vinamcu_top.dft.v), 5A (atpg/), 5B (atpg_tdf/).
set -eo pipefail; cd "$(dirname "$0")"
run() { echo "======== $* ========"; "$@" || { echo "######## PHASE 5C FAILED at $* ########"; exit 1; }; }
run bash 24_chip_rtl_sim.sh
run bash 25_occ_unit.sh
run bash 25b_occ_selftest.sh
run bash 26_chip_synth.sh
run bash 25_occ_unit.sh
run env MODE=sa  bash 27_chip_atpg_sim.sh
run env MODE=tdf bash 27_chip_atpg_sim.sh
run bash 27b_chip_selftest.sh
echo; echo "######## PHASE 5C (PLL + OCC) DONE ########"
