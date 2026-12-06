#!/usr/bin/env bash
# Phase 5C.1: chip-level RTL simulation (PLL + OCC + RTL core) running the firmware in mission mode.
set -eo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports
cat rtl/filelist.f rtl/filelist_chip_sim.f > reports/chip_files.f; grep -v "sim_top.v" tb/filelist_tb.f >> reports/chip_files.f
iverilog -g2012 -DSYNTHESIS -s tb_chip -o reports/chip_sim.out -c reports/chip_files.f tb/tb_chip.v
vvp reports/chip_sim.out ${1:++vcd} | tee reports/24_chip_rtl_sim.log
grep -q "CHIP SYSTEM SIM \[RTL, PLL+OCC\]: PASSED" reports/24_chip_rtl_sim.log
