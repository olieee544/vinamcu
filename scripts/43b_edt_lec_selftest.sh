#!/usr/bin/env bash
# Self-test of the EDT LEC: swap one XOR cell for XNOR in the gate netlist of edt_comp and of edt_decomp -> LEC MUST fail.
set -eo pipefail; cd "$(dirname "$0")/.."; YOSYS=${YOSYS:-yosys}; D=reports/lec_edt_mutant; mkdir -p $D
F=0
for M in edt_comp edt_decomp; do
  python3 - "$M" <<'EOP'
import re, sys
mod = sys.argv[1]; s = open('syn/vinamcu_chip_edt.syn.v').read()
i = s.index(f'module {mod}'); j = s.index('endmodule', i); body = s[i:j]
m = re.search(r'sky130_fd_sc_hd__(xor|xnor)([23])_(\d+) +\S+ *\(.*?\);', body, re.S)
assert m, f'no xor/xnor cell found in {mod}'
kind = 'xnor' if m.group(1) == 'xor' else 'xor'; blk = m.group(0)
blk2 = blk.replace(f'sky130_fd_sc_hd__{m.group(1)}{m.group(2)}_', f'sky130_fd_sc_hd__{kind}{m.group(2)}_', 1)
blk2 = blk2.replace('.X(', '.Y(', 1) if m.group(1) == 'xor' else blk2.replace('.Y(', '.X(', 1)   # output pin differs: xor X / xnor Y
assert blk2 != blk
body = body.replace(blk, blk2, 1)
open(f'reports/lec_edt_mutant/mutant_{mod}.v', 'w').write(s[:i] + body + s[j:])
print(f'{mod}: {m.group(1)}{m.group(2)} -> {kind}{m.group(2)} (first occurrence, output pin renamed)')
EOP
  sed "s#syn/vinamcu_chip_edt.syn.v#$D/mutant_$M.v#; s#43_lec_${M}_status.rpt#lec_edt_mutant/status_$M.rpt#" reports/43_lec_$M.ys > $D/mut_$M.ys
  if $YOSYS -q -l $D/mut_$M.log $D/mut_$M.ys > /dev/null 2>&1; then echo "[FAIL] mutant of $M NOT detected by LEC"; F=1
  elif grep -q "ERROR: Found .* unproven" $D/mut_$M.log; then echo "[PASS] mutant of $M detected: $(grep -m1 Unproven $D/mut_$M.log | sed 's/^ *//' | cut -c1-110)"
  else echo "[FAIL] LEC stopped for another reason (not a proof failure): $(grep -m1 ERROR $D/mut_$M.log | cut -c1-140)"; F=1; fi
done
[ $F = 0 ] && echo "=== EDT LEC SELF-TEST: PASSED (2/2) ===" || { echo "=== EDT LEC SELF-TEST: FAILED ==="; exit 1; }
