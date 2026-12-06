#!/usr/bin/env bash
# Phase 3 flow: synthesis sky130 -> LEC -> STA -> gate-level sim -> gate-level DFT DRC/CDC.
# Re-runs the Phase 2 RTL checks first (SRAM/flash are now macro wrappers).
set -e; cd "$(dirname "$0")"
run() { echo "======== $* ========"; "$@" || { echo "######## PHASE 3 FAILED at $* ########"; exit 1; }; }
run bash 01_build_fw.sh
run bash 02_sim.sh
run bash 05_dft_drc.sh
run python3 06_drc_selftest.py
run bash 07_synth_sky130.sh
run bash 08b_lec_selftest.sh
run bash 08_lec.sh
run bash 09_sta.sh
run bash 10_gl_sim.sh
run bash 11_gl_drc.sh
run python3 11b_gl_drc_selftest.py
echo; echo "######## PHASE 3 DONE ########"
