#!/usr/bin/env bash
# Phase 8B bench sensitivity: ONE deliberate design error at a time; the power-aware chip test (85_pwr_chip_test.sh) must FAIL for each (the reference run must PASS).
#   bash scripts/86_pwr_mutation_check.sh [numbers...]       about 4 min per mutation (one CXXRTL build each)
cd "$(dirname "$0")/.."; ROOT=$(pwd); WORK=${WORK:-/tmp/pwr_mut}; mkdir -p "$WORK"
declare -A DESC
DESC[1]="no isolation at all (power-aware model without clamps)"
DESC[2]="wrong clamp value on spi_cs_n / uart_tx (0 instead of 1)"
DESC[3]="PMU opens the power switch BEFORE enabling isolation"
DESC[4]="TDR core half without the 'arm' mask (spurious start at wake)"
DESC[5]="firmware without the restore of the repair registers"
DESC[6]="CORE_NA stuck at 0 (JTAG cannot tell that the core is off)"
mutate() { python3 - "$@" <<'EOP'
import sys, re
m, d = sys.argv[1], sys.argv[2]
def edit(f, a, b):
    t = open(f"{d}/{f}").read(); assert a in t, f"pattern not found in {f}: {a[:50]}"; open(f"{d}/{f}", "w").write(t.replace(a, b, 1))
if m == "3":
    edit("rtl/aon/pmu.v", "ISO_ON:  begin core_iso_en <= 1'b1;", "ISO_ON:  begin core_pwr_en <= 1'b0;")
    edit("rtl/aon/pmu.v", "OFF:     begin core_pwr_en <= 1'b0; cnt <= 4'd0;", "OFF:     begin core_iso_en <= 1'b1; cnt <= 4'd0;")
elif m == "4": edit("rtl/mbist/mbist_tdr_core.v", "assign go_sys  = (tog_s2 ^ tog_s3) & arm[2];", "assign go_sys  = (tog_s2 ^ tog_s3);")
elif m == "6": edit("rtl/top/vinamcu_top.v", "wire core_na_d = ~(core_pwr_en & ~core_iso_en) | ~rst_core_n;", "wire core_na_d = 1'b0;")
EOP
}
ALLOK=1; export PATH CXXRTL_INC
echo "[86] reference (no mutation)"; D=$WORK/m0; rm -rf $D; mkdir -p $D; cp -r rtl scripts tb upf fw $D/ 2>/dev/null; mkdir -p $D/build_p8; cp build_p8/top_rtl.v $D/build_p8/
(cd $D && python3 scripts/82_pwr_model_gen.py --out build_p8/pa_top.v > /dev/null && TOP=build_p8/pa_top.v TAG=ref bash scripts/85_pwr_chip_test.sh > run.log 2>&1)
grep -q "PWR-AWARE CHIP TEST: PASSED" $D/run.log && echo "[86] reference PASSED (as required)" || { echo "[86] reference FAILED: the mutation results below are meaningless"; ALLOK=0; }
for m in ${@:-1 2 3 4 5 6}; do
  D=$WORK/m$m; rm -rf $D; mkdir -p $D; cp -r rtl scripts tb upf fw $D/ 2>/dev/null; mkdir -p $D/build_p8; cp build_p8/top_rtl.v $D/build_p8/
  GEN=""; FWO=""
  case $m in 1) GEN="--no-iso";; 2) GEN="--clamp spi_cs_n=0 --clamp uart_tx=0";; 5) FWO="--no-restore";; esac
  mutate $m $D 2> $D/mut.err || { echo "[86] M$m: mutation did not apply: $(tail -1 $D/mut.err)"; ALLOK=0; continue; }
  (cd $D && python3 scripts/82_pwr_model_gen.py $GEN --out build_p8/pa_top.v > /dev/null && FWOPT="$FWO" TOP=build_p8/pa_top.v TAG=m$m bash scripts/85_pwr_chip_test.sh > run.log 2>&1)
  if grep -q "PWR-AWARE CHIP TEST: FAILED" $D/run.log; then echo "[86] M$m CAUGHT ($(grep -c '\[FAIL\]' $D/run.log) failing checks): ${DESC[$m]}"; grep -m1 "\[FAIL\]" $D/run.log | cut -c1-150
  else echo "[86] M$m NOT CAUGHT: ${DESC[$m]}"; ALLOK=0; fi
done
[ $ALLOK = 1 ] && echo "=== PWR MUTATION CHECK: PASSED (every injected error was caught) ===" || { echo "=== PWR MUTATION CHECK: FAILED ==="; exit 1; }
