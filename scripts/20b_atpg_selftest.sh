#!/usr/bin/env bash
# Self-test of the pattern application: inject a stuck-at defect on the D pin of a scan cell whose
# expected capture value toggles across the first patterns -> the tester simulation MUST fail.
set -eo pipefail; cd "$(dirname "$0")/.."
NP=${NPAT:-8}
SEL=$(python3 - "$NP" <<'EOP'
import json, sys
np = int(sys.argv[1]); meta = json.load(open('atpg/tb_meta.json'))
ex = [l.strip() for l in open('atpg/tb_ex.mem')][:np]; mk = open('atpg/tb_mk.mem').readline().strip()
cells = [c for ch in meta['chains'] for c in ch['cells']]
for k, cell in enumerate(cells):
    if mk[k] == '1': continue
    col = {e[k] for e in ex}
    if col == {'0', '1'}: print(f'{cell}:{1 - int(ex[0][k])}'); break
EOP
)
[ -n "$SEL" ] || { echo "ERROR: no toggling cell found in the first $NP patterns"; exit 1; }
echo "inject stuck-at on $SEL (first $NP patterns)"
if NPAT=$NP INJECT="$SEL" LOG=atpg/20b_selftest.log bash scripts/20_atpg_sim.sh > /dev/null 2>&1; then
  echo "[FAIL] injected defect $SEL NOT detected"; echo "=== ATPG SELF-TEST: FAILED ==="; exit 1
fi
grep -q "ATPG PATTERN SIM: FAILED" atpg/20b_selftest.log || { echo "[FAIL] sim did not run (see atpg/20b_selftest.log)"; exit 1; }
echo "[PASS] injected defect $SEL detected: $(grep -m1 '\[atpg\] pattern' atpg/20b_selftest.log)"
echo "=== ATPG SELF-TEST: PASSED ==="
