MEMORY {
  FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 16K
  SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 8K
}
SECTIONS {
  .text : { KEEP(*(.text.start)) *(.text*) *(.rodata*) *(.srodata*) . = ALIGN(4); } > FLASH
  _sidata = LOADADDR(.data);
  .data : { . = ALIGN(4); _sdata = .; *(.data*) *(.sdata*) . = ALIGN(4); _edata = .; } > SRAM AT > FLASH
  .bss  : { . = ALIGN(4); _sbss = .; *(.bss*) *(.sbss*) *(COMMON) . = ALIGN(4); _ebss = .; } > SRAM
  _stack_top = ORIGIN(SRAM) + LENGTH(SRAM);
}
