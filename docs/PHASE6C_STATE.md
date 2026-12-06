# PHASE 6C -- checkpoint (resume point for a new session)

Project VinaMCU_DFT. Phase 6: 6A engine (DONE, user-verified) -> 6B integration + control + BIRA/repair (DONE, user-verified on the first
version) -> **6C sign-off flow (this checkpoint: preparation DONE and sandbox-verified, flow NOT yet run on the user's machine)**.

## Changes made in 6C on top of the user-verified 6B (user must re-run 6B once)
* `sram_col_sp` (parameterised) -> `sram_col_1024x1` (fixed): Yosys would have renamed the parameterised black box and the per-type macro handling
  (X-bound, LEC expose, ATPG model) would have missed it.
* `mbist_tdr`: STAT path = sys_clk register + tck qualified capture + bit counter; BUSY own 2-FF (CDC-checker clean, -63 flops (TDR 289 -> 226)).
* Downstream scripts taught the new macro / SRAM wrapper (list in `phase6/patches/scripts_*.patch`; originals in `phase6/orig/scripts/`).
* New scripts: 58 lint, 60 snapshot, 65 coverage compare, run_phase6c.sh (staged).

## Sandbox evidence (Yosys 0.71 / Verilator 5.48 / CXXRTL; see docs/sandbox_reference/p6c_*)
* 6B bench 264 checks / 0 failures; 6A all PASS; R1 Phase-2 firmware regression identical to baseline; R2 firmware + JTAG MBIST PASS; synth check PASS.
* RTL DFT-DRC/CDC differential old vs new top: 0 new violations, +14 2-FF synchronisers, +1 qualified capture (config reconstructed).
* Verilator lint: 0 errors, no latch/multidriver/comb-loop warning in 6B files.
* xbound_insert unit test (synthetic netlist): 65 bypass muxes, nets correct.  Coverage comparator tested (identical -> PASS, -1.4 pt -> FAIL).

## NOT verified (needs the user's machine: liberty, iverilog, OpenSTA, quaigh, pysat)
p3 (iverilog sim, sky130 synthesis, LEC, STA, gate sim, gate DRC), p4 (scan, X-bound, LEC, DRC, shift sim, GL sim), p5a-p5e, cmp.
Run: `bash scripts/run_phase6c.sh pre` then stage by stage. FF bits 2260 -> 3441 (+52 %), fault universe will grow (baseline 93 160).

## Open
Gate-level MBIST fault-injection sim; low-power isolation of the PD_CORE -> TDR status path; area trims (BIRA CAP, ff_exp/ff_act); at-speed MBIST; flash signature test.
Baseline Phase 5E numbers (from earlier reports): stuck-at FC 97.72 % / TC 100 % on 93 160 faults, EDT 32 chains 1020 patterns.
