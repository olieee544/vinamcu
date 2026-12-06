#!/usr/bin/env bash
# Phase 5E-1: EDT hardware + model (no netlist needed): generate RTL, RTL-vs-model self-test, encodability study.
set -eo pipefail; cd "$(dirname "$0")/.."
run() { echo "======== $* ========"; "$@" || { echo "######## PHASE 5E-1 FAILED at $* ########"; exit 1; }; }
run python3 scripts/gen_edt_rtl.py ${EDT_LENS_FILE:+--lens-file "$EDT_LENS_FILE"}
run python3 scripts/32_edt_selftest.py
run python3 scripts/33_edt_encodability.py 100
echo; echo "######## PHASE 5E-1 DONE ########"
