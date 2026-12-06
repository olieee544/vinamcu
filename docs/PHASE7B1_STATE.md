# PHASE 7B-1 -- checkpoint (resume point)

Project VinaMCU_DFT. Phase 7 = LBIST. 7A engine (DONE, user-verified: `PHASE 7A DONE`) -> **7B-1 coverage measurement on the real design (this checkpoint, sandbox only)** -> 7B-2 integration -> 7C flow re-run + work instruction.

## What 7B-1 established (sandbox, NOT yet reproduced on the user's machine)
* 8192 exact-PRPG patterns, 32 sys chains: **72,95 % raw / 75,4 % test coverage**; ceiling of any pseudo-random test with sys-only observation about **93,5 %**.
* Undetected (38 432): 12 % LBIST-unobservable, 12 % redundant, **76 % random-resistant** (sample of 600, SAT classification, 95 % intervals in README_phase7B1.md).
* MBIST made random testing 2,5 points harder; the sys-only observation costs about 3 more.
* what-if (existing tpi_select, new bench): 128 OP -> 85,5 %, 256 OP -> 87,9 %, 256 OP + 128 CP -> 89,3 % (all outputs observed; ~1 point optimistic, unexplained 1,2-point discrepancy vs this tool).
* Tool validated: engine vs bit-serial reference; chain model vs real RTL (128/129-cell chains); chain split == scan_insert --sys-chains 32 on the MBIST netlist; whole tool vs Phase 5D on the old chip (74,76 % vs 74,75 %); classifier vs exhaustive truth.

## Facts about the user's package worth remembering
* `atpg/` = MBIST model (4426 scan cells, 8+1+1 chains, 70 194 gates); `atpg32/` = PRE-MBIST 32-chain model (3237 cells).
* `syn/vinamcu_top.dft32.v`, `syn/vinamcu_chip*.syn.v`, `scan32/`, `atpg32/edt*` are PRE-MBIST (5 Dec). The chip/EDT wrapper still uses the 32-chain core WITHOUT MBIST. A 32-chain MBIST core was only generated as chain lists (scan_insert.py --sys-chains 32 --rtc-chains 2: 32 sys chains of 128/129 cells, 2 rtc 72/71, tck 174) -- no netlist, no LEC.
* The package did not contain `atpg/vinamcu.test` (excluded by the pack command).

## DECISION NEEDED from the user before 7B-2 (see README_phase7B1.md section 4)
A. LBIST as complement, no netlist change (~73 %)   B. + observation points (128 -> ~85 %, 256 -> ~88 %)   C. + control points (~89 %)   D. reseeding top-up (toward 93,5 %).
Also: LBIST clock (test_clk vs PLL), which sessions run in user mode, whether to bring PO / rtc / tck into the MISR (raises the 93,5 % ceiling).

## Plan after the decision
7B-2: integration of lbist_engine on the 32 sys chains (EDT wrapper interface, OCC capture gating, TDR/APB control, held PIs, X-freedom proof, golden signature from a simulation of the real design); test-point insertion at netlist level if B/C (LEC + scan + DRC re-run); 7C: flow re-run, coverage vs Phase 6C baseline, work instruction (single sheet).
