#!/usr/bin/env bash
# Phase 8: hierarchical RTL netlist for the power-intent tools (pwr_intent.py, 81_pwr_crossings_yosys.py): every module EXCEPT the top is a blackbox (-lib: ports only),
# the top is elaborated (proc, opt_clean), hierarchy kept -> named-port instances, bit-exact connectivity.  Same view as the Sky130 hierarchical netlist, available before synthesis.
#   RTL_TOP=rtl/top/vinamcu_top.v OUT=build_p8/top_rtl.v bash scripts/80b_pwr_rtl_netlist.sh
cd "$(dirname "$0")/.."; mkdir -p build_p8; YOSYS=${YOSYS:-yosys}; TOP=${RTL_TOP:-rtl/top/vinamcu_top.v}; OUT=${OUT:-build_p8/top_rtl.v}
LIBF=""; for f in $(cat rtl/filelist.f); do [ "$f" = "rtl/top/vinamcu_top.v" ] && continue; LIBF="$LIBF $f"; done
cat > build_p8/rtlnet.ys <<EOY
$(for f in $LIBF; do echo "read_verilog -lib -DSYNTHESIS $f"; done)
read_verilog -DSYNTHESIS $TOP
hierarchy -top vinamcu_top
proc
opt_clean
write_verilog -noattr -noexpr ${OUT}.top
write_verilog -noattr -blackboxes ${OUT}.bb
EOY
$YOSYS -q -l build_p8/rtlnet.log build_p8/rtlnet.ys || { echo "[80b] yosys FAILED"; tail -5 build_p8/rtlnet.log; exit 1; }
cat ${OUT}.top ${OUT}.bb > $OUT; rm -f ${OUT}.top ${OUT}.bb
echo "[80b] $OUT: $(grep -c '^module' $OUT) module(s), $(grep -c 'u_[a-z0-9_]* (' $OUT) top-level named instances"
