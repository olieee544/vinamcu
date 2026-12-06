# VinaMCU_DFT — Phase 5E: nén scan (EDT) cho miền sys_clk — GÓI ĐẦY ĐỦ

Giải nén vào thư mục MỚI, vào `nix develop`, rồi chạy MỘT lệnh:

    cd ~ && unzip VinaMCU_DFT_phase5e_full.zip && cd VinaMCU_DFT
    cat syn/liberty.txt && ls "$(cat syn/liberty.txt)"          # liberty sky130 phải tồn tại (đổi bằng: export SKY130_LIB=... ; bash scripts/00_find_pdk.sh)
    export PATH="$HOME/.venv-vinamcu/bin:$PATH"                  # python có python-sat (xem mục Sự cố)
    git init -q && git add -A && git commit -qm "Phase 5E package" && git tag p5e-pkg
    bash scripts/run_phase5e.sh 2>&1 | tee reports/run_phase5e.log
    grep -E "PASSED|FAILED|DONE|PASS|FAIL" reports/run_phase5e.log
    cat reports/phase5e_summary.rpt

`SKIP_SIM=1` bỏ 2 bước mô phỏng gate-level (44, 44b) nếu muốn chạy nhanh trước. Script dừng ở bước đầu tiên hỏng và in `FAILED at ...`.
Gói KHÔNG chứa kết quả Phase 5A/5B/5D (`atpg*/`, rất nặng); flow 5E tự dựng lại mọi thứ từ `syn/vinamcu_top.syn.v` và `scan/pre_flat.json` (Phase 3–4 của bạn).

## Thiết kế
| Khối | Nội dung |
|---|---|
| Chain | Tách lại: **32 chain sys** (7×96 + 25×95 cell = 3047), **2 chain rtc** (72 + 71), **1 chain tck** (47, 2 cell cạnh âm ở đầu). `scan_insert.py --sys-chains 32 --rtc-chains 2` (tham số mới, mặc định cũ không đổi) |
| Giải nén | LFSR 32 bit Galois, đa thức x³²+x²²+x²+x+1 (đã kiểm primitive), **2 kênh vào**, mỗi kênh bơm vào 8 stage; phase shifter: chain = XOR 3 stage; **tự xóa khi scan_en=0** (xung capture xóa LFSR) |
| Nén kết quả | **4 kênh ra**; mỗi chain nối vào đúng 2 kênh; XOR tổ hợp |
| Giao thức | T = 96 + 8 = **104 xung shift/pattern** (thay vì 381). Chain 95 cell ở chu kỳ unload thứ 96 ra giá trị biết trước (y[0] = 0) nên cả cell cuối của chain 96 vẫn quan sát được |
| Chip | `rtl/chip/vinamcu_chip_edt.v` = PLL + OCC + EDT + core 32 chain. Chân sys chỉ còn `edt_in[1:0]`, `edt_out[3:0]` (6 chân thay vì 16 với 8 chain, hay 64 với 32 chain không nén). rtc/tck: chân scan riêng, không nén |
| ATPG | `scripts/edt_atpg.py` (stuck-at). Pha 1: pattern EDT ngẫu nhiên. Pha 2: với mỗi fault còn lại — SAT sinh **cube** (tập care bit tối thiểu, lấy từ lõi UNSAT của SAT: chính xác, không bi quan kiểu X), gộp cube động dưới các bit đã cố định, kiểm tra mã hóa bằng GF(2), điền các bit tự do ngẫu nhiên (pseudo-random fill của bộ giải nén), mô phỏng lỗi và loại **mọi** fault phát hiện được kể cả do điền ngẫu nhiên. **Phát hiện = đầu ra SAU compactor khác** (aliasing được mô phỏng chính xác) |

## Flow (`run_phase5e.sh`)
| # | Bước | Nội dung | Dòng PASS |
|---|---|---|---|
| 1 | 48_edt_toy_sim.sh | Chạy THẬT testbench + wrapper RTL (PLL, OCC, EDT) + engine ATPG trên thiết kế đồ chơi (không cần netlist/PDK, ~1 phút); 3 lỗi cài vào dữ liệu phải bị bắt | EDT TOY SIM: PASSED |
| 2 | 40_rechain.sh | Tách chain 32/2/1 + X-bound macro + chain trace (Yosys, liberty thật) + X-source DRC + LEC syn.v↔dft32.v (mission mode) + DRC/CDC | RECHAIN 32/2/1: DONE |
| 3 | gen_edt_rtl.py | Sinh `rtl/edt/*.v` + `edt/edt_config.json` theo độ dài chain thật | EDT: 32 chains … |
| 4 | 32_edt_selftest.py | RTL EDT vs mô hình Python, 4 mutant RTL | EDT RTL SELF-TEST: PASSED |
| 5 | 33_edt_encodability.py | Khả năng mã hóa (208 biến/pattern) | (số liệu) |
| 6 | 18_atpg_model.sh | Mô hình ATPG full-scan từ netlist dft32 | ATPG MODEL CHECK: PASSED |
| 7 | 43_edt_chip_synth.sh | Synth wrapper (EDT + OCC) sang sky130 + LEC 5 module | EDT CHIP SYNTH + LEC: PASSED |
| 8 | 43b_edt_lec_selftest.sh | Cài lỗi vào netlist, LEC phải fail | EDT LEC SELF-TEST: PASSED (2/2) |
| 9 | edt_atpg.py (EDT) | ATPG nén, toàn universe | EDT ATPG: DONE |
| 10 | edt_atpg.py --no-edt | Cùng engine, KHÔNG nén (đối chứng công bằng) | BASELINE ATPG: DONE |
| 11 | 47_edt_summary.py | Bảng so sánh | `reports/phase5e_summary.rpt` |
| 12 | 45b / 45 | Kiểm tra giao thức theo từng nhịp xung (+5 mutant) | EDT PROTOCOL SELF-TEST / CHECK: PASSED |
| 13 | 46_edt_fsim_check.py | Mô phỏng lỗi độc lập (parser và bộ tính khác) cho mẫu fault | EDT FSIM CHECK: PASSED |
| 14 | 44_edt_sim.sh | Pattern EDT lên netlist chip gate-level qua chân chip (iverilog) | EDT PATTERN SIM (CHIP, OCC+EDT): PASSED |
| 15 | 44b_edt_selftest.sh | Cài stuck-at vào D của 1 cell, mô phỏng phải fail | EDT SELF-TEST: PASSED |

## Số liệu đo trong sandbox Copilot (netlist của bạn, md5 syn.v 186e0791…; xem `docs/sandbox_reference/`)
| | Pattern | FC | TC | Chu kỳ/pattern | Chu kỳ tester |
|---|---|---|---|---|---|
| Phase 5A (quaigh, 8 chain) | 5649 | 97.67 % | — | 382 | 2 158 299 |
| Cùng engine, KHÔNG nén | 1010 | 97.72 % | 100 % | 382 | 386 201 |
| **EDT 32 chain, 2 vào / 4 ra** | **1020** | **97.72 %** | **100 %** | **105** | **107 206** |

- Fault không test được: **2120** (≈ 2,28 %) — trùng khít với 2120 mà phân loại SAT ở Phase 5D tìm ra bằng một con đường khác. 0 fault "không mã hóa được", 0 bị bỏ, 0 bị triệt tiêu trong compactor.
- **Đọc đúng con số:** EDT chỉ làm tăng số pattern ~1 % so với cùng engine không nén (1020 vs 1010) và giảm chu kỳ shift mỗi pattern 3,6× (382→105). Phần "giảm 20× so với 5A" gồm cả việc engine này **gộp cube tốt hơn quaigh** (5649 → 1010 pattern) — đó không phải công của EDT. So sánh công bằng cho EDT là dòng 2 vs dòng 3: **giảm 3,6× thời gian test, tiết kiệm 10 chân so với 8 chain không nén và 58 chân so với 32 chain không nén, độ phủ không đổi**.
- Mã hóa: mọi cube dùng 20–170 care bit mã hóa được 100 %; pattern đầy ở ~190–199 care bit. Cube thật trung bình **26 care bit** (trung vị 14), nên giới hạn gộp là số lần thử thất bại, không phải dung lượng mã hóa.

## Đã kiểm chứng ở đâu
| Hạng mục | Sandbox Copilot | Máy bạn |
|---|---|---|
| Tách chain 32/2/1 (JSON) + kiểm tra cấu trúc, bắt lỗi cài vào | PASS | chưa |
| RTL EDT vs mô hình (CXXRTL) 635 chu kỳ + 4 mutant | PASS | chưa |
| Synth + LEC wrapper (liberty FUNCTIONAL + core giả) + LEC self-test 2/2 | PASS | chưa |
| ATPG EDT toàn universe + đối chứng không nén | PASS (số liệu trên) | chưa |
| Giao thức từng nhịp xung (3 cửa sổ pattern tất định) + 5/5 mutant | PASS | chưa |
| Mô phỏng lỗi độc lập (200 fault phát hiện + 100 không test được), bắt được nhãn sai | PASS | chưa |
| **Testbench thật + wrapper RTL thật + dữ liệu ATPG, trên core đồ chơi (Verilator)**, 91 pattern: 3 640 phép so, 0 sai lệch, mỗi capture đúng 1 xung; 6+ mutant dữ liệu + 1 mutant RTL bị bắt | PASS | chưa (bước 1 sẽ chạy bằng iverilog) |
| 40 (Yosys + liberty thật: chain trace, LEC, DRC/CDC trên dft32), 18, 43 với liberty thật | KHÔNG (không có liberty / PDK) | chưa |
| 44, 44b (gate-level iverilog, PDK model) | KHÔNG (không có iverilog + PDK) | chưa |

Điểm rủi ro cao nhất khi chạy thật: bước 2 (cả 4 kiểm tra đều dùng script cũ của Phase 4 với tham số mới), bước 7 (liberty thật), bước 14.

## Giới hạn / quyết định (nói rõ)
- Chỉ stuck-at. EDT cho transition (LOC) chưa làm (mô hình 2 khung có sẵn ở 5B; cần mở rộng cube sang 2 khung) → có thể làm là 5E-3.
- Nén chỉ cho sys_clk (3047/3237 cell = 94 %). rtc (143) và tck (47) giữ chân scan riêng.
- Không có mask X trong compactor (miền sys không còn nguồn X sau X-bound Phase 4). Nếu sau này thêm khối có X (PLL analog thật, macro không X-bound) phải thêm mask.
- LFSR/compactor không nằm trong scan chain; lỗi của chúng lộ ra qua mọi pattern fail (chưa có test riêng, bước 44 gián tiếp kiểm tra).
- Engine tự viết (Python + python-sat), không phải Tessent/Modus: không có bypass mode, chưa nén theo từng miền clock động, coverage tính trên mô hình cổng generic (AND/OR/NOT) của Phase 5A, không phải chân cell sky130.
- Mô phỏng gate-level dùng model PDK UNIT_DELAY, không phải timing thật (STA Phase 9).
- Thời gian ước tính: bước 2 ~30–40 phút (LEC), bước 9 + 10 mỗi bước ~10–15 phút (sandbox 1 CPU: 9 phút), bước 14 vài chục phút.

## Sự cố thường gặp
- `ImportError: libstdc++.so.6` khi import pysat: script tự thử `LD_LIBRARY_PATH` cho đúng 2 lệnh dùng pysat; nếu vẫn lỗi: `LIBSTD=$(ls -d /nix/store/*-gcc-*-lib/lib | tail -1)` rồi `LD_LIBRARY_PATH=$LIBSTD bash scripts/run_phase5e.sh`.
- Bước 4 báo iverilog không biên dịch được testbench: tự chuyển sang CXXRTL (cần `yosys-config` và g++; hoặc đặt `CXXRTL_INC`).
- Chạy lại một phần: mỗi script chạy độc lập được theo thứ tự trong bảng; `edt_atpg.py` có `--resume`, `--time-budget SEC`, `--sample N` (chỉ để thử).
