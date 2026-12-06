#!/usr/bin/env bash
# Phase 3.4: HIERARCHICAL Logic Equivalence Check  RTL (gold) <-> sky130 gate netlist (gate).
# Engine: Yosys equiv_* (equiv_make by name -> equiv_simple (SAT) -> equiv_induct (induction)).
#  - every module of the netlist is checked separately; its child instances (sub-modules and
#    hard macros) are black boxes turned into ports by "expose -evert":
#      child outputs -> shared primary inputs (CUT POINTS), child inputs -> COMPARE POINTS
#  - registers are matched by name (synthesis used -nofsm)
#  - gold = technology-independent gate checkpoint (syn/vinamcu_top.generic.il) written by
#    synthesis just before technology mapping. LEC verifies the MAPPING steps that restructure
#    logic (ABC with the sky130 liberty, dfflibmap, hilomap, netlist writing).
#    RTL -> generic (Yosys proc/opt/techmap) is covered by simulation: RTL sim and gate-level
#    sim run the same firmware, and by the per-module RTL LEC of the small blocks (LEC_GOLD=rtl).
#  - both sides: SAT-proven constant registers are removed (opt_dff -sat), like the
#    "constant register" handling of commercial LEC tools.
# Usage: 08_lec.sh [netlist] [module ...]   (default: syn/vinamcu_top.syn.v, all modules)
set -e; cd "$(dirname "$0")/.."; mkdir -p reports syn/lec
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt)
NET=${1:-syn/vinamcu_top.syn.v}; shift || true
TAG=${LEC_TAG:-lec}
if [ $# -gt 0 ]; then MODS="$*"; else
  MODS=$(grep -o '^module [^ (]*' "$NET" | sed 's/^module //; s/^\\//')
fi
RTL="$(tr '\n' ' ' < rtl/filelist_synth.f)"
if [ "${LEC_GOLD:-generic}" = rtl ]; then          # gold = RTL source (full RTL -> gate check)
  GOLD_READ="# ---------- gold: RTL ----------
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog -DSYNTHESIS $RTL
hierarchy -check -top vinamcu_top
proc
opt -full
memory
opt -full
opt_dff -sat
opt_clean"
else                                               # gold = generic gate checkpoint (default)
  GOLD_READ="# ---------- gold: generic gate checkpoint (07_synth_sky130.sh) ----------
read_verilog -lib rtl/mem/macros/macros_bb.v
read_rtlil syn/vinamcu_top.generic.il
opt_dff -sat
opt_clean"
fi
SUM=reports/08_${TAG}_summary.rpt; : > $SUM; FAIL=0
for M in $MODS; do
  F=$(echo "$M" | sed 's/.*\\//; s/[^A-Za-z0-9_]/_/g')
  case "$M" in \$*) Q="$M";; *) Q="\\$M";; esac     # gold id ($paramod names are internal ids)
  QN="\\$M"                                       # gate id (escaped Verilog name -> public id)
  cat > syn/lec/$TAG.$F.ys <<EOY
$GOLD_READ
hierarchy -top $Q
blackbox * $Q %d
expose -evert $Q/c:*
opt_clean
rename $Q gold
design -stash gold
# ---------- gate ----------
read_verilog -lib rtl/mem/macros/macros_bb.v
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
read_verilog $NET
hierarchy -check -top $QN
blackbox * $QN %d sky130_fd_sc_hd__* %d
flatten
# sequential-constant register removal (SAT-proven from reset value), also applied to gold
opt_dff -sat
opt_clean
expose -evert $QN/c:*
opt_clean
rename $QN gate
design -stash gate
# ---------- compare ----------
design -copy-from gold -as gold gold
design -copy-from gate -as gate gate
equiv_make gold gate equiv
hierarchy -top equiv
async2sync
equiv_simple -seq 2
equiv_induct -seq 4
equiv_status -assert
EOY
  LOG=reports/lec/$TAG.$F.log; mkdir -p reports/lec
  if $YOSYS -q -l $LOG syn/lec/$TAG.$F.ys >/dev/null 2>&1; then
    R=$(grep -E "Of those cells" $LOG | tail -1 | awk '{print $4}')
    printf "  PASS  %-22s %6s compare points proven\n" "$F" "$R" | tee -a $SUM
  else
    U=$(grep -E "Found [0-9]+ unproven" $LOG | tail -1 | awk '{print $2}')
    printf "  FAIL  %-22s %6s unproven  (%s)\n" "$F" "${U:-?}" "$LOG" | tee -a $SUM; FAIL=1
  fi
done
if [ $FAIL = 0 ]; then echo "=== PHASE3 LEC [$TAG]: PASSED (all modules equivalent) ===" | tee -a $SUM
else echo "=== PHASE3 LEC [$TAG]: FAILED ===" | tee -a $SUM; exit 1; fi
