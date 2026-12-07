# Reverting Phase 8
`phase8/orig/` holds the Phase 6C/7 version of every pre-existing file that Phase 8B modified; `phase8/patches/*.patch` are unified diffs (orig -> current).
Revert one file: `cp phase8/orig/<path> <path>`. Phase 8B only ADDS: rtl/mbist/mbist_tdr_aon.v, mbist_tdr_core.v, tb/pwr/*, scripts/80b-86_*, 84_mk_pwr_fw.py, run_phase8b.sh, docs/README_phase8*.md.
Do NOT overwrite your dft/dft_config.json: the sandbox used a RECONSTRUCTED copy (docs/sandbox_reference/p8b_reconstructed_dft_config.json), it is not part of the delivery.
