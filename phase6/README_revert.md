# Reverting Phase 6 changes
`phase6/orig/` holds the pristine Phase 5E version of every pre-existing file that Phase 6 modified
(RTL: jtag_tap.v, vinamcu_top.v, macros_bb.v, filelist*.f; scripts: the ones listed in phase6/patches/scripts_*.patch).
`phase6/patches/*.patch` are unified diffs (orig -> current). To revert one file: `cp phase6/orig/<path> <path>`.
Phase 6 only ADDS rtl/mbist/*, rtl/mem/ahb_sram_mb.v, rtl/mem/macros/sram_col_1024x1.v, tb/mbist/*, scripts/5x-6x_*.
