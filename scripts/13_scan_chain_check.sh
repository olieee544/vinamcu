#!/usr/bin/env bash
# Phase 4: independent scan-chain trace. Env: NET (scan netlist), CHAINS, OUT (report dir)
# test_mode / scan_en are tied through a wrapper module (scripts/make_tie_wrapper.py), then the
# design is flattened with REAL liberty cell functions and constant-propagated.
set -e; cd "$(dirname "$0")/.."
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt)
NET=${NET:-syn/vinamcu_top.scan.v}; CHAINS=${CHAINS:-scan/vinamcu_top.chains}; OUT=${OUT:-reports}
mkdir -p "$OUT"
python3 scripts/make_tie_wrapper.py "$NET" "$OUT/chk_shift.v" "test_mode=1'b1" "scan_en=1'b1" > /dev/null
cat > "$OUT/13_chain.ys" <<EOY
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog $NET
read_verilog $OUT/chk_shift.v
hierarchy -check -top chk_top
flatten
opt_expr
opt_clean
write_json $OUT/13_shift.json
EOY
$YOSYS -q -l "$OUT/13_chain_yosys.log" "$OUT/13_chain.ys"
python3 scripts/scan_chain_check.py --top chk_top --json "$OUT/13_shift.json" --chains "$CHAINS" --report "$OUT/13_scan_chain.rpt"
