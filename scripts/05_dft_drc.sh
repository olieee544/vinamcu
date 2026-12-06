#!/usr/bin/env bash
# RTL DFT-rule check + CDC check.  Env: RTL_ROOT (default .), OUT (default reports)
set -e; cd "$(dirname "$0")/.."
RTL_ROOT=${RTL_ROOT:-.}; OUT=${OUT:-reports}; YOSYS=${YOSYS:-yosys}; mkdir -p "$OUT"
FILES=$(sed "s|^|$RTL_ROOT/|" rtl/filelist.f | tr '\n' ' ')
cat > "$OUT/05_dft_drc.ys" <<EOY
read_verilog -DSYNTHESIS $FILES
hierarchy -check -top vinamcu_top
proc
flatten
synth -top vinamcu_top -run coarse
check -assert
write_json $OUT/05_func.json
# test-mode netlist: tie test_mode = 1 and propagate constants
delete -port vinamcu_top/test_mode
connect -set test_mode 1'1
opt -full
opt_clean -purge
write_json $OUT/05_test.json
EOY
$YOSYS -q -l "$OUT/05_yosys.log" "$OUT/05_dft_drc.ys"
python3 scripts/dft_rtl_check.py --func "$OUT/05_func.json" --test "$OUT/05_test.json" \
  --cfg dft/dft_config.json --drc-out "$OUT/05_dft_drc.rpt" --cdc-out "$OUT/06_cdc.rpt"
