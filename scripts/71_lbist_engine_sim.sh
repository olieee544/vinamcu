#!/usr/bin/env bash
# Phase 7A: lbist_engine RTL vs the independent python model, 3 configurations (Yosys CXXRTL, same flow as 6A/6B).
#   A: 32 chains x 24, MISR 32   B: 16 chains x 10, MISR 16 (parametrisation)   C: 32 chains x 144, MISR 32 (default size)
#   bash scripts/71_lbist_engine_sim.sh 2>&1 | tee reports/71_lbist_engine_sim.log        Env: CFGS="A B C" to pick, CXXSTD (default c++14)
cd "$(dirname "$0")/.."; mkdir -p reports build_lbist; . scripts/cxxrtl_env.sh
stage() { echo "[71] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[71] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
if [ -z "$SKIP_PRE" ]; then   # SKIP_PRE=1 is used by the mutation check (vectors already exist, RTL is mutated on purpose)
stage "check phase-shifter file / polynomials" python3 scripts/lbist_gen.py --check
stage "model self-check"                       python3 scripts/70_lbist_model.py --selfcheck
stage "generate vectors"                       python3 scripts/70_lbist_model.py --vectors build_lbist
fi
echo "[71] yosys: $($YOSYS -V 2>&1 | head -1)   cxxrtl header: ${H:-<none found>}"
RTL="rtl/lbist/lbist_phase_shifter.v rtl/lbist/lbist_prpg.v rtl/lbist/lbist_misr.v rtl/lbist/lbist_engine.v"
declare -A PAR=( [A]="-set NCH 32 -set CHLEN 24 -set MISR_W 32" [B]="-set NCH 16 -set CHLEN 10 -set MISR_W 16" [C]="-set NCH 32 -set CHLEN 144 -set MISR_W 32" )
: > reports/71_lbist_engine_sim.log; ALLOK=1
for c in ${CFGS:-A B C}; do
  stage "cfg $c: yosys write_cxxrtl" $YOSYS -q -p "read_verilog $RTL; chparam ${PAR[$c]} lbist_engine; hierarchy -check -top lbist_engine; proc; flatten; opt -fast; write_cxxrtl build_lbist/eng_$c.cpp"
  fixinc build_lbist/eng_$c.cpp
  stage "cfg $c: g++" g++ -O2 -std=${CXXSTD:-c++14} $INCF -Ibuild_lbist "-DENG=\"eng_$c.cpp\"" tb/lbist/lbist_cxxrtl_main.cpp -o build_lbist/sim_$c
  echo "[71] cfg $c: running"
  ./build_lbist/sim_$c build_lbist/lbist_vec_$c.txt 2>&1 | tee -a reports/71_lbist_engine_sim.log
  [ ${PIPESTATUS[0]} -eq 0 ] || ALLOK=0
done
[ $ALLOK = 1 ] && echo "=== LBIST ENGINE SIM (all configs): PASSED ===" || { echo "=== LBIST ENGINE SIM: FAILED ==="; exit 1; }
