#!/usr/bin/env bash
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
verilator --lint-only -Wall -Wno-fatal -Wno-DECLFILENAME -Wno-UNUSEDSIGNAL -Wno-UNUSEDPARAM -DSYNTHESIS --top-module vinamcu_top \
  rtl/lint_waivers.vlt -f rtl/filelist.f 2>&1 | tee reports/03_lint.log
N=$(grep -c '^%Warning' reports/03_lint.log || true)
echo "Lint done: $N warnings outside waivers (target 0, review each one)"
