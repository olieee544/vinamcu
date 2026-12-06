# VinaMCU_DFT — Phase 5A: Stuck-at ATPG (full scan) với quaigh

Patch đặt chồng lên thư mục Phase 4 ĐÃ PASS trên máy user (không ghi đè RTL / netlist / chain).

## Chạy
    cd ~/VinaMCU_DFT && git add -A && git commit -qm "before p5a" ; cd ~
    unzip -o VinaMCU_DFT_p5a_patch.zip && cd VinaMCU_DFT
    bash scripts/run_phase5.sh 2>&1 | tee reports/run_phase5.log
    grep -E "PASSED|FAILED|DONE|coverage|Patterns:|Test time" reports/run_phase5.log

## Flow
| Bước | Script | Nội dung | PASS |
|---|---|---|---|
| P | gen_test_protocol.py | Protocol: capture = 1 xung trên cả 3 clock | file sinh ra |
| 18 | 18_atpg_model.sh → atpg_model.py | dft.v + liberty → flatten gate; test_mode=1, scan_en=0, por_n=1, trst_n=1; bỏ macro (đã X-bound); cắt FF: Q→PPI, D→PPO; 2 FF cạnh âm bị mask. Ghi atpg/vinamcu.bench + map.json | ATPG MODEL CHECK: PASSED |
| 18 (check) | atpg_model_check.py | Đánh giá JSON Yosys trực tiếp vs .bench trên 64 pattern ngẫu nhiên | 0 mismatch |
| 19 | 19_atpg.sh → quaigh atpg, atpg_patterns.py | Sinh pattern stuck-at; tính response bằng benchsim (độc lập quaigh); coverage mẫu bằng fault-sim riêng | ATPG PATTERNS: WRITTEN |
| 20 | 20_atpg_sim.sh → gen_atpg_tb.py | Áp NPAT pattern (mặc định 32) lên dft.v qua chân scan như tester (load/unload chồng, capture 1 xung) | ATPG PATTERN SIM: PASSED |
| 20b | 20b_atpg_selftest.sh | Cài stuck-at vào chân D của 1 scan cell → mô phỏng tester PHẢI fail | ATPG SELF-TEST: PASSED |

Tuỳ chọn: `QUAIGH_OPTS="-r 2000 --seed 3"`, `FSIM=3000` (số site lấy mẫu), `NPAT=64`.

## Mô hình ATPG (sandbox Copilot, dft.v bản sandbox md5 867ea218…)
33 PI (không tính clock) · 3237 scan cell (PPI/PPO, 2 mask) · 85 PO · 47 015 cổng (AND/OR/NOT).
Số trên máy user có thể khác nhẹ (dft.v user md5 6e36bdd6…).

## Trạng thái xác minh
| Hạng mục | Sandbox | Máy user |
|---|---|---|
| 18 model + self-check (+ mutant bench bắt được 13 mismatch) | PASS | chưa |
| benchsim / parser pattern (dữ liệu giả lập Atalanta) | PASS | — |
| 19 quaigh ATPG | KHÔNG chạy được (không có quaigh) | chưa |
| 20 / 20b mô phỏng tester (iverilog) | KHÔNG chạy được (không có iverilog) | chưa |

## Giới hạn (nói rõ)
- Fault universe = cổng generic sau khi làm phẳng hàm liberty (AND/OR/NOT), không phải chân cell sky130;
  coverage của quaigh và của benchsim là trên mô hình này.
- Định dạng file pattern của quaigh (kiểu Atalanta .test) được parse phòng thủ; nếu không nhận ra,
  script in 12 dòng đầu file để chỉnh parser.
- Coverage benchsim là ước lượng thống kê (lấy mẫu site, khoảng tin cậy 95 % in kèm).
- Phase 5B: OCC + transition (launch-on-capture). Phase 5C: TPI theo SCOAP, nén test (EDT).
