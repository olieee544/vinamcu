#!/usr/bin/env bash
# Phase 7B: builds build_l7/load_sim = lbist_engine RTL (Yosys CXXRTL) + harness tb/lbist/lbist_load_check.cpp (used by 76_lbist_load_check.py).
cd "$(dirname "$0")/.."; mkdir -p build_l7; . scripts/cxxrtl_env.sh
stage() { echo "[76b] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[76b] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
RTL="rtl/lbist/lbist_phase_shifter.v rtl/lbist/lbist_prpg.v rtl/lbist/lbist_misr.v rtl/lbist/lbist_engine.v"
stage "yosys write_cxxrtl" $YOSYS -q -p "read_verilog $RTL; chparam -set NCH 32 -set CHLEN 129 -set MISR_W 32 lbist_engine; hierarchy -check -top lbist_engine; proc; flatten; opt -fast; write_cxxrtl build_l7/eng.cpp"
fixinc build_l7/eng.cpp
stage "g++" g++ -O2 -std=${CXXSTD:-c++14} $INCF -Ibuild_l7 '-DENG="eng.cpp"' tb/lbist/lbist_load_check.cpp -o build_l7/load_sim
echo "[76b] built build_l7/load_sim"
