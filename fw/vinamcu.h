#ifndef VINAMCU_H
#define VINAMCU_H
#include <stdint.h>
#define REG32(a) (*(volatile uint32_t *)(a))
#define APB(n, off)  REG32(0x40000000u + ((n) << 12) + (off))
/* UART */
#define UART_DATA    APB(0, 0x0)
#define UART_STATUS  APB(0, 0x4)
#define UART_BAUDDIV APB(0, 0x8)
/* GPIO */
#define GPIO_OUT     APB(1, 0x0)
#define GPIO_DIR     APB(1, 0x4)
#define GPIO_IN      APB(1, 0x8)
/* TIMER */
#define TIMER_CTRL   APB(2, 0x0)
#define TIMER_COUNT  APB(2, 0x4)
#define TIMER_CMP    APB(2, 0x8)
#define TIMER_STATUS APB(2, 0xC)
/* SYSCTRL (core) */
#define SYS_CHIPID   APB(3, 0x0)
#define SYS_SCRATCH  APB(3, 0x4)
#define SYS_TEST     APB(3, 0x8)
/* SPI */
#define SPI_CTRL     APB(4, 0x0)
#define SPI_DATA     APB(4, 0x4)
#define SPI_STATUS   APB(4, 0x8)
#define SPI_CS       APB(4, 0xC)
/* I2C */
#define I2C_DIV      APB(5, 0x0)
#define I2C_CMD      APB(5, 0x4)
#define I2C_DATA     APB(5, 0x8)
#define I2C_STATUS   APB(5, 0xC)
#define I2C_START 1u
#define I2C_STOP  2u
#define I2C_WRITE 4u
#define I2C_READ  8u
#define I2C_NACK  16u
/* WDT */
#define WDT_LOAD     APB(6, 0x0)
#define WDT_CTRL     APB(6, 0x4)
#define WDT_KICK     APB(6, 0x8)
#define WDT_COUNT    APB(6, 0xC)
#define WDT_KEY      0x5A5AA5A5u
/* RTC (AON) */
#define RTC_WDATA    APB(7, 0x00)
#define RTC_WCMD     APB(7, 0x04)
#define RTC_STATUS   APB(7, 0x08)
#define RTC_SNAP     APB(7, 0x0C)
#define RTC_CNT      APB(7, 0x10)
#define RTC_SEL_CNT   0u
#define RTC_SEL_ALARM 1u
#define RTC_SEL_CTRL  2u
/* AON control */
#define AON_RSTCAUSE APB(8, 0x00)
#define AON_PMU      APB(8, 0x04)
#define AON_WAKEEN   APB(8, 0x08)
#define AON_BKP(n)   APB(8, 0x10 + 4 * (n))
#define CAUSE_POR  1u
#define CAUSE_WDT  2u
#define CAUSE_STBY 4u
#define PMU_STANDBY_KEY 0x5AFE0001u

#define TEST_PASS    0x600Du
#define TEST_FAIL(n) (0xBAD00000u | (n))
#endif
