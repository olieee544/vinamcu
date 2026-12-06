#!/usr/bin/env bash
# Phase 5B: LOC transition model + pseudo-random LOC patterns + transition fault simulation.
# Needs atpg/vinamcu.bench + atpg/vinamcu.map.json (Phase 5A step 18).
# Env: TDF_NPAT (default 2048), FSIM (sampled sites, default 2000), SEED (default 1)
set -eo pipefail; cd "$(dirname "$0")/.."
[ -f atpg/vinamcu.bench ] || { echo "ERROR: run scripts/18_atpg_model.sh first (Phase 5A)"; exit 1; }
mkdir -p atpg_tdf
python3 scripts/tdf_model.py atpg/vinamcu.bench atpg/vinamcu.map.json atpg_tdf/vinamcu_loc.bench atpg_tdf/vinamcu_loc.map.json \
  | tee atpg_tdf/22_tdf.rpt
python3 scripts/tdf_patterns.py atpg_tdf/vinamcu_loc.bench atpg_tdf/vinamcu_loc.map.json atpg_tdf \
  --npat ${TDF_NPAT:-2048} --fsim ${FSIM:-2000} --seed ${SEED:-1} | tee -a atpg_tdf/22_tdf.rpt
