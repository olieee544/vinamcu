#!/usr/bin/env bash
# Phase 5C.2: synthesis of the chip wrapper (OCC + reset gating) to sky130, core and PLL as black boxes,
# then LEC RTL <-> gate for vinamcu_occ and vinamcu_chip (clock-path cells + PLL + core = cut points).
set -eo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports syn
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt); CORE=${CORE:-syn/vinamcu_top.dft.v}
python3 scripts/make_core_stub.py "$CORE" syn/core_bb.v
DONT="-dont_use *lpflow* -dont_use *probe* -dont_use *clkbuf* -dont_use *clkinv* -dont_use *dlygate* \
      -dont_use *dlymetal* -dont_use *diode* -dont_use *fill* -dont_use *tap* -dont_use *decap* \
      -dont_use *buf_16* -dont_use *sdf* -dont_use *edf* -dont_use *dlx* -dont_use *dlr* -dont_use *ebuf* \
      -dont_use *einv* -dont_use *macro* -dont_use *bleeder* -dont_use *mux4* -dont_use *mux2_4* -dont_use *dlclkp*"
cat > reports/26_synth.ys <<EOY
read_liberty -lib $LIB
read_verilog -lib rtl/chip/vinamcu_pll_bb.v
read_verilog -lib syn/core_bb.v
read_verilog -DDFT_CORE $(tr '\n' ' ' < rtl/filelist_chip_synth.f)
hierarchy -check -top vinamcu_chip
synth -top vinamcu_chip -nofsm
dfflibmap -liberty $LIB $DONT
abc -liberty $LIB $DONT
hilomap -singleton -hicell sky130_fd_sc_hd__conb_1 HI -locell sky130_fd_sc_hd__conb_1 LO
opt_clean
check -assert
tee -q -o reports/26_chip_stat.rpt stat -liberty $LIB
write_verilog -noattr -noexpr syn/vinamcu_chip.syn.v
EOY
$YOSYS -q -l reports/26_synth.log reports/26_synth.ys
grep -q "sky130_fd_sc_hd__dlclkp_1 u_icg" syn/vinamcu_chip.syn.v || { echo "ERROR: ICG instance lost in synthesis"; exit 1; }
grep -cE "^\s*sky130_fd_sc_hd__mux2_4 +u_cmux_(fast|out)" syn/vinamcu_chip.syn.v | grep -q '^2$' || { echo "ERROR: clock mux instances lost"; exit 1; }
echo "chip wrapper netlist: syn/vinamcu_chip.syn.v (core + PLL black boxes, ICG + 2 clock muxes kept)"
FAIL=0
for M in vinamcu_occ vinamcu_chip; do
cat > reports/26_lec_$M.ys <<EOY
read_verilog -lib rtl/chip/clk_cells_bb.v
read_verilog -lib rtl/chip/vinamcu_pll_bb.v
read_verilog -lib syn/core_bb.v
read_verilog -DDFT_CORE $(tr '\n' ' ' < rtl/filelist_chip_synth.f)
hierarchy -check -top vinamcu_chip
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
read_verilog -lib syn/core_bb.v
read_verilog syn/vinamcu_chip.syn.v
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
# no -seq: -seq 2 leaves the shift-register FF chains unproven (reproduced + checked with 4 mutants)
equiv_simple
equiv_induct
tee -o reports/26_lec_${M}_status.rpt equiv_status
equiv_status -assert
EOY
  if $YOSYS -q -l reports/26_lec_$M.log reports/26_lec_$M.ys >/dev/null 2>&1; then
    echo "  PASS  LEC $M: $(grep -E 'Of those' reports/26_lec_${M}_status.rpt | sed 's/^ *//')"
  else
    echo "  FAIL  LEC $M (reports/26_lec_$M.log)"; grep -E "ERROR|Unproven" reports/26_lec_$M.log | head -5; FAIL=1
  fi
done
[ $FAIL = 0 ] && echo "=== CHIP WRAPPER SYNTH + LEC: PASSED ===" || { echo "=== CHIP WRAPPER SYNTH + LEC: FAILED ==="; exit 1; }
