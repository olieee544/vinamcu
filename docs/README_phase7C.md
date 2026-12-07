# Phase 7C -- flow re-run on the final LBIST design, comparison, closing Phase 7

Final design = MBIST (Phase 6) + 128 LBIST observation points (7B-2) + 32-chain scan core (`syn/vinamcu_top.dft32tp.v`) + LBIST chip wrapper (`rtl/chip/vinamcu_chip_lbist.v`, 7B-3).
Run on the user's machine with `bash scripts/run_phase7c.sh` (stages c32 mdl32 cov syn sig; optional lec, sum). Numbers below are SANDBOX numbers (Yosys 0.71, Verilator 5.49, Python,
functional liberty): they are not yet reproduced on your machine and are not mixed with your measured numbers (7B-1: 72,95 %, 7B-2: 83,12 %).

## 1. What was re-run on the final design, and the result (sandbox)

| Stage | Result |
|---|---|
| Re-chain `scan_tp/pre_flat.json` into 32 sys + 2 rtc + 1 tck chains | 4554 scan flops, 0 non-scan; sys chains 132-133 cells; `41_chain_json_check` PASSED |
| X-bound / X-source DRC | macros = 5 (flash, 2 SRAM, 2 spare column), 98 bounded outputs, 0 violations |
| Scan chain trace (real chain definition, liberty functions) | 35/35 chains traced, 4554 flops on chains, 0 errors |
| Gate DFT-DRC / CDC on the final core | 0 violations (DRC and CDC) |
| ATPG model (`18_atpg_model.sh`) of the final netlist | 4664 outputs x 64 patterns, 0 mismatches |
| **LBIST coverage**, exact PRPG, 32 chains, observation = sys scan cells | **83,88 % at 8192 patterns** (91 511 / 109 092); 77,11 % at 1024; 81,96 % at 4096 |
| Wrapper synthesis + LEC RTL <-> gate (lbist_chip_ctrl, vinamcu_occ, vinamcu_chip_lbist) | 3/3 PASS (1110 / 18 / 264 cells proven, 0 unproven); LEC rejects a netlist with one changed cell |
| Flop census of the wrapper | 342 flops, every one with an asynchronous reset or set |
| Full-chip gate-level simulation vs independent bench model | signatures identical (16 and 64 patterns), 19/19 checks, RTL wrapper and synthesised wrapper |

## 2. Comparison (same tool, same PRPG seed; sandbox bench unless stated)

| Design state | LBIST coverage @ 8192 |
|---|---|
| MBIST, no observation points (7B-1) | 73,69 % sandbox  /  **72,95 % your machine** |
| + 128 observation points, 8 chains (7B-2) | 84,02 % sandbox  /  **83,12 % your machine** |
| **Final: 32 chains + LBIST wrapper (7C)** | **83,88 % sandbox**  /  your machine: not yet run |
| Tester ATPG for reference (Phase 6C p5a, quaigh, raw) | 97,33 % on 137 086 faults, 8012 patterns |

The 0,14-point difference between the 8-chain and the 32-chain design is the new cell-to-PRPG-bit assignment, well inside the ~1-point seed-to-seed spread of this tool.
LBIST is a complement: it reaches about 86 % of the tester coverage (83,88 / 97,33) with 7 pins, no tester pattern memory, and a session of (8192+1) x 133 + 8192 + 2 = 1 097 863 clocks.

## 3. Cost
| | Before LBIST (6C) | After (7C) |
|---|---|---|
| Core scan flops | 4426 | 4554 (+128, +2,9 %) |
| Longest sys chain | 129 (8 chains) | 133 (32 chains) |
| Wrapper flops (outside the core) | 0 | 342 |
| Chip pins | | +7 (the EDT variant also uses 7) |

## 4. NOT done / not verified (stated, not hidden)
* iverilog + PDK models + 4-state simulation (`91_lbist_chip_sim.sh`): the proof that no X reaches the MISR. The sandbox only shows that the signature does not depend on the power-up value of the flops without reset (INIT=0 and INIT=1 identical).
* LEC pre-scan <-> final DFT netlist (`17_lec_dft.sh`, 35+ minutes): stage `lec`.
* Tester ATPG on the final design (p5b-p5e, EDT with the MBIST core): not re-run since MBIST was added; the EDT chip wrapper is still the pre-MBIST version.
* At-speed LBIST, timing of the LBIST paths, power-aware LBIST (Phase 8).
* Coverage ceiling with sys-only observation is about 93,5 %; the remaining gap needs control points, reseeding, or MISR inputs from POs / rtc / tck.

## 5. Files added in Phase 7 (all new; nothing of Phase 1-6 is modified)
rtl/lbist/*, rtl/chip/vinamcu_chip_lbist.v, rtl/filelist_chip_lbist_synth.f, tb/lbist/*, tb/tb_chip_lbist.v, scripts/70-92_*, scripts/cxxrtl_env.sh, scripts/run_phase7a.sh, run_phase7b1.sh, run_phase7b2.sh, run_phase7c.sh,
docs/README_phase7A..7C.md, docs/PHASE7_STATE.md, docs/sandbox_reference/p7*, VinaMCU_WorkInstruction_Phase7.xlsx.
