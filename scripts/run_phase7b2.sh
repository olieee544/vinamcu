#!/usr/bin/env bash
# Phase 7B-2: LBIST observation points (option B, default 128 points): select -> insert -> scan -> X-bound -> ATPG model -> end-to-end checks -> coverage.
# STAGE-BASED like Phase 6C: a failing stage stops the run with its name and exit code; fix and re-run only that stage.
#   bash scripts/run_phase7b2.sh                 # sel ins mdl cov chk   (about 25-35 minutes on one core)
#   bash scripts/run_phase7b2.sh sel             # only these stages
#   stages:  sel  choose the points on the real bench with the exact LBIST patterns            -> tp/ops.txt, tp/tp_report.rpt
#            ins  insert flops into scan/pre_flat.json, scan insertion, X-bound, write netlist -> scan_tp/, syn/vinamcu_top.dft_tp.v
#            mdl  rebuild the ATPG model from the new netlist + end-to-end check (old outputs unchanged, every point observes its net)
#            cov  LBIST coverage on the new model (8192 patterns)
#            chk  scan chain trace, gate DFT-DRC/CDC, CDC probe of the observation flops (keeps them alive; with negative controls)
#            lec  (long, ~35+ min) LEC pre-scan vs DFT on the new netlist           sim  (iverilog) shift sim + gate-level firmware sim on the new netlist
# Env: NOP (points, default 128)  NPAT (default 8192)  SYS_CHAINS (default 8, like Phase 4/6C)  BAN (ban list file, see 84_lbist_tp_ban.py)
# Writes ONLY new files: tp/ scan_tp/ atpg_tp/ syn/vinamcu_top.dft_tp.v reports/p7b2_*.  Nothing of Phase 1-7B-1 is modified.
# Inside the nix devshell + venv (yosys, python3).  No pysat needed.  Long stages: run with nohup, e.g.  nohup bash scripts/run_phase7b2.sh lec > reports/p7b2_lec.out 2>&1 &
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports tp scan_tp atpg_tp
NOP=${NOP:-128}; NPAT=${NPAT:-8192}; SYSC=${SYS_CHAINS:-8}; NETTP=syn/vinamcu_top.dft_tp.v
STAGES=${*:-sel ins mdl cov chk}
need() { for f in "$@"; do [ -f "$f" ] || { echo "ERROR: $f missing"; exit 1; }; done; }
stage() {
  local name=$1; shift
  echo; echo "################ 7B-2 stage: $name ################"
  ( set -eo pipefail; "$@" ) 2>&1 | tee reports/p7b2_$name.log; local rc=${PIPESTATUS[0]}
  if [ $rc -ne 0 ]; then echo "######## P7B2 STAGE '$name' FAILED (exit $rc) -> reports/p7b2_$name.log ########"; exit $rc; fi
  echo "[7B-2] stage $name OK ($(date +%H:%M:%S))" | tee -a reports/p7b2_progress.log
}
do_sel() {
  need atpg/vinamcu.bench atpg/vinamcu.map.json atpg/18_model.json scan/pre_flat.json dft/dft_config.json rtl/lbist/lbist_ps_report.txt
  grep -q "4426 " atpg/18_model.rpt 2>/dev/null || echo "WARNING: atpg/18_model.rpt does not show 4426 scan cells: atpg/ is not the MBIST model"
  python3 scripts/81_lbist_tp_select.py --nop $NOP --npat $NPAT --out tp ${BAN:+--ban "$BAN"}
  grep -q "^selected $NOP points" tp/tp_report.rpt
}
do_ins() {
  need tp/ops.txt scan/pre_flat.json
  python3 scripts/82_lbist_tp_insert.py --ops tp/ops.txt --in scan/pre_flat.json --out scan_tp/pre_flat.json --report scan_tp/82_insert.rpt
  python3 scripts/82_lbist_tp_insert.py --verify --ops tp/ops.txt --in scan/pre_flat.json --out scan_tp/pre_flat.json
  python3 scripts/scan_insert.py --in scan_tp/pre_flat.json --out scan_tp/scan.json --chains scan_tp/vinamcu_top.chains \
    --report scan_tp/12_scan_insert.rpt --sys-chains $SYSC --rtc-chains 1 > /dev/null
  head -4 scan_tp/12_scan_insert.rpt | tail -2
  python3 scripts/41_chain_json_check.py scan_tp/scan.json scan_tp/vinamcu_top.chains
  SCAN_JSON=scan_tp/scan.json OUT=scan_tp NETOUT=$NETTP bash scripts/16_xbound.sh | tail -4
  [ "$(grep -c u_lbist_op_ $NETTP)" -ge $((NOP * 4)) ] || { echo "ERROR: observation flops not found in $NETTP"; exit 1; }
}
do_mdl() {
  need $NETTP scan_tp/vinamcu_top.chains atpg/vinamcu.bench
  NET=$NETTP OUT=atpg_tp CHAINS=scan_tp/vinamcu_top.chains bash scripts/18_atpg_model.sh | tail -4
  python3 scripts/83_lbist_tp_check.py --old atpg --new atpg_tp --ops tp/ops.txt
}
do_cov() {
  need atpg_tp/vinamcu.bench
  python3 scripts/75_lbist_coverage.py --dir atpg_tp --npat $NPAT --out reports/75_lbist_coverage_tp.rpt | tail -6
  echo "---- comparison (same tool, same 32-chain wiring, same PRPG seed) ----"
  [ -f reports/75_lbist_coverage.rpt ] && { echo "without points (Phase 7B-1):"; grep -E "^ +[0-9]+ patterns" reports/75_lbist_coverage.rpt | tail -3; } || echo "(run Phase 7B-1 for the 'without points' numbers)"
  echo "with $NOP observation points:"; grep -E "^ +[0-9]+ patterns" reports/75_lbist_coverage_tp.rpt | tail -3
}
do_chk() {
  need $NETTP scan_tp/vinamcu_top.chains
  NET=$NETTP CHAINS=scan_tp/vinamcu_top.chains OUT=scan_tp bash scripts/13_scan_chain_check.sh | tail -5
  mkdir -p scan_tp/drc; NET=$NETTP OUT=scan_tp/drc bash scripts/11_gl_drc.sh | grep -E "^Violations|DFT-DRC/CDC"
  bash scripts/85_lbist_tp_cdc_probe.sh scan_tp/pre_flat.json syn/vinamcu_top.syn.v
}
do_lec() { need $NETTP; NSYS=$SYSC NRTC=1 GATE=$NETTP OUT=scan_tp bash scripts/17_lec_dft.sh; }
do_sim() {
  need $NETTP
  NET=$NETTP bash scripts/86_tp_shift_sim.sh 2>&1 | tail -4
  NET=$NETTP bash scripts/10_gl_sim.sh 2>&1 | tail -4
}
for s in $STAGES; do
  case $s in
    sel) stage sel do_sel ;; ins) stage ins do_ins ;; mdl) stage mdl do_mdl ;; cov) stage cov do_cov ;;
    chk) stage chk do_chk ;; lec) stage lec do_lec ;; sim) stage sim do_sim ;;
    *) echo "unknown stage '$s' (valid: sel ins mdl cov chk lec sim)"; exit 2 ;;
  esac
done
echo; echo "######## PHASE 7B-2 ($STAGES) DONE ########"
