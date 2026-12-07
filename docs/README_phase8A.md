# Phase 8A -- power-intent inventory and structural check

> **CORRECTION (found in 8B):** the first version of `pwr_intent.py` skipped any port connected to a concatenation (`{ _1_[15:13], PSEL }`), so the nets `PSEL` and `PWDATA` (u_apb -> u_aon / u_rtc)
> were missing from the crossing list. Correct counts for the 6C design with u_mbist / u_mbtdr in PD_CORE: **17 distinct PD_CORE -> PD_AON / port nets** (not 15) and **10** PD_AON -> PD_CORE nets (not 6).
> The findings F1-F5 are unchanged (both missing nets are covered by the domain-wide ISO_CORE clamp 0). The analyser is fixed and cross-checked against an independent Yosys bit-level extraction (8B).

8A answers: **what does the chip's power intent really look like, and where does the UPF disagree with the RTL?** Nothing in RTL, netlist or UPF is changed.
All numbers below come from the sandbox (Python on the hierarchical netlist `syn/vinamcu_top.syn.v` and `upf/vinamcu.upf` of package VinaMCU_P8_pkg, MD5 15203a01...); not yet run on the user's machine.

## 1. What the existing UPF already covers (read from upf/vinamcu.upf)
Two domains (PD_AON always-on, PD_CORE switchable, both 1.8 V, no level shifters), a header power switch `SW_CORE` controlled by `core_pwr_en`, two isolation strategies
(ISO_CORE: clamp 0 on all PD_CORE outputs; ISO_CORE_HI: clamp 1 on `u_spi/cs_n` and `u_uart/uart_tx`), enable `core_iso_en`, two power states. The file says it is not consumed
by the open-source flow and its syntax has not been checked by a UPF tool: that is still true.

## 2. Tool: `scripts/pwr_intent.py` (structural, NOT a UPF simulator)
Parses the module port directions and the top-level named-port instances, assigns instances to domains from the UPF `-elements` (others = parent domain PD_AON), builds net
driver/load pairs (with `assign` aliases), and lists every PD_CORE -> PD_AON / port crossing with the UPF strategy that covers it (an explicit `-elements` entry wins over the domain-wide one, as in UPF).
It does not check supply networks, power-state tables, or isolation location semantics. Checks of the tool itself: a self-test; a mutation (removing the clamp-0 strategy turns 15 nets
into "NO ISOLATION" and the exit code to 1); a mutation removing the `-elements` entry of ISO_CORE_HI (cs_n / uart_tx fall back to clamp 0 and are flagged "clamp != idle level").
Two real tool bugs were found and fixed while building it (bus nets `PRD[n]` merged into one net and producing a false crossing; module splitting). 

## 3. Findings
| # | Finding | Evidence | Severity |
|---|---|---|---|
| F1 | `u_mbist` and `u_mbtdr` (added in Phase 6B) are **not listed in the UPF**, so every UPF tool treats them as PD_AON. Both are reset by `rst_core_n` (the PD_CORE reset), exactly like the other PD_CORE blocks; `u_aon`, `u_pmu`, `u_rtc` use `rst_aon_n` | `scripts/pwr_domain_mismatch.py` on the netlist | **High** (UPF out of date after 6B) |
| F2 | `u_mbtdr` is a **mixed-domain module**: its 226 flops are reset partly by `trst_n` (tck side, always-on TAP logic) and partly by `rst_core_n` (sys side: `stat_r`, `cfg_s1/s2`, `tog_s1..3`). A module cannot sit in two domains: in STANDBY the sys side loses power while the TAP keeps driving `tdo` through it (`mb_tdo` = `u_mbtdr.tdo_mb -> u_tap.mb_tdo`) | netlist + `rtl/mbist/mbist_tdr.v` | **High** (real design defect from 6B, not an analysis artefact) |
| F3 | The `ISO_CORE` strategy is domain-wide, so `mb_tdo` shows as "isolated" only by accident; the design never decided it | analysis | Medium |
| F4 | MBIST repair state (`rrv/rra/rcv/rci`, 758 flops in `u_mbist`; spare rows 128 flops in each `ahb_sram_mb`) is plain registers in PD_CORE and **is lost in STANDBY** (already stated in README_phase6B) | RTL + flop census | Medium (functional: must be reloaded after wake) |
| F5 | Synthesis `dont_use` contains `*lpflow*`, the Sky130 HD family that holds the low-power cells (isolation, level shifters). The open flow therefore cannot insert real isolation cells; the isolation exists only in UPF intent | `scripts/07_synth_sky130.sh` | Medium (limits 8B: isolation can be modelled, not implemented with real cells, unless the dont_use list is changed and the real liberty is checked) |
| F6 | With the two blocks placed in PD_CORE, the remaining crossings are covered: 17 PD_CORE -> PD_AON / port nets (corrected; first reported as 15) each map to a strategy; clamp 1 for `cs_n` / `uart_tx` (idle high) confirmed; PD_AON -> PD_CORE crossings (10 nets, corrected; first reported as 6) need no isolation | `reports/80_pwr_intent_corrected.rpt` | Info |
| F7 | `rst_aon_n` / `por_n` fan-out, PMU sequence (iso on -> reset on -> power off -> power on -> iso off -> reset off) and the `test_mode` override of `core_pwr_en` / `core_iso_en` are consistent with the UPF comments; not re-verified dynamically | RTL read | Info |

## 4. Result of `bash scripts/80_pwr_intent_check.sh`
`=== PWR INTENT CHECK: FAILED (mixed-domain block ...) ===` on purpose: the check finds F2 and fails until it is fixed. The crossings are all covered once u_mbist / u_mbtdr are in PD_CORE.

## 5. What 8B has to decide (not done here)
* F1: add `u_mbist` to `PD_CORE` elements in the UPF (trivial).
* F2: split `mbist_tdr` into a tck-side block (PD_AON) and a sys-side block (PD_CORE) with an isolated crossing, or move its sys-side registers to an always-on reset and clock (cost: always-on area/power). Needs a design choice: which behaviour should JTAG MBIST have when the core is off (answer BUSY / not-powered via the TDR, or force the core on).
* F4: what to do with MBIST repair after STANDBY wake: reload from the AON backup registers (`BKP0..3`, 4 x 32 bit) or accept a re-run.
* F5: real isolation cells need `lpflow` cells; decide between modelling only, or changing the flow after the real liberty is inspected.
* LBIST: the engine sits outside the core in the chip wrapper (always powered with the chip); its relationship to the core power states belongs to 8C.

## 6. Run it
```
cd ~ && tar -xzf VinaMCU_P8A_delta.tar.gz
cd ~/VinaMCU_DFT && bash scripts/80_pwr_intent_check.sh 2>&1 | tee reports/80_pwr_intent_check.log
```
Expected: self-test PASSED, `u_mbist` and `u_mbtdr` listed as mismatches, the MIXED-DOMAIN line for `u_mbtdr`, 17 covered nets (corrected), final line FAILED (mixed-domain block).
