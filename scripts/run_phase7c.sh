#!/usr/bin/env bash
# Phase 7B-3 + 7C: LBIST integrated into the chip, flow re-run on the final design (MBIST + 128 observation points + 32-chain core + LBIST wrapper).
# STAGE-BASED like Phase 6C / 7B-2: a failing stage stops the run with its name and exit code; fix and re-run only that stage.
#   bash scripts/run_phase7c.sh                  # c32 mdl32 cov syn sig      (about 30-45 minutes + iverilog time, one core)
#   bash scripts/run_phase7c.sh sig              # only these stages
#   stages:  c32    re-chain the MBIST + 128-OP core into 32 sys + 2 rtc + 1 tck chains (scan_tp/pre_flat.json from run_phase7b2.sh stage 'ins'),
#                   chain checks, X-bound, scan chain trace, gate DFT-DRC/CDC          -> scan32tp/, syn/vinamcu_top.dft32tp.v
#            mdl32  ATPG model of that netlist                                         -> atpg32tp/
#            cov    LBIST coverage on the final 32-chain design (exact PRPG, 8192 patterns)
#            syn    synthesis of the LBIST chip wrapper + LEC RTL<->gate (lbist_chip_ctrl, vinamcu_occ, vinamcu_chip_lbist) -> syn/vinamcu_chip_lbist.syn.v
#            sig    independent golden signatures (bench model) and the full-chip iverilog simulation, 4-state, RTL wrapper and gate wrapper
#            lec    (long, ~35+ min) LEC pre-scan netlist <-> final DFT netlist (test_mode = 0)      sum  one-page summary of the numbers
# Env: NPAT (signature simulation, default 16)  COVPAT (coverage patterns, default 8192)
# Writes ONLY new files: scan32tp/ atpg32tp/ syn/vinamcu_top.dft32tp.v syn/vinamcu_chip_lbist.syn.v syn/core32tp_bb.v reports/p7c_*.  Nothing of Phase 1-7B-2 is modified.
# Inside the nix devshell + venv.  Long stages: run with nohup, e.g.  nohup bash scripts/run_phase7c.sh lec > reports/p7c_lec.out 2>&1 &
set -o pipefail; cd "$(dirname "$0")/.."; mkdir -p reports scan32tp atpg32tp
NPAT=${NPAT:-16}; COVPAT=${COVPAT:-8192}; NET=syn/vinamcu_top.dft32tp.v
STAGES=${*:-c32 mdl32 cov syn sig}
need() { for f in "$@"; do [ -f "$f" ] || { echo "ERROR: $f missing"; exit 1; }; done; }
stage() {
  local name=$1; shift
  echo; echo "################ 7C stage: $name ################"
  ( set -eo pipefail; "$@" ) 2>&1 | tee reports/p7c_$name.log; local rc=${PIPESTATUS[0]}
  if [ $rc -ne 0 ]; then echo "######## P7C STAGE '$name' FAILED (exit $rc) -> reports/p7c_$name.log ########"; exit $rc; fi
  echo "[7C] stage $name OK ($(date +%H:%M:%S))" | tee -a reports/p7c_progress.log
}
do_c32() {
  need scan_tp/pre_flat.json tp/ops.txt rtl/lbist/lbist_chip_ctrl.v
  python3 scripts/scan_insert.py --in scan_tp/pre_flat.json --out scan32tp/scan.json --chains scan32tp/vinamcu_top.chains \
    --report scan32tp/12_scan_insert.rpt --sys-chains 32 --rtc-chains 2 > /dev/null
  grep -E "Scan flip|sys0 |sys31|rtc0|rtc1|tck0" scan32tp/12_scan_insert.rpt
  python3 scripts/41_chain_json_check.py scan32tp/scan.json scan32tp/vinamcu_top.chains
  SCAN_JSON=scan32tp/scan.json OUT=scan32tp NETOUT=$NET bash scripts/16_xbound.sh | tail -4
  [ "$(grep -c u_lbist_op_ $NET)" -ge 512 ] || { echo "ERROR: observation flops not found in $NET"; exit 1; }
  NET=$NET CHAINS=scan32tp/vinamcu_top.chains OUT=scan32tp bash scripts/13_scan_chain_check.sh | tail -5
  mkdir -p scan32tp/drc; NET=$NET OUT=scan32tp/drc bash scripts/11_gl_drc.sh | grep -E "^Violations|DFT-DRC/CDC"
}
do_mdl32() {
  need $NET scan32tp/vinamcu_top.chains
  NET=$NET OUT=atpg32tp CHAINS=scan32tp/vinamcu_top.chains bash scripts/18_atpg_model.sh | tail -4
}
do_cov() {
  need atpg32tp/vinamcu.bench
  python3 scripts/75_lbist_coverage.py --dir atpg32tp --npat $COVPAT --out reports/75_lbist_coverage_final.rpt | tail -8
  echo "---- LBIST stuck-at coverage, same tool and PRPG seed, three design states ----"
  [ -f reports/75_lbist_coverage.rpt ]    && { echo "7B-1  MBIST, no observation points (8 chains):";  grep -E "^ +[0-9]+ patterns" reports/75_lbist_coverage.rpt | tail -2; }
  [ -f reports/75_lbist_coverage_tp.rpt ] && { echo "7B-2  + 128 observation points (8 chains):";      grep -E "^ +[0-9]+ patterns" reports/75_lbist_coverage_tp.rpt | tail -2; }
  echo "7C    final design (32 chains, 133 cells):";           grep -E "^ +[0-9]+ patterns" reports/75_lbist_coverage_final.rpt | tail -2
}
do_syn() { need $NET; CORE=$NET bash scripts/87_lbist_chip_synth.sh; }
do_sig() {
  need $NET atpg32tp/vinamcu.bench scan_tp/pre_flat.json
  NPAT=$NPAT bash scripts/91_lbist_chip_sim.sh | tail -14
  [ -f syn/vinamcu_chip_lbist.syn.v ] && WRAP=gate NPAT=$NPAT bash scripts/91_lbist_chip_sim.sh | tail -6 || echo "(stage syn not run: gate-wrapper simulation skipped)"
}
do_lec() { need $NET; NSYS=32 NRTC=2 GATE=$NET OUT=scan32tp bash scripts/17_lec_dft.sh; }
do_sum() {
  python3 - <<'EOP'
import re, os
def grab(path, pat, n=1):
    try: t = open(path).read()
    except OSError: return "(not run)"
    m = re.findall(pat, t); return m[-1] if m else "(not found)"
print("LBIST on the final design")
print("  scan flops / chains      :", grab("scan32tp/12_scan_insert.rpt", r"Scan flip-flops : (\d+)"), "/ 32 sys + 2 rtc + 1 tck")
print("  X-bound macros           :", grab("reports/p7c_c32.log", r"macros=(\d+)  violations=(\d+)"))
print("  gate DFT-DRC/CDC         :", grab("reports/p7c_c32.log", r"=== (GATE DFT-DRC/CDC: \w+) ==="))
print("  LBIST coverage 8192 pat. :", grab("reports/75_lbist_coverage_final.rpt", r"8192 patterns : +\d+ +([\d.]+ %)"))
print("  wrapper synth + LEC      :", grab("reports/p7c_syn.log", r"=== (LBIST CHIP SYNTH \+ LEC: \w+) ==="))
for w in ("rtl", "gate"):
    print(f"  full-chip sim ({w:4s})     :", grab(f"reports/91_lbist_chip_sim_{w}_{os.environ.get('NPAT', '16')}.log", r"=== (LBIST FULL-CHIP SIM \(npat \d+\): \w+) ==="))
print("  LEC pre-scan vs DFT      :", grab("reports/p7c_lec.log", r"=== (LEC PRE-SCAN vs DFT[^=]*: \w+) ==="))
EOP
}
for s in $STAGES; do
  case $s in
    c32) stage c32 do_c32 ;; mdl32) stage mdl32 do_mdl32 ;; cov) stage cov do_cov ;; syn) stage syn do_syn ;; sig) stage sig do_sig ;;
    lec) stage lec do_lec ;; sum) stage sum do_sum ;;
    *) echo "unknown stage '$s' (valid: c32 mdl32 cov syn sig lec sum)"; exit 2 ;;
  esac
done
echo; echo "######## PHASE 7C ($STAGES) DONE ########"
