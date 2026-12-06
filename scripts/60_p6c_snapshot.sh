#!/usr/bin/env bash
# Phase 6C step 0: keep an untouched copy of the Phase 5E results BEFORE the flow is re-run on the new (MBIST) top.
# Re-running Phase 3-5 overwrites syn/, scan/, atpg*/, reports/.  The copy is the baseline for the coverage comparison.
#   bash scripts/60_p6c_snapshot.sh            (creates ../VinaMCU_DFT_p5e_baseline once; never overwrites an existing one)
cd "$(dirname "$0")/.."; ROOT=$(pwd); B="$(dirname "$ROOT")/$(basename "$ROOT")_p5e_baseline"
if [ -e "$B" ]; then echo "[60] baseline already exists: $B  (kept as is)"; exit 0; fi
echo "[60] workspace size: $(du -sh . 2>/dev/null | cut -f1)   free space here: $(df -h . | awk 'NR==2{print $4}')"
mkdir -p "$B" && tar --exclude=.git -cf - . | (cd "$B" && tar xf -) || { echo "[60] copy FAILED (disk full?)"; rm -rf "$B"; exit 1; }
echo "[60] baseline copy: $B"
for f in atpg/19_patterns.rpt atpg32/edt_base atpg32/edt reports/phase5e_summary.rpt syn/vinamcu_top.syn.v syn/vinamcu_top.dft.v; do
  [ -e "$B/$f" ] && echo "[60]   has $f" || echo "[60]   MISSING $f (that comparison will be skipped)"; done
echo "=== P6C SNAPSHOT: DONE ==="
