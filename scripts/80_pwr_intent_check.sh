#!/usr/bin/env bash
# Phase 8A/8B: power-intent structural check (no UPF tool needed, nothing is changed).
#   bash scripts/80_pwr_intent_check.sh 2>&1 | tee reports/80_pwr_intent_check.log
#   NET=syn/vinamcu_top.syn.v bash scripts/80_pwr_intent_check.sh     use a synthesised hierarchical netlist instead of the RTL view (after Phase 8C synthesis)
# Steps:
#  (1) self-test of the analyser
#  (2) CURRENT design: RTL view (80b) + upf/vinamcu.upf  -> domain mismatches (instance in the wrong power domain by its reset), mixed-domain blocks,
#      every PD_CORE -> PD_AON / port crossing needs a matching isolation strategy with the right clamp
#  (3) independent extraction of the crossings with Yosys (bit-exact) must equal the text analyser's set
#  (4) NEGATIVE CONTROL: the Phase 6C design (phase8/orig RTL + UPF) must still be FLAGGED (u_mbist / u_mbtdr mismatch, u_mbtdr mixed-domain)
# Exit 0 only if (1)-(4) behave as stated.
cd "$(dirname "$0")/.."; mkdir -p reports build_p8
UPF=${UPF:-upf/vinamcu.upf}; FAIL=0
echo "[80] (1) analyser self-test"; python3 scripts/pwr_intent.py --selftest || { echo "[80] FAILED: self-test"; exit 1; }
if [ -z "$NET" ]; then bash scripts/80b_pwr_rtl_netlist.sh || exit 1; NET=build_p8/top_rtl.v; fi
echo "[80] (2) current design ($NET, $UPF)"
python3 scripts/pwr_domain_mismatch.py --net $NET --upf $UPF | tee build_p8/mismatch.txt; rc_mix=${PIPESTATUS[0]}
python3 scripts/pwr_intent.py --net $NET --upf $UPF --out reports/80_pwr_intent.rpt > build_p8/pi.txt; rc_iso=$?
sed -n '/top-level instances/,/(instances named/p;/PD_CORE -> PD_AON/,$p' build_p8/pi.txt | cut -c1-172
[ $rc_mix -eq 0 ] || { echo "[80] FAIL: power-domain mismatch / mixed-domain block"; FAIL=1; }
[ $rc_iso -eq 0 ] || { echo "[80] FAIL: unisolated crossing or wrong clamp"; FAIL=1; }
echo "[80] (3) independent bit-level extraction (Yosys) vs text analyser"
RTLTOP=""; [ "$NET" = build_p8/top_rtl.v ] && RTLTOP="--rtl-top rtl/top/vinamcu_top.v"
python3 scripts/81_pwr_crossings_yosys.py --net $NET --upf $UPF $RTLTOP --compare reports/80_pwr_intent.rpt.json > build_p8/x81.txt 2>&1; rc81=$?
tail -5 build_p8/x81.txt
[ $rc81 -eq 0 ] && grep -q "text analyser == yosys bit-level: PASSED" build_p8/x81.txt || { echo "[80] FAIL: independent extraction failed or disagrees (exit $rc81)"; FAIL=1; }
echo "[80] (4) negative control: the Phase 6C design must still be flagged"
if [ -f phase8/orig/rtl/top/vinamcu_top.v ]; then
  RTL_TOP=phase8/orig/rtl/top/vinamcu_top.v OUT=build_p8/top_rtl_6c.v bash scripts/80b_pwr_rtl_netlist.sh > /dev/null || FAIL=1
  python3 scripts/pwr_domain_mismatch.py --net build_p8/top_rtl_6c.v --upf phase8/orig/upf/vinamcu.upf > build_p8/neg.txt; rcn=$?
  if [ $rcn -ne 0 ] && grep -q "u_mbist" build_p8/neg.txt && grep -q "MIXED-DOMAIN blocks.*u_mbtdr" build_p8/neg.txt; then echo "[80]     6C design flagged as expected (u_mbist / u_mbtdr mismatch, u_mbtdr mixed-domain)"
  else echo "[80] FAIL: the 6C design was NOT flagged: the checker lost its ability to see the defect"; FAIL=1; fi
else echo "[80]     (phase8/orig not found: negative control skipped)"; fi
[ $FAIL -eq 0 ] && echo "=== PWR INTENT CHECK: PASSED ===" || { echo "=== PWR INTENT CHECK: FAILED ==="; exit 1; }
