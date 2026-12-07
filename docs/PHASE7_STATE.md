# PHASE 7 (LBIST) -- final checkpoint

Project VinaMCU_DFT. Phase 7 delivered in four steps; the last two are SANDBOX-verified only (not yet run on the user's machine).

| Step | State | Verified where |
|---|---|---|
| 7A engine (PRPG + phase shifter + MISR + sequencer) | DONE | user's machine (`PHASE 7A DONE`) |
| 7B-1 coverage on the real design + SAT classification | DONE: 72,95 % @8192, ceiling 93,5 % | user's machine |
| 7B-2 128 observation points (option B) | DONE: 83,12 % @8192 (+10,17) | user's machine (`PHASE 7B-2 ... DONE`) |
| 7B-3 LBIST integrated into the chip (32-chain core, wrapper outside the core, 7 pins) | sandbox PASS | sandbox: gate-level sim 19/19, signatures = independent bench model |
| 7C flow re-run on the final design | sandbox PASS | sandbox: chains 35/35, DRC/CDC 0, wrapper LEC 3/3, coverage 83,88 % |

## Next actions for the user
1. `bash scripts/run_phase7c.sh` (c32 mdl32 cov syn sig), then `lec` in the background. Key stage: `sig` (iverilog, 4-state = the X-freedom proof).
2. Commit: git has no commits yet (set user.name / user.email first).
3. Re-run `run_phase6b.sh` after the 6C delta; re-run the tester ATPG stages (p5b-p5e) on the final design; the EDT chip wrapper is still pre-MBIST.
4. Then Phase 8: low-power DFT (always-on / switchable domains, isolation, retention, power-aware scan / ATPG / DRC), as agreed.

## Design facts to remember
* Chip wrapper `vinamcu_chip_lbist`: PLL + OCC (atspeed_en = 0) + `lbist_chip_ctrl` (152-bit config/result register + engine) + core; pins lb_cfg_en, lb_si, lb_start / lb_so, lb_busy, lb_done, lb_pass.
* Session = (npat+1) x 133 + npat + 2 test_clk cycles. Signature captured in the engine's FIN state. Reset the chip after a session.
* Golden signatures (sandbox bench, seeds DEADBEEFCAFE1234 / 123456789ABCDEF1): 16 patterns 0x777812ad / 0xe67a0081; 64 patterns 0x64132d8d / 0xc62e4bcb.
* Yosys renames parameterised modules ($paramod): the chip path uses default parameters and `flatten lbist_chip_ctrl`.
* The sandbox cannot build the whole flat chip with CXXRTL (g++ OOM); it uses Verilator with the same Verilog testbench.
