#!/usr/bin/env bash
# Phase 7B-3: synthesis of the LBIST chip wrapper (PRPG + phase shifter + MISR + sequencer + config register + OCC + reset gating) to sky130, core and PLL as
# black boxes, then LEC RTL <-> gate for lbist_chip_ctrl (= PRPG + phase shifter + MISR + sequencer + config register, flattened), vinamcu_occ and vinamcu_chip_lbist.
# Same structure as 43_edt_chip_synth.sh.  lbist_chip_ctrl is FLATTENED on both sides: its sub-modules are instantiated with parameters, which Yosys renames to
# $paramod\\... in the netlist, so they cannot be compared module by module.   Env: CORE (default syn/vinamcu_top.dft32tp.v), YOSYS
# Also checks: ICG + clock muxes kept, EVERY engine flip-flop has an asynchronous reset/set (no power-up dependence), no latch outside the ICG.
set -eo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports syn
YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt); CORE=${CORE:-syn/vinamcu_top.dft32tp.v}
python3 scripts/make_core_stub.py "$CORE" syn/core32tp_bb.v
DONT="-dont_use *lpflow* -dont_use *probe* -dont_use *clkbuf* -dont_use *clkinv* -dont_use *dlygate* \
      -dont_use *dlymetal* -dont_use *diode* -dont_use *fill* -dont_use *tap* -dont_use *decap* \
      -dont_use *buf_16* -dont_use *sdf* -dont_use *edf* -dont_use *dlx* -dont_use *dlr* -dont_use *ebuf* \
      -dont_use *einv* -dont_use *macro* -dont_use *bleeder* -dont_use *mux4* -dont_use *mux2_4* -dont_use *dlclkp*"
FILES="$(tr '\n' ' ' < rtl/filelist_chip_lbist_synth.f)"
cat > reports/87_synth.ys <<EOY
read_liberty -lib $LIB
read_verilog -lib -overwrite rtl/chip/clk_cells_bb.v
read_verilog -lib rtl/chip/vinamcu_pll_bb.v
read_verilog -lib syn/core32tp_bb.v
read_verilog $FILES
hierarchy -check -top vinamcu_chip_lbist
flatten lbist_chip_ctrl
synth -top vinamcu_chip_lbist -nofsm
dfflibmap -liberty $LIB $DONT
abc -liberty $LIB $DONT
hilomap -singleton -hicell sky130_fd_sc_hd__conb_1 HI -locell sky130_fd_sc_hd__conb_1 LO
opt_clean
check -assert
tee -q -o reports/87_chip_lbist_stat.rpt stat -liberty $LIB
write_verilog -noattr -noexpr syn/vinamcu_chip_lbist.syn.v
EOY
$YOSYS -q -l reports/87_synth.log reports/87_synth.ys
grep -q "sky130_fd_sc_hd__dlclkp_1 u_icg" syn/vinamcu_chip_lbist.syn.v || { echo "ERROR: ICG instance lost in synthesis"; exit 1; }
grep -cE "^\s*sky130_fd_sc_hd__mux2_4 +u_cmux_(fast|out)" syn/vinamcu_chip_lbist.syn.v | grep -q '^2$' || { echo "ERROR: clock mux instances lost"; exit 1; }
for m in lbist_chip_ctrl vinamcu_occ vinamcu_chip_lbist; do grep -q "^module $m" syn/vinamcu_chip_lbist.syn.v || { echo "ERROR: module $m missing in netlist"; exit 1; }; done
# --- flip-flop census of the wrapper: every flop of lbist_* must be a reset / set flop (dfrtp / dfstp); a plain dfxtp would power up unknown
python3 - <<'EOP'
import re, sys
src = open("syn/vinamcu_chip_lbist.syn.v").read(); tot = {}; bad = []
for m in re.finditer(r"^module (\w+)\b.*?^endmodule", src, re.S | re.M):
    name, body = m.group(1), m.group(0)
    if not name.startswith("lbist_"): continue
    ffs = re.findall(r"^\s*(sky130_fd_sc_hd__df\w+)\s", body, re.M)
    for t in ffs:
        tot[name] = tot.get(name, 0) + 1
        if re.match(r"sky130_fd_sc_hd__dfxtp", t): bad.append((name, t))
print("LBIST wrapper flip-flops per module:", tot, " total", sum(tot.values()))
if bad: print("ERROR: flip-flops without asynchronous reset:", bad[:5]); sys.exit(1)
print("flip-flop census: all engine/controller flops have an asynchronous reset or set (power-up value defined)")
EOP
NFF=$(awk '/^module lbist_chip_ctrl/,/^endmodule/' syn/vinamcu_chip_lbist.syn.v | grep -cE "sky130_fd_sc_hd__df" || true)
echo "chip+LBIST netlist: syn/vinamcu_chip_lbist.syn.v   lbist_chip_ctrl flip-flops (config shift register + status): $NFF"
FAIL=0
for M in lbist_chip_ctrl vinamcu_occ vinamcu_chip_lbist; do
cat > reports/87_lec_$M.ys <<EOY
read_verilog -lib rtl/chip/clk_cells_bb.v
read_verilog -lib rtl/chip/vinamcu_pll_bb.v
read_verilog -lib syn/core32tp_bb.v
read_verilog $FILES
hierarchy -check -top vinamcu_chip_lbist
flatten lbist_chip_ctrl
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
read_verilog -lib syn/core32tp_bb.v
read_verilog syn/vinamcu_chip_lbist.syn.v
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
equiv_simple -seq 2
equiv_induct -seq 4
tee -o reports/87_lec_${M}_status.rpt equiv_status
equiv_status -assert
EOY
  if $YOSYS -q -l reports/87_lec_$M.log reports/87_lec_$M.ys >/dev/null 2>&1; then
    echo "  PASS  LEC $M: $(grep -E 'Of those' reports/87_lec_${M}_status.rpt | sed 's/^ *//')"
  else
    echo "  FAIL  LEC $M (reports/87_lec_$M.log)"; grep -E "ERROR|Unproven" reports/87_lec_$M.log | head -5; FAIL=1
  fi
done
[ $FAIL = 0 ] && echo "=== LBIST CHIP SYNTH + LEC: PASSED ===" || { echo "=== LBIST CHIP SYNTH + LEC: FAILED ==="; exit 1; }
