#!/usr/bin/env bash
# Phase 2 flow. Stops at the first failing step.
set -e; cd "$(dirname "$0")"
STEPS="01_build_fw.sh 02_sim.sh 03_lint.sh 04_synth_check.sh 05_dft_drc.sh"
for s in $STEPS; do
  echo "======== $s ========"
  bash $s || { echo "######## PHASE 2 FAILED at $s ########"; exit 1; }
done
echo "======== 06_drc_selftest.py ========"
python3 06_drc_selftest.py || { echo "######## PHASE 2 FAILED at 06_drc_selftest.py ########"; exit 1; }
echo; echo "######## PHASE 2 DONE ########"
