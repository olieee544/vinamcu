# Phase 6B -- MBIST integration, JTAG/APB control, BIRA and repair

Phase 6A delivered the engine. 6B puts it on the two SRAM banks, adds the two control paths and the repair machinery.
Everything below was simulated on the real RTL; nothing here was run on the user's machine yet.

## 1. What was added / changed

| File | New / patched | Role |
|---|---|---|
| `rtl/mbist/mbist_bira.v` | new | CAM fault collection + exact repair analysis (spare rows / spare columns) |
| `rtl/mbist/mbist_subsys.v` | new | ONE engine + ONE BIRA shared by both banks, APB slave (slot 9), session sequencer, repair registers, TAP/APB arbitration |
| `rtl/mbist/mbist_tdr.v` | new | JTAG test-data registers `MBIST_CTL` (IR=0010) and `MBIST_STAT` (IR=0011) + tck<->sys_clk CDC |
| `rtl/mem/ahb_sram_mb.v` | new | drop-in for `ahb_sram`: MBIST port, AHB ERROR while under test, row/column repair. Keeps macro `sram_sp_1024x32` and the instance name `u_mem` |
| `rtl/mem/macros/sram_col_1024x1.v` | new | spare-column storage macro (1024 x 1, NOT parameterised -> keeps its type name through Yosys flatten), behavioural model |
| `rtl/dft/jtag_tap.v` | patched | 5 hook outputs + `mb_tdo`; unused IR codes still behave as BYPASS |
| `rtl/top/vinamcu_top.v` | patched | uses `ahb_sram_mb`, instantiates `u_mbist`, `u_mbtdr`; APB slot 9 = MBIST |
| `rtl/mem/macros/macros_bb.v` | patched | + black box `sram_col_1024x1` |
| `rtl/filelist.f`, `rtl/filelist_synth.f` | patched | new files (originals in `phase6/orig/`, diffs in `phase6/patches/`) |
| `rtl/mbist/mbist_algo_rom.v` | replaces `.vh` | the 6A march table as a module (an `include` is not portable across the older scripts' filelists) |

`ahb_sram.v` is kept untouched (unused by the top now). Design choice that protects Phase 3-5E scripts: the main macro type
`sram_sp_1024x32` and the instance paths `u_sram0.u_mem` / `u_sram1.u_mem` are unchanged (`xbound_insert`, `18_atpg_model`,
`17_lec_dft`, the gate-level sims hard-code them).

## 2. Architecture

```
 JTAG pins -> jtag_tap -(hooks)-> mbist_tdr --cfg/go (2FF sync)--> mbist_subsys <-- APB slot 9 (0x4000_9000)
 (PD_AON, tck)                   (tck + sync)  <--status (2FF)--     | engine+BIRA+sequencer+repair regs (PD_CORE, sys_clk)
                                                                      +--tst_*--> ahb_sram_mb u_sram0 (bank 0) -> sram_sp_1024x32 u_mem
                                                                      |            + spare rows (flops) + sram_col_1024x1 u_scol
                                                                      +--tst_*--> ahb_sram_mb u_sram1 (bank 1)
```

* **Control ownership** = `test_mode`: 1 -> TAP owns the engine (APB START is rejected, `GO_REJ`), 0 -> APB owns it (TAP start ignored).
  STATUS and the repair signature are readable from both sides.
* **Destructive-test guard**: START needs `KEY=0xA5` and `BUSY=0`, else `GO_REJ=1` and nothing runs.
* **One session** (one START): latch configuration -> run -> (BIRA_EN and fails) analyse -> apply repair -> re-run; up to 4 runs.
  `PASS` means the LAST run was clean, i.e. the bank is good AFTER repair. The bank under test answers AHB with a 2-cycle ERROR for the whole session;
  the other bank keeps working (checked).

## 3. Repair

* Resources per bank: **2 spare rows** (32+1 flops each, in `ahb_sram_mb`) and **1 spare column** (`sram_col_1024x1` macro).
  Parameters `NSR`, `NSC` exist; the APB map exposes two row registers and one column register.
* Row repair: access to a repaired address bypasses the main macro. Column repair: bit `idx` of every read comes from the spare column; writes also go there.
  Highest-numbered matching spare row wins, so a new allocation overrides an older mapping of the same address (needed when a spare row is itself bad).
* BIRA: 8-entry CAM of failing rows with OR-ed failing-bit masks. No overflow -> exact search over all 2^8 row subsets, minimal (rows + columns).
  Overflow (more than 8 failing rows, e.g. a column fault) -> must-repair columns only, then re-run (the next run is no longer overflowing).
* Repair state is in plain registers (reset by `rst_core_n`, lost when PD_CORE powers down). Firmware / ATE reloads it from non-volatile storage through
  `REP_ROW0/1`, `REP_COL0` (shown to work in test T6). The JTAG STAT register returns the signature for the last session's bank.
* Fault classes covered by the repair tests: SAF, TF, column stuck-at, row stuck-at, bad spare row.

## 4. APB map (slot 9)

| Off | Name | Access | Fields |
|---|---|---|---|
| 0x00 | CTRL | RW | [0] GO(w) [3:1] ALGO [4] STOP [5] BIRA_EN [6] APAR [7] BANK [10:8] BG_SEL [11] REP_EN [12] REP_CLR [31:24] KEY(w) |
| 0x04 | STATUS | R | [0] BUSY [1] DONE [2] PASS [3] CFG_ERR [4] REPAIRED [5] UNREP [6] GO_REJ (write 1 to clear) [7] REP_ANY [11:8] ITER [12] SESS_BANK [31:16] FAIL_CNT |
| 0x08 | FF_ADDR | R | [9:0] first failing address of the last run, [12:10] march element |
| 0x0C / 0x10 | FF_EXP / FF_ACT | R | expected / actual data of that mismatch |
| 0x14 | RAW | R | [9:0] first failing address of run 1 (before repair), [31:16] its mismatch count |
| 0x18 / 0x1C | REP_ROW0/1 | RW | [9:0] address, [31] valid (window = CTRL.BANK, writable when idle) |
| 0x20 | REP_COL0 | RW | [4:0] bit, [31] valid |
| 0x24 | ID | R | 0x4D42_0002 |

`BG_SEL`: 0 = 0x00000000, 1 = 0xAAAAAAAA, 2 = 0xCCCCCCCC, 3 = 0xF0F0F0F0, 4 = 0xFF00FF00, 5 = 0xFFFF0000, 6 = 0x55555555 (Checkerboard: ALGO=4, APAR=1), 7 = 0xFFFFFFFF.

JTAG: `MBIST_CTL` (IR=0010, 32 bit, same layout as CTRL, Capture-DR reads the current configuration) and `MBIST_STAT` (IR=0011, 72 bit, captured into `st_cap` at Capture-DR and streamed LSB first by a bit counter -- 6C changed this from a shift register to a CDC-checker-clean qualified capture; BUSY has its own 2-FF synchroniser:
[31:0] = STATUS, [41:32] FF_ADDR, [52:42] row0 {valid,addr}, [63:53] row1, [69:64] column {valid,bit}). Poll `BUSY` before trusting the multi-bit fields.
The start request is raised one TCK after the configuration is latched (so the quasi-static configuration is stable before the toggle crosses into `sys_clk`).

## 5. Stack hazard (important for user mode)

March tests overwrite the whole bank. `STACKADDR = 0x2000_2000` is the top of **SRAM1**, and `.data/.bss` live in SRAM0, so a software-started MBIST
on either bank destroys live data. Safe uses: (a) at boot before `.data/.bss/stack` init, (b) from a routine that runs with no live data in that bank,
(c) in test mode (CPU idle). The firmware test in `scripts/62_mk_mbist_fw.py` uses no SRAM at all. Pair this with the KEY guard.

## 6. Verification (all in this package, all run in the sandbox with Yosys CXXRTL)

| Step | Script | What it proves |
|---|---|---|
| 54 | `54_mb_build.sh`, then `build_mbist/mb_sim [vectors]` | T1 reset/ID, T2 key guard, T3 all 5 algorithms x 2 banks fault-free (latency formula exact), T4 AHB ERROR during test + other bank untouched, T5 detection + stop-on-fail, T6 BIRA single cell + AHB read/write/byte/halfword integrity + REP_EN + software-loaded repair, T7 column / row / bad-spare-row / column+2 cells / 4 scattered (UNREP) / 2 columns (UNREP), T8 JTAG path incl. IDCODE, BYPASS, unknown IR, wrong key, STAT/CTL, T9 random fault sets vs an independent set-cover oracle (`61_mb_gen_vectors.py`) |
| 55 | `55_mb_system_regress.sh` | R1 Phase-2 firmware regression on the patched top (same pass criteria as `02b`); R2 firmware-driven MBIST through APB slot 9 on the real CPU, and JTAG-driven MBIST in test mode on the real top |
| 57 | `57_mb_mutation_check.sh` (optional, slow) | 6 deliberate RTL bugs (spare-row priority, column read index, BIRA row limit, missing APB key check, missing JTAG key check, REPAIRED never set) -- the bench must fail for each |
| 56 | `56_mb_synth_check.sh` | every new/changed block elaborates and synthesises (generic gates) with 0 `check` problems and no latch |

Bugs found by this bench while writing 6B (all fixed): (1) a session started by an APB write used the PREVIOUS CTRL value (config latched in the same cycle
it was being written), (2) the idle-time `REP_EN` was derived from the write data bus, (3) wrong bit index for `REP_CLR`, caught by a Yosys range warning.

## 7. Limits / not done (6C)

* Not run on the user's machine; no Sky130 mapping, LEC, gate-level sim, DFT-DRC/CDC, scan insertion or coverage re-baseline yet.
  Downstream scripts will see **new black boxes** (`sram_col_1024x1`) and new flops (spare rows, TDR, BIRA) -- `xbound_insert`, `18_atpg_model`, `16_xbound`, the LEC `expose` lines and the
  gate-level sim file lists must learn `sram_col_1024x1` (done in 6C). That is the first job of 6C.
* BIRA is the largest block (about 6.7k generic cells, 482 flops) because the exact subset search is combinational; `CAP` or the search can be trimmed if area matters.
* No at-speed MBIST (2 clocks per march op), no ROM/flash test, no retention/disturb tests, no spare-row/column fault model for the spare column macro (assumed good).
* The tck/sys_clk CDC is handled structurally (2FF + toggle) and simulated with tck = sys_clk/4; it is not formally CDC-checked.
