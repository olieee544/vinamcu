#!/usr/bin/env bash
# Phase 3.7: re-run the DFT-rule / CDC checker on the sky130 gate netlist.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt)
# optional overrides (used by 11b_gl_drc_selftest.sh): NET=<netlist>  OUT=<report dir>
NET=${NET:-syn/vinamcu_top.syn.v}; OUT=${OUT:-reports}; mkdir -p "$OUT"
# Scan netlist: CDC must be checked in MISSION mode -> tie scan_en=0 (SCE=0, scan mux folds away)
SCAN_TIE=""
if grep -qE "input +scan_en" "$NET"; then
  SCAN_TIE=$(printf "delete -port vinamcu_top/scan_en\nconnect -set scan_en 1'0\nopt -full\nopt_clean")
fi
cat > "$OUT/gl_drc.ys" <<EOY
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
delete sky130_fd_sc_hd__mux2_1 sky130_fd_sc_hd__mux2i_1
read_verilog techlib/cells_dft_override.v
read_verilog rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v
read_verilog $NET
hierarchy -check -top vinamcu_top
proc
memory -nomap
# fold mux-feedback hold logic back into flip-flop enables (needed to recognise qualified CDC captures)
opt_dff
flatten
opt_clean
$SCAN_TIE
write_json $OUT/11_gl_func.json
delete -port vinamcu_top/test_mode
connect -set test_mode 1'1
opt -full
# re-optimise combinational logic after tying test_mode=1: removes redundant terms such as
# (~q & por_n) | por_n that opt cannot fold (absorption), so reset/clock tracing sees the real driver
abc -g AND,NAND,OR,NOR,XOR,XNOR,ANDNOT,ORNOT,MUX
opt -full
opt_clean -purge
write_json $OUT/11_gl_test.json
EOY
$YOSYS -q -l "$OUT/11_gl_drc_yosys.log" "$OUT/gl_drc.ys"
python3 scripts/dft_rtl_check.py --title GATE --func "$OUT/11_gl_func.json" --test "$OUT/11_gl_test.json" \
  --cfg dft/dft_config.json --drc-out "$OUT/11_gl_dft_drc.rpt" --cdc-out "$OUT/11_gl_cdc.rpt"
