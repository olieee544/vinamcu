#!/usr/bin/env bash
# build the 6B CXXRTL test bench (mb_sys + C++ masters). Usage: bash scripts/54_mb_build.sh   -> build_mbist/mb_sim
cd "$(dirname "$0")/.."; mkdir -p build_mbist reports
YOSYS=${YOSYS:-yosys}
stage() { echo "[54] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[54] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
stage "yosys write_cxxrtl (mb_sys)" $YOSYS -p "read_verilog -DSYNTHESIS -DMBIST_FI -Itb/mbist rtl/mbist/mbist_algo_rom.v rtl/mbist/mbist_ctrl.v rtl/mbist/mbist_bira.v rtl/mbist/mbist_tdr.v rtl/mbist/mbist_tdr_aon.v rtl/mbist/mbist_tdr_core.v rtl/mbist/mbist_subsys.v rtl/mem/ahb_sram_mb.v rtl/mem/macros/sram_col_1024x1.v tb/mbist/sram_sp_1024x32_fi.v rtl/dft/jtag_tap.v tb/mbist/mb_sys.v; hierarchy -check -top mb_sys; proc; flatten; opt -fast; write_cxxrtl build_mbist/mb_sys.cpp"
D=$($YOSYS-config --datdir 2>/dev/null)
INCF=""; for d in "$CXXRTL_INC" "$D/include" "$D/include/backends/cxxrtl/runtime"; do [ -n "$d" ] && [ -d "$d" ] && INCF="$INCF -I$d"; done
H=${CXXRTL_HDR:-$(find "$CXXRTL_INC" "$D" -name cxxrtl.h 2>/dev/null | head -1)}
if ! grep -q '<cxxrtl/cxxrtl.h>' build_mbist/mb_sys.cpp && [ -n "$H" ]; then sed -i "s|^#include <[^>]*cxxrtl\.h>|#include \"$H\"|" build_mbist/mb_sys.cpp; INCF="$INCF -I$(dirname "$H") -I$(dirname "$(dirname "$H")")"; fi
stage "g++ compile" g++ -O2 -std=${CXXSTD:-c++14} $INCF -Ibuild_mbist tb/mbist/mb_sys_main.cpp -o build_mbist/mb_sim
