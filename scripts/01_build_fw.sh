#!/usr/bin/env bash
set -e; cd "$(dirname "$0")/../fw"
for p in riscv64-unknown-elf- riscv32-unknown-elf- riscv64-none-elf- riscv32-none-elf-; do
  if command -v ${p}gcc >/dev/null; then make CROSS=$p; exit 0; fi
done
if command -v zig >/dev/null; then Z="zig"
elif python3 -c "import ziglang" 2>/dev/null; then Z="python3 -m ziglang"
elif [ -f firmware.hex ]; then
  echo "WARN: không có compiler RISC-V -> dùng fw/firmware.hex có sẵn (đã build sẵn)"; exit 0
else echo "ERROR: không có compiler và không có firmware.hex"; exit 1; fi
$Z cc -target riscv32-freestanding-none -mcpu=generic_rv32+m+c -Os -ffreestanding -nostdlib -Wall \
   -T link.ld start.S main.c -o firmware.elf
$Z objcopy -O binary firmware.elf firmware.bin
python3 bin2hex.py firmware.bin firmware.hex
