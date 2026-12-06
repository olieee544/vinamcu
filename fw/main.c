#include "vinamcu.h"

/* ---------------- console ---------------- */
static void putc_(char c) { while (UART_STATUS & 1) { } UART_DATA = (uint8_t)c; }
static void puts_(const char *s) { while (*s) putc_(*s++); }
static void puthex(uint32_t v) {
  for (int i = 28; i >= 0; i -= 4) putc_("0123456789ABCDEF"[(v >> i) & 0xF]);
}
static void uart_flush(void) { while (UART_STATUS & 1) { } }

static uint32_t fails = 0;
static void check(int id, const char *name, uint32_t got, uint32_t exp) {
  puts_(got == exp ? "[PASS] " : "[FAIL] ");
  puts_(name); puts_(" = 0x"); puthex(got);
  if (got != exp) { puts_(" exp 0x"); puthex(exp); fails++; SYS_TEST = TEST_FAIL(id); }
  puts_("\r\n");
}

uint32_t data_init = 0xC0FFEE11;
uint32_t bss_zero;
volatile uint32_t sink;

/* ---------------- drivers ---------------- */
static uint8_t spi_xfer(uint32_t mode, uint8_t tx) {
  GPIO_OUT = (GPIO_OUT & ~0xCu) | (mode << 2);     /* mode strap for the TB slave model */
  SPI_CTRL = (2u << 8) | mode;                      /* HALFDIV=2 -> SCLK = clk/6 */
  SPI_CS = 1;
  SPI_DATA = tx;
  while (SPI_STATUS & 1) { }
  SPI_CS = 0;
  return (uint8_t)SPI_DATA;
}
static void i2c_cmd(uint32_t c) { I2C_CMD = c; while (I2C_STATUS & 1) { } }
static int  i2c_wr(uint8_t b) { I2C_DATA = b; i2c_cmd(I2C_WRITE); return (I2C_STATUS >> 1) & 1; } /* 1 = NACK */
static uint8_t i2c_rd(int nack) { i2c_cmd(I2C_READ | (nack ? I2C_NACK : 0)); return (uint8_t)I2C_DATA; }

static void rtc_write(uint32_t sel, uint32_t v) {
  while (RTC_STATUS & 1) { }
  RTC_WDATA = v; RTC_WCMD = sel;
  while (RTC_STATUS & 1) { }
}
static uint32_t rtc_read(void) {
  while (RTC_STATUS & 1) { }
  RTC_SNAP = 1;
  while (RTC_STATUS & 1) { }
  return RTC_CNT;
}

/* ---------------- stage 1: power-on tests ---------------- */
static void stage1(void) {
  puts_("== STAGE 1: POR boot, functional tests ==\r\n");
  check(1, "CHIP_ID", SYS_CHIPID, 0x564E0100);
  check(2, ".data init", data_init, 0xC0FFEE11);
  check(3, ".bss zero", bss_zero, 0);

  volatile uint32_t *s0 = (uint32_t *)0x20000100, *s1 = (uint32_t *)0x20001100;
  s0[0] = 0x12345678; s1[0] = 0xA5A5F00F;
  ((volatile uint8_t  *)s0)[1] = 0xAB;
  ((volatile uint16_t *)s1)[1] = 0xBEEF;
  check(4, "SRAM0 byte", s0[0], 0x1234AB78);
  check(5, "SRAM1 half", s1[0], 0xBEEFF00F);

  volatile int32_t a = -1234, b = 56;
  check(6, "MUL/DIV", (uint32_t)(a * b + a / b), (uint32_t)(-69104 - 22));

  GPIO_DIR = 0xFFFF; GPIO_OUT = 0x5AC3;
  sink = GPIO_IN; sink = GPIO_IN;
  check(7, "GPIO loopback", GPIO_IN, 0x5AC3);

  TIMER_COUNT = 0; TIMER_CMP = 200; TIMER_CTRL = 1;
  int guard = 0;
  while (!(TIMER_STATUS & 1) && guard < 10000) guard++;
  TIMER_CTRL = 0; TIMER_STATUS = 1;
  check(8, "TIMER match", guard < 10000, 1);

  /* SPI: 4 modes against TB slave model (response = 0x96 ^ mode) */
  for (uint32_t m = 0; m < 4; m++) {
    uint8_t r = spi_xfer(m, (uint8_t)(0x3A + m));
    check(10 + (int)m, "SPI mode rx", r, 0x96u ^ m);
  }

  /* I2C: EEPROM @0x50 write 4 bytes at 0x10, read back with repeated START */
  I2C_DIV = 8;
  static const uint8_t wd[4] = { 0xDE, 0xAD, 0x5A, 0x01 };
  i2c_cmd(I2C_START);
  uint32_t nack = i2c_wr(0xA0) | i2c_wr(0x10);
  for (int k = 0; k < 4; k++) nack |= i2c_wr(wd[k]);
  i2c_cmd(I2C_STOP);
  check(20, "I2C write ACK", nack, 0);
  i2c_cmd(I2C_START);
  nack = i2c_wr(0xA0) | i2c_wr(0x10);
  i2c_cmd(I2C_START);                                 /* repeated START */
  nack |= i2c_wr(0xA1);
  uint32_t rd = 0;
  for (int k = 0; k < 4; k++) rd = (rd << 8) | i2c_rd(k == 3);
  i2c_cmd(I2C_STOP);
  check(21, "I2C read ACK", nack, 0);
  check(22, "I2C readback", rd, 0xDEAD5A01);
  i2c_cmd(I2C_START);
  nack = i2c_wr(0xA2);                                /* no device at 0x51 */
  i2c_cmd(I2C_STOP);
  check(23, "I2C NACK @0x51", nack, 1);

  /* UART RX loopback */
  uart_flush();
  for (int i = 0; i < 400; i++) sink = i;
  sink = UART_DATA;
  UART_DATA = 0x5A;
  guard = 0;
  while (!(UART_STATUS & 2) && guard < 10000) guard++;
  check(24, "UART RX loopback", UART_DATA & 0xFF, 0x5A);

  /* RTC (CDC handshake sys_clk <-> rtc_clk) */
  rtc_write(RTC_SEL_CNT, 100);
  rtc_write(RTC_SEL_ALARM, 103);
  rtc_write(RTC_SEL_CTRL, 3);                         /* EN + clear alarm */
  uint32_t t0 = rtc_read();
  guard = 0;
  while (!(RTC_STATUS & 2) && guard < 100000) guard++;
  uint32_t t1 = rtc_read();
  check(30, "RTC counting", (t0 >= 100) && (t1 > t0), 1);
  check(31, "RTC alarm", (RTC_STATUS >> 1) & 1, 1);
  rtc_write(RTC_SEL_CTRL, 2);                         /* stop + clear alarm */
  guard = 0;
  while ((RTC_STATUS & 2) && guard < 100000) guard++;
  check(32, "RTC alarm clear", (RTC_STATUS >> 1) & 1, 0);

  /* enter STANDBY, wake by RTC alarm */
  AON_BKP(0) = fails;
  AON_BKP(1) = 1;
  puts_("-> entering STANDBY (RTC alarm wake)\r\n");
  uart_flush();
  rtc_write(RTC_SEL_CNT, 0);
  rtc_write(RTC_SEL_ALARM, 8);                        /* 8 RTC ticks after power-off sequence */
  rtc_write(RTC_SEL_CTRL, 3);
  AON_WAKEEN = 1;
  AON_PMU = PMU_STANDBY_KEY;
  while (1) { }
}

/* ---------------- stage 2: wake from standby ---------------- */
static void stage2(uint32_t cause) {
  puts_("== STAGE 2: wake from STANDBY ==\r\n");
  check(40, "RST_CAUSE stby", cause & (CAUSE_STBY | CAUSE_WDT), CAUSE_STBY);
  check(41, "BKP retained", AON_BKP(1), 1);
  rtc_write(RTC_SEL_CTRL, 2);                         /* stop RTC, clear alarm */
  AON_WAKEEN = 0;

  WDT_LOAD = 3000; WDT_CTRL = 1;               /* 3000 clk; each kick reloads */
  int ok = 1;
  for (int k = 0; k < 3; k++) {
    for (int i = 0; i < 100; i++) sink = i;
    WDT_KICK = WDT_KEY;
    if (WDT_COUNT < 2500) ok = 0;
  }
  AON_BKP(2) = fails + (ok ? 0 : 1);                 /* record before printing (WDT running) */
  AON_BKP(1) = 2;
  WDT_KICK = WDT_KEY;
  while (1) { }                                       /* stop kicking -> WDT reset */
}

/* ---------------- stage 3: after watchdog reset ---------------- */
static void stage3(uint32_t cause) {
  puts_("== STAGE 3: after WDT reset ==\r\n");
  check(49, "WDT kick (stage 2)", AON_BKP(2), 0);
  check(50, "RST_CAUSE wdt", cause & (CAUSE_STBY | CAUSE_WDT), CAUSE_WDT);
  check(51, "BKP stage", AON_BKP(1), 2);
  check(52, "WDT stopped by reset", WDT_CTRL & 1, 0);
  uint32_t total = fails + AON_BKP(0) + AON_BKP(2);
  puts_("total failures = 0x"); puthex(total); puts_("\r\n");
  if (total == 0) { puts_("ALL FIRMWARE TESTS PASSED\r\n"); SYS_TEST = TEST_PASS; }
  else            { puts_("FIRMWARE TESTS FAILED\r\n"); if (SYS_TEST == 0) SYS_TEST = TEST_FAIL(99); }
  uart_flush();
}

int main(void) {
  UART_BAUDDIV = 16;
  uint32_t cause = AON_RSTCAUSE;
  AON_RSTCAUSE = cause;                               /* W1C */
  puts_("\r\nVinaMCU boot, RST_CAUSE=0x"); puthex(cause); puts_("\r\n");
  if (cause & CAUSE_WDT)       stage3(cause);
  else if (cause & CAUSE_STBY) stage2(cause);
  else                         stage1();
  return 0;
}
