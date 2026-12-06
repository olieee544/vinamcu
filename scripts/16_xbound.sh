#!/usr/bin/env bash
# Phase 4.4: memory X-bound/bypass on the scan netlist + X-source DRC (test_mode=1).
# In : $SCAN_JSON (default scan/scan.json, from 12_scan_insert.sh)   Out: syn/vinamcu_top.dft.v
# Env: SKIP_BIT="<macro_inst>:<bit>" builds a mutant (used by 16b selftest); OUT=<report dir>
set -eo pipefail; cd "$(dirname "$0")/.."
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt); OUT=${OUT:-reports}; NETOUT=${NETOUT:-syn/vinamcu_top.dft.v}
mkdir -p "$OUT"
python3 scripts/xbound_insert.py --in "${SCAN_JSON:-scan/scan.json}" --out "$OUT/dft.json" \
  --report "$OUT/16_xbound.rpt" ${SKIP_BIT:+--skip-bit "$SKIP_BIT"} > /dev/null
cat > "$OUT/16_write.ys" <<EOY
read_liberty -lib $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_json $OUT/dft.json
hierarchy -check -top vinamcu_top
check -assert
tee -q -o $OUT/16_dft_stat.rpt stat
write_verilog -noattr $NETOUT
EOY
$YOSYS -q -l "$OUT/16_write.log" "$OUT/16_write.ys"
python3 scripts/make_tie_wrapper.py "$NETOUT" "$OUT/xchk_w.v" "test_mode=1'b1" "scan_en=1'b0" > /dev/null
cat > "$OUT/16_xchk.ys" <<EOY
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog $NETOUT
read_verilog $OUT/xchk_w.v
hierarchy -check -top chk_top
flatten
# keep the macro instances so the checker can see whether their Q bits still have loads
setattr -set keep 1 t:sram_sp_1024x32 t:flash_rom_4096x32 t:sram_col_1024x1
opt -full
opt_clean -purge
write_json $OUT/16_xchk.json
EOY
$YOSYS -q -l "$OUT/16_xchk.log" "$OUT/16_xchk.ys"
cat "$OUT/16_xbound.rpt"
python3 scripts/xsource_check.py "$OUT/16_xchk.json" chk_top | tee "$OUT/16_xsource.rpt"
