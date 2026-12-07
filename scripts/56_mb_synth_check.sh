#!/usr/bin/env bash
# Phase 6B: every new/changed block must elaborate and synthesise cleanly (generic gates): `check -assert` = 0 problems,
# no latch.  SRAM / spare-column macros are black boxes (macros_bb.v), exactly as in Phase 3.  Sky130 mapping + LEC = 6C.
#   bash scripts/56_mb_synth_check.sh 2>&1 | tee reports/56_mb_synth_check.log
cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}
FAILS=0
chk() {   # name, top, files...
  local name=$1 top=$2; shift 2
  $YOSYS -p "read_verilog -DSYNTHESIS $*; hierarchy -check -top $top; proc; opt; check -assert; synth -top $top -flatten; check -assert; tee -o reports/56_$name.stat stat" > reports/56_$name.log 2>&1
  local rc=$?
  if [ $rc -ne 0 ]; then echo "[56] $name: yosys FAILED (exit $rc)"; tail -12 reports/56_$name.log; FAILS=$((FAILS+1)); return; fi
  if ! grep -q "Found and reported 0 problems" reports/56_$name.log; then echo "[56] $name: check did not report 0 problems"; FAILS=$((FAILS+1)); return; fi
  if grep -E "Latch inferred|DLATCH|dlatch" reports/56_$name.log reports/56_$name.stat | grep -vi "no latch inferred" | grep -v "Executing PROC_DLATCH" | grep -q .; then echo "[56] $name: LATCH found"; FAILS=$((FAILS+1)); return; fi
  local cells ff
  cells=$(grep -iE 'number of cells|^ +[0-9]+ +cells' reports/56_$name.stat | head -1 | tr -s ' ')
  ff=$(grep -E 'DFF' reports/56_$name.stat | awk '{s+=$1} END{print s+0}')
  echo "[56] $name: OK  cells:$cells  flops: $ff"
}
chk bira      mbist_bira      rtl/mbist/mbist_bira.v
chk tdr       mbist_tdr       rtl/mbist/mbist_tdr.v rtl/mbist/mbist_tdr_aon.v rtl/mbist/mbist_tdr_core.v
chk tdr_aon   mbist_tdr_aon   rtl/mbist/mbist_tdr_aon.v
chk tdr_core  mbist_tdr_core  rtl/mbist/mbist_tdr_core.v
chk subsys    mbist_subsys    rtl/mbist/mbist_algo_rom.v rtl/mbist/mbist_ctrl.v rtl/mbist/mbist_bira.v rtl/mbist/mbist_subsys.v
chk sram_bank ahb_sram_mb     rtl/mem/ahb_sram_mb.v rtl/mem/macros/macros_bb.v
chk tap       jtag_tap        rtl/dft/jtag_tap.v
if [ $FAILS -ne 0 ]; then echo "[56] $FAILS block(s) FAILED"; exit 1; fi
echo "=== MBIST 6B SYNTH CHECK: PASSED ==="
