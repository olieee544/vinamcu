#!/usr/bin/env bash
# Phase 5E-2a: re-chain for EDT: 32 sys chains (95-96 cells) + 2 rtc chains + 1 tck chain, memory X-bound, then the same
# checks as Phase 4 (chain trace, X-source DRC, LEC syn <-> dft32 in mission mode, DRC/CDC) on the NEW netlist.
# In : scan/pre_flat.json (Phase 4 step 12), syn/vinamcu_top.syn.v     Out: scan32/, syn/vinamcu_top.dft32.v
set -eo pipefail; cd "$(dirname "$0")/.."
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt); mkdir -p scan32 reports
[ -f scan/pre_flat.json ] || { echo "ERROR: scan/pre_flat.json missing (run Phase 4 step 12 first)"; exit 1; }
python3 scripts/scan_insert.py --in scan/pre_flat.json --out scan32/scan.json --chains scan32/vinamcu_top.chains \
  --report scan32/12_scan_insert.rpt --sys-chains 32 --rtc-chains 2 > /dev/null
grep -E "Scan flip-flops|sys31|rtc[01]|tck0" scan32/12_scan_insert.rpt | head -6
python3 scripts/41_chain_json_check.py scan32/scan.json scan32/vinamcu_top.chains
SCAN_JSON=scan32/scan.json OUT=scan32 NETOUT=syn/vinamcu_top.dft32.v bash scripts/16_xbound.sh | tail -3
python3 scripts/41_chain_json_check.py scan32/dft.json scan32/vinamcu_top.chains
echo "--- independent chain trace on the written netlist (Yosys + real liberty)"
NET=syn/vinamcu_top.dft32.v CHAINS=scan32/vinamcu_top.chains OUT=scan32 bash scripts/13_scan_chain_check.sh | tail -3
echo "--- LEC syn.v <-> dft32.v (mission mode, scan_en=0)"
NSYS=32 NRTC=2 GATE=syn/vinamcu_top.dft32.v OUT=scan32 bash scripts/17_lec_dft.sh | tail -2
echo "--- DRC / CDC on dft32.v"
NET=syn/vinamcu_top.dft32.v OUT=scan32/drc bash scripts/11_gl_drc.sh | grep -E "^Violations|DFT-DRC/CDC"
echo "=== RECHAIN 32/2/1: DONE -> syn/vinamcu_top.dft32.v, scan32/vinamcu_top.chains ==="
