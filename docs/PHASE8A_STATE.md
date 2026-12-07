# PHASE 8A -- checkpoint
Phase 8 = low-power DFT (user chose 8A / 8B / 8C). 8A done in the sandbox from package VinaMCU_P8_pkg (MD5 15203a01a45426417e11927e9a2488c0); not yet run on the user's machine.
Findings: F1 UPF not updated for u_mbist / u_mbtdr (6B); F2 u_mbtdr is mixed-domain (real defect); F3-F7 see README_phase8A.md.
Next: 8B = fix F1/F2 (+ decisions F4/F5), model-based power-aware simulation of STANDBY / wake with MBIST and TAP; 8C = power-aware scan/ATPG/LBIST/DRC for the power states, flow re-run, work instruction.
Open decisions for the user (8B): JTAG MBIST behaviour with the core off; MBIST repair after wake (reload from BKP or re-run); isolation cells (model only vs lpflow cells).
