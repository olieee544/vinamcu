# Phase 8B -- fix the power-domain defects of Phase 6B, power-aware simulation of STANDBY / wake

8A found that the UPF did not know the MBIST blocks and that `mbist_tdr` mixed two power domains. 8B fixes both, decides what happens to JTAG and to the MBIST repair state
around STANDBY, and proves it with a **power-aware simulation of the real chip running real firmware**. Everything below was run in the AI sandbox (Yosys 0.71 CXXRTL, Python);
it is not yet run on your machine. Nothing in Phase 1-7 was changed except the files listed in section 1 (originals in `phase8/orig/`, diffs in `phase8/patches/`).

## 0. Decisions (taken as the defaults proposed after 8A; change them and say so)
| # | Decision | What it means |
|---|---|---|
| 1 | Split `mbist_tdr` by power domain | `u_mbtdr` (tck side, PD_AON) + `u_mbtdr_c` (sys side, PD_CORE); one isolated crossing between them |
| 2 | JTAG while the core is off | no forcing of the power: `MBIST_STAT` bit 70 **CORE_NA = 1** and every other field reads 0 |
| 3 | MBIST repair after STANDBY | repair registers are NOT retained; **firmware restores them from BKP0 / BKP1** after every wake (procedure below, tested on the real CPU) |
| 4 | Isolation cells | **intent + behavioural model only**: no cell is inserted (the flow excludes `lpflow` cells; no liberty list was available) |

## 1. What changed
| File | Change |
|---|---|
| `rtl/mbist/mbist_tdr_aon.v`, `mbist_tdr_core.v` | NEW: the two halves. AON half = every tck flop, `cfg_t`, start toggle, `core_na_r` (+2-FF into tck), tdo path. CORE half = `stat_r`, `cfg_s1/2`, toggle synchroniser, **new `arm` mask** |
| `rtl/mbist/mbist_tdr.v` | now a thin wrapper of the two halves (old name and ports kept, + input `core_na_d`) for benches |
| `rtl/top/vinamcu_top.v` | instantiates `u_mbtdr` (AON) and `u_mbtdr_c` (CORE); `core_na_d = ~(core_pwr_en & ~core_iso_en) \| ~rst_core_n` (always-on signals only) |
| `upf/vinamcu.upf` | `u_mbist` and `u_mbtdr_c` added to PD_CORE; notes on the MBIST / JTAG / BKP behaviour |
| `rtl/filelist*.f`, `tb/mbist/mb_sys.v`, `scripts/54, 56, 57` | new files / port; 6B bench kept running |

**New STAT field:** bit 70 = CORE_NA (PD_CORE unpowered, isolated, or in reset). While CORE_NA = 1 all other STAT bits are clamped to 0 and must be ignored. Bit 71 stays reserved. With the core up, bit 70 = 0, so the
Phase 6B layout is unchanged.

**Bug found and fixed on the way (not in the 8A list):** after a core reset the synchroniser flops start at 0 while the always-on `go_tog` may already be 1, so the edge detector would raise a **spurious start**
at wake from STANDBY (or after a WDT reset) and set `GO_REJ`. Proven: with the `arm` mask removed the power-aware test fails with `GO_REJ = 1` (mutation M4). The same defect existed since 6B.

## 2. The power-aware model (`scripts/82_pwr_model_gen.py`)
Generated from the UPF and the crossing list, not hand-written. It does what a UPF-aware simulator does at the domain boundary: PD_CORE **unpowered** (`core_pwr_en = 0`) -> every PD_CORE output that leaves the domain
is replaced by changing pseudo-random noise; **isolation enabled** (`core_iso_en = 1`) -> the signal is clamped to the UPF value (ISO_CORE 0, ISO_CORE_HI 1 for `spi_cs_n` / `uart_tx`); isolation has priority over power.
17 crossing nets are wrapped (APB bus `PADDR PENABLE PSEL PWDATA PWRITE`, `wdt_timeout`, the TDR status `mb_stat_c`, and the output pins). Limits (stated): no loss of state inside PD_CORE (wake is a reboot and the PMU holds the core
reset), no supply ramp / power-good timing, no X (noise instead), the isolation location is not modelled, no retention (none in the design).

## 3. Verification (sandbox)
| Check | Result |
|---|---|
| 8A structural check on the new design (`80_pwr_intent_check.sh`) | PASSED: no mismatching instance, no mixed-domain block, 22 PD_CORE -> PD_AON/port pairs (17 nets) all covered, clamp 1 for `cs_n` / `uart_tx`; the old `mb_tdo` crossing is gone |
| Independent extraction of the crossings: Yosys bit-level vs text analyser | equal (22 / 24 pairs). **Negative control:** the Phase 6C design is still flagged |
| **Phase-2 firmware regression on the power-aware chip** (POR boot, STANDBY / wake, WDT reset, SPI / I2C / UART / RTC, JTAG IDCODE) | log **identical** to the pre-6B baseline: the model does not disturb real behaviour |
| **Power-aware chip test** (`85_pwr_chip_test.sh`, PicoRV32 running `84_mk_pwr_fw.py`) | 18/18: first boot -> repair registers written and saved in BKP -> STANDBY; core off 400 clocks with every output at its clamp; JTAG while off: IDCODE ok, `MBIST_STAT` = CORE_NA only, a start request with the key is accepted by the TAP; wake; firmware finds the repair registers **lost (0)**, restores them from BKP, they equal the original values -> `TEST_STATUS = 0x600D`; after the wake CORE_NA = 0, BUSY = 0, **GO_REJ = 0** |
| **Mutations** (`86_pwr_mutation_check.sh`): reference passes; each deliberate error must make the chip test fail | **6/6 caught**: M1 no isolation at all (5 failing checks, `cpu_trap=1` while off); M2 wrong clamp on `spi_cs_n` / `uart_tx`; M3 PMU opens the switch before enabling isolation; M4 no `arm` mask (`GO_REJ = 1` at wake); M5 firmware without the restore (`TEST_STATUS = 0xBAD3`); M6 CORE_NA stuck at 0. M1 was first reported "not caught": that was a defect of the mutation itself (the `--no-iso` option still clamped the unpowered branch); fixed and rerun |
| 6B subsystem bench (`54` + 60 random fault sets, JTAG, APB) on the split TDR | 264 checks, 0 failures |
| DFT-DRC and CDC, old RTL vs new RTL (same reconstructed `dft_config.json`) | both 0 violations; new: +1 synchroniser (`na_s1`, CORE_NA into tck), +7 flops (`core_na_r`, `na_s1/2`, `arm` x3, bit 70 of `st_cap` no longer constant) |
| Generic synthesis of the two new modules | `check -assert` 0 problems, no latch (394 / 104 cells) |

## 4. MBIST repair across STANDBY (decision 3)
The repair registers are plain flops in PD_CORE (`mbist_subsys.rrv/rra/rcv/rci`, spare rows in `ahb_sram_mb`): they are lost at STANDBY and reset to 0 (shown by check 1 / 2 of the test). The always-on `BKP0..BKP3` (reset by POR only)
are the backup. Procedure for the real firmware (NOT compiled: the project has no RISC-V compiler; the same sequence was assembled by hand and run on the CPU in the test):
```c
/* after an MBIST + BIRA session, before requesting STANDBY */
AON_BKP(0) = MB_REP_ROW0;  AON_BKP(1) = MB_REP_COL0;     /* bank 0; use BKP2/3 for bank 1 (set CTRL.BANK, write/read the window) */
/* boot, after EVERY wake (RST_CAUSE.STBY_WAKE), before the first use of the SRAM banks */
if (AON_RST_CAUSE & CAUSE_STBY) { MB_REP_ROW0 = AON_BKP(0); MB_REP_COL0 = AON_BKP(1); }
```
Limits: REP_ROW1 has no BKP slot (2 banks x (2 rows + 1 column) = 6 words > 4 BKP registers: either pack, or keep only the repairs that matter), the window is writable only while MBIST is idle, and the firmware
must do this before the SRAM is used (a repaired cell read before the restore returns the faulty bit).

## 5. Impact on the other phases (needs 8C / a re-run)
* **Netlist changes** (+6 flops, split module): the Sky130 netlist, scan chains, ATPG, EDT and the LBIST wrapper flow must be re-run (8C).
* **`tp/ops.txt` (the 128 observation points) becomes INVALID after re-synthesis:** it names cells like `u_mbist.u_bira._7919_`, and ABC renames cells on every synthesis. Re-run the point selection (`run_phase7b2.sh sel ins ...`).
* **LBIST golden signatures change** (different netlist, different scan order): recompute them.
* STAT bit 70 and the new `u_mbtdr_c` / `u_mbtdr` names appear in the DRC/CDC reports.

## 6. Not done / not verified (stated)
* No UPF tool, no Sky130 synthesis, no isolation cells, no retention, no power-up sequencing of the supply: all of that is outside what this flow can show.
* 8C: power-aware scan / ATPG / LBIST (LBIST engine and OCC are outside the core and always powered; what the core outputs mean for LBIST while the core is off), DFT-DRC for the power states, flow re-run, work instruction.
* Firmware: the restore procedure is documented and tested by a hand-assembled program, not by a rebuilt `fw/firmware.hex` (the project's flow uses the prebuilt hex).

## 7. Run it (on your machine, inside the nix devshell + venv)
```
cd ~/VinaMCU_DFT && git add -A -- rtl scripts tb docs upf phase6 && git commit -qm "before 8B"
cd ~ && tar -xzf VinaMCU_P8B_delta.tar.gz
cd ~/VinaMCU_DFT && bash scripts/run_phase8b.sh 2>&1 | tee reports/run_phase8b.log | grep -E "^=====|PASSED|FAILED|DONE|STAGE|ERROR"
```
Expected: `PHASE 8B DONE`. Do not edit any script while it runs (bash reads scripts incrementally; an edit during a run makes it execute a half line).
Optional (about 4 minutes per mutation): `bash scripts/86_pwr_mutation_check.sh`.
