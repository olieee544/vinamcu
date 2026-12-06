#!/usr/bin/env bash
# Phase 4.5: LEC pre-scan netlist (gold) <-> final DFT netlist (scan + X-bound) in MISSION mode:
# test_mode=0 (both sides), scan_en=0, scan_in=0, scan_out left open. Both flattened with real liberty functions;
# flip-flops matched by instance name (scan insertion keeps names). Pure combinational
# equivalence of every next-state / output function (equiv_simple).
set -e; cd "$(dirname "$0")/.."
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt)
GOLD=${GOLD:-syn/vinamcu_top.syn.v}; GATE=${GATE:-syn/vinamcu_top.dft.v}; OUT=${OUT:-reports}
mkdir -p "$OUT"
python3 scripts/make_tie_wrapper.py "$GOLD" "$OUT/lec_gold_w.v" "test_mode=1'b0" > /dev/null
python3 scripts/make_tie_wrapper.py "$GATE" "$OUT/lec_gate_w.v" "test_mode=1'b0" "scan_en=1'b0" "scan_in_sys=${NSYS:-8}'h0" \
  "scan_in_rtc=${NRTC:-1}'h0" "scan_in_tck=1'b0" scan_out_sys=open scan_out_rtc=open scan_out_tck=open > /dev/null
cat > "$OUT/17_lec_dft.ys" <<EOY
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog $GOLD
read_verilog $OUT/lec_gold_w.v
hierarchy -check -top chk_top
flatten
expose -evert t:sram_sp_1024x32 t:flash_rom_4096x32 t:sram_col_1024x1
opt_clean
rename chk_top gold
design -stash gold
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog $GATE
read_verilog $OUT/lec_gate_w.v
hierarchy -check -top chk_top
flatten
expose -evert t:sram_sp_1024x32 t:flash_rom_4096x32 t:sram_col_1024x1
opt_clean
rename chk_top gate
design -stash gate
design -copy-from gold -as gold gold
design -copy-from gate -as gate gate
equiv_make gold gate equiv
hierarchy -top equiv
async2sync
equiv_simple
tee -o $OUT/17_lec_dft_status.rpt equiv_status
equiv_status -assert
EOY
if $YOSYS -q -l "$OUT/17_lec_dft.log" "$OUT/17_lec_dft.ys"; then
  grep -E "Found|Of those" "$OUT/17_lec_dft_status.rpt"; echo "=== LEC PRE-SCAN vs DFT (test_mode=0, scan_en=0): PASSED ==="
else
  grep -E "Unproven|ERROR" "$OUT/17_lec_dft.log" | head -10; echo "=== LEC PRE-SCAN vs DFT (test_mode=0, scan_en=0): FAILED ==="; exit 1
fi
