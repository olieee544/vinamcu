#!/usr/bin/env bash
# Phase 4.1-4.3: flatten the sky130 netlist, insert mux-D scan, stitch chains, write scan netlist.
# Env: SYS_CHAINS (default 8)
set -e; cd "$(dirname "$0")/.."; mkdir -p scan reports
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt)
cat > scan/flatten.ys <<EOY
read_liberty -lib $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog syn/vinamcu_top.syn.v
hierarchy -check -top vinamcu_top
flatten
opt_clean
write_json scan/pre_flat.json
EOY
$YOSYS -q -l reports/12_flatten.log scan/flatten.ys
python3 scripts/scan_insert.py --in scan/pre_flat.json --out scan/scan.json \
  --chains scan/vinamcu_top.chains --report reports/12_scan_insert.rpt --sys-chains ${SYS_CHAINS:-8}
cat > scan/write.ys <<EOY
read_liberty -lib $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_json scan/scan.json
hierarchy -check -top vinamcu_top
check -assert
tee -q -o reports/12_scan_stat.rpt stat
write_verilog -noattr syn/vinamcu_top.scan.v
EOY
$YOSYS -q -l reports/12_write.log scan/write.ys
echo "=== SCAN INSERTION: DONE -> syn/vinamcu_top.scan.v, scan/vinamcu_top.chains ==="
