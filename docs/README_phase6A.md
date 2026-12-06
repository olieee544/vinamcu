# Phase 6A -- MBIST engine, march algorithms, fault model

Run (nothing else needed; Phase 1-5E files are NOT touched):
```
cd ~/VinaMCU_DFT
bash scripts/run_phase6a.sh 2>&1 | tee reports/run_phase6a.log        # ends with: ######## PHASE 6A DONE ########
```
## Files
| File | Role |
|---|---|
| `rtl/mbist/mbist_ctrl.v` | MBIST engine (param ADDR_W=10, DATA_W=32), macro-polarity memory port |
| `rtl/mbist/mbist_algo_rom.v` | march table as a module, AUTO-GENERATED from `scripts/mbist_algo.py` (6B: was a `.vh` include in 6A; delete the old `.vh`) |
| `scripts/mbist_algo.py` | single source of truth for algorithms (`--gen-rom`, `--check-rom`) |
| `scripts/50_mbist_faultmodel.py` | independent python RAM fault model + coverage matrix (+ textbook self-checks) |
| `scripts/51_gen_mbist_vectors.py` | golden vectors on the real 1024x32 geometry |
| `scripts/52_mbist_engine_sim.sh`, `tb/mbist/mbist_cxxrtl_main.cpp` | RTL (CXXRTL) vs model, 660 vectors + directed |
| `scripts/53_mbist_synth_check.sh` | Yosys elaboration/synthesis sanity (no latch, `check -assert`) |

## Engine interface (what 6B will wrap)
`start, cfg_algo[2:0], cfg_bg[31:0], cfg_apar, cfg_stop` -> `busy, done, pass, cfg_err, fail_cnt[15:0], ff_addr/ff_exp/ff_act/ff_elem`,
`fail_vld/fail_addr/fail_xor` (1-clk strobe per mismatch, input for BIRA), memory port `mem_cen, mem_wen[3:0], mem_a, mem_d, mem_q`.
Algorithms: 0 MATS+ (5N), 1 March C- (10N), 2 March A (15N), 3 March B (17N), 4 Checkerboard (4N, use cfg_bg=0x55555555 + cfg_apar=1).
Data: d0 = cfg_bg ^ (cfg_apar & addr[0] ? ~0 : 0), d1 = ~d0. Latency (fault-free, 1024 words): 2*ops*1024 + elems + 2 clk
(March C- = 20,488 clk). Each op is 2 clk (functional, not at-speed).

## Verified (see docs/sandbox_reference/p6a_*)
* Python model exhaustive on 8x8 cells: all marches 100% SAF/AF(no-access)/TF-up; March C-/A/B 100% TF-down, CFin, CFid (inter-word) and AF;
  MATS+ misses TF-down; solid background gives only 50% CFid intra-word, column-stripe backgrounds take March C- to 100% (verified for 8 bit: 0x00,0xAA,0xCC,0xF0). The same construction for 32 bit is 0x0000_0000, 0xAAAA_AAAA, 0xCCCC_CCCC, 0xF0F0_F0F0, 0xFF00_FF00, 0xFFFF_0000 (6 runs) -- extrapolated, not separately enumerated.
* RTL vs model: 660 vectors on 1024x32 (SAF/TF/CFin/CFid/AF, intra+inter word, stop/no-stop, both init values): 0 mismatches
  (detect flag, first-fail address, fail count, strobe count); latency formula exact for 60 fault-free runs; illegal algo -> cfg_err; back-to-back restart OK.
* Harness sensitivity: 3 deliberately injected RTL bugs (wrong element direction, comparator ignoring bit 31, wrong parity bit) were all caught.
* Synthesis (generic gates): 0 check problems, no latch, ~710-720 cells, 157 flops.

## Limits (not claimed)
* Coverage numbers come from a behavioural fault model, not from a layout/defect model; linked faults, NPSF, retention, read-disturb, speed faults are out of scope.
* Not run on sky130 liberty / not scan-inserted / no LEC yet (6C). No wrapper, JTAG TDR, APB or BIRA yet (6B).
* The fail log holds ff_exp/ff_act (64 flops); can be trimmed in 6C if area matters.
