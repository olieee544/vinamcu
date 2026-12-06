#!/usr/bin/env bash
# Phase 5.1: build the full-scan ATPG model of the DFT netlist (capture mode, stuck-at).
#  test setup (= scan/vinamcu_top.protocol): test_mode=1, scan_en=0, por_n=1, trst_n=1
#  liberty cell functions are flattened into generic gates; flip-flops are kept (keep attr) so they
#  can be cut into pseudo-PI (Q) / pseudo-PO (D); macro black boxes removed (outputs X-bounded).
# Out: atpg/vinamcu.bench (combinational), atpg/vinamcu.map.json (bench I/O <-> pins / scan cells)
set -eo pipefail; cd "$(dirname "$0")/.."
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt); NET=${NET:-syn/vinamcu_top.dft.v}; OUT=${OUT:-atpg}
mkdir -p "$OUT"
python3 scripts/make_tie_wrapper.py "$NET" "$OUT/atpg_w.v" "test_mode=1'b1" "scan_en=1'b0" \
  "por_n=1'b1" "trst_n=1'b1" > /dev/null
cat > "$OUT/18_model.ys" <<EOY
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog $NET
read_verilog $OUT/atpg_w.v
hierarchy -check -top chk_top
flatten
setattr -set keep 1 t:\$_*DFF*
delete t:sram_sp_1024x32 t:flash_rom_4096x32 t:sram_col_1024x1
techmap
opt -full -noff
opt_clean -purge
tee -q -o $OUT/18_model_stat.rpt stat
write_json $OUT/18_model.json
EOY
$YOSYS -q -l "$OUT/18_model.log" "$OUT/18_model.ys"
python3 scripts/atpg_model.py "$OUT/18_model.json" "${CHAINS:-scan/vinamcu_top.chains}" "$OUT/vinamcu.bench" "$OUT/vinamcu.map.json" \
  | tee "$OUT/18_model.rpt"
# self-check: Yosys JSON evaluated directly vs .bench (catches converter bugs)
python3 scripts/atpg_model_check.py "$OUT/18_model.json" "$OUT/vinamcu.bench" "$OUT/vinamcu.map.json" 64 | tee -a "$OUT/18_model.rpt"
