#!/usr/bin/env bash
# Self-test of the X-source DRC: leave ONE SRAM output bit unbounded -> X-01 must fire.
set -e; cd "$(dirname "$0")/.."
D=reports/xb_mutant; mkdir -p $D
if SKIP_BIT='u_sram0.u_mem:5' OUT=$D NETOUT=$D/mutant.dft.v bash scripts/16_xbound.sh > $D/run.log 2>&1; then
  echo "[FAIL] X1_sram0_Q5_unbounded -> NOT caught"; echo "=== X-BOUND SELF-TEST: FAILED ==="; exit 1
fi
grep -q "X-01.*u_sram0.u_mem.Q\[5\]" $D/run.log && echo "[PASS] X1_sram0_Q5_unbounded -> caught: $(grep -m1 X-01 $D/run.log | sed 's/^ *//')" \
  || { echo "[FAIL] mutant failed for another reason (see $D/run.log)"; exit 1; }
echo "=== X-BOUND SELF-TEST: PASSED (1/1) ==="
