#!/usr/bin/env bash
# System simulation with Icarus Verilog. "bash 02_sim.sh vcd" dumps waveform.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
cat rtl/filelist.f tb/filelist_tb.f > reports/sim_files.f
iverilog -g2012 -DSYNTHESIS -o reports/sim_mi.out -c reports/sim_files.f tb/tb_vinamcu.v tb/mulint_probe.v
vvp reports/sim_mi.out ${1:++vcd} | tee reports/02_sim_mi.log
grep -q "SYSTEM SIM \[RTL\]: PASSED" reports/02_sim_mi.log
