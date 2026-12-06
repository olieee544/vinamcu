# VinaMCU_DFT — Phase 5C: PLL + On-Chip Clock controller (OCC)

Patch toàn file MỚI (không sửa file nào có sẵn). Core `vinamcu_top` giữ nguyên → mọi flow Phase 3–5B
(synth, LEC, scan, DRC/CDC, ATPG) KHÔNG phải chạy lại.

## Kiến trúc
```
ref_clk 10 MHz ──► PLL x5 ──pll_clk 50 MHz──┐
                                             ├─► OCC ──clk_core──► vinamcu_top.sys_clk (core, không đổi)
test_clk (tester) ───────────────────────────┘
por_n ──► AND(pll_lock | test_mode) ──► core por_n     (mission: core chờ PLL lock)
```
| test_mode | scan_en | occ_atspeed | clk_core |
|---|---|---|---|
| 0 | x | x | pll_clk (mission) |
| 1 | 1 | x | test_clk (shift chậm) |
| 1 | 0 | 0 | test_clk (capture chậm, stuck-at) |
| 1 | 0 | 1 | đúng 2 xung pll_clk (launch + capture at-speed, LOC) |

OCC: đồng bộ scan_en (2-FF, miền pll_clk) → phát hiện cạnh xuống → thanh ghi dịch nạp 2 bit '1' → ICG
`sky130_fd_sc_hd__dlclkp_1` mở đúng 2 chu kỳ → 1 lần cho mỗi capture. Đường clock dùng cell gọi tường minh
(ICG + 2 `mux2_4`) để synthesis không tái cấu trúc. Quy ước tester: test_clk = 0 khi đổi scan_en → mọi lần
đổi select của mux đều xảy ra khi cả 2 ngõ vào mux = 0 → không glitch.
Chân mới của chip: `ref_clk`, `test_clk`, `occ_atspeed`, `pll_lock`, `scan_en` (bỏ chân `sys_clk`).
`occ_atspeed` là chân test tạm thời → Phase 7 chuyển vào thanh ghi IJTAG.

## Chạy
    cd ~/VinaMCU_DFT && git add -A && git commit -qm "Phase 5B closed" && git tag p5b-done ; cd ~
    unzip -o VinaMCU_DFT_p5c_occ_patch.zip && cd VinaMCU_DFT
    bash scripts/run_phase5c_occ.sh 2>&1 | tee reports/run_phase5c.log
    grep -E "PASSED|FAILED|DONE|PASS |FAIL |period|locked" reports/run_phase5c.log

| Bước | Script | Nội dung | PASS |
|---|---|---|---|
| 24 | 24_chip_rtl_sim.sh | Chip RTL (PLL model + OCC + core RTL) chạy firmware mission; đo chu kỳ clock core | CHIP SYSTEM SIM [RTL, PLL+OCC]: PASSED, period 20.00 ns |
| 25 | 25_occ_unit.sh | Unit test OCC: 4 chế độ, đúng 2 xung, khoảng 20 ns, one-shot, không glitch (RTL; lần 2 cả gate) | OCC UNIT TEST: PASSED |
| 25b | 25b_occ_selftest.sh | 4 mutant OCC, unit test phải bắt được | OCC SELF-TEST: PASSED (4/4) |
| 26 | 26_chip_synth.sh | Synth wrapper (core + PLL blackbox), giữ ICG/mux; LEC RTL↔gate cho vinamcu_occ, vinamcu_chip | CHIP WRAPPER SYNTH + LEC: PASSED |
| 27 sa | MODE=sa 27_chip_atpg_sim.sh | Pattern stuck-at 5A trên chip gate: shift/capture chậm qua OCC | CHIP SA PATTERN SIM (OCC): PASSED |
| 27 tdf | MODE=tdf 27_chip_atpg_sim.sh | Pattern LOC 5B: launch+capture do OCC phát từ PLL, tester không cấp clock | CHIP TDF PATTERN SIM (OCC): PASSED |
| 27b | 27b_chip_selftest.sh | Cài stuck-at vào 1 cell sys_clk → mô phỏng chip phải fail | CHIP ATPG SELF-TEST: PASSED |

Biến: `NPAT` (16), `REF_PERIOD` (ns, mặc định 500 → PLL 100 ns), `MODE`.

## Trạng thái xác minh
| Hạng mục | Sandbox Copilot | Máy user |
|---|---|---|
| OCC logic (CXXRTL, 16 check) + 4 mutant | PASS, 4/4 bắt được | chưa |
| Parse/elaborate chip RTL và chip -DDFT_CORE (Yosys) | PASS | chưa |
| gen_chip_tb.py trên netlist giả | chạy được | chưa |
| 24, 25 (iverilog), 26 (liberty thật), 27, 27b | KHÔNG (không có iverilog / liberty / core) | chưa |

## Giới hạn (nói rõ)
- PLL là mô hình hành vi (không jitter, không analog); synthesis/STA coi là blackbox.
- Mô phỏng gate dùng mô hình PDK UNIT_DELAY (#1/cell) – không phải timing thật. Mặc định REF_PERIOD=500 ns
  (PLL 10 MHz) để launch→capture đủ dài cho chuỗi cổng unit-delay; `REF_PERIOD=100` = 50 MHz thật (có thể
  fail giả nếu đường dài > 20 cell). Kiểm at-speed thật = STA chế độ capture + SDF ở Phase 9.
- OCC FF (5 FF trong wrapper) không nằm trong scan chain (chuẩn công nghiệp: OCC là non-scan / chain riêng).
- Mô phỏng mission ở mức gate cho cả chip chưa làm (core đã PASS mission gate-level ở Phase 3/4).
