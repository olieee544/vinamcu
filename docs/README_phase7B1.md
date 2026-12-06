# Phase 7B-1 -- LBIST on the REAL VinaMCU design: how good is pseudo-random testing here?

Phase 7A delivered the engine. 7B-1 answers the question that decides everything else in Phase 7: **what stuck-at coverage can LBIST reach on
the actual chip, and why does it miss what it misses?** Nothing in the design is changed. All numbers below were produced in the AI sandbox
(Yosys 0.71 / CXXRTL / Python / pysat) on the netlist data of the package `VinaMCU_P7_pkg` (MD5 9cdd5aa7...); they are NOT yet reproduced on the user's machine.

## 1. Result (8192 pseudo-random patterns, 32 sys chains, 64-bit PRPG, seed DEADBEEFCAFE1234)

| Pattern count | Detected faults | Coverage (raw, 142 056-fault universe) |
|---|---|---|
| 64 | 58 633 | 41,27 % |
| 256 | 75 495 | 53,14 % |
| 1 024 | 87 289 | 61,45 % |
| 4 096 | 98 218 | 69,14 % |
| **8 192** | **103 624** | **72,95 %** |

LBIST session = (8192+1) x 129 + 8192 + 2 = 1 065 091 clocks (21,3 ms at the 20 ns constraint; the real LBIST clock is a decision for 7C).
For comparison: tester ATPG (Phase 5A, quaigh) 97,33 % raw with 8012 patterns.

### Why the other ~27 points are missing (SAT classification of a random sample of 600 of the 38 432 undetected faults)

| Class | Meaning | Share of undetected (95 % interval) | ~Faults | Points of the universe |
|---|---|---|---|---|
| A LBIST-unobservable | testable by the tester, invisible to LBIST (cone ends only at primary outputs / rtc / tck cells) | 12,3 % [9,9 - 15,2] | 4 740 | 3,3 |
| B redundant | untestable by anything (also excluded in Phase 5) | 11,8 % [9,5 - 14,7] | 4 548 | 3,2 |
| **C random-resistant** | a test exists under LBIST observation, the PRPG did not produce one | **75,8 % [72,3 - 79,1]** | **29 144** | **20,5** |
| D SAT budget exhausted | unknown | 0 % | 0 | 0 |

* Raw coverage 72,95 %; **test coverage** (redundant faults removed from the denominator) 75,4 %.
* **Ceiling of any pseudo-random test with this observation = 93,5 %** (all class C found, class A stays invisible).
* Structural check, independent of the sampling: 5 848 faults (4,1 % of the universe) have a site that cannot reach ANY sys scan cell
  (only 28 of them cannot reach any output at all). So 5 820 is a hard upper bound for class A (the sampled estimate is ~4 740, interval 3,8k - 5,8k).

### Where the loss comes from (same 4096 patterns)

| Condition | Coverage |
|---|---|
| Old chip (no MBIST), every output observed, Phase 5D measured | 74,75 % |
| Same, this tool | 74,76 % (23 529 undetected; Phase 5D: 23 527) |
| **New chip (MBIST), every output observed** | **72,24 %**  -> MBIST logic costs about 2,5 points |
| **New chip, only sys scan cells observed, rtc/tck/PIs held (= LBIST)** | **69,14 %**  -> observation limit and held inputs cost about 3,1 more points |

### Test points (existing `tpi_select.py`, new bench, 4096 random patterns, every output observed)

| | Coverage |
|---|---|
| random patterns only | 73,82 % |
| + 32 / 64 / 128 / 256 observation points | 79,93 / 82,35 / 85,46 / **87,91 %** |
| + 128 control points | 75,77 % (alone) |
| + 256 OP + 128 CP | **89,32 %** |

An observation point costs about one scan flop (or one XOR input into a shared one); 256 OP = +5,8 % of the 4426 flops. Keep in mind: this what-if observes
every output, so the LBIST-observation limit (class A, ~3 points) comes on top. Compare the GAINS, not the absolute values: `tpi_select.py` starts from 73,82 %
where this tool (same conditions, 4096 patterns) gets 72,24 % (PRPG) / 72,64 % (ideal random bits). That 1,2-1,6 point difference is **not explained** (see 2b).

## 2. Why these numbers can be trusted (what was verified)

| Check | Result |
|---|---|
| Fault-simulation engine vs a bit-serial reference that shifts the PRPG one bit at a time and injects every fault explicitly (6 random circuits incl. wide AND/OR cones, unequal chains, unobserved cells) | detected-fault sets identical, fault by fault |
| Chain-loading model (cell position <-> PRPG cycle) vs the REAL `lbist_engine` RTL driving 32 chains of 128/129 cells | 64 chain images, 0 mismatches |
| Chain split used by the model vs `scan_insert.py --sys-chains 32` on the MBIST netlist | 32/32 chains identical, lengths 128/129, 4109 sys cells |
| **Whole tool vs Phase 5D on the old chip** (same conditions: every output observed, rtc/tck/PIs random) | 74,76 % vs 74,75 %; undetected 23 529 vs 23 527 |
| SAT classifier vs exhaustive simulation (8 circuits, 1701 faults, classes A/B/C) | 0 mismatches |
| Reproducibility | the same 72,95 % / 38 432 undetected were obtained again in a second, separate run (the tool is deterministic) |

### 2b. Sensitivity checks (new chip, every output observed, 4096 patterns)

| Variation | Coverage | Reading |
|---|---|---|
| PRPG seed DEADBEEF... (the reported run) | 72,24 % | |
| PRPG, another seed | 71,54 % | seed-to-seed spread about 0,7 points: quote LBIST coverage as "about 73 % at 8192", not to the second decimal |
| Ideal random bits instead of the PRPG | 72,64 % | the 64-bit PRPG + phase shifter is at most ~0,4-1 point below ideal random: **not the limiting factor** |
| Ideal random bits and random values on wkup_pin / uart_rx / i2c_* | 72,62 % | the test-protocol constants on those inputs cost nothing |
| `tpi_select.py` (Phase 5D tool, its own random patterns) | 73,82 % | **1,2 points above every variant here, cause not found.** On the OLD chip the two tools agree to 2 faults, so the discrepancy appears only with the MBIST logic. It does not change any conclusion below, but absolute `tpi_select` numbers on the new chip should be read as about 1 point optimistic until it is understood |

## 3. Model assumptions (stated, not hidden)

* Observation = the 4109 sys scan cells only (through the MISR). Primary outputs, rtc (143 cells) and tck (174 cells) are NOT observed by LBIST.
* rtc/tck cells are held at 0 and primary inputs at the test-protocol constants (test_mode = 1, wkup_pin = 0, uart_rx = 1, i2c = 1, others 0).
* One capture pulse per pattern, stuck-at only. MISR aliasing (2^-32) is not simulated. No X: the 5 X-bounded macros are bypassed exactly as in Phase 4/5.
* Fault universe = `faultlib` collapsed universe (142 056 faults); quaigh's own universe is 137 086. Percentages are comparable, counts are not.
* The 600-fault sample gives the class shares with the intervals above; totals are scaled from the sample.

## 4. What this means for the plan (decision needed before 7B-2)

1. **LBIST alone will not reach a typical 90 %+ target.** 8192 patterns -> 73 % (test coverage 75 %). More patterns help very slowly
   (4096 -> 8192 gives +3,8 points; the curve is flattening).
2. **Test points are the lever.** 256 observation points lift the random coverage by about 14 points (what-if); with the LBIST observation limit expect roughly 85 %.
   Getting past ~90 % needs both observation and control points or top-up seeds.
3. **The structural ceiling is 93,5 %** unless primary outputs and rtc/tck cells are brought into the MISR.
4. MBIST (Phase 6) made LBIST harder by 2,5 points: the BIRA CAM, the spare rows and the TDR are wide, deep logic fed by registers that random patterns rarely excite.

### Options (the user decides; the sandbox cannot decide for you)

| Option | What it means | Expected result | Cost / risk |
|---|---|---|---|
| **A. LBIST as a complement** (recommended starting point) | Keep tester ATPG/EDT (97,3 %) as the production test; LBIST = self-test with whatever coverage it reaches | ~73 % raw / 75 % test coverage, no netlist change | Easiest. Weak as a stand-alone test |
| **B. A + observation points** | Insert N OPs (cost: N scan flops), re-run scan / LEC / DRC | N = 128: ~85 %, N = 256: ~88 % (what-if, all outputs observed; LBIST limit comes on top) | Netlist change -> repeat Phase 3/4/5 flow once (planned anyway after LBIST) |
| **C. B + control points** | + control points on near-constant nets | ~89 % with 256 OP + 128 CP (what-if) | More flops and muxes, more timing risk |
| **D. Reseeding top-up** | Store a few seeds that encode deterministic patterns for the class-C faults (as EDT does) | Closer to the 93,5 % ceiling | Needs seed solving (SAT, linear algebra over the 64-bit PRPG): a larger piece of work |

## 5. Next steps (7B-2 .. 7C), once the option is chosen
7B-2: integrate the engine (32 chains, OCC capture gating, TDR/APB control, hold PIs, X-freedom proof), golden signature from a simulation of the real design.
If option B/C: select the points (existing `tpi_select.py` output), insert them at netlist level, LEC + scan + DRC re-run.
7C: flow re-run on the final design, coverage compared with the Phase 6C baseline, work instruction.

## 6. Run it
```
cd ~/VinaMCU_DFT && tar -xzf VinaMCU_P7B1_delta.tar.gz        # new files only
bash scripts/run_phase7b1.sh 2>&1 | tee reports/run_phase7b1.log | grep -E "^=====|PASSED|FAILED|DONE|STAGE|LBIST [0-9]|coverage now|Ceiling|  [ABCD]  "
```
Prerequisite: `atpg/vinamcu.bench` must be the MBIST model (4426 scan cells; true after Phase 6C stage p5a). About 10 minutes on one core (NPAT=8192).
Expected: `PHASE 7B-1 DONE`, `coverage now 72.95 %` and class shares close to the table (the 600-fault sample is seeded, so the classes should repeat exactly).

| File | Role |
|---|---|
| `scripts/75_lbist_coverage.py` | exact-PRPG coverage curve on the real bench (`--dir atpg32 --observe all --fill random` reproduces the Phase 5D conditions) |
| `scripts/78_lbist_classify.py` | SAT classification of undetected faults (classes A-D) |
| `scripts/77_lbist_cov_selftest.py`, `79_lbist_classify_selftest.py` | self-tests against bit-serial / exhaustive references |
| `scripts/76_lbist_load_check.py`, `76b_build_load_check.sh`, `tb/lbist/lbist_load_check.cpp` | chain-loading model vs real RTL |
| `scripts/run_phase7b1.sh` | all of the above in one command |
