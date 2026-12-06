# VinaMCU functional-mode constraints (pre-CTS, ideal clocks). Units: ns.
create_clock -name sys_clk -period 20.0      [get_ports sys_clk]
create_clock -name rtc_clk -period 30517.578 [get_ports rtc_clk]
create_clock -name tck     -period 100.0     [get_ports tck]
set_clock_groups -asynchronous -group {sys_clk} -group {rtc_clk} -group {tck}
set_clock_uncertainty 0.5 [all_clocks]
set_clock_transition  0.15 [all_clocks]

# mission mode: DFT hook tied off
set_case_analysis 0 [get_ports test_mode]

# asynchronous inputs: synchronized inside (verified by CDC-03) -> no timing relation
set_false_path -from [get_ports {por_n trst_n wkup_pin uart_rx gpio_in[*] i2c_scl_i i2c_sda_i}]

# environment
set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs]
set_load 0.02 [all_outputs]

# synchronous IO (40 % of the period outside the chip)
set_input_delay  8.0 -clock sys_clk [get_ports spi_miso]
set_output_delay 8.0 -clock sys_clk [get_ports {spi_sclk spi_mosi spi_cs_n uart_tx gpio_out[*] gpio_oe[*] i2c_scl_oe i2c_sda_oe core_pwr_en core_iso_en cpu_trap test_status[*]}]
# JTAG: TMS/TDI sampled on TCK rise, TDO launched on TCK fall
set_input_delay  20.0 -clock tck [get_ports {tms tdi}]
set_output_delay 20.0 -clock tck [get_ports {tdo tdo_oe}]
