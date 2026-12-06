#!/usr/bin/env bash
# Cross-check simulation with Yosys CXXRTL (same sim_top + models as iverilog).
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}
$YOSYS -q -p "read_verilog -DSYNTHESIS $(cat rtl/filelist.f tb/filelist_tb.f | tr '\n' ' '); \
  hierarchy -check -top sim_top; proc; flatten; opt -fast; write_cxxrtl tb/sim_top.cpp"
INC=$($YOSYS-config --datdir 2>/dev/null)/include/backends/cxxrtl/runtime
g++ -O1 -std=c++14 -I"$INC" -Itb tb/cxxrtl_main.cpp -o reports/sim_cxx
./reports/sim_cxx | tee reports/02b_sim_cxxrtl.log
grep -q "PASSED" reports/02b_sim_cxxrtl.log
