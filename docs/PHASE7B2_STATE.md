# PHASE 7B-2 -- checkpoint (resume point)

Project VinaMCU_DFT, Phase 7 = LBIST. 7A engine (DONE, user-verified) -> 7B-1 coverage on the real design (DONE, user-verified, 72,95 % @8192) -> **7B-2 observation points, option B, 128 points (this checkpoint, sandbox only)** -> 7B-3 integration of the engine into the chip -> 7C.

## Decisions taken by the user
Option B (128 observation points). Defaults accepted: LBIST clock = sys_clk in test mode through the OCC; MISR does not take PO / rtc / tck; user-mode LBIST only at boot / CPU idle, chip reset after a session.

## What 7B-2 delivers (sandbox: Yosys 0.71; NOT yet run on the user's machine)
* `81` selects 128 REAL nets with the exact PRPG patterns under LBIST observation, candidates restricted by a functional fan-in cone rule (no rtc/tck/async/clock source) -> `tp/ops.txt`.
* `82` inserts one dfxtp_1 per point into `scan/pre_flat.json` before scan insertion; `--verify` proves nothing else changed.
* Flow: insert -> `scan_insert.py` (8 sys + 1 rtc chains, 4554 scan flops) -> `16_xbound.sh` -> `syn/vinamcu_top.dft_tp.v` -> `18_atpg_model.sh` -> `83` end-to-end check -> `75` coverage -> `13` / `11` / `85` checks.
* Results (sandbox bench, 108 572 faults): 73,69 % -> 84,02 % at 8192 patterns on the inserted design (+10,33); seed 2: 74,88 % -> 85,26 % (+10,38); in-sample prediction 84,92 %.
* Verified: sandbox bench == user's bench (4511 outputs, 1024 patterns); insertion structural diff; chain trace 10/10; X-bound macros=5, 0 violations; gate DRC/CDC 0 violations; **CDC probe**: 128/128 flops analysed, 0 violations, 3/3 negative controls flagged; end-to-end: old outputs unchanged, 128/128 points observe the chosen net.

## Run on the user's machine
`bash scripts/run_phase7b2.sh` (stages sel ins mdl cov chk, ~25-35 min); optional `lec` (~35 min), `sim` (iverilog). Expected: coverage roughly 83-84 % at 8192 patterns (72,95 % + ~10 points), `PHASE 7B-2 (...) DONE`.

## Open
* LEC (17), STA (09b: +1 load on 128 nets, margin was +1,2 ns), iverilog shift / gate sim on dft_tp.v: user's machine.
* The chip / EDT wrapper (`vinamcu_chip_edt.v`, `vinamcu_top.dft32.v`, `syn/vinamcu_chip_edt.syn.v`) is still PRE-MBIST. 7B-3 must regenerate the 32-chain core WITH MBIST and the 128 points (scan_insert.py --sys-chains 32 --rtc-chains 2, 17 + 11 + chain trace), then wire lbist_engine (OCC capture gating, TDR/APB control, held PIs, X-freedom, golden signature).
* Options C (control points) and D (reseeding) remain available if 84 % is not enough; ceiling with sys-only observation is about 93,5 %.
