#!/usr/bin/env bash
# Phase 5D flow: self-tests of the analysis engine, then fault classification + top-up, then SCOAP/TPI analysis.
# Prerequisites: Phase 5A + 5B done (atpg/, atpg_tdf/), pip install python-sat (inside the nix devshell venv).
set -eo pipefail; cd "$(dirname "$0")"
run() { echo "======== $* ========"; "$@" || { echo "######## PHASE 5D FAILED at $* ########"; exit 1; }; }
run python3 28b_faultlib_selftest.py 60 11
run python3 28c_classify_selftest.py 4 3
run python3 28d_tpi_selftest.py
run bash 28_classify_sa.sh
run bash 29_tdf_classify.sh
run bash 30_scoap_tpi.sh
echo; echo "######## PHASE 5D DONE (analysis; netlist not modified) ########"
