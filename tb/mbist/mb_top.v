// Phase 6B: the REAL vinamcu_top (CPU + bus + peripherals + MBIST) with the pins exposed; used by mb_top_main.cpp.
module mb_top #(parameter FW_HEX = "build_mbist/fw_mbist.hex") (
  input  wire        sys_clk, rtc_clk, por_n, test_mode,
  input  wire        tck, tms, tdi, trst_n,
  output wire        tdo,
  input  wire [15:0] gpio_in,
  output wire [31:0] test_status,
  output wire        cpu_trap, core_pwr_en, core_iso_en
);
  wire uart_tx, spi_sclk, spi_mosi, spi_cs_n, i2c_scl_oe, i2c_sda_oe, tdo_oe;
  wire [15:0] gpio_out, gpio_oe;
  vinamcu_top #(.FW_HEX(FW_HEX)) dut (
    .sys_clk(sys_clk), .rtc_clk(rtc_clk), .por_n(por_n), .test_mode(test_mode), .wkup_pin(1'b0),
    .tck(tck), .tms(tms), .tdi(tdi), .trst_n(trst_n), .tdo(tdo), .tdo_oe(tdo_oe),
    .uart_tx(uart_tx), .uart_rx(1'b1), .gpio_out(gpio_out), .gpio_oe(gpio_oe), .gpio_in(gpio_in),
    .spi_sclk(spi_sclk), .spi_mosi(spi_mosi), .spi_cs_n(spi_cs_n), .spi_miso(1'b0),
    .i2c_scl_oe(i2c_scl_oe), .i2c_sda_oe(i2c_sda_oe), .i2c_scl_i(1'b1), .i2c_sda_i(1'b1),
    .core_pwr_en(core_pwr_en), .core_iso_en(core_iso_en), .cpu_trap(cpu_trap), .test_status(test_status));
endmodule
