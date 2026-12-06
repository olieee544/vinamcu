#!/usr/bin/env bash
# Phase 3.5: pre-layout STA (OpenSTA). Needs the REAL sky130 liberty (timing data).
set -e; cd "$(dirname "$0")/.."; mkdir -p reports
KIND=$(cat syn/liberty_kind.txt 2>/dev/null || echo none)
if [ "$KIND" != "real" ]; then
  echo "SKIP STA: netlist was mapped with the functional-only liberty (no timing data)."
  echo "          Install the sky130A PDK (or export SKY130_LIB=...) and re-run 07_synth_sky130.sh."
  echo "=== PHASE3 STA: SKIPPED ==="; exit 0
fi
LIB=$(cat syn/liberty.txt)
# OpenSTA verilog reader does not accept parameter overrides "#(.P(v))" on instances
# (flash macro INIT_FILE is simulation-only) -> strip them into a timing-only copy
python3 - <<'EOP'
import re
s = open('syn/vinamcu_top.syn.v').read()
t, n = re.subn(r'#\(\s*\.[A-Za-z_]\w*\([^()]*\)(\s*,\s*\.[A-Za-z_]\w*\([^()]*\))*\s*\)\s*', '', s)
open('syn/vinamcu_top.sta.v', 'w').write(t)
print(f'STA netlist: removed {n} parameter override(s)')
EOP
cat > syn/sta.tcl <<EOT
read_liberty $LIB
read_liberty techlib/macros_est.lib
read_verilog syn/vinamcu_top.sta.v
link_design vinamcu_top
read_sdc constraints/vinamcu.sdc
check_setup -verbose
report_checks -path_delay max -group_path_count 3 -fields {slew cap fanout} -digits 3 > reports/09_sta_setup.rpt
report_checks -path_delay min -group_path_count 3 -digits 3 > reports/09_sta_hold.rpt
report_worst_slack -max -digits 3
report_worst_slack -min -digits 3
report_tns -digits 3
report_clock_min_period
EOT
sta -no_init -exit syn/sta.tcl | tee reports/09_sta.log
WS=$(awk '/^worst slack/{n++; if (n==1) print $NF}' reports/09_sta.log)
WH=$(awk '/^worst slack/{n++; if (n==2) print $NF}' reports/09_sta.log)
if grep -q '^Error' reports/09_sta.log || [ -z "$WS" ]; then
  grep '^Error' reports/09_sta.log | head -5
  echo "=== PHASE3 STA: ERROR (STA did not complete, see reports/09_sta.log) ==="; exit 1
fi
echo "setup WNS = $WS ns, hold WNS = $WH ns (pre-CTS, ideal clocks)"
if awk "BEGIN{exit !($WS >= 0)}"; then echo "=== PHASE3 STA: PASSED (setup) ==="
else echo "=== PHASE3 STA: FAILED (setup violation) ==="; exit 1; fi
[ -n "$WH" ] && awk "BEGIN{exit !($WH < 0)}" && echo "NOTE: hold violations pre-CTS are expected to be fixed in P&R (Phase 9)." || true
