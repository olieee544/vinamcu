# PHASE 6B -- checkpoint (resume point for a new session)

Project VinaMCU_DFT, Phase 6 split: 6A engine (DONE, user-verified) -> **6B integration + control + BIRA/repair (this checkpoint)** -> 6C sign-off.

## Decisions taken (user-approved or defaulted)
* Control: TDR in TAP (`MBIST_CTL`=0010, `MBIST_STAT`=0011) when `test_mode=1`; APB slot 9 (0x4000_9000) when `test_mode=0`.
* ONE shared engine + BIRA for both SRAM banks; bank under test returns AHB ERROR (2-cycle) for the whole session.
* Repair: 2 spare rows (flops, in `ahb_sram_mb`) + 1 spare column (`sram_col_sp` macro) per bank; repair state in registers (reload via APB/TAP).
* Main macro `sram_sp_1024x32` and instance names `u_sram{0,1}.u_mem` unchanged (protects Phase 3-5E scripts).
* Destructive-test guard: KEY 0xA5 + not busy (+ not test_mode for APB).

## Result of the sandbox run (Yosys 0.71 CXXRTL; NOT yet run on the user's machine)
* `54_mb_build.sh` + `mb_sim`: 264 checks / 0 failures on the standard vectors (60 random fault sets vs set-cover oracle, 45 repairable / 15 not);
  a second run with 200 vectors (seed 11) 651 checks / 0 failures.
* `55_mb_system_regress.sh`: R1 Phase-2 firmware regression on the patched top = log IDENTICAL to the pre-6B baseline (47 lines, JTAG done@552);
  R2 firmware-driven MBIST on the real PicoRV32 via APB slot 9 (TEST_STATUS 0x600D, ~20.6k clocks) and JTAG-driven MBIST in test mode: PASS.
* `56_mb_synth_check.sh`: bira 6664 cells/482 flops, tdr 513/289, subsys (engine+bira+regs) 8668/758, ahb_sram_mb 767/128, tap 149/58; 0 check problems, no latch.
* `57_mb_mutation_check.sh`: see docs/sandbox_reference/p6b_mutation.log.

## Not done / next (6C)
1. Make the downstream flow know the new black box `sram_col_sp` (xbound_insert, 18_atpg_model, 16_xbound, LEC `expose`, gate-level sim file lists, STA).
2. Re-run Phase 3 flow on the new top: synthesis (Sky130), LEC RTL<->gate for the changed modules, gate-level sim, `11_gl_drc` (expect CDC findings on mbist_tdr -- review).
3. Re-run Phase 4/5 (scan insertion, chains, ATPG) and compare stuck-at coverage with the Phase 5E baseline; EDT/OCC wrappers need the new top.
4. Gate-level MBIST sim with fault injection (fault models exist only for the behavioural macro).
5. Work-instruction sheet for Phase 6 (6A+6B+6C), lessons learned, final delta package.
