#!/usr/bin/env bash
# Phase 5E: end-to-end regression of the EDT tester protocol on a TOY design (RTL only, no PDK, no netlist, ~1 min).
# The REAL chip wrapper RTL (PLL model + OCC + EDT) + the REAL testbench generator (gen_edt_tb.py) + the REAL ATPG engine
# (edt_atpg.py) are used around a behavioural toy core (shift registers + toy logic with the same ports as vinamcu_top).
# Then data mutants (one flipped bit in x / expected EDT output / expected PO) MUST make the simulation fail.
# Simulator: iverilog if present (FORCE_VERILATOR=1 to override), else verilator (--binary --timing).
set -eo pipefail; cd "$(dirname "$0")/.."
W=${TOY_DIR:-edt/toy}; rm -rf "$W"; mkdir -p "$W"
python3 scripts/48_edt_toy_env.py "$W" | tail -2
if command -v iverilog > /dev/null && [ -z "$FORCE_VERILATOR" ]; then
  iverilog -g2012 -s tb_edt -o "$W/sim.vvp" -c "$W/files.f"; RUN="vvp $W/sim.vvp"; SIM=iverilog
elif command -v verilator > /dev/null || [ -n "$VERILATOR_ROOT" ]; then
  VL=${VERILATOR_BIN:-$(command -v verilator || echo "$VERILATOR_ROOT/bin/verilator_bin")}
  $VL --binary --timing -CFLAGS '-std=c++20 -fcoroutines' -Wno-fatal -Wno-WIDTH -Wno-UNUSED -Wno-DECLFILENAME -Wno-INITIALDLY -Wno-BLKSEQ \
      -Wno-STMTDLY -Wno-TIMESCALEMOD -Wno-WAITCONST -Wno-LATCH -Wno-MULTIDRIVEN -Wno-UNOPTFLAT -Wno-CASEINCOMPLETE -Wno-PINMISSING \
      --top-module tb_edt -Mdir "$W/obj" -f "$W/files.f" -o sim > "$W/build.log" 2>&1 || { tail -20 "$W/build.log"; exit 1; }
  RUN="$W/obj/sim"; SIM=verilator
else echo "ERROR: neither iverilog nor verilator found"; exit 1; fi
echo "simulator: $SIM"
$RUN | tee "$W/sim.log" | grep -E "^\[edt\]|PATTERN SIM"
grep -q "EDT PATTERN SIM (CHIP, OCC+EDT): PASSED" "$W/sim.log"
cp -r "$W/data" "$W/data_orig"; F=0
mutate() {  # name file row pos
  cp "$W"/data_orig/tb_*.mem "$W"/data/; python3 - "$W/data/$2" "$3" "$4" <<'EOP'
import sys
fn, row, pos = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); L = open(fn).read().split('\n'); s = L[row]; i = len(s) - 1 - pos
L[row] = s[:i] + ('1' if s[i] == '0' else '0') + s[i + 1:]; open(fn, 'w').write('\n'.join(L))
EOP
  $RUN > "$W/mut.log" 2>&1 || true
  if grep -q "PATTERN SIM (CHIP, OCC+EDT): PASSED" "$W/mut.log"; then echo "[FAIL] mutant [$1] NOT caught"; F=1
  else echo "[PASS] mutant [$1] caught: $(grep -m1 '^\[edt\] pattern' "$W/mut.log" | cut -c1-90)"; fi
}
mutate "x stream bit" tb_x.mem 40 9; mutate "expected EDT output" tb_eo.mem 40 30; mutate "expected PO" tb_po.mem 40 2
cp "$W"/data_orig/tb_*.mem "$W"/data/
[ $F = 0 ] && echo "=== EDT TOY SIM: PASSED (golden + 3/3 data mutants caught) ===" || { echo "=== EDT TOY SIM: FAILED ==="; exit 1; }
