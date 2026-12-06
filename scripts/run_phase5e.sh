#!/usr/bin/env bash
# Phase 5E: scan compression (EDT) for the sys_clk domain. ONE command; stops at the first failing step.
#   bash scripts/run_phase5e.sh 2>&1 | tee reports/run_phase5e.log
# Needs (Phase 3-5D already done in this tree): syn/vinamcu_top.syn.v, scan/pre_flat.json, liberty in syn/liberty.txt, yosys, iverilog,
# python3 with python-sat (LD_LIBRARY_PATH for libstdc++ if needed, see docs). Env: SKIP_SIM=1 (skip 44/44b), NPAT_SIM (16), SEED (1).
set -eo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports atpg32
# python-sat needs libstdc++ inside nix develop (Phase 5D lesson): applied ONLY to the commands that import it
PYSAT_ENV=""
if ! python3 -c "from pysat.solvers import Glucose4" 2>/dev/null; then
  LIBSTD=$(ls -d /nix/store/*-gcc-*-lib/lib 2>/dev/null | tail -1)
  if LD_LIBRARY_PATH="$LIBSTD" python3 -c "from pysat.solvers import Glucose4" 2>/dev/null; then PYSAT_ENV="LD_LIBRARY_PATH=$LIBSTD"
  else echo "ERROR: python-sat cannot be imported (pip install python-sat in the venv; libstdc++ path: see docs/README_phase5E.md)"; exit 1; fi
fi
run() { echo; echo "======== $* ========"; "$@" || { echo "######## PHASE 5E FAILED at $* ########"; exit 1; }; }
run bash scripts/48_edt_toy_sim.sh
run bash scripts/40_rechain.sh
run python3 scripts/gen_edt_rtl.py --lens-file scan32/vinamcu_top.chains
run python3 scripts/32_edt_selftest.py
run python3 scripts/33_edt_encodability.py 100
run env NET=syn/vinamcu_top.dft32.v OUT=atpg32 CHAINS=scan32/vinamcu_top.chains bash scripts/18_atpg_model.sh
run bash scripts/43_edt_chip_synth.sh
run bash scripts/43b_edt_lec_selftest.sh
run env $PYSAT_ENV python3 scripts/edt_atpg.py --bench atpg32/vinamcu.bench --map atpg32/vinamcu.map.json --edt edt/edt_config.json --out atpg32/edt --seed ${SEED:-1}
run env $PYSAT_ENV python3 scripts/edt_atpg.py --bench atpg32/vinamcu.bench --map atpg32/vinamcu.map.json --edt edt/edt_config.json --out atpg32/edt_base --seed ${SEED:-1} --no-edt
run python3 scripts/47_edt_summary.py atpg32/edt atpg32/edt_base reports/phase5e_summary.rpt
run python3 scripts/45b_protocol_selftest.py --bench atpg32/vinamcu.bench --map atpg32/vinamcu.map.json --edt edt/edt_config.json --dir atpg32/edt
run python3 scripts/45_edt_protocol_check.py --bench atpg32/vinamcu.bench --map atpg32/vinamcu.map.json --edt edt/edt_config.json --dir atpg32/edt --npat 40
run python3 scripts/46_edt_fsim_check.py --bench atpg32/vinamcu.bench --map atpg32/vinamcu.map.json --edt edt/edt_config.json --dir atpg32/edt
if [ -z "$SKIP_SIM" ]; then
  run env NPAT=${NPAT_SIM:-16} bash scripts/44_edt_sim.sh
  run bash scripts/44b_edt_selftest.sh
fi
echo; echo "######## PHASE 5E DONE ########"
