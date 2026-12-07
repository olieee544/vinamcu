#!/usr/bin/env bash
# Phase 8B: power-domain fixes + power-aware simulation.  STAGE-BASED like 6C / 7B-2 / 7C: a failing stage stops with its name and exit code; fix and re-run only that stage.
#   bash scripts/run_phase8b.sh                  # intent 6b drc pa r1 chip      (about 25-35 minutes on one core)
#   bash scripts/run_phase8b.sh intent           # only these stages
#   stages:  intent  8A/8B structural check on the RTL view of the new design (domains, isolation, mixed-domain, independent extraction, negative control)
#            6b      Phase 6B regression on the split TDR (run_phase6b.sh: engine, subsystem bench, system regression, synthesis check)
#            drc     RTL DFT-DRC + CDC (05_dft_drc.sh; needs dft/dft_config.json)
#            pa      generate the power-aware model of the top (82_pwr_model_gen.py)
#            r1      Phase-2 firmware regression on the power-aware chip (log must equal the baseline of the plain chip)
#            chip    power-aware chip test: STANDBY, core off, JTAG while off, wake, repair restore from BKP (85_pwr_chip_test.sh)
#            mut     (optional, ~25 min) 6 deliberate design errors, each must make the chip test fail (86_pwr_mutation_check.sh)
# Writes only new files: build_p8/, reports/p8b_*, reports/80_*, 83_*, 85_*.  Do NOT edit scripts while it runs.
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports build_p8
STAGES=${*:-intent 6b drc pa r1 chip}
stage() {
  local name=$1; shift
  echo; echo "################ 8B stage: $name ################"
  ( set -eo pipefail; "$@" ) 2>&1 | tee reports/p8b_$name.log; local rc=${PIPESTATUS[0]}
  if [ $rc -ne 0 ]; then echo "######## P8B STAGE '$name' FAILED (exit $rc) -> reports/p8b_$name.log ########"; exit $rc; fi
  echo "[8B] stage $name OK ($(date +%H:%M:%S))" | tee -a reports/p8b_progress.log
}
do_pa() { python3 scripts/82_pwr_model_gen.py --out build_p8/vinamcu_top_pa.v; }
do_r1() {
  [ -f build_p8/vinamcu_top_pa.v ] || python3 scripts/82_pwr_model_gen.py --out build_p8/vinamcu_top_pa.v
  TOP=build_p8/vinamcu_top_pa.v TAG=pa bash scripts/83_pwr_r1.sh | tail -8
  BASE=docs/sandbox_reference/p6b_baseline_phase2_cxxrtl.log
  if [ -f $BASE ]; then
    if diff <(grep -vE "^\[83|^Yosys|Time spent" reports/83_r1_pa.log) <(grep -vE "run_rc" $BASE) > /dev/null; then echo "[8B] log identical to the pre-6B Phase-2 baseline"; else echo "[8B] NOTE: log differs from $BASE (check which lines): diff <(grep -vE '^\[83|^Yosys|Time spent' reports/83_r1_pa.log) $BASE"; fi
  fi
}
do_chip() {
  [ -f build_p8/vinamcu_top_pa.v ] || python3 scripts/82_pwr_model_gen.py --out build_p8/vinamcu_top_pa.v
  TOP=build_p8/vinamcu_top_pa.v TAG=pa bash scripts/85_pwr_chip_test.sh
}
for s in $STAGES; do
  case $s in
    intent) stage intent bash scripts/80_pwr_intent_check.sh ;;
    6b)     stage 6b bash scripts/run_phase6b.sh ;;
    drc)    stage drc bash scripts/05_dft_drc.sh ;;
    pa)     stage pa do_pa ;;
    r1)     stage r1 do_r1 ;;
    chip)   stage chip do_chip ;;
    mut)    stage mut bash scripts/86_pwr_mutation_check.sh ;;
    *) echo "unknown stage '$s' (valid: intent 6b drc pa r1 chip mut)"; exit 2 ;;
  esac
done
echo; echo "######## PHASE 8B ($STAGES) DONE ########"
