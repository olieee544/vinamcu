#!/usr/bin/env bash
# Phase 7A: LBIST engine (PRPG + phase shifter + MISR + sequencer), generator, independent model.  ONE command, stops at the first failing step.
#   bash scripts/run_phase7a.sh 2>&1 | tee reports/run_phase7a.log | grep -E "^=====|PASSED|FAILED|DONE|STAGE"
# Needs: python3, yosys, g++ (run inside the nix devshell + venv like every other phase).  Touches NO Phase 1-6 file.
# Optional (about 1 min per mutation):  bash scripts/73_lbist_mutation_check.sh
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports build_lbist
run() { echo; echo "======== $* ========"; "$@" || { echo "######## PHASE 7A FAILED at $* ########"; exit 1; }; }
run python3 scripts/lbist_gen.py --check          # polynomials primitive, phase-shifter algebra, generated Verilog up to date
run python3 scripts/70_lbist_model.py --selfcheck # MISR theory checks
run bash scripts/71_lbist_engine_sim.sh           # RTL vs independent model, 3 configurations
run bash scripts/72_lbist_synth_check.sh          # synthesis sanity, no latch
echo; echo "######## PHASE 7A DONE ########"
