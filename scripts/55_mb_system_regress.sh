#!/usr/bin/env bash
# Phase 6B system-level checks on the REAL vinamcu_top (patched: ahb_sram_mb + mbist_subsys + mbist_tdr + TAP hooks):
#   R1  Phase-2 mission-mode regression: the unchanged firmware (fw/firmware.hex) must still end with TEST_STATUS=0x600D,
#       SPI ok_mask 0xF, JTAG IDCODE ok  (same CXXRTL flow / same pass criteria as 02b_sim_cxxrtl.sh)
#   R2  firmware-driven MBIST over APB slot 9 + JTAG-driven MBIST in test mode (tb/mbist/mb_top_main.cpp)
#   bash scripts/55_mb_system_regress.sh 2>&1 | tee reports/55_mb_system_regress.log
cd "$(dirname "$0")/.."; mkdir -p build_mbist reports build_sys
YOSYS=${YOSYS:-yosys}
stage() { echo "[55] $1"; shift; "$@"; rc=$?; if [ $rc -ne 0 ]; then echo "[55] STAGE FAILED (exit $rc): $*"; exit $rc; fi; }
D=$($YOSYS-config --datdir 2>/dev/null)
INCF=""; for d in "$CXXRTL_INC" "$D/include" "$D/include/backends/cxxrtl/runtime"; do [ -n "$d" ] && [ -d "$d" ] && INCF="$INCF -I$d"; done
H=${CXXRTL_HDR:-$(find "$CXXRTL_INC" "$D" -name cxxrtl.h 2>/dev/null | head -1)}
fixinc() { if ! grep -q '<cxxrtl/cxxrtl.h>' "$1" && [ -n "$H" ]; then sed -i "s|^#include <[^>]*cxxrtl\.h>|#include \"$H\"|" "$1"; INCF="$INCF -I$(dirname "$H") -I$(dirname "$(dirname "$H")")"; fi; }

# ---- R1 ----
stage "R1 yosys write_cxxrtl (sim_top, Phase-2 testbench)" $YOSYS -p "read_verilog -DSYNTHESIS $(cat rtl/filelist.f tb/filelist_tb.f | tr '\n' ' '); hierarchy -check -top sim_top; proc; flatten; opt -fast; write_cxxrtl build_sys/sim_top_new.cpp"
fixinc build_sys/sim_top_new.cpp
sed 's|#include "sim_top.cpp"|#include "sim_top_new.cpp"|' tb/cxxrtl_main.cpp > build_sys/sim_main_new.cpp
stage "R1 g++" g++ -O1 -std=${CXXSTD:-c++14} $INCF -Ibuild_sys build_sys/sim_main_new.cpp -o build_sys/sim_new
echo "[55] R1 running firmware regression"
./build_sys/sim_new | tee reports/55_r1_system_sim.log
grep -q "SYSTEM SIM (CXXRTL): PASSED" reports/55_r1_system_sim.log || { echo "[55] R1 FAILED"; exit 1; }

# ---- R2 ----
python3 scripts/62_mk_mbist_fw.py build_mbist/fw_mbist.hex
stage "R2 yosys write_cxxrtl (mb_top)" $YOSYS -p "read_verilog -DSYNTHESIS $(cat rtl/filelist.f | tr '\n' ' ') tb/mbist/mb_top.v; hierarchy -check -top mb_top; proc; flatten; opt -fast; write_cxxrtl build_mbist/mb_top.cpp"
fixinc build_mbist/mb_top.cpp
stage "R2 g++" g++ -O1 -std=${CXXSTD:-c++14} $INCF -Ibuild_mbist tb/mbist/mb_top_main.cpp -o build_mbist/mb_top_sim
echo "[55] R2 running"
./build_mbist/mb_top_sim | tee reports/55_r2_top_mbist.log
grep -q "TOP-LEVEL INTEGRATION: PASSED" reports/55_r2_top_mbist.log || { echo "[55] R2 FAILED"; exit 1; }
echo "=== MBIST 6B SYSTEM REGRESSION: PASSED ==="
