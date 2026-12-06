# PHASE 7A -- checkpoint (resume point for a new session)

Project VinaMCU_DFT. Phase 7 = LBIST. Split (same style as Phase 6): **7A engine (this checkpoint)** -> 7B integration + coverage on the real netlist -> 7C flow re-run + work instruction.

## State
* 7A delivered and verified IN THE SANDBOX (Yosys 0.71 CXXRTL): engine RTL, generator, independent model, 3-config RTL-vs-model bench, synthesis check, 10-mutation sensitivity check.
  **Not yet run on the user's machine.**  User command: `bash scripts/run_phase7a.sh 2>&1 | tee reports/run_phase7a.log | grep -E "^=====|PASSED|FAILED|DONE|STAGE"` -> `PHASE 7A DONE`.
* The sandbox does not keep the project between sessions: for 7B the user must send a new handoff (below).

## Design decisions taken as DEFAULTS (user may change)
1. Scope: sys_clk-domain flops only, on the SAME 32 chains as EDT (`40_rechain.sh`). rtc_clk / tck chains and the 190 hold cells stay with tester ATPG. Stuck-at first; at-speed (LOC) as an extension.
2. Control: JTAG TDR (test mode) + APB slot (user mode) like MBIST; seed/npat/golden live in the TDR/APB registers (removes 56 flops from the engine).
3. LBIST destroys all chain state -> the chip is reset after a session; user-mode LBIST only when the CPU is idle / at boot.
4. PRPG 64 bit, MISR 32 bit (aliasing 2^-32), pattern counter 24 bit.

## 7B inputs needed (pack on the user's machine, from ~/VinaMCU_DFT)
```
cd ~ && find VinaMCU_DFT \( -name .git -o -name __pycache__ -o -name reports -o -name work -o -name 'build_*' \) -prune -o -type f ! -name '*.vcd' ! -name '*.test' ! -name '*.out' ! -name '*.bak*' -size -30M -print > /tmp/p7_files.txt; wc -l /tmp/p7_files.txt; tar -czf VinaMCU_P7_pkg.tar.gz -T /tmp/p7_files.txt; base64 -w 0 VinaMCU_P7_pkg.tar.gz > VinaMCU_P7_pkg.txt; ls -lh VinaMCU_P7_pkg.*; md5sum VinaMCU_P7_pkg.txt
```
Needed inside: rtl/ (incl. chip wrapper, OCC, EDT, mbist), scripts/, tb/, fw/, scan/ + the 32-chain rechain output, atpg/vinamcu.bench + vinamcu.map.json (70k-gate full-scan model for pseudo-random fault simulation), syn/*.dft.v.
## 7B plan
1. Chain / OCC / EDT interface study of the real wrapper; wire the engine to the 32 chains; capture gating through the OCC; PI constants; X-freedom proof.
2. Pseudo-random stuck-at coverage curve on the real bench with the exact PRPG sequence (fault simulation in the sandbox) -> pattern count and test-point need (Phase 5D scoap_tpi).
3. Golden signature from a simulation of the real design; TDR/APB control; hook into the TAP like MBIST.
## 7C plan
Synthesis / LEC / scan / DRC re-run on the LBIST top, coverage vs Phase 6C baseline, work instruction sheet (single sheet, like Phase 6).
## Known facts from the user's earlier logs (for sizing)
Phase 5B: 2048 pseudo-random LOC patterns reached only 35.88 % transition coverage (sampled) -> expect random-pattern resistance; stuck-at baseline 97.33 % FC (8012 quaigh patterns) on 137 086 faults.
