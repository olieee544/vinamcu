#!/usr/bin/env bash
# DIAGNOSTIC ONLY: pre-layout STA with the reset-synchronizer outputs excluded (reset tree is
# unbuffered before P&R). Shows the real logic critical paths. NOT a sign-off result.
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
LIB=$(cat syn/liberty.txt)
[ -f syn/vinamcu_top.sta.v ] || { echo "run 09_sta.sh first"; exit 1; }
cat > syn/sta_logic.tcl <<EOT
read_liberty $LIB
read_liberty techlib/macros_est.lib
read_verilog syn/vinamcu_top.sta.v
link_design vinamcu_top
read_sdc constraints/vinamcu.sdc
set_false_path -from [get_cells {u_rstc/u_sync_core/_3_ u_rstc/u_sync_aon/_3_ u_rstc/u_sync_rtc/_3_}]
report_checks -path_delay max -group_path_count 3 -fields {slew cap fanout} -digits 3 > reports/09b_sta_logic_setup.rpt
report_worst_slack -max -digits 3
report_tns -digits 3
report_clock_min_period
EOT
sta -no_init -exit syn/sta_logic.tcl | tee reports/09b_sta_logic.log
