# VinaMCU_DFT — Phase 5B: Transition-delay test (Launch-On-Capture)

Patch (6 file mới + README), giải nén chồng lên thư mục đã PASS Phase 5A. KHÔNG sửa file nào có sẵn;
dùng lại `scripts/benchsim.py` và `atpg/vinamcu.bench`, `atpg/vinamcu.map.json` của Phase 5A.

## Chạy
    cd ~/VinaMCU_DFT && git add -A && git commit -qm "Phase 5A closed" && git tag p5a-done ; cd ~
    unzip -o VinaMCU_DFT_p5b_patch.zip && cd VinaMCU_DFT
    bash scripts/run_phase5b.sh 2>&1 | tee reports/run_phase5b.log
    grep -E "PASSED|FAILED|DONE|coverage|Undetected|Test time|LOC model" reports/run_phase5b.log

## Quyết định kiến trúc: KHÔNG chèn OCC
VinaMCU không có PLL: sys_clk / rtc_clk / tck đều vào từ chân. Tester cấp trực tiếp 2 xung at-speed
(launch + capture) trên sys_clk = "external clocking". OCC chỉ cần khi clock nhanh sinh trong chip (PLL),
lúc đó tester không với tới clock nhanh. → OCC đưa vào cùng mô hình PLL (Phase 8); flow LOC ở đây
giữ nguyên, chỉ đổi nơi sinh xung.

## Flow
| Bước | Script | Nội dung | PASS |
|---|---|---|---|
| 22b | 22b_tdf_fsim_selftest.py | Mạch 3 cell: model + fault-sim so với brute-force cycle sim (mọi response, mọi transition fault, pattern phát hiện đầu tiên) | TDF FAULT-SIM SELF-TEST: PASSED |
| 22 | 22_tdf.sh → tdf_model.py, tdf_patterns.py | Mô hình 2 khung LOC từ model stuck-at; pattern giả ngẫu nhiên (seed); fault-sim transition lấy mẫu; đường cong coverage | TDF PATTERNS: WRITTEN |
| 23 | 23_tdf_sim.sh → gen_tdf_tb.py | Áp NPAT pattern LOC lên dft.v qua chân scan: shift → scan_en=0 → launch (sys_clk) → capture (sys_clk); rtc/tck không xung (hold) | TDF PATTERN SIM: PASSED |
| 23b | 23b_tdf_selftest.sh | Cài stuck-at vào D của 1 cell sys_clk → mô phỏng PHẢI fail | TDF SELF-TEST: PASSED |

Tùy chọn: `TDF_NPAT=4096`, `FSIM=3000`, `SEED=2`, `NPAT=32` (số pattern mô phỏng ở bước 23).

## Mô hình LOC
- Khung A (launch): PI + PPI (scan load) → D_A.
- Khung B (capture): cell sys_clk Q_B = D_A; cell rtc_clk / tck giữ nguyên (không có xung) và vẫn được so khi unload.
- PI giữ nguyên trong launch/capture; PO không quan sát ở tốc độ thật (chuẩn LOC).
- Fault: slow-to-rise / slow-to-fall trên mọi output cổng + mọi PPI của cell sys_clk.

## Trạng thái xác minh
| Hạng mục | Sandbox Copilot | Máy user |
|---|---|---|
| 22b self-test fault-sim (brute-force) | PASS | chưa |
| tdf_model / tdf_patterns trên mạch ngẫu nhiên cỡ thật (3270 input, 47k cổng, 2048 pattern, 2000 site) | chạy 12 s | chưa |
| 22 trên model thật | KHÔNG (sandbox bị reset, mất model) | chưa |
| 23 / 23b iverilog | KHÔNG (không có iverilog) | chưa |

## Giới hạn (nói rõ)
- quaigh không có mô hình transition fault → pattern giả ngẫu nhiên + fault grading; chưa có ATPG tất định cho
  TDF (top-up). Coverage là ước lượng lấy mẫu (khoảng tin cậy in kèm).
- Khoảng launch→capture trong mô phỏng = 400 ns (kiểm GIAO THỨC trên mô phỏng unit-delay); thời gian thật
  20 ns là việc của STA (Phase 9).
- Fault universe: cổng generic sau khi làm phẳng hàm liberty (giống Phase 5A).
