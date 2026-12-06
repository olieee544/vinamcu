#!/usr/bin/env bash
# Phase 7B-2: gate-level DFT-DRC/CDC on the observation flops (see 85_lbist_tp_cdc_probe.py).  Three runs of 11_gl_drc.sh:
#   R0 reference : the original pre-scan netlist                       -> N0 FF bits in sys_clk, Violations 0
#   R1 probe     : + the observation flops (kept alive)               -> must have N0 + #points FF bits, Violations 0   <- the real result
#   R2 negative  : + 3 flops that observe rtc / async-dependent nets  -> the checker MUST report violations naming u_probe_neg_*
#   bash scripts/85_lbist_tp_cdc_probe.sh [scan_tp/pre_flat.json] [syn/vinamcu_top.syn.v]
cd "$(dirname "$0")/.."; YOSYS=${YOSYS:-yosys}; LIB=$(cat syn/liberty.txt)
PF=${1:-scan_tp/pre_flat.json}; ORIG=${2:-syn/vinamcu_top.syn.v}; W=${PROBE_DIR:-scan_tp/probe}; mkdir -p $W
write() { cat > $W/w_$1.ys <<EOY
read_liberty -lib $LIB
read_verilog -lib rtl/mem/macros/macros_bb.v
read_json $W/$1.json
hierarchy -check -top vinamcu_top
check -assert
write_verilog -noattr $W/$1.v
EOY
  $YOSYS -q -l $W/w_$1.log $W/w_$1.ys; }
drc() { NET=$1 OUT=$2 bash scripts/11_gl_drc.sh > $2.log 2>&1; }
ffbits() { grep -E "^ +sys_clk +:" $1 | head -1 | awk '{print $3}'; }
python3 scripts/85_lbist_tp_cdc_probe.py --in $PF --out $W/p1.json --neg 0 || exit 1;  write p1 || exit 1
python3 scripts/85_lbist_tp_cdc_probe.py --in $PF --out $W/p2.json --neg 3 || exit 1;  write p2 || exit 1
NPTS=$(grep -c "u_lbist_op_" $W/p1.v | head -1); NPTS=$(python3 - <<EOP
import json; m = json.load(open("$PF"))["modules"]["vinamcu_top"]; print(sum(1 for n in m["cells"] if n.startswith("u_lbist_op_")))
EOP
)
drc $ORIG $W/r0; drc $W/p1.v $W/r1; drc $W/p2.v $W/r2
N0=$(ffbits $W/r0.log); N1=$(ffbits $W/r1.log)
V1=$(grep -E "^Violations" $W/r1.log | tr '\n' ' ')
# the checker names a violation after the dummy port bit op_q[k]: k < NPTS = observation flop k, k >= NPTS = negative control
read NEGHIT OPHIT <<< $(python3 - <<EOP
import re
neg = op = 0
for f in ("$W/r2/11_gl_cdc.rpt", "$W/r2/11_gl_dft_drc.rpt"):
    try: t = open(f).read()
    except OSError: continue
    for m in re.finditer(r"\[(?:CDC|DFT)-\d+\]\s+op_q\[(\d+)\]", t):
        if int(m.group(1)) >= $NPTS: neg += 1
        else: op += 1
print(neg, op)
EOP
)
echo "[85] R0 original  : sys_clk FF bits $N0"
echo "[85] R1 probe     : sys_clk FF bits $N1 (expected $N0 + $NPTS = $((N0 + NPTS)))   $V1"
echo "[85] R2 negative  : negative controls flagged $NEGHIT of 3; observation flops flagged $OPHIT (must be 0)"
ok=1
[ "$N1" = "$((N0 + NPTS))" ] || { echo "[85] FAIL: observation flops were not all analysed"; ok=0; }
grep -q "GATE DFT-DRC/CDC: PASSED" $W/r1.log || { echo "[85] FAIL: DRC/CDC violations on the observation flops:"; grep -E "^\s*\[(DFT|CDC)" $W/r1/11_gl_cdc.rpt $W/r1/11_gl_dft_drc.rpt | head -10; ok=0; }
[ "$NEGHIT" = "3" ] || { echo "[85] FAIL: negative controls not all detected: the checker cannot see this violation class"; ok=0; }
[ "$OPHIT" = "0" ] || { echo "[85] FAIL: observation flops flagged in the negative run"; ok=0; }
[ $ok = 1 ] && echo "=== LBIST OP CDC PROBE: PASSED ===" || { echo "=== LBIST OP CDC PROBE: FAILED ==="; exit 1; }
