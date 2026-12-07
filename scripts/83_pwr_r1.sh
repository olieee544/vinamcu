#!/usr/bin/env bash
# Phase 8B: Phase-2 firmware regression (POR boot, STANDBY / wake, WDT reset, SPI/I2C/UART/RTC tests, JTAG IDCODE) on the chip with a given TOP file:
#   TOP=build_p8/vinamcu_top_pa.v TAG=pa bash scripts/83_pwr_r1.sh       (default TOP = rtl/top/vinamcu_top.v, TAG=rtl)
# Output: reports/83_r1_<TAG>.log ; build in build_p8/r1_<TAG>/.  Pass criteria are those of tb/cxxrtl_main.cpp (TEST_STATUS 0x600D, SPI ok_mask 0xF, JTAG IDCODE ok).
cd "$(dirname "$0")/.."; mkdir -p reports build_p8; . scripts/cxxrtl_env.sh 2>/dev/null || { YOSYS=${YOSYS:-yosys}; }
TOP=${TOP:-rtl/top/vinamcu_top.v}; TAG=${TAG:-rtl}; D=build_p8/r1_$TAG; mkdir -p $D
FL=""; for f in $(cat rtl/filelist.f tb/filelist_tb.f); do [ "$f" = "rtl/top/vinamcu_top.v" ] && f=$TOP; FL="$FL $f"; done
stage() { echo "[83:$TAG] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[83:$TAG] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
stage "yosys write_cxxrtl" $YOSYS -p "read_verilog -DSYNTHESIS $FL; hierarchy -check -top sim_top; proc; flatten; opt -fast; write_cxxrtl $D/sim_top.cpp"
fixinc $D/sim_top.cpp
cp tb/cxxrtl_main.cpp $D/main.cpp
stage "g++" g++ -O1 -std=${CXXSTD:-c++14} $INCF -I$D $D/main.cpp -o $D/sim
./$D/sim 2>&1 | tee reports/83_r1_$TAG.log
grep -q "SYSTEM SIM (CXXRTL): PASSED" reports/83_r1_$TAG.log
