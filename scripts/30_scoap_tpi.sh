#!/usr/bin/env bash
# Phase 5D.2: SCOAP report + test-point (TPI) analysis. Does NOT modify any netlist.
#   stuck-at (atpg/*) : observation + control points what-if;   transition (atpg_tdf/*): observation points what-if
# Env: NPAT (random patterns, default 4096)  OP (default 32)  CP (default 16)  SAMPLE (default 20000)
set -eo pipefail; cd "$(dirname "$0")/.."
for f in atpg/vinamcu.bench atpg/vinamcu.map.json atpg_tdf/vinamcu_loc.bench atpg_tdf/vinamcu_loc.map.json; do [ -f $f ] || { echo "ERROR: $f missing (Phase 5A/5B first)"; exit 1; }; done
MJ=""; [ -f atpg/18_model.json ] && MJ="--model-json atpg/18_model.json"
mkdir -p atpg_5d/tpi_sa atpg_5d/tpi_tdf
python3 scripts/scoap_report.py atpg/vinamcu.bench atpg_5d/tpi_sa/scoap.txt | tee atpg_5d/tpi_sa/scoap_summary.txt
python3 scripts/tpi_select.py --mode sa  --bench atpg/vinamcu.bench --map atpg/vinamcu.map.json --out atpg_5d/tpi_sa \
  --npat ${NPAT:-4096} --op ${OP:-32} --cp ${CP:-16} --sample ${SAMPLE:-20000} $MJ | tee atpg_5d/tpi_sa/run.log
python3 scripts/tpi_select.py --mode tdf --bench atpg_tdf/vinamcu_loc.bench --map atpg_tdf/vinamcu_loc.map.json --out atpg_5d/tpi_tdf \
  --npat ${NPAT:-4096} --op ${OP:-32} --cp 0 --sample ${SAMPLE:-20000} | tee atpg_5d/tpi_tdf/run.log
grep -q "TPI ANALYSIS: DONE" atpg_5d/tpi_sa/run.log && grep -q "TPI ANALYSIS: DONE" atpg_5d/tpi_tdf/run.log
