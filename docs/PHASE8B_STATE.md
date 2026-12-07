# PHASE 8B -- checkpoint (resume point)
Phase 8 = low-power DFT (8A inventory DONE/user-verified, 8B fixes + power-aware simulation = this checkpoint, 8C power-aware DFT + flow re-run + work instruction).
8B is verified in the sandbox only (Yosys 0.71 CXXRTL, Python); NOT yet run on the user's machine: `bash scripts/run_phase8b.sh` (stages intent 6b drc pa r1 chip; optional mut).
Decisions (defaults proposed after 8A, user did not object): (1) split mbist_tdr by power domain; (2) JTAG while the core is off -> MBIST_STAT bit 70 CORE_NA = 1, rest 0; (3) repair restored by firmware from BKP0/1;
(4) isolation = intent + behavioural model only (no lpflow cells).
Facts: u_mbtdr (PD_AON) + u_mbtdr_c (PD_CORE); u_mbist in PD_CORE; 22 PD_CORE->PD_AON/port crossings (17 nets), 24 PD_AON->PD_CORE (7 nets); new bug fixed: spurious start at wake (`arm`); 8A tool bug fixed:
concatenated port connections were skipped (PSEL / PWDATA missing) -> the 8A numbers (18/15) were wrong, correct 22 pairs / 17 nets; independent Yosys extraction agrees.
For 8C: Sky130 re-synthesis invalidates tp/ops.txt (cell names) and the LBIST goldens; LBIST engine/OCC are outside the core and always powered; run the 7C flow again on the new RTL (scripts/run_phase7b2.sh sel ins mdl cov chk, run_phase7c.sh).
The sandbox used a RECONSTRUCTED dft/dft_config.json (docs/sandbox_reference/p8b_reconstructed_dft_config.json): never copy it over the user's file.
