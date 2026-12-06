# VinaMCU_DFT -- Phase 6 memory inventory (read from RTL in VinaMCU_P6_pkg, nothing run on the user's machine)

| Memory | Instance(s) | Org | Address | Macro view | MBIST? |
|---|---|---|---|---|---|
| SRAM bank 0 | `u_sram0` (ahb_sram -> sram_sp_1024x32) | 1024 x 32, byte WEN | 0x2000_0000 (4 KB) | **black-box** (macros_bb.v) | YES |
| SRAM bank 1 | `u_sram1` (same module) | 1024 x 32, byte WEN | 0x2000_1000 (4 KB) | **black-box** | YES (CPU stack top = 0x2000_2000 is here) |
| Flash/ROM | `u_flash` (ahb_flash -> flash_rom_4096x32) | 4096 x 32, read-only | 0x0000_0000 (16 KB) | **black-box** | NO march: use checksum/signature (6B/6C decision) |
| PicoRV32 regfile | `cpuregs` (inside picorv32, synthesised to flops) | 31 x 32 | - | flops | NO: covered by scan/ATPG (Phase 4-5) |

Macro port (sram_sp_1024x32): `CLK, CEN(act-low), WEN[3:0](act-low per byte), A[9:0], D[31:0], Q[31:0]`; one access per clock;
read data valid in the cycle AFTER the read is issued; `Q` only changes on a read.
Both SRAMs and the flash sit in PD_CORE (switchable). `test_mode` forces `core_pwr_en=1`, `core_iso_en=0` (vinamcu_top.v).
Consequences: (1) scan cannot see the SRAM cells -> MBIST must wrap the macro from outside (6B wrapper);
(2) one engine can serve both banks (same geometry) via a bank select, or one engine per bank -- decided in 6B.
