// VinaMCU top (Phase 2). Scope of this module = PD_AON (glue + AON instances).
// PD_CORE (switchable) = u_cpu u_bridge u_ic u_flash u_sram0 u_sram1 u_apb
//                        u_uart u_gpio u_timer u_sys u_spi u_i2c u_wdt
// PD_AON              = top glue, u_rstc u_pmu u_aon u_rtc u_tap
// Clocks: sys_clk (50 MHz), rtc_clk (32.768 kHz), tck (JTAG)
// Memory map: 0x0000_0000 FLASH 16K | 0x2000_0000 SRAM0 4K | 0x2000_1000 SRAM1 4K
// APB 0x4000_n000: 0 UART 1 GPIO 2 TIMER 3 SYSCTRL 4 SPI 5 I2C 6 WDT 7 RTC 8 AON_CTRL 9 MBIST (Phase 6B)
// Phase 6B: u_sram0/u_sram1 = ahb_sram_mb (MBIST port + spare row/col repair), u_mbist = engine+BIRA+APB (PD_CORE),
//           JTAG MBIST TDRs, TAP gets MBIST_CTL / MBIST_STAT.
// Phase 8B: the TDR is split by power domain: u_mbtdr = PD_AON half, u_mbtdr_c = PD_CORE half (see UPF).
module vinamcu_top #(parameter FW_HEX = "fw/firmware.hex") (
  input  wire        sys_clk,
  input  wire        rtc_clk,
  input  wire        por_n,
  input  wire        test_mode,
  input  wire        wkup_pin,
  // JTAG
  input  wire        tck, tms, tdi, trst_n,
  output wire        tdo, tdo_oe,
  // UART / GPIO
  output wire        uart_tx,
  input  wire        uart_rx,
  output wire [15:0] gpio_out,
  output wire [15:0] gpio_oe,
  input  wire [15:0] gpio_in,
  // SPI
  output wire        spi_sclk, spi_mosi, spi_cs_n,
  input  wire        spi_miso,
  // I2C (open drain)
  output wire        i2c_scl_oe, i2c_sda_oe,
  input  wire        i2c_scl_i, i2c_sda_i,
  // status / power control
  output wire        core_pwr_en,     // -> power switch of PD_CORE
  output wire        core_iso_en,     // -> isolation enable (UPF)
  output wire        cpu_trap,
  output wire [31:0] test_status
);
  // ---------------- reset / power ----------------
  wire rst_aon_n, rst_core_n, rtc_rst_n;
  wire wdt_timeout, wdt_evt, stby_req, stby_evt, rtc_alarm;
  wire pmu_pwr_en, pmu_iso_en, pmu_core_rst;
  wire [1:0] wake_en;

  rst_ctrl u_rstc (.sys_clk(sys_clk), .rtc_clk(rtc_clk), .por_n(por_n), .test_mode(test_mode),
    .wdt_timeout(wdt_timeout), .pmu_core_rst(pmu_core_rst),
    .rst_aon_n(rst_aon_n), .rst_core_n(rst_core_n), .rtc_rst_n(rtc_rst_n), .wdt_reset_evt(wdt_evt));

  pmu u_pmu (.clk(sys_clk), .rst_n(rst_aon_n), .stby_req(stby_req), .wake_en(wake_en),
    .rtc_alarm(rtc_alarm), .wkup_pin(wkup_pin), .core_pwr_en(pmu_pwr_en), .core_iso_en(pmu_iso_en),
    .core_rst(pmu_core_rst), .stby_wake_evt(stby_evt));

  // DFT rule: power controls static in test mode (core ON, isolation OFF)
  assign core_pwr_en = pmu_pwr_en | test_mode;
  assign core_iso_en = pmu_iso_en & ~test_mode;

  // ---------------- JTAG TAP ----------------
  wire mb_sel_ctl, mb_sel_stat, mb_cdr, mb_shdr, mb_udr, mb_tdo;
  jtag_tap u_tap (.tck(tck), .trst_n(trst_n), .tms(tms), .tdi(tdi), .tdo(tdo), .tdo_oe(tdo_oe),
    .mb_sel_ctl(mb_sel_ctl), .mb_sel_stat(mb_sel_stat), .mb_cdr(mb_cdr), .mb_shdr(mb_shdr), .mb_udr(mb_udr), .mb_tdo(mb_tdo));

  // MBIST JTAG test-data registers.  Phase 8B: split by power domain.
  //   u_mbtdr   (PD_AON)  : tck-side registers, configuration cfg_t + start toggle (survive STANDBY), CORE_NA status, tdo path
  //   u_mbtdr_c (PD_CORE) : status register, synchronisers into sys_clk; its stat_c output is the isolated CORE -> AON crossing
  // core_na_d = PD_CORE not available (unpowered / isolated / in reset), computed ONLY from always-on signals.
  wire [11:0] mb_cfg_t, mb_cfg; wire mb_go_tog, mb_go; wire [71:0] mb_stat, mb_stat_c;
  wire core_na_d = ~(core_pwr_en & ~core_iso_en) | ~rst_core_n;
  mbist_tdr_aon u_mbtdr (.tck(tck), .trst_n(trst_n), .sys_clk(sys_clk), .sys_rst_n(rst_aon_n), .core_na_d(core_na_d),
    .sel_ctl(mb_sel_ctl), .sel_stat(mb_sel_stat), .st_cdr(mb_cdr), .st_shdr(mb_shdr), .st_udr(mb_udr), .tdi(tdi),
    .tdo_mb(mb_tdo), .cfg_t_o(mb_cfg_t), .go_tog_o(mb_go_tog), .stat_c(mb_stat_c));
  mbist_tdr_core u_mbtdr_c (.sys_clk(sys_clk), .sys_rst_n(rst_core_n), .cfg_t(mb_cfg_t), .go_tog(mb_go_tog), .stat_sys(mb_stat),
    .cfg_sys(mb_cfg), .go_sys(mb_go), .stat_c(mb_stat_c));

  // ---------------- CPU ----------------
  wire        mem_valid, mem_instr, mem_ready;
  wire [31:0] mem_addr, mem_wdata, mem_rdata;
  wire [3:0]  mem_wstrb;

  picorv32 #(
    .ENABLE_COUNTERS(1), .ENABLE_REGS_DUALPORT(1), .BARREL_SHIFTER(1),
    .COMPRESSED_ISA(1), .ENABLE_MUL(1), .ENABLE_DIV(1), .ENABLE_IRQ(0),
    .PROGADDR_RESET(32'h0000_0000), .STACKADDR(32'h2000_2000)
  ) u_cpu (
    .clk(sys_clk), .resetn(rst_core_n), .trap(cpu_trap),
    .mem_valid(mem_valid), .mem_instr(mem_instr), .mem_ready(mem_ready),
    .mem_addr(mem_addr), .mem_wdata(mem_wdata), .mem_wstrb(mem_wstrb), .mem_rdata(mem_rdata),
    .mem_la_read(), .mem_la_write(), .mem_la_addr(), .mem_la_wdata(), .mem_la_wstrb(),
    .pcpi_valid(), .pcpi_insn(), .pcpi_rs1(), .pcpi_rs2(),
    .pcpi_wr(1'b0), .pcpi_rd(32'h0), .pcpi_wait(1'b0), .pcpi_ready(1'b0),
    .irq(32'h0), .eoi(), .trace_valid(), .trace_data()
  );

  // ---------------- AHB-Lite ----------------
  wire [31:0] HADDR, HWDATA, HRDATA;
  wire [1:0]  HTRANS; wire HWRITE; wire [2:0] HSIZE; wire [3:0] HPROT;
  wire        HREADY, HRESP;
  wire [3:0]  HSEL, HREADYOUT_S, HRESP_S;
  wire [31:0] HRDATA_S0, HRDATA_S1, HRDATA_S2, HRDATA_S3;

  pico2ahb u_bridge (
    .clk(sys_clk), .rst_n(rst_core_n),
    .mem_valid(mem_valid), .mem_instr(mem_instr), .mem_ready(mem_ready), .mem_addr(mem_addr),
    .mem_wdata(mem_wdata), .mem_wstrb(mem_wstrb), .mem_rdata(mem_rdata),
    .HADDR(HADDR), .HTRANS(HTRANS), .HWRITE(HWRITE), .HSIZE(HSIZE), .HPROT(HPROT),
    .HWDATA(HWDATA), .HRDATA(HRDATA), .HREADY(HREADY), .HRESP(HRESP));

  ahb_interconnect u_ic (
    .clk(sys_clk), .rst_n(rst_core_n), .HADDR(HADDR), .HTRANS(HTRANS),
    .HRDATA(HRDATA), .HREADY(HREADY), .HRESP(HRESP), .HSEL(HSEL),
    .HRDATA_S0(HRDATA_S0), .HRDATA_S1(HRDATA_S1), .HRDATA_S2(HRDATA_S2), .HRDATA_S3(HRDATA_S3),
    .HREADYOUT_S(HREADYOUT_S), .HRESP_S(HRESP_S));

  ahb_flash #(.INIT_FILE(FW_HEX)) u_flash (
    .HCLK(sys_clk), .HRESETn(rst_core_n), .HSEL(HSEL[0]), .HREADY(HREADY), .HADDR(HADDR),
    .HTRANS(HTRANS), .HWRITE(HWRITE), .HRDATA(HRDATA_S0),
    .HREADYOUT(HREADYOUT_S[0]), .HRESP(HRESP_S[0]));

  // ---- MBIST port + repair buses of the two SRAM banks ----
  wire [1:0]  mb_tst_en; wire mb_tst_cen; wire [3:0] mb_tst_wen; wire [9:0] mb_tst_a; wire [31:0] mb_tst_d;
  wire [31:0] mb_q0, mb_q1;
  wire [1:0]  r0_rv, r1_rv; wire [19:0] r0_ra, r1_ra; wire r0_cv, r1_cv; wire [4:0] r0_ci, r1_ci;

  ahb_sram_mb u_sram0 (
    .HCLK(sys_clk), .HRESETn(rst_core_n), .HSEL(HSEL[1]), .HREADY(HREADY), .HADDR(HADDR),
    .HTRANS(HTRANS), .HWRITE(HWRITE), .HSIZE(HSIZE), .HWDATA(HWDATA), .HRDATA(HRDATA_S1),
    .HREADYOUT(HREADYOUT_S[1]), .HRESP(HRESP_S[1]),
    .tst_en(mb_tst_en[0]), .tst_cen(mb_tst_cen), .tst_wen(mb_tst_wen), .tst_a(mb_tst_a), .tst_d(mb_tst_d), .tst_q(mb_q0),
    .rep_row_v(r0_rv), .rep_row_a(r0_ra), .rep_col_v(r0_cv), .rep_col_i(r0_ci), .fi_bus(192'd0));

  ahb_sram_mb u_sram1 (
    .HCLK(sys_clk), .HRESETn(rst_core_n), .HSEL(HSEL[2]), .HREADY(HREADY), .HADDR(HADDR),
    .HTRANS(HTRANS), .HWRITE(HWRITE), .HSIZE(HSIZE), .HWDATA(HWDATA), .HRDATA(HRDATA_S2),
    .HREADYOUT(HREADYOUT_S[2]), .HRESP(HRESP_S[2]),
    .tst_en(mb_tst_en[1]), .tst_cen(mb_tst_cen), .tst_wen(mb_tst_wen), .tst_a(mb_tst_a), .tst_d(mb_tst_d), .tst_q(mb_q1),
    .rep_row_v(r1_rv), .rep_row_a(r1_ra), .rep_col_v(r1_cv), .rep_col_i(r1_ci), .fi_bus(192'd0));

  // ---------------- APB ----------------
  wire [15:0]  PADDR; wire PWRITE, PENABLE; wire [31:0] PWDATA; wire [15:0] PSEL;
  wire [31:0]  PRD [0:15];
  wire [15:0]  PREADY, PSLVERR;
  wire [511:0] PRDATA_BUS;
  genvar g;
  generate for (g = 0; g < 16; g = g + 1) begin : g_prd
    assign PRDATA_BUS[g*32 +: 32] = PRD[g];
  end endgenerate
  generate for (g = 10; g < 16; g = g + 1) begin : g_unused      // unused slots -> SLVERR
    assign PRD[g] = 32'h0; assign PREADY[g] = 1'b1; assign PSLVERR[g] = 1'b1;
  end endgenerate

  ahb2apb u_apb (
    .HCLK(sys_clk), .HRESETn(rst_core_n), .HSEL(HSEL[3]), .HREADY(HREADY), .HADDR(HADDR),
    .HTRANS(HTRANS), .HWRITE(HWRITE), .HWDATA(HWDATA), .HRDATA(HRDATA_S3),
    .HREADYOUT(HREADYOUT_S[3]), .HRESP(HRESP_S[3]),
    .PADDR(PADDR), .PWRITE(PWRITE), .PWDATA(PWDATA), .PENABLE(PENABLE), .PSEL(PSEL),
    .PRDATA(PRDATA_BUS), .PREADY(PREADY), .PSLVERR(PSLVERR));

  wire timer_irq;  // routed to CPU IRQ in a later phase

  // MBIST subsystem (PD_CORE): engine + BIRA + APB slot 9; control owner = test_mode ? TAP : APB
  mbist_subsys u_mbist (.clk(sys_clk), .rst_n(rst_core_n), .test_mode(test_mode),
    .PSEL(PSEL[9]), .PENABLE(PENABLE), .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[9]),
    .PREADY(PREADY[9]), .PSLVERR(PSLVERR[9]),
    .tap_cfg(mb_cfg), .tap_go(mb_go), .stat_o(mb_stat),
    .tst_en(mb_tst_en), .tst_cen(mb_tst_cen), .tst_wen(mb_tst_wen), .tst_a(mb_tst_a), .tst_d(mb_tst_d),
    .tst_q0(mb_q0), .tst_q1(mb_q1),
    .rep0_row_v(r0_rv), .rep1_row_v(r1_rv), .rep0_row_a(r0_ra), .rep1_row_a(r1_ra),
    .rep0_col_v(r0_cv), .rep1_col_v(r1_cv), .rep0_col_i(r0_ci), .rep1_col_i(r1_ci));

  apb_uart u_uart (.PCLK(sys_clk), .PRESETn(rst_core_n), .PSEL(PSEL[0]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[0]),
    .PREADY(PREADY[0]), .PSLVERR(PSLVERR[0]), .uart_tx(uart_tx), .uart_rx(uart_rx));

  apb_gpio u_gpio (.PCLK(sys_clk), .PRESETn(rst_core_n), .PSEL(PSEL[1]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[1]),
    .PREADY(PREADY[1]), .PSLVERR(PSLVERR[1]),
    .gpio_out(gpio_out), .gpio_oe(gpio_oe), .gpio_in(gpio_in));

  apb_timer u_timer (.PCLK(sys_clk), .PRESETn(rst_core_n), .PSEL(PSEL[2]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[2]),
    .PREADY(PREADY[2]), .PSLVERR(PSLVERR[2]), .irq(timer_irq));

  apb_sysctrl u_sys (.PCLK(sys_clk), .PRESETn(rst_core_n), .PSEL(PSEL[3]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[3]),
    .PREADY(PREADY[3]), .PSLVERR(PSLVERR[3]), .test_status(test_status));

  apb_spi u_spi (.PCLK(sys_clk), .PRESETn(rst_core_n), .PSEL(PSEL[4]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[4]),
    .PREADY(PREADY[4]), .PSLVERR(PSLVERR[4]),
    .sclk(spi_sclk), .mosi(spi_mosi), .cs_n(spi_cs_n), .miso(spi_miso));

  apb_i2c u_i2c (.PCLK(sys_clk), .PRESETn(rst_core_n), .PSEL(PSEL[5]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[5]),
    .PREADY(PREADY[5]), .PSLVERR(PSLVERR[5]),
    .scl_oe(i2c_scl_oe), .sda_oe(i2c_sda_oe), .scl_i(i2c_scl_i), .sda_i(i2c_sda_i));

  apb_wdt u_wdt (.PCLK(sys_clk), .PRESETn(rst_core_n), .PSEL(PSEL[6]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[6]),
    .PREADY(PREADY[6]), .PSLVERR(PSLVERR[6]), .wdt_timeout(wdt_timeout));

  // ---- AON APB slaves (reset by POR only). PD_CORE->PD_AON inputs isolated by UPF ----
  apb_rtc u_rtc (.PCLK(sys_clk), .PRESETn(rst_aon_n), .PSEL(PSEL[7]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[7]),
    .PREADY(PREADY[7]), .PSLVERR(PSLVERR[7]),
    .rtc_clk(rtc_clk), .rtc_rst_n(rtc_rst_n), .alarm_sys(rtc_alarm));

  apb_aon_ctrl u_aon (.PCLK(sys_clk), .PRESETn(rst_aon_n), .PSEL(PSEL[8]), .PENABLE(PENABLE),
    .PWRITE(PWRITE), .PADDR(PADDR[11:0]), .PWDATA(PWDATA), .PRDATA(PRD[8]),
    .PREADY(PREADY[8]), .PSLVERR(PSLVERR[8]),
    .evt_wdt(wdt_evt), .evt_stby(stby_evt), .pwr_en_sts(core_pwr_en), .iso_en_sts(core_iso_en),
    .stby_req(stby_req), .wake_en(wake_en));
endmodule
