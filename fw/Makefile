# Default: riscv GNU toolchain from nix. Override: make CROSS=riscv32-unknown-elf-
CROSS  ?= riscv64-unknown-elf-
CC      = $(CROSS)gcc
OBJCOPY = $(CROSS)objcopy
CFLAGS  = -march=rv32imc -mabi=ilp32 -Os -ffreestanding -nostdlib -Wall
all: firmware.hex
firmware.elf: start.S main.c link.ld vinamcu.h
	$(CC) $(CFLAGS) -T link.ld start.S main.c -o $@ -lgcc
firmware.bin: firmware.elf
	$(OBJCOPY) -O binary $< $@
firmware.hex: firmware.bin
	python3 bin2hex.py $< $@
clean:
	rm -f firmware.elf firmware.bin firmware.hex
