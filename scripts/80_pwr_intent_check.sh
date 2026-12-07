#!/usr/bin/env bash
# Phase 8A: power-intent structural check on the REAL hierarchical netlist (no UPF tool needed, no netlist changed).
#   bash scripts/80_pwr_intent_check.sh 2>&1 | tee reports/80_pwr_intent_check.log
# Steps: (1) self-test of the analyser  (2) UPF as written  (3) UPF + the Phase-6B/7 blocks placed in PD_CORE (u_mbist, u_mbtdr)  (4) domain census.
# Exit 0 only if the analyser works AND every PD_CORE -> PD_AON / port crossing of the corrected map has a matching isolation strategy with the right clamp.
cd "$(dirname "$0")/.."; mkdir -p reports build_p8
NET=${NET:-syn/vinamcu_top.syn.v}; UPF=${UPF:-upf/vinamcu.upf}
echo "[80] (1) analyser self-test"; python3 scripts/pwr_intent.py --selftest || { echo "[80] FAILED: self-test"; exit 1; }
echo "[80] (2) UPF as written (blocks not listed in the UPF are treated as PD_AON)"
python3 scripts/pwr_intent.py --net $NET --upf $UPF --out reports/80_pwr_intent_asis.rpt > build_p8/asis.txt; rc_asis=$?
sed -n '/top-level instances/,/(instances named/p' build_p8/asis.txt
echo "[80]     blocks assumed PD_AON although reset by rst_core_n (power-domain mismatch candidates):"
python3 scripts/pwr_domain_mismatch.py --net $NET --upf $UPF | tee build_p8/mismatch.txt; rc_mix=${PIPESTATUS[0]}
echo "[80] (3) with the mismatching blocks moved to PD_CORE (as their reset says)"
python3 scripts/pwr_domain_mismatch.py --net $NET --upf $UPF --write-map build_p8/map_fixed.json > /dev/null
python3 scripts/pwr_intent.py --net $NET --upf $UPF --map build_p8/map_fixed.json --out reports/80_pwr_intent_corrected.rpt > build_p8/corr.txt; rc=$?
sed -n '/PD_CORE -> PD_AON/,$p' build_p8/corr.txt | cut -c1-170
if [ $rc -ne 0 ]; then echo "=== PWR INTENT CHECK: FAILED (unisolated crossings) ==="; exit 1; fi
if [ $rc_mix -ne 0 ]; then echo "=== PWR INTENT CHECK: FAILED (mixed-domain block: see above; to be fixed in Phase 8B) ==="; exit 1; fi
echo "=== PWR INTENT CHECK: PASSED ==="
