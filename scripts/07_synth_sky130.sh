#!/usr/bin/env bash
# Phase 3.1-3.3: synthesis to sky130_fd_sc_hd.
#   Uses the REAL PDK liberty if found (scripts/00_find_pdk.sh), otherwise the bundled
#   functional-only liberty (techlib/sky130_fd_sc_hd_func.lib, no real timing).
set -e; cd "$(dirname "$0")/.."; mkdir -p reports syn
YOSYS=${YOSYS:-yosys}
REAL=$(bash scripts/00_find_pdk.sh)
if [ -n "$REAL" ]; then LIB="$REAL"; KIND=real; else LIB=techlib/sky130_fd_sc_hd_func.lib; KIND=functional; fi
echo "liberty ($KIND): $LIB"; echo "$LIB" > syn/liberty.txt; echo "$KIND" > syn/liberty_kind.txt
# cells the mapper must not use (real lib contains special/physical/low-power cells)
DONT="-dont_use *lpflow* -dont_use *probe* -dont_use *clkbuf* -dont_use *clkinv* -dont_use *dlygate* \
      -dont_use *dlymetal* -dont_use *diode* -dont_use *fill* -dont_use *tap* -dont_use *decap* \
      -dont_use *buf_16* -dont_use *sdf* -dont_use *edf* -dont_use *dlx* -dont_use *dlr* -dont_use *ebuf* \
      -dont_use *einv* -dont_use *macro* -dont_use *bleeder* -dont_use *mux4*"
cat > syn/synth.ys <<EOY
read_liberty -lib $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_verilog -DSYNTHESIS $(tr '\n' ' ' < rtl/filelist_synth.f)
hierarchy -check -top vinamcu_top
# CPU register file -> flip-flops now, WITHOUT merging the address registers into the read
# ports (-nordff): keeps decoded_rs1/rs2 as named registers (needed for scan + LEC matching)
proc
opt_clean
memory -nordff
opt_clean
# -nofsm: keep the RTL state encoding so LEC can match every register by name
synth -top vinamcu_top -nofsm -run begin:fine
# coarse level: remove registers that are provably constant (e.g. unreachable one-hot CPU
# states, PC bit 0 with compressed ISA). Done here (same as the LEC gold model) so that the
# register sets of RTL and netlist match 1:1 -> induction-based LEC can close.
opt_dff -sat
opt_clean
write_rtlil syn/vinamcu_top.coarse.il
synth -top vinamcu_top -nofsm -noabc -run fine:
# checkpoint: technology-independent gate netlist (\$_AND_/\$_MUX_/\$_DFF_*) = LEC reference
write_rtlil syn/vinamcu_top.generic.il
tee -q -o reports/07_generic_stat.rpt stat
dfflibmap -liberty $LIB $DONT
abc -liberty $LIB -D 20000 $DONT
hilomap -singleton -hicell sky130_fd_sc_hd__conb_1 HI -locell sky130_fd_sc_hd__conb_1 LO
setundef -zero
opt_clean
check -assert
tee -q -o reports/07_synth_area.rpt stat -liberty $LIB
write_verilog -noattr -noexpr syn/vinamcu_top.syn.v
write_json syn/vinamcu_top.syn.json
EOY
$YOSYS -q -l reports/07_synth.log syn/synth.ys
python3 scripts/synth_report.py syn/vinamcu_top.syn.json reports/07_synth_area.rpt "$KIND" | tee reports/07_synth_summary.rpt
