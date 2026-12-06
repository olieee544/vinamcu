#!/usr/bin/env bash
# LEC self-test: a correct block must PASS, a netlist with one injected gate change must FAIL.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports syn
python3 - <<'EOP'
s = open('syn/vinamcu_top.syn.v').read()
i = s.index('module ahb_sram_mb('); j = s.index('endmodule', i)
body = s[i:j]
for a, b in (('nand2_1', 'nor2_1'), ('and2_1', 'or2_1'), ('nor2_1', 'nand2_1'), ('or2_1', 'and2_1')):
    old = 'sky130_fd_sc_hd__' + a + ' '
    if old in body: break
else: raise SystemExit('no 2-input gate found in ahb_sram_mb for the mutant')
k = body.index(old)          # first 2-input gate inside ahb_sram_mb -> its dual (one-gate design bug)
open('syn/mutant.syn.v', 'w').write(s[:i] + body[:k] + 'sky130_fd_sc_hd__' + b + ' ' + body[k+len(old):] + s[j:])
EOP
ok=0
LEC_TAG=selftest_good bash scripts/08_lec.sh syn/vinamcu_top.syn.v ahb_sram_mb > reports/08b_good.log 2>&1 \
  && echo "[PASS] golden ahb_sram_mb netlist   -> equivalent" || { echo "[FAIL] golden ahb_sram_mb not proven"; ok=1; }
if LEC_TAG=selftest_mut bash scripts/08_lec.sh syn/mutant.syn.v ahb_sram_mb > reports/08b_mut.log 2>&1; then
  echo "[FAIL] mutant (gate -> dual)        -> NOT detected"; ok=1
else
  echo "[PASS] mutant (gate -> dual)        -> detected (see reports/lec/selftest_mut.ahb_sram_mb.log)"
fi
[ $ok = 0 ] && echo "=== LEC SELF-TEST: PASSED ===" || { echo "=== LEC SELF-TEST: FAILED ==="; exit 1; }
