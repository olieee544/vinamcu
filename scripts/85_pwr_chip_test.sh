#!/usr/bin/env bash
# Phase 8B: power-aware chip test on a given TOP (RTL top or the generated power-aware model): STANDBY entry / core off / JTAG while off / wake / repair restore from BKP.
#   TOP=build_p8/vinamcu_top_pa.v TAG=pa bash scripts/85_pwr_chip_test.sh       -> reports/85_pwr_<TAG>.log
# Steps: assemble the firmware (84_mk_pwr_fw.py) -> yosys write_cxxrtl (pa_top + the whole chip, flattened) -> g++ -> run tb/pwr/pa_main.cpp.  Needs yosys + g++ (like Phase 6B/7).
cd "$(dirname "$0")/.."; mkdir -p reports build_p8; . scripts/cxxrtl_env.sh 2>/dev/null || { YOSYS=${YOSYS:-yosys}; }
TOP=${TOP:-rtl/top/vinamcu_top.v}; TAG=${TAG:-rtl}; D=build_p8/pa_$TAG; mkdir -p $D; FW=${FW:-$D/fw_pwr.hex}
stage() { echo "[85:$TAG] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[85:$TAG] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
stage "firmware" python3 scripts/84_mk_pwr_fw.py $FW $FWOPT
FL=""; for f in $(cat rtl/filelist.f); do [ "$f" = "rtl/top/vinamcu_top.v" ] && f=$TOP; FL="$FL $f"; done
stage "yosys write_cxxrtl" $YOSYS -p "read_verilog -DSYNTHESIS $FL tb/pwr/pa_top.v; chparam -set FW_HEX \"$FW\" pa_top; hierarchy -check -top pa_top; proc; flatten; opt -fast; write_cxxrtl $D/pa_top.cpp"
fixinc $D/pa_top.cpp
stage "g++" g++ -O1 -std=${CXXSTD:-c++14} $INCF -I$D tb/pwr/pa_main.cpp -o $D/pa_sim
./$D/pa_sim ${MAXC:-120000} 2>&1 | tee reports/85_pwr_$TAG.log
grep -q "PWR-AWARE CHIP TEST: PASSED" reports/85_pwr_$TAG.log
