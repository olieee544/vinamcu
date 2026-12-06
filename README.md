# VinaMCU_DFT — Phase 4: Scan insertion + Memory X-bound + Test protocol

Gói TRỌN BỘ (Phase 1→4). Giải nén vào thư mục mới, chạy trong `nix develop`.
Liberty: `syn/liberty.txt` trỏ tới `~/.ciel/.../sky130_fd_sc_hd__tt_025C_1v80.lib` (đổi nếu máy khác:
`bash scripts/00_find_pdk.sh` hoặc `export SKY130_LIB=...`).

## Chạy
    bash scripts/run_phase3.sh   # (tùy chọn) tái tạo Phase 3: synth, LEC, STA, GL sim, gate DRC
    bash scripts/run_phase4.sh 2>&1 | tee reports/run_phase4.log
    grep -E "PASSED|FAILED|DONE" reports/run_phase4.log

## Flow Phase 4 (run_phase4.sh)
| Bước | Script | Nội dung | Tiêu chí PASS |
|---|---|---|---|
| 12 | 12_scan_insert.sh → scan_insert.py | Flatten, thay dfxtp/dfrtp/dfstp/dfrtn → sdf*, chia chain theo miền clock, SCE = scan_en & test_mode | Coverage 100 % |
| 13 | 13_scan_chain_check.sh | Trace từng chain ở scan_en=1 | Chains traced OK 10/10, Errors 0 |
| 13b | 13b_scan_chain_selftest.py | Mutant S1 bypass, S2 đảo scan_en, S3 sai clock | 3/3 caught |
| 16 | 16_xbound.sh → xbound_insert.py, xsource_check.py | 96 bit Q của 2 SRAM + flash qua mux2 (S=test_mode); bypass SRAM Q=D^A^WEN/CEN, FLASH Q=A^CEN | X-SOURCE DRC: PASSED |
| 16b | 16b_xbound_selftest.sh | Bỏ bound u_sram0.Q[5] | 1/1 caught |
| — | gen_test_protocol.py | scan/vinamcu_top.protocol (constraints, chains, load_unload, capture) | file sinh ra |
| 17 | 17_lec_dft.sh | LEC syn.v (gold) ↔ dft.v (gate), test_mode=0, scan_en=0 | LEC PRE-SCAN vs DFT: PASSED |
| 11 | NET=…dft.v 11_gl_drc.sh | DRC/CDC trên netlist DFT | Violations 0 / 0 |
| 15 | NET=…dft.v 15_scan_shift_sim.sh | Shift chuỗi giả ngẫu nhiên qua mọi chain (iverilog, model PDK) | SCAN SHIFT SIM: PASSED |
| 10 | NET=…dft.v 10_gl_sim.sh | Firmware trên netlist DFT (mission mode) | SYSTEM SIM [GATE]: PASSED |

## Số liệu
- 3237 scan FF (100 %): sdfxtp 2090, sdfrtp 994, sdfstp 151, sdfrtn 2.
- 10 chain: sys0–sys7 (380–381), rtc0 (143), tck0 (47, 2 FF cạnh âm ở đầu chain). 1 chain = 1 miền clock → không cần lockup latch.
- Cổng test mới: scan_en, scan_in_sys[7:0]/scan_out_sys[7:0], scan_in_rtc/scan_out_rtc, scan_in_tck/scan_out_tck (chân riêng).
- Shift: 381 chu kỳ/pattern.

## Trạng thái xác minh
| Hạng mục | Nơi chạy | Kết quả |
|---|---|---|
| 12, 13, 13b | sandbox Copilot (một phiên chạy song song, liberty thật) — CHƯA chạy trên máy user | PASS trong sandbox |
| 16, 16b, protocol | sandbox Copilot (liberty thật) — CHƯA chạy trên máy user | PASS trong sandbox |
| 17, 11, 15, 10 trên dft.v | CHƯA chạy ở đâu cả | — |

Kết luận: TOÀN BỘ Phase 4 chưa chạy trên máy user. Lần chạy run_phase4.sh đầu tiên trên máy user là lần xác minh chính thức.

## Giới hạn / dời sang Phase 5
- OCC (at-speed, transition LOC) và TPI dựa SCOAP: làm cùng ATPG ở Phase 5.
- STA cây reset: waiver từ Phase 3 → Phase 9 (P&R).
- Gate sim cần `tb/gl_init.v` (sinh tự động, khởi tạo FF không reset, xem P3-16).
