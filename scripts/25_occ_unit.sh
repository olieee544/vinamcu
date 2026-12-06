#!/usr/bin/env bash
# Phase 5C.3: OCC unit test on RTL and (if syn/vinamcu_chip.syn.v exists) on the sky130 gate netlist.
set -eo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports
iverilog -g2012 -s tb_occ -o reports/occ_rtl.out rtl/chip/sky130_clk_cells_sim.v rtl/chip/vinamcu_occ.v tb/tb_occ.v
vvp reports/occ_rtl.out | tee reports/25_occ_rtl.log
grep -q "OCC UNIT TEST: PASSED" reports/25_occ_rtl.log
if [ -f syn/vinamcu_chip.syn.v ]; then
  LIB=$(cat syn/liberty.txt); PDKV=$(cd "$(dirname "$LIB")/../verilog" && pwd)
  python3 - <<'EOP'
s = open('syn/vinamcu_chip.syn.v').read(); i = s.index('module vinamcu_occ'); j = s.index('endmodule', i) + 9
open('reports/occ_gate_only.v', 'w').write(s[i:j] + '\n')
EOP
  iverilog -g2012 -s tb_occ -DFUNCTIONAL -DUNIT_DELAY=#1 -o reports/occ_gate.out "$PDKV/primitives.v" "$PDKV/sky130_fd_sc_hd.v" \
    reports/occ_gate_only.v tb/tb_occ.v
  vvp reports/occ_gate.out | sed 's/OCC UNIT TEST/OCC UNIT TEST [GATE]/' | tee reports/25_occ_gate.log
  grep -q "OCC UNIT TEST \[GATE\]: PASSED" reports/25_occ_gate.log
fi
