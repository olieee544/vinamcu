read_liberty /home/oliee/.ciel/ciel/sky130/versions/8afc8346a57fe1ab7934ba5a6056ea8b43078e71/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
read_liberty techlib/macros_est.lib
read_verilog syn/vinamcu_top.sta.v
link_design vinamcu_top
read_sdc constraints/vinamcu.sdc
check_setup -verbose
set_false_path -from [get_pins u_rstc/u_sync_core/_3_/CLK]
report_checks -path_delay max -group_path_count 3 -fields {slew cap fanout} -digits 3 > reports/09_sta_nodrst.rpt
report_worst_slack -max -digits 3
report_clock_min_period
