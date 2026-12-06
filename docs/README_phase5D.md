# VinaMCU_DFT — Phase 5D: phân loại fault chưa phát hiện, top-up ATPG, SCOAP + TPI (phân tích)

Patch toàn file MỚI, chồng lên thư mục đã PASS Phase 5A/5B/5C. **Không sửa netlist, không sửa RTL.**
Mục đích: biết 2 092 fault stuck-at (quaigh) và ~64 % fault transition chưa phát hiện thuộc loại nào, nâng coverage
transition bằng SAT-ATPG, và đo xem test point (TPI) có đáng chèn không — trước khi sửa netlist.

## Chuẩn bị (1 lần)
    cd ~/VinaMCU_DFT && git add -A && git commit -qm "Phase 5C closed" ; git tag p5c-done ; cd ~
    unzip -o VinaMCU_DFT_p5d_patch.zip && cd VinaMCU_DFT
    pip install python-sat            # trong venv đang dùng (~/.venv-vinamcu), Python thuần + wheel, không cần Nix

## Chạy
    bash scripts/run_phase5d.sh 2>&1 | tee reports/run_phase5d.log
    grep -E "PASSED|FAILED|DONE|FC =|TC =|After top-up|Random coverage|What-if|\+ [0-9]+ |baseline" reports/run_phase5d.log

| Bước | Script | Nội dung | PASS |
|---|---|---|---|
| 28b | 28b_faultlib_selftest.py | 60 mạch ngẫu nhiên: fault-sim vs SAT vs mô phỏng vét cạn (mọi fault, cả transition); chứng minh gộp fault tương đương là chính xác; SCOAP so với tính tay | FAULTLIB SELF-TEST: PASSED |
| 28c | 28c_classify_selftest.py | Mô hình scan nhỏ (stuck-at + LOC): phân loại vs vét cạn 2^10 vector, **trùng tập hợp tuyệt đối**; top-up + pattern ban đầu phủ mọi fault testable | CLASSIFY SELF-TEST: PASSED |
| 28d | 28d_tpi_selftest.py | TPI what-if == bench sửa tay (thêm output / thêm mux) từng fault; mạch có cấu trúc kháng pattern ngẫu nhiên | TPI SELF-TEST: PASSED |
| 28 | 28_classify_sa.sh | Phân loại fault stuck-at còn lại sau pattern quaigh | FAULT CLASSIFY [sa]: DONE |
| 29 | 29_tdf_classify.sh | Phân loại + top-up SAT cho transition LOC | FAULT CLASSIFY [tdf]: DONE |
| 29b | 29b_topup_sim.sh | (tùy chọn) áp pattern top-up lên dft.v qua chân scan (iverilog) | TOP-UP PATTERN SIM: PASSED |
| 30 | 30_scoap_tpi.sh | SCOAP + chọn test point + what-if coverage | TPI ANALYSIS: DONE |

## Các lớp phân loại
| Lớp | Ý nghĩa | Xử lý |
|---|---|---|
| detected | pattern có sẵn phát hiện | — |
| UNOBSERVABLE | cone của fault không tới output quan sát được (ví dụ chỉ nuôi PPO bị mask) | không test được → loại khỏi TC |
| TIED | net hằng, fault trùng giá trị hằng | không test được |
| REDUNDANT | SAT chứng minh UNSAT: không pattern nào phát hiện | không test được (logic thừa / tái hội tụ) |
| TESTABLE (top-up) | SAT / random chọn lọc tìm được pattern mới | thêm vào bộ pattern |
| ABORTED | hết ngân sách xung đột SAT | tăng CONF_BUDGET |

**FC** (fault coverage) = detected / tổng.  **TC** (test coverage) = detected / (tổng − untestable). Công nghiệp
thường báo TC; FC thấp hơn TC đúng bằng phần fault không test được.

## Tuỳ chọn
    CONF_BUDGET=50000 MAX_SAT=0 TIME_BUDGET=3600 bash scripts/28_classify_sa.sh
    TIME_BUDGET=3600 bash scripts/29_tdf_classify.sh
    NPAT=8192 OP=64 CP=32 bash scripts/30_scoap_tpi.sh
    (fault_classify.py) --extra-random 4096 : thử pattern ngẫu nhiên chọn lọc TRƯỚC khi gọi SAT (rẻ hơn nhiều)

## Hiệu năng đo trong sandbox (mạch ngẫu nhiên 50 270 nút, 3 270 input, 180 184 fault, nhiều XOR → cone rất lớn = trường hợp xấu)
- Fault-sim: 22 ms/fault (bản đầu) → 0,9 ms/fault sau khi thêm thoát-sớm + khối pattern tăng dần; toàn universe ~75 s cho 64 pattern.
- SAT: ~0,8 s/lần gọi trên cone lớn; fault dropping theo lô 16 pattern. Thiết kế thật (cone nhỏ hơn) nhiều khả năng nhanh hơn, chưa đo được.
- Nếu quá chậm: `TIME_BUDGET`, `MAX_SAT`, `--extra-random`.

## Trạng thái xác minh
| Hạng mục | Sandbox Copilot | Máy user |
|---|---|---|
| 28b faultlib self-test: 60 mạch, 14 680 fault/transition, 0 mismatch (SAT 2 446 SAT / 7 058 UNSAT) | PASS | chưa |
| 28c classify self-test: 4 mô hình, stuck-at + transition, trùng tập hợp tuyệt đối với vét cạn 2^10 | PASS | chưa |
| 28d TPI self-test: what-if == bench sửa tay, 146 fault, 0 mismatch | PASS | chưa |
| 28 → 29 → 30 chạy trọn luồng shell trên thư mục `atpg/`, `atpg_tdf/` thu nhỏ đúng định dạng 5A/5B (tên file, tham số, thư mục đầu ra, định dạng `topup/`) | PASS | chưa |
| fault_classify / tpi_select trên mạch ngẫu nhiên cỡ thật (50 270 nút, 3 270 input, 180 184 fault) | chạy được, số liệu hiệu năng bên dưới | chưa |
| 28 / 29 / 30 trên mô hình VinaMCU thật | KHÔNG (sandbox không có `atpg/`, `atpg_tdf/` thật) | chưa |
| 29b áp top-up lên dft.v (iverilog) | KHÔNG (không có iverilog / netlist) | chưa |

Phụ thuộc: `28c_classify_selftest.py` dùng `scripts/tdf_model.py` của patch Phase 5B; 29b dùng `scripts/gen_atpg_tb.py`,
`scripts/gen_tdf_tb.py` của Phase 5A/5B. Cả ba đã có sẵn trên máy bạn.

## Giới hạn (nói rõ)
- Universe fault là của công cụ này (gộp tương đương: stem + branch), không trùng tuyệt đối với quaigh → so **phần trăm và lớp**, không so số tuyệt đối.
- Phân loại REDUNDANT trong mô hình full-scan sau ràng buộc test (test_mode=1, scan_en=0, macro đã X-bound, PPO mask).
  "Không test được" ở đây ≠ "thiết kế sai": thường là logic dành cho chế độ chức năng / debug / secure.
- Control point chỉ được mô hình hoá cho stuck-at (what-if, p_enable = 1/4); transition chỉ đánh giá observation point.
- Bước này CHƯA chèn test point vào netlist: chèn cần chạy lại LEC (test_mode=0) + scan (Phase 4) → bước riêng sau khi bạn duyệt danh sách.
- Nén test (EDT) là Phase 5E.
