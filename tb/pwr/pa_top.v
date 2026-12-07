// Phase 8B: chip wrapper for the power-aware bench: exposes EVERY output of vinamcu_top (all crossing ports) and wkup_pin.  Pure wiring, no logic.
module pa_top #(parameter FW_HEX = "build_p8/fw_pwr.hex") (
  input  wire sys_clk, rtc_clk, por_n, test_mode, wkup_pin,
  input  wire tck, tms, tdi, trst_n, uart_rx, spi_miso, i2c_scl_i, i2c_sda_i,
  input  wire [15:0] gpio_in,
  output wire tdo, tdo_oe, uart_tx, spi_sclk, spi_mosi, spi_cs_n, i2c_scl_oe, i2c_sda_oe, core_pwr_en, core_iso_en, cpu_trap,
  output wire [15:0] gpio_out, gpio_oe,
  output wire [31:0] test_status
);
  vinamcu_top #(.FW_HEX(FW_HEX)) dut (
    .sys_clk(sys_clk), .rtc_clk(rtc_clk), .por_n(por_n), .test_mode(test_mode), .wkup_pin(wkup_pin),
    .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n), .tdo(tdo), .tdo_oe(tdo_oe),
    .uart_tx(uart_tx), .uart_rx(uart_rx), .gpio_out(gpio_out), .gpio_oe(gpio_oe), .gpio_in(gpio_in),
    .spi_sclk(spi_sclk), .spi_mosi(spi_mosi), .spi_cs_n(spi_cs_n), .spi_miso(spi_miso),
    .i2c_scl_oe(i2c_scl_oe), .i2c_sda_oe(i2c_sda_oe), .i2c_scl_i(i2c_scl_i), .i2c_sda_i(i2c_sda_i),
    .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en), .cpu_trap(cpu_trap), .test_status(test_status));
endmodule
