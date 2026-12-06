# Phase 6C -- sign-off flow on the MBIST top

6C re-runs the Phase 3 -> 5E flow on the top that now contains MBIST + BIRA + repair, and compares with the Phase 5E baseline.
**What could be done without the Sky130 liberty / quaigh / OpenSTA (not available in the AI sandbox) is done and verified; the heavy
flow is a staged script for YOUR machine.** Nothing below is claimed as passing on your machine until you have run it.

## 1. Done and verified in the sandbox (Yosys 0.71, Verilator 5.48, CXXRTL)

| Item | Result |
|---|---|
| **Spare-column macro renamed** `sram_col_sp` (parameterised) -> `sram_col_1024x1` | Parameterised black boxes get renamed `$paramod\...` by Yosys, so `xbound_insert`, LEC `expose`, ATPG model deletion would have silently missed the new macro (its Q would be an unbounded X source). 6B bench re-run after the change: 264 checks, 0 failures |
| **TDR status path made CDC-checker-clean** | The checker (`dft_rtl_check.py`) showed that a 72-bit combinational status word crossing sys_clk -> tck violates CDC-02. Now: status registered in sys_clk, captured in tck with a tck-domain enable, streamed by a bit counter; BUSY through its own 2-FF. -63 flops (TDR 289 -> 226) |
| **DFT-DRC / CDC differential, old top vs new top** (same checker, same config) | **0 new violations.** New: +14 recognised 2-FF synchronisers (`cfg_s1` x12, `tog_s1`, `busy_s1`) and one 66-bit qualified capture (`u_mbtdr.st_cap`). Caveat: `dft/dft_config.json` was not in the package, so the config was reconstructed; both tops showed the same 16 SPI-input items with it (your real config will give its own baseline -- compare, don't trust the absolute number) |
| Verilator lint of all RTL | 0 errors; no latch / multi-driver / comb-loop warnings in the 6B files |
| Downstream scripts taught the new macro and the new SRAM wrapper | `xbound_insert.py`, `xsource_check.py`, `16_xbound.sh`, `14/17_lec*.sh`, `18_atpg_model.sh`, 16 gate/RTL sim file lists, `08b_lec_selftest.sh` (the module `ahb_sram` no longer exists in the netlist; it uses `ahb_sram_mb`). `xbound_insert.py` unit-tested on a synthetic netlist: 65 bypass muxes (32 SRAM + 1 spare column + 32 flash), nets re-driven correctly |
| Re-run of all 6A + 6B checks on the changed RTL | see `docs/sandbox_reference/p6c_*` |

## 2. Cost you should know about

| | Phase 5E top | MBIST top | |
|---|---|---|---|
| FF bits total | 2260 | 3441 | **+1181 (+52 %)** |
| sys_clk | 2060 | 3119 | BIRA CAM (8 x 42), spare rows (2 banks x 2 x 33), engine (157), registers |
| tck | 59 | 181 | TDR: 32 CTL + 66 STAT + counter + config |

The fault universe (93 160 at baseline) will grow accordingly and so will ATPG time. If area matters, the cheap trims are: BIRA `CAP` 8 -> 4
(-168 flops), drop `ff_exp/ff_act` (-64), narrower STAT. Not done: it changes the verified design; your call.

## 3. Run it (on your machine, from `~/VinaMCU_DFT`)

```bash
cd ~/VinaMCU_DFT && git add -A && git commit -qm "before Phase 6C" && echo committed
cd ~ && tar -xzf VinaMCU_P6C_delta.tar.gz && rm -f VinaMCU_DFT/rtl/mem/macros/sram_col_sp.v VinaMCU_DFT/rtl/mbist/mbist_algo_rom.vh
cd ~/VinaMCU_DFT && bash scripts/run_phase6b.sh 2>&1 | tee reports/run_phase6b.log | grep -E "^=====|PASSED|FAILED|DONE|STAGE"
bash scripts/run_phase6c.sh pre 2>&1 | tail -15
```
Then one stage at a time (each stops at the first failing step; fix; re-run the same stage):
```bash
bash scripts/run_phase6c.sh p3      # sky130 synthesis, LEC, STA, gate-level sim, gate DRC     (longest: synthesis + LEC)
bash scripts/run_phase6c.sh p4      # scan insertion + X-bound + LEC + DRC + shift sim + GL sim
bash scripts/run_phase6c.sh p5a     # stuck-at ATPG
bash scripts/run_phase6c.sh p5b p5c p5d p5e
bash scripts/run_phase6c.sh cmp     # coverage vs ../VinaMCU_DFT_p5e_baseline
```
`pre` first copies the whole workspace to `~/VinaMCU_DFT_p5e_baseline` (Phase 5E results). **Do not skip it**: the flow overwrites `syn/`, `scan/`, `atpg*/`, `reports/`.

## 4. What to expect / where it is most likely to fail (predictions from the RTL structure, NOT observed)

| Stage | Expected | If it fails |
|---|---|---|
| p3 `02_sim.sh` (iverilog) | Phase-2 firmware PASS | first iverilog error lines: new constructs (`+:` part selects with variable base, functions in continuous assigns) are accepted by Yosys/Verilator but iverilog is the one I could not run |
| p3 `07` synthesis | hard macros listed: `sram_sp_1024x32` x2, `sram_col_1024x1` x2, `flash_rom_4096x32` | `reports/07_synth_summary.rpt` |
| p3 `08_lec` | hierarchical LEC per module; `ahb_sram_mb`, `mbist_subsys`, `mbist_bira`, `mbist_tdr` are new. BIRA (FSM + big combinational search) is the likeliest induction failure | `reports/lec/*.mbist_bira.log` |
| p3 `11_gl_drc` | CDC clean incl. 14 new synchronisers | any `[CDC-0x] u_mbtdr...` line |
| p4 `12_scan_insert` | `Non-scan: 0`, tck domain 1 chain, ~181 cells | `reports/12_scan_insert.rpt` |
| p4 `16_xbound` | X-source DRC `macros=5 violations=0` (2 SRAM + 2 spare column + flash), 98 bounded outputs | `reports/16_xbound.rpt` |
| p4 `17_lec_dft` | functional mode unchanged | `reports/lec/*` |
| p5* | universe > 93 160, FC close to 97.7 % | the `cmp` stage prints the deltas; a drop > 0.5 points fails it |

Send the last 15 lines of `reports/p6c_<stage>.log` of a failing stage and I will give you the local fix commands.

## 5. Still open (not in this delivery)

1. Gate-level MBIST simulation with fault injection (needs a fault-injecting macro model in the netlist flow).
2. Everything under "p3 ... p5e" above until you have run it.
3. Power intent: the status path from PD_CORE to the TDR in PD_AON crosses a power domain without isolation. Belongs to the low-power DFT phase.
4. At-speed MBIST, flash/ROM signature test.
