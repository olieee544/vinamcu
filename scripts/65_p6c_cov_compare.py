#!/usr/bin/env python3
"""Phase 6C: compare Phase-5E baseline results with the re-run on the MBIST top.
usage: 65_p6c_cov_compare.py <baseline_dir> <new_dir> [tolerance_points]
Reads every report listed below that exists in BOTH trees, prints the fault universe / FC / TC / pattern lines side by side and
fails when a FC or TC value dropped by more than the tolerance (default 0.50 percentage points).
A larger fault universe is expected (MBIST adds ~1.2k flops of logic) and is reported, not failed."""
import re, sys, os
base, new = sys.argv[1], sys.argv[2]; tol = float(sys.argv[3]) if len(sys.argv) > 3 else 0.5
FILES = ['atpg/19_patterns.rpt', 'reports/phase5e_summary.rpt', 'atpg32/edt/edt_report.rpt', 'atpg32/edt_base/edt_report.rpt']
extra = []
for root in (base, new):
    for d in ('atpg', 'atpg32', 'atpg32/edt', 'atpg32/edt_b', 'atpg32/edt_base', 'reports'):
        p = os.path.join(root, d)
        if os.path.isdir(p):
            for f in os.listdir(p):
                if f.endswith('.rpt') and re.search(r'edt|atpg|classif|tdf|tpi|summary|pattern', f): extra.append(os.path.join(d, f))
FILES = sorted(set(FILES + extra))
KEY = re.compile(r'(Fault universe|FC\s*=|TC\s*=|[Cc]overage|untestable|[Pp]atterns?\b)')
NUM = re.compile(r'\b(FC|TC)\s*=\s*([\d.]+)\s*%')
ROW = re.compile(r'^\s*(.*?\S)\s+(\d+)\s+([\d.]+)\s+([\d.]+|-)\s+\d+\s+\d+\s*$')      # table row: label patterns FC TC cyc/pat tester cycles
def rows(path):
    r = {}
    for l in open(path, errors='replace'):
        m = ROW.match(l)
        if m: r[m.group(1)] = (int(m.group(2)), float(m.group(3)), None if m.group(4) == '-' else float(m.group(4)))
    return r
bad = 0; seen = 0
for rel in FILES:
    pb, pn = os.path.join(base, rel), os.path.join(new, rel)
    if not (os.path.isfile(pb) and os.path.isfile(pn)): continue
    lb = [l.rstrip() for l in open(pb, errors='replace') if KEY.search(l)][:12]
    ln = [l.rstrip() for l in open(pn, errors='replace') if KEY.search(l)][:12]
    if not lb and not ln: continue
    seen += 1
    print(f'\n##### {rel}'); print('  baseline:'); [print('    ' + l[:170]) for l in lb]; print('  new     :'); [print('    ' + l[:170]) for l in ln]
    for (kb, vb), (kn, vn) in zip(NUM.findall(' '.join(lb)), NUM.findall(' '.join(ln))):
        d = float(vn) - float(vb)
        flag = 'DROP' if d < -tol else 'ok'
        print(f'    {kb}: {vb} -> {vn}  ({d:+.2f} points)  [{flag}]')
        if d < -tol: bad += 1
    rb, rn = rows(pb), rows(pn)
    for lab in rb:
        if lab not in rn: print(f'    [row missing in new run] {lab}'); continue
        (pb_, fb, tb), (pn_, fn, tn) = rb[lab], rn[lab]
        for nm, vb, vn in (('FC', fb, fn), ('TC', tb, tn)):
            if vb is None or vn is None: continue
            d = vn - vb; flag = 'DROP' if d < -tol else 'ok'
            print(f'    {lab[:44]:44s} {nm}: {vb} -> {vn} ({d:+.2f} points) [{flag}]')
            if d < -tol: bad += 1
        print(f'    {lab[:44]:44s} patterns: {pb_} -> {pn_} ({pn_ - pb_:+d})')
if seen == 0: print('no comparable report found in both trees (run the Phase 5 stages first)'); sys.exit(2)
print(f'\n=== P6C COVERAGE COMPARE: {"PASSED" if bad == 0 else "FAILED (%d value(s) dropped more than %.2f points)" % (bad, tol)} ===')
sys.exit(1 if bad else 0)
