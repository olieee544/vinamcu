#!/usr/bin/env bash
cd "$(dirname "$0")/.."; ROOT=$(pwd); BASE=${1:-"$(dirname "$ROOT")/$(basename "$ROOT")_p5e_baseline"}
[ -d "$BASE" ] || { echo "[66] no baseline dir: $BASE"; exit 2; }
same=0; diff=0; miss=0
for f in syn/vinamcu_top.syn.v syn/vinamcu_top.scan.v syn/vinamcu_top.dft.v scan/vinamcu_top.chains \
         atpg/19_patterns.rpt atpg32/edt/edt_atpg.rpt reports/phase5e_summary.rpt; do
  if [ ! -f "$ROOT/$f" ] || [ ! -f "$BASE/$f" ]; then echo "[66] -        $f (missing in one tree)"; miss=$((miss+1))
  elif cmp -s "$ROOT/$f" "$BASE/$f"; then echo "[66] STALE    $f  == identical to the Phase 5E baseline"; same=$((same+1))
  else echo "[66] new      $f  (differs from baseline)"; diff=$((diff+1)); fi
done
echo "[66] regenerated: $diff   stale: $same   missing: $miss"
[ $same -eq 0 ] && echo "=== STALE CHECK: PASSED ===" || { echo "=== STALE CHECK: FAILED ($same file(s) not regenerated for the MBIST design) ==="; exit 1; }
