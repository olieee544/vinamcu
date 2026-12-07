#!/usr/bin/env bash
# Phase 7B-3: sensitivity of the full-chip bench.  ONE deliberate bug at a time is injected into a COPY of the wrapper RTL; the chip test
# (tb/tb_chip_lbist.v + expected signatures of the independent bench model) must FAIL for each.   Needs verilator (sandbox / CI), ~2 min per mutation.
#   bash scripts/92_lbist_chip_mutation.sh [numbers...]      (prerequisite: build_l7c/expected.txt from 89_lbist_chip_model.py --npat 16)
cd "$(dirname "$0")/.."; ROOT=$(pwd); WORK=${WORK:-/tmp/lb_chip_mut}; mkdir -p "$WORK"
declare -A DESC FILE
DESC[1]="two PRPG chain inputs swapped at the core (wiring)";            FILE[1]=rtl/chip/vinamcu_chip_lbist.v
DESC[2]="two chain outputs swapped at the MISR input (wiring)";          FILE[2]=rtl/lbist/lbist_chip_ctrl.v
DESC[3]="core scan_en stuck at 1 (the capture never happens)";           FILE[3]=rtl/chip/vinamcu_chip_lbist.v
DESC[4]="signature captured one clock after done, with priority over the shift (the bug fixed in 7B-3)"; FILE[4]=rtl/lbist/lbist_chip_ctrl.v
DESC[5]="rtc / tck scan inputs not tied low but to the PRPG (those chains are never clocked: must NOT change the result) -> equivalence expected";  FILE[5]=rtl/chip/vinamcu_chip_lbist.v
mutate() { python3 - "$@" <<'EOP'
import sys
m, f = sys.argv[1], sys.argv[2]; t = open(f).read()
def rep(a, b):
    global t
    assert a in t, "pattern not found: " + a[:50]; t = t.replace(a, b, 1)
if m == "1": rep(".scan_in_sys(chain_in)", ".scan_in_sys({chain_in[31:2], chain_in[0], chain_in[1]})")
elif m == "2": rep(".chain_out(chain_out)", ".chain_out({chain_out[30], chain_out[31], chain_out[29:0]})")
elif m == "3": rep(".scan_en(lb_scan_en), .scan_in_sys", ".scan_en(1'b1), .scan_in_sys")
elif m == "4":
    rep("  wire           fin     = busy & ~scan_en & ~cap_pulse;", "  reg done_q; always @(posedge clk or negedge rst_n) if (!rst_n) done_q <= 1'b0; else done_q <= done;\n  wire           fin     = done & ~done_q & ~err;")
    rep("    else if (fin) sr[MISR_W-1:0] <= sig;", "    else if (fin) sr[MISR_W-1:0] <= sig;")
elif m == "5": rep(".scan_in_rtc(2'b00), .scan_in_tck(1'b0)", ".scan_in_rtc(chain_in[1:0]), .scan_in_tck(chain_in[2])")
open(f, "w").write(t)
EOP
}
LIST=${@:-1 2 3 4 5}; ALLOK=1
for m in $LIST; do
  D=$WORK/m$m; rm -rf $D; mkdir -p $D/build_l7c $D/reports; cp -r rtl scripts tb syn fw $D/ 2>/dev/null; cp build_l7c/expected.txt $D/build_l7c/
  mutate $m $D/${FILE[$m]} 2> $D/mut.err || { echo "[92] M$m: mutation did not apply: $(tail -1 $D/mut.err)"; ALLOK=0; continue; }
  (cd $D && INIT=0 NPAT=16 bash scripts/90_lbist_chip_vl.sh > run.log 2>&1)
  if grep -q "FULL-CHIP SIM (npat 16): FAILED" $D/run.log; then R=CAUGHT; else R=PASSED; fi
  if [ $m = 5 ]; then   # equivalence mutation: the result must be UNCHANGED (rtc/tck chains are not clocked in LBIST)
    [ $R = PASSED ] && echo "[92] M$m OK (no effect, as expected): ${DESC[$m]}" || { echo "[92] M$m UNEXPECTED FAILURE: ${DESC[$m]}"; ALLOK=0; }
  else
    [ $R = CAUGHT ] && echo "[92] M$m CAUGHT ($(grep -c 'FAIL\]' $D/run.log) failing checks): ${DESC[$m]}" || { echo "[92] M$m NOT CAUGHT: ${DESC[$m]}"; ALLOK=0; }
  fi
done
[ $ALLOK = 1 ] && echo "=== LBIST CHIP MUTATION CHECK: PASSED ===" || { echo "=== LBIST CHIP MUTATION CHECK: FAILED ==="; exit 1; }
