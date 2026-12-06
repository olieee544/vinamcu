#!/usr/bin/env bash
# Phase 6C: re-run the Phase 3 -> 5E flow on the MBIST top and compare with the Phase 5E baseline.
# STAGE-BASED so that a failure can be fixed locally and the flow resumed from that stage:
#   bash scripts/run_phase6c.sh                 # all stages in order, stops at the first failing one
#   bash scripts/run_phase6c.sh p4 p5a          # only these stages
#   stages: pre p3 p4 p5a p5b p5c p5d p5e cmp
#     pre  baseline snapshot + verilator lint + RTL DFT-DRC/CDC            (minutes)
#     p3   run_phase3.sh : RTL sim, sky130 synthesis, LEC, STA, gate-level sim, gate DRC/CDC      (LONG: synthesis + LEC)
#     p4   run_phase4.sh : scan insertion, chain check, X-bound, LEC, DRC, shift sim, GL sim
#     p5a  run_phase5.sh      stuck-at ATPG + simulation
#     p5b  run_phase5b.sh     transition-delay ATPG
#     p5c  run_phase5c_occ.sh OCC / chip wrapper / at-speed
#     p5d  run_phase5d.sh     fault classification, TPI
#     p5e  run_phase5e.sh     EDT compression
#     cmp  coverage comparison against ../VinaMCU_DFT_p5e_baseline
# Each stage log: reports/p6c_<stage>.log ; finished stages are appended to reports/p6c_progress.log
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports
ROOT=$(pwd); BASE="$(dirname "$ROOT")/$(basename "$ROOT")_p5e_baseline"
STAGES=${*:-pre p3 p4 p5a p5b p5c p5d p5e cmp}
stage() {
  local name=$1; shift
  echo; echo "################ 6C stage: $name ################"
  "$@" 2>&1 | tee reports/p6c_$name.log; local rc=${PIPESTATUS[0]}
  if [ $rc -ne 0 ]; then echo "######## P6C STAGE '$name' FAILED (exit $rc) -> reports/p6c_$name.log ########"; exit $rc; fi
  echo "[6C] stage $name OK ($(date +%H:%M:%S))" | tee -a reports/p6c_progress.log
}
for s in $STAGES; do
  case $s in
    pre)  stage pre  bash -c "bash scripts/60_p6c_snapshot.sh && bash scripts/58_mb_lint.sh && bash scripts/05_dft_drc.sh" ;;
    p3)   stage p3   bash scripts/run_phase3.sh ;;
    p4)   stage p4   bash scripts/run_phase4.sh ;;
    p5a)  stage p5a  bash scripts/run_phase5.sh ;;
    p5b)  stage p5b  bash scripts/run_phase5b.sh ;;
    p5c)  stage p5c  bash scripts/run_phase5c_occ.sh ;;
    p5d)  stage p5d  bash scripts/run_phase5d.sh ;;
    p5e)  stage p5e  bash scripts/run_phase5e.sh ;;
    cmp)  [ -d "$BASE" ] || { echo "no baseline at $BASE (run stage pre first)"; exit 1; }
          stage cmp  python3 scripts/65_p6c_cov_compare.py "$BASE" "$ROOT" ;;
    *)    echo "unknown stage '$s' (valid: pre p3 p4 p5a p5b p5c p5d p5e cmp)"; exit 2 ;;
  esac
done
echo; echo "######## PHASE 6C ($STAGES) DONE ########"
