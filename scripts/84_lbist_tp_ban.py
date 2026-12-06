#!/usr/bin/env python3
"""Phase 7B-2: if gate-level DFT-DRC / CDC (11_gl_drc.sh) reports a violation on an observation flop u_lbist_op_<k>, put its net on a ban list and re-select.
usage: 84_lbist_tp_ban.py --ops tp/ops.txt --reports scan_tp/probe/r1/11_gl_dft_drc.rpt scan_tp/probe/r1/11_gl_cdc.rpt --ban tp/ban.txt
then:  python3 scripts/81_lbist_tp_select.py --nop 128 --ban tp/ban.txt   (and rerun the insertion stages).  Prints how many were banned (0 = nothing to do)."""
import re, sys, argparse
ap = argparse.ArgumentParser(); ap.add_argument("--ops", required=True); ap.add_argument("--reports", nargs="+", required=True); ap.add_argument("--ban", required=True)
ap.add_argument("--prefix", default="u_lbist_op_"); a = ap.parse_args()
ops = {int(l.split()[0]) - 1: l.split() for l in open(a.ops) if l.strip() and not l.startswith("#")}
bad = set()
for r in a.reports:
    try: txt = open(r).read()
    except OSError: continue
    for m in re.finditer(r"\[(?:DFT|CDC)-\d+\][^\n]*?" + re.escape(a.prefix) + r"(\d+)", txt): bad.add(int(m.group(1)))
    for m in re.finditer(r"\[(?:DFT|CDC)-\d+\]\s+op_q\[(\d+)\]", txt): bad.add(int(m.group(1)))      # names used by the CDC probe (85_*)
old = set(l.split()[0] for l in open(a.ban)) if __import__("os").path.exists(a.ban) else set()
new = {f"{ops[k][1]}.{ops[k][2]}" for k in bad if k in ops} - old
with open(a.ban, "a") as f:
    for x in sorted(new): f.write(x + "\n")
print(f"observation flops with DRC/CDC violations: {len(bad)}; newly banned nets: {len(new)} (ban list {a.ban})")
