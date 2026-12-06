#!/usr/bin/env bash
# Self-test of the chip-level at-speed pattern simulation: stuck-at on the D pin of a sys_clk scan cell whose
# expected capture value toggles in the first LOC patterns -> the chip simulation MUST fail.
set -eo pipefail; cd "$(dirname "$0")/.."
NP=${NPAT:-6}
SEL=$(python3 - "$NP" <<'EOP'
import json, sys
np = int(sys.argv[1]); meta = json.load(open('atpg_tdf/tb_meta.json'))
ex = [l.strip() for l in open('atpg_tdf/tb_ex.mem')][:np]; k = 0
for ch in meta['chains']:
    for cell in ch['cells']:
        if ch['dom'] == 'sys' and {e[k] for e in ex} == {'0', '1'}: print(f'{cell}:{1 - int(ex[0][k])}'); sys.exit(0)
        k += 1
EOP
)
[ -n "$SEL" ] || { echo "ERROR: no toggling sys_clk cell"; exit 1; }
echo "inject stuck-at on $SEL (first $NP LOC patterns, chip level)"
if MODE=tdf NPAT=$NP INJECT="$SEL" LOG=atpg_tdf/27b_selftest.log bash scripts/27_chip_atpg_sim.sh > /dev/null 2>&1; then
  echo "[FAIL] injected defect NOT detected"; echo "=== CHIP ATPG SELF-TEST: FAILED ==="; exit 1
fi
grep -q "PATTERN SIM (OCC): FAILED" atpg_tdf/27b_selftest.log || { echo "[FAIL] sim did not run (see atpg_tdf/27b_selftest.log)"; exit 1; }
echo "[PASS] detected: $(grep -m1 'pattern .* chain' atpg_tdf/27b_selftest.log)"
echo "=== CHIP ATPG SELF-TEST: PASSED ==="
