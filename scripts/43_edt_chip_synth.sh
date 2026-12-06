#!/usr/bin/env bash
# Phase 5E: synthesis of the EDT chip wrapper (EDT decompressor/compactor + OCC + reset gating) to sky130, core and PLL
# as black boxes, then LEC RTL <-> gate for edt_decomp, edt_comp, vinamcu_occ and vinamcu_chip_edt.
# Env: CORE (core netlist, default syn/vinamcu_top.dft32.v), YOSYS
set -eo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports syn
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt); CORE=${CORE:-syn/vinamcu_top.dft32.v}
python3 scripts/make_core_stub.py "$CORE" syn/core32_bb.v
DONT="-dont_use *lpflow* -dont_use *probe* -dont_use *clkbuf* -dont_use *clkinv* -dont_use *dlygate* \
      -dont_use *dlymetal* -dont_use *diode* -dont_use *fill* -dont_use *tap* -dont_use *decap* \
      -dont_use *buf_16* -dont_use *sdf* -dont_use *edf* -dont_use *dlx* -dont_use *dlr* -dont_use *ebuf* \
      -dont_use *einv* -dont_use *macro* -dont_use *bleeder* -dont_use *mux4* -dont_use *mux2_4* -dont_use *dlclkp*"
FILES="$(tr '\n' ' ' < rtl/filelist_chip_edt_synth.f)"
cat > reports/43_synth.ys <<EOY
read_liberty -lib $LIB
read_verilog -lib -overwrite rtl/chip/clk_cells_bb.v
read_verilog -lib rtl/chip/vinamcu_pll_bb.v
read_verilog -lib syn/core32_bb.v
read_verilog $FILES
hierarchy -check -top vinamcu_chip_edt
synth -top vinamcu_chip_edt -nofsm
dfflibmap -liberty $LIB $DONT
abc -liberty $LIB $DONT
hilomap -singleton -hicell sky130_fd_sc_hd__conb_1 HI -locell sky130_fd_sc_hd__conb_1 LO
opt_clean
check -assert
tee -q -o reports/43_chip_edt_stat.rpt stat -liberty $LIB
write_verilog -noattr -noexpr syn/vinamcu_chip_edt.syn.v
EOY
$YOSYS -q -l reports/43_synth.log reports/43_synth.ys
grep -q "sky130_fd_sc_hd__dlclkp_1 u_icg" syn/vinamcu_chip_edt.syn.v || { echo "ERROR: ICG instance lost in synthesis"; exit 1; }
grep -cE "^\s*sky130_fd_sc_hd__mux2_4 +u_cmux_(fast|out)" syn/vinamcu_chip_edt.syn.v | grep -q '^2$' || { echo "ERROR: clock mux instances lost"; exit 1; }
for m in edt_decomp edt_comp edt_top vinamcu_occ vinamcu_chip_edt; do grep -q "^module $m" syn/vinamcu_chip_edt.syn.v || { echo "ERROR: module $m missing in netlist"; exit 1; }; done
NFF=$(awk '/^module edt_decomp/,/^endmodule/' syn/vinamcu_chip_edt.syn.v | grep -cE "sky130_fd_sc_hd__df")
echo "chip+EDT netlist: syn/vinamcu_chip_edt.syn.v   EDT decompressor flip-flops: $NFF (expect 32)"
[ "$NFF" = 32 ] || { echo "ERROR: expected 32 LFSR flip-flops"; exit 1; }
FAIL=0
for M in edt_decomp edt_comp edt_top vinamcu_occ vinamcu_chip_edt; do
cat > reports/43_lec_$M.ys <<EOY
read_verilog -lib rtl/chip/clk_cells_bb.v
read_verilog -lib rtl/chip/vinamcu_pll_bb.v
read_verilog -lib syn/core32_bb.v
read_verilog $FILES
hierarchy -check -top vinamcu_chip_edt
proc
opt -full
opt_clean
hierarchy -top $M
blackbox * $M %d
expose -evert $M/c:*
opt_clean
rename $M gold
design -stash gold
read_liberty -ignore_miss_func -ignore_miss_dir $LIB
read_verilog -lib -overwrite rtl/chip/clk_cells_bb.v
read_verilog -lib rtl/chip/vinamcu_pll_bb.v
read_verilog -lib syn/core32_bb.v
read_verilog syn/vinamcu_chip_edt.syn.v
hierarchy -check -top $M
blackbox * $M %d sky130_fd_sc_hd__* %d
flatten
expose -evert $M/c:*
opt_clean
rename $M gate
design -stash gate
design -copy-from gold -as gold gold
design -copy-from gate -as gate gate
equiv_make gold gate equiv
hierarchy -top equiv
async2sync
equiv_simple
equiv_induct
tee -o reports/43_lec_${M}_status.rpt equiv_status
equiv_status -assert
EOY
  if $YOSYS -q -l reports/43_lec_$M.log reports/43_lec_$M.ys >/dev/null 2>&1; then
    echo "  PASS  LEC $M: $(grep -E 'Of those' reports/43_lec_${M}_status.rpt | sed 's/^ *//')"
  else
    echo "  FAIL  LEC $M (reports/43_lec_$M.log)"; grep -E "ERROR|Unproven" reports/43_lec_$M.log | head -5; FAIL=1
  fi
done
[ $FAIL = 0 ] && echo "=== EDT CHIP SYNTH + LEC: PASSED ===" || { echo "=== EDT CHIP SYNTH + LEC: FAILED ==="; exit 1; }
