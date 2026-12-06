#!/usr/bin/env python3
"""Summarise the mapped netlist: cell area, FF bits per module/domain, cell mix, unmapped cells."""
import json, sys, re
from collections import Counter, defaultdict
net = json.load(open(sys.argv[1])); kind = sys.argv[3]
area_rpt = open(sys.argv[2]).read()
mods = net['modules']
def leaf_counts(m, mult, acc, ffs, path):
    for cn, c in mods[m]['cells'].items():
        t = c['type']
        if t in mods and not mods[t].get('attributes', {}).get('blackbox'):
            leaf_counts(t, mult, acc, ffs, path + [cn.lstrip('\\')])
        else:
            acc[t] += mult
            if re.search(r'__df', t): ffs[path[0] if path else '(top)'] += mult
top = [m for m, v in mods.items() if v.get('attributes', {}).get('top')][0]
acc, ffs = Counter(), Counter()
leaf_counts(top, 1, acc, ffs, [])
generic = {t: n for t, n in acc.items() if t.startswith('$')}
macros = {t: n for t, n in acc.items() if not t.startswith('$') and 'sky130' not in t}
m = re.findall(r'Chip area for (?:top )?module .*?:\s*([\d.]+)', area_rpt)
print(f'VinaMCU synthesis summary (liberty: {kind})\n' + '=' * 60)
print(f'Std-cell area (top, incl. submodules): {m[-1] if m else "?"} um^2   (macros excluded)')
print(f'Std cells: {sum(n for t, n in acc.items() if "sky130" in t)}   Flip-flops: {sum(ffs.values())}')
print('\nFlip-flops per top-level instance (= future scan cells):')
for k, v in sorted(ffs.items(), key=lambda x: -x[1]): print(f'  {k:12s} {v:5d}')
print('\nFlip-flop cell types:')
for t, n in sorted(acc.items()):
    if '__df' in t: print(f'  {t:28s} {n:5d}')
print('\nTop 12 combinational cells:')
for t, n in Counter({t: n for t, n in acc.items() if 'sky130' in t and '__df' not in t}).most_common(12):
    print(f'  {t:28s} {n:5d}')
print('\nHard macros (blackbox):'); [print(f'  {t:28s} {n:5d}') for t, n in macros.items()]
print(f'\nUnmapped generic cells: {sum(generic.values())}' + (f'  {generic}' if generic else ''))
sys.exit(1 if generic else 0)
