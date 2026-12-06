# Phase 7B-2 -- LBIST observation points (option B: 128 points)

7B-1 showed that pseudo-random testing alone reaches about 73 % on VinaMCU. You chose **option B: add 128 observation points**.
7B-2 selects them under the real LBIST conditions, inserts them into the netlist, and proves that the insertion does what the selection assumed.
Everything was run in the AI sandbox (Yosys 0.71, Python); it is NOT yet reproduced on your machine. Nothing of Phase 1-7B-1 is modified:
the flow writes only `tp/`, `scan_tp/`, `atpg_tp/` and `syn/vinamcu_top.dft_tp.v`.

## 1. What an observation point is here
One flip-flop `sky130_fd_sc_hd__dfxtp_1` per point (`u_lbist_op_<k>`): D = the observed net, CLK = sys_clk, Q has no load in mission mode.
It is inserted into `scan/pre_flat.json` BEFORE scan insertion, so `scan_insert.py` puts it on a sys_clk scan chain like any other flop:
during LBIST the value that net had at the capture edge is shifted into the MISR. Mission behaviour is unchanged (one extra D-pin load per observed net).
Cost: +128 scan flops on 4426 (+2,9 %); the sys scan chains grow from 4109 to 4237 cells.

## 2. How the points are chosen (`scripts/81_lbist_tp_select.py`)
* Patterns: the exact PRPG sequence of `rtl/lbist` (8192 patterns, 32 sys chains). Observation: only the sys scan cells, as the MISR sees. A point adds one more observed net.
* Candidates: only REAL nets of the pre-scan netlist that can be tapped without a CDC / DFT-DRC violation: the net's functional fan-in cone may contain only sys_clk flops,
  macro outputs, static/reset inputs and constants (no rtc_clk / tck flop, no async or tck-domain input, no clock); nets that drive clock / async-reset pins are excluded.
  A bench node is a real net only if `atpg/18_model.json` kept the name of an input pin of a load cell (`dut.<inst>.<PIN>`; output-pin names are purged by `opt_clean`) -> the net is
  `cell[inst].connections[PIN]` in `pre_flat.json`. On the sandbox bench: 19 955 candidates of 56 665 gate nodes (35 951 have no real net name, 757 excluded by the cone rule).
* Selection: greedy set cover over the faults the patterns miss (15 000-fault sample, lazy heap, same method as Phase 5D `tpi_select.py`).
* Evaluation: EXACT coverage of the whole fault universe with the points added (not a sample).
The first point alone (a net inside `u_mbist.u_bira`) covers 987 of the 15 000 sampled undetected faults: the BIRA search logic is the biggest source of random-pattern resistance.

## 3. Result (sandbox bench, 108 572 faults; 8192 patterns)

| | 1 024 patterns | 4 096 | **8 192** |
|---|---|---|---|
| no points | 63,53 % | 70,12 % | 73,69 % |
| 128 points, prediction at selection time (in-sample: chosen on these very patterns) | 77,09 % | 82,62 % | 84,92 % (+11,24) |
| **128 points, re-measured on the bench rebuilt from the INSERTED netlist** (same seed) | 76,80 % | 81,86 % | **84,02 %** (+10,33) |
| same, PRPG seed 2 (patterns the selection never saw): no points -> with 128 points | | | 74,88 % -> **85,26 %** (+10,38) |

**Realised gain: about +10,3 points at 8192 patterns** (two seeds, both on the inserted design). The +11,24 predicted at selection time is optimistic because the points were chosen
to catch exactly the faults those patterns missed. Seed-to-seed spread of the absolute coverage is about 1 point (73,69 vs 74,88 without points; 84,02 vs 85,26 with).
Coverage vs number of points at 8192 patterns (prediction): 1: 75,4 / 4: 76,6 / 16: 78,3 / 32: 80,2 / 64: 82,4 / 96: 83,9 / 128: 84,9 %.

**What to expect on your machine:** your bench has a different gate decomposition (142 056 faults, baseline 72,95 %), so expect roughly **83-84 %** at 8192 patterns (72,95 % + about 10 points).
This is raw coverage with sys-only observation: the structural ceiling of 93,5 % (7B-1) still applies, class A (about 3 points) stays invisible to LBIST.

## 4. What was verified, and how (sandbox)

| Check | Result |
|---|---|
| Sandbox ATPG bench = your bench, functionally | The sandbox rebuilt `atpg/` with your own `18_atpg_model.sh` (needs a liberty: the project's functional liberty + the 36 cell types it lacked, written from the sky130 definitions). All **4511 outputs equal your bench's on 1024 random patterns** (`80_bench_equiv.py`). Gate decomposition differs (Yosys 0.71 vs your 0.62), so counts differ, functions do not |
| Insertion changes nothing else | `82 --verify`: only the 128 flops and their Q nets were added; every existing cell, port and net untouched (and the check catches a deliberately changed cell) |
| Scan insertion / chain checks on the new netlist | 4554 scan flops, 10 chains, `41_chain_json_check` PASSED, `13_scan_chain_check` (real liberty functions): 10/10 chains traced, 0 errors; `16_xbound`: macros=5, 98 outputs, X-source DRC 0 violations |
| **End-to-end** (`83_lbist_tp_check.py`): rebuild the ATPG model from the inserted netlist | **old outputs: 0 functional differences** on 4511 outputs; the 7 changed `scan_out_*` pins are exactly the new last cells of their chains (10/10 checked); **128/128 points observe exactly the net the selection chose** (node -> (inst,pin) -> bit -> flop -> PPO). Mutation: swapping two points' targets is caught |
| Gate DFT-DRC / CDC (`11_gl_drc.sh`) on the scan netlist | 0 violations. **This alone proves nothing about the new flops**: with scan_en tied 0 their Q has no load and `opt_clean` removes them before the checker runs |
| **CDC probe** (`85_lbist_tp_cdc_probe.sh`): flops kept alive through dummy output ports | checker analysed **4162 + 128 = 4290** sys_clk flops (all 128), **0 violations**; 3 negative controls (flops observing a tck-domain and an rtc_clk-domain net) are flagged **3/3** (`[CDC-02] ... tck -> sys_clk through combinational logic`) |

## 5. Limits (stated, not hidden)
* Not reproduced on your machine; the real liberty was not available. Your `17_lec_dft.sh` (about 35 min) and `09b_sta_logic.sh` (timing with one more load on 128 nets; the data-path margin was only +1,2 ns) are not run in the sandbox. `15_scan_shift_sim` / `10_gl_sim` need iverilog: stage `sim`.
* The prediction is in-sample (see section 3); quote the re-measured +10,3 points, and the absolute value as "about 84-85 %" in the sandbox model.
* Raw coverage 84 % is not a test-coverage claim: redundant faults (about 3 points) are still in the denominator, and class A stays invisible. Reaching 90 %+ needs control points or reseeding (options C / D), or MISR inputs from POs / rtc / tck.
* Cost of the points: +128 scan flops, one more D load on each observed net, and longer chains: with 32 LBIST chains the longest chain grows from 129 to 133 cells (4237 / 32), so one 8192-pattern session grows from 1 065 091 to (8193 x 133 + 8192 + 2) = 1 097 863 clocks (+3 %).
* Candidate nets are limited to those the model JSON names (about 37 % of gate nodes): points that would be even better but have no name are not considered.

## 6. Run it (your machine, inside the nix devshell + venv)
```
cd ~/VinaMCU_DFT && git add -A -- rtl scripts tb docs phase6 && git commit -qm "before 7B-2"
cd ~ && tar -xzf VinaMCU_P7B2_delta.tar.gz
cd ~/VinaMCU_DFT && bash scripts/run_phase7b2.sh 2>&1 | grep -E "^######|\[7B-2\]|PASSED|FAILED|DONE|STAGE|ERROR|selected|candidate|patterns :|with|without"
```
Default stages `sel ins mdl cov chk`, about 25-35 minutes; every stage logs to `reports/p7b2_<stage>.log`. Long optional stages: `lec` (about 35 min), `sim` (iverilog).
If the CDC probe or the DRC flags an observation flop: `python3 scripts/84_lbist_tp_ban.py --ops tp/ops.txt --reports scan_tp/probe/r1/11_gl_dft_drc.rpt scan_tp/probe/r1/11_gl_cdc.rpt --ban tp/ban.txt`,
then `BAN=tp/ban.txt bash scripts/run_phase7b2.sh sel ins mdl cov chk` (the flagged nets are excluded and others chosen).
If `sel` stops with "only N candidate nets": the net names in your `atpg/18_model.json` are formatted differently; send the line it prints.

| File | Role |
|---|---|
| `scripts/81_lbist_tp_select.py` | exact-PRPG selection, candidate filter, exact evaluation |
| `scripts/82_lbist_tp_insert.py` | insertion into `pre_flat.json` + `--verify` structural proof |
| `scripts/83_lbist_tp_check.py` | end-to-end check old bench vs bench of the inserted netlist |
| `scripts/84_lbist_tp_ban.py` | turn DRC/CDC findings into a ban list |
| `scripts/85_lbist_tp_cdc_probe.{py,sh}` | CDC / DFT-DRC on the observation flops with negative controls |
| `scripts/86_tp_shift_sim.sh` | iverilog shift simulation of the new netlist (does not touch `tb/tb_scan_shift.v`) |
| `scripts/80_bench_equiv.py` | functional equivalence of two ATPG benches (used to validate the sandbox flow) |
| `scripts/run_phase7b2.sh` | the staged runner |
| `docs/sandbox_reference/p7b2_*` | sandbox logs, the selected points, and `sandbox_extend_func_lib.py` (how the sandbox liberty was completed) |

## 7. Next: 7B-3 (integration of the engine into the chip)
The engine (7A) still has to be wired to the 32 sys chains of the EDT chip, with OCC capture gating, TDR/APB control, held PIs and an X-freedom proof. The chip/EDT wrapper
(`vinamcu_chip_edt.v`, `vinamcu_top.dft32.v`, `syn/vinamcu_chip_edt.syn.v`) is still the PRE-MBIST version, so 7B-3 starts by regenerating the 32-chain MBIST core with the 128 points
(`40_rechain.sh`-style, `scan_insert.py --sys-chains 32 --rtc-chains 2`) and re-running the EDT stages; that needs your machine for synthesis-level checks.
