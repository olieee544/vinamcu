#!/usr/bin/env bash
# Phase 6A: RTL (mbist_ctrl) vs independent python fault model, via Yosys CXXRTL (same flow as 02b_sim_cxxrtl.sh).
#   bash scripts/52_mbist_engine_sim.sh 2>&1 | tee reports/52_mbist_engine_sim.log
# v2: every stage prints its name + exit code (no silent failure). Overrides: YOSYS, CXXRTL_INC, CXXSTD (default c++14), NPC, SEED.
cd "$(dirname "$0")/.."; mkdir -p reports build_mbist
YOSYS=${YOSYS:-yosys}
stage() { echo "[52] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[52] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
stage "check ROM"      python3 scripts/mbist_algo.py --check-rom
stage "gen vectors"    python3 scripts/51_gen_mbist_vectors.py ${NPC:-6} ${SEED:-1} build_mbist/vectors.txt
echo "[52] yosys version: $($YOSYS -V 2>&1 | head -1)"
stage "yosys write_cxxrtl" $YOSYS -p "read_verilog rtl/mbist/mbist_algo_rom.v rtl/mbist/mbist_ctrl.v; hierarchy -check -top mbist_ctrl; proc; flatten; opt -fast; write_cxxrtl build_mbist/mbist_ctrl.cpp"
# --- locate cxxrtl.h robustly: old Yosys emits <backends/cxxrtl/cxxrtl.h>, new Yosys emits <cxxrtl/cxxrtl.h> ---
D=$($YOSYS-config --datdir 2>/dev/null)
echo "[52] yosys datdir: ${D:-<yosys-config not found>}   generated include: $(grep -m1 'cxxrtl.h' build_mbist/mbist_ctrl.cpp)"
INCF=""
for d in "$CXXRTL_INC" "$D/include" "$D/include/backends/cxxrtl/runtime"; do [ -n "$d" ] && [ -d "$d" ] && INCF="$INCF -I$d"; done
CXX_CMD() { g++ -O2 -std=${CXXSTD:-c++14} $INCF -Ibuild_mbist tb/mbist/mbist_cxxrtl_main.cpp -o build_mbist/mbist_sim; }
echo "[52] g++ compile (attempt 1: include paths from yosys-config)"
if ! CXX_CMD 2> build_mbist/cxx1.err; then
  H=${CXXRTL_HDR:-$(find "$CXXRTL_INC" "$D" -name cxxrtl.h 2>/dev/null | head -1)}
  if [ -z "$H" ]; then cat build_mbist/cxx1.err | head -20; echo "[52] STAGE FAILED: cxxrtl.h not found. Run: find / -name cxxrtl.h 2>/dev/null | head   and set CXXRTL_HDR=<that file>"; exit 1; fi
  echo "[52] attempt 2: patching generated include -> $H"
  sed -i "s|^#include <[^>]*cxxrtl\.h>|#include \"$H\"|" build_mbist/mbist_ctrl.cpp
  INCF="$INCF -I$(dirname "$H") -I$(dirname "$(dirname "$H")")"
  stage "g++ compile (patched)" CXX_CMD
fi
echo "[52] running sim"
./build_mbist/mbist_sim build_mbist/vectors.txt > reports/52_mbist_engine_sim.log 2>&1; rc=$?
cat reports/52_mbist_engine_sim.log
if [ $rc -ne 0 ]; then echo "[52] SIM EXIT CODE $rc (139 = segfault, 3 = harness error, 1 = mismatches)"; exit $rc; fi
grep -q "RTL vs MODEL: PASSED" reports/52_mbist_engine_sim.log || { echo "[52] PASS line missing"; exit 1; }
