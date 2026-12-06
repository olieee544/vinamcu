#!/usr/bin/env bash
# Self-test of the OCC LEC: mutate the OCC gate netlist (or2 -> and2 on the pulses[0] next-state), LEC MUST fail.
set -eo pipefail; cd "$(dirname "$0")/.."; YOSYS=${YOSYS:-yosys}; D=reports/lec_mutant; mkdir -p $D
python3 - <<'EOP'
s = open('syn/vinamcu_chip.syn.v').read(); i = s.index('module vinamcu_occ'); j = s.index('endmodule', i)
old = 'sky130_fd_sc_hd__or2_0 _06_ ('
assert old in s[i:j], 'pattern or2_0 _06_ not found in vinamcu_occ'
open('reports/lec_mutant/mutant.syn.v', 'w').write(s[:i] + s[i:j].replace(old, 'sky130_fd_sc_hd__and2_0 _06_ (', 1) + s[j:])
EOP
sed 's#syn/vinamcu_chip.syn.v#reports/lec_mutant/mutant.syn.v#; s#26_lec_vinamcu_occ_status.rpt#lec_mutant/status.rpt#' reports/26_lec_vinamcu_occ.ys > $D/mut.ys
if $YOSYS -q -l $D/mut.log $D/mut.ys > /dev/null 2>&1; then
  echo "[FAIL] OCC mutant NOT detected"; echo "=== CHIP LEC SELF-TEST: FAILED ==="; exit 1
fi
echo "[PASS] OCC mutant detected: $(grep -m1 Unproven $D/mut.log | sed 's/^ *//')"
echo "=== CHIP LEC SELF-TEST: PASSED ==="
