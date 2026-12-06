#!/usr/bin/env bash
# Gate-level cross-check with CXXRTL (2-state): netlist + functional cell models + macro models.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt)
$YOSYS -q -p "read_verilog techlib/sky130_fd_sc_hd_func_cells.v; \
  read_verilog syn/vinamcu_top.syn.v; \
  read_verilog -DGATE_SIM rtl/mem/macros/sram_sp_1024x32.v rtl/mem/macros/flash_rom_4096x32.v rtl/mem/macros/sram_col_1024x1.v \
     $(tr '\n' ' ' < tb/filelist_tb.f); \
  hierarchy -check -top sim_top; proc; flatten; opt -fast; write_cxxrtl -g0 tb/sim_top.cpp"
# needs ~2.5 GB RAM to compile (-O0 -g0); close other heavy jobs first
INC=${CXXRTL_INC:-$($YOSYS-config --datdir 2>/dev/null)/include/backends/cxxrtl/runtime}
g++ -O0 -g0 -std=c++14 -I"$INC" -Itb tb/cxxrtl_main.cpp -o reports/gl_sim_cxx
./reports/gl_sim_cxx 3000000 | tee reports/10b_gl_sim_cxxrtl.log
grep -q "PASSED" reports/10b_gl_sim_cxxrtl.log
