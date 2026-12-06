#!/usr/bin/env bash
# LEC self-test: a correct block must PASS, a netlist with one injected gate change must FAIL.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports syn
python3 - <<'EOP'
s = open('syn/vinamcu_top.syn.v').read()
i = s.index('module ahb_sram('); j = s.index('endmodule', i)
body = s[i:j]; old = 'sky130_fd_sc_hd__nand2_1 '
k = body.index(old)          # first NAND2 inside ahb_sram -> NOR2 (one-gate design bug)
open('syn/mutant.syn.v', 'w').write(s[:i] + body[:k] + 'sky130_fd_sc_hd__nor2_1 ' + body[k+len(old):] + s[j:])
EOP
ok=0
LEC_TAG=selftest_good bash scripts/08_lec.sh syn/vinamcu_top.syn.v ahb_sram > reports/08b_good.log 2>&1 \
  && echo "[PASS] golden ahb_sram netlist      -> equivalent" || { echo "[FAIL] golden ahb_sram not proven"; ok=1; }
if LEC_TAG=selftest_mut bash scripts/08_lec.sh syn/mutant.syn.v ahb_sram > reports/08b_mut.log 2>&1; then
  echo "[FAIL] mutant (NAND2->NOR2)        -> NOT detected"; ok=1
else
  echo "[PASS] mutant (NAND2->NOR2)        -> detected (see reports/lec/selftest_mut.ahb_sram.log)"
fi
[ $ok = 0 ] && echo "=== LEC SELF-TEST: PASSED ===" || { echo "=== LEC SELF-TEST: FAILED ==="; exit 1; }
