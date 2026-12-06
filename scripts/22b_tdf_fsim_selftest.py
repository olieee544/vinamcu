#!/usr/bin/env python3
"""Self-test of the LOC model + transition fault simulator: a small 3-cell circuit (2 sys_clk cells,
1 rtc_clk cell, 1 PI) is run through tdf_model.py + tdf_patterns.py, then EVERY response and EVERY
transition fault (first detecting pattern) is recomputed by brute-force cycle simulation."""
import json, os, re, subprocess, sys, tempfile
S = os.path.dirname(os.path.abspath(__file__)); T = tempfile.mkdtemp(prefix='tdf_selftest_')
open(f'{T}/sa.bench', 'w').write('''INPUT(n1)\nINPUT(n2)\nINPUT(n3)\nINPUT(n4)
OUTPUT(po_0)\nOUTPUT(ppo_1)\nOUTPUT(ppo_2)\nOUTPUT(ppo_3)
c1 = VDD()\nn10 = AND(n1, n2)\nt1 = NOT(n3)\nn11 = XOR(n10, t1)\nn12 = OR(n2, n4)\nn13 = AND(n12, c1)
po_0 = BUF(n13)\nppo_1 = BUF(n11)\nppo_2 = BUF(n10)\nppo_3 = BUF(n13)\n''')
json.dump({'inputs': [{'name': 'n1', 'kind': 'PI', 'ref': 'gpio_in[0]'}, {'name': 'n2', 'kind': 'PPI', 'ref': 'c0'},
                      {'name': 'n3', 'kind': 'PPI', 'ref': 'c1'}, {'name': 'n4', 'kind': 'PPI', 'ref': 'r0'}],
           'outputs': [{'name': 'po_0', 'kind': 'PO', 'ref': 'tdo', 'net': 'n13', 'mask': False},
                       {'name': 'ppo_1', 'kind': 'PPO', 'ref': 'c0', 'net': 'n11', 'mask': False},
                       {'name': 'ppo_2', 'kind': 'PPO', 'ref': 'c1', 'net': 'n10', 'mask': False},
                       {'name': 'ppo_3', 'kind': 'PPO', 'ref': 'r0', 'net': 'n13', 'mask': False}],
           'chains': [{'name': 'sys0', 'dom': 'sys', 'si': 'scan_in_sys[0]', 'so': 'scan_out_sys[0]', 'cells': ['c0', 'c1']},
                      {'name': 'rtc0', 'dom': 'rtc', 'si': 'scan_in_rtc[0]', 'so': 'scan_out_rtc[0]', 'cells': ['r0']}]},
          open(f'{T}/sa.map.json', 'w'))
run = lambda *a: subprocess.run([sys.executable, *a], check=True, capture_output=True, text=True)
run(f'{S}/tdf_model.py', f'{T}/sa.bench', f'{T}/sa.map.json', f'{T}/loc.bench', f'{T}/loc.map.json')
run(f'{S}/tdf_patterns.py', f'{T}/loc.bench', f'{T}/loc.map.json', f'{T}/out', '--npat', '32', '--fsim', '100', '--seed', '3')
G = [(m.group(1), m.group(2), [x.strip() for x in m.group(3).split(',') if x.strip()])
     for m in (re.match(r'(\w+) = (\w+)\(([^)]*)\)', l) for l in open(f'{T}/sa.bench')) if m]
def ev(inp, ovr={}):
    v = dict(inp); v.update({k: x for k, x in ovr.items() if k in v})
    for y, op, a in G:
        r = {'VDD': lambda: 1, 'AND': lambda: int(all(v[x] for x in a)), 'OR': lambda: int(any(v[x] for x in a)),
             'XOR': lambda: sum(v[x] for x in a) % 2, 'NOT': lambda: 1 - v[a[0]], 'BUF': lambda: v[a[0]]}[op]()
        v[y] = ovr.get(y, r)
    return v
pis = [l.strip() for l in open(f'{T}/out/tb_pi.mem')]; lds = [l.strip() for l in open(f'{T}/out/tb_ld.mem')]
exs = [l.strip() for l in open(f'{T}/out/tb_ex.mem')]
bad, first = 0, {}
for p, (pi, ld, e) in enumerate(zip(pis, lds, exs)):
    inA = {'n1': int(pi), 'n2': int(ld[0]), 'n3': int(ld[1]), 'n4': int(ld[2])}
    vA = ev(inA); inB = dict(inA, n2=vA['n11'], n3=vA['n10']); vB = ev(inB)
    good = (vB['n11'], vB['n10'], inA['n4'])
    bad += ''.join(map(str, good)) != e
    for s in ('n10', 't1', 'n11', 'n12', 'n13', 'n2', 'n3'):
        for kind, (a0, b1) in (('STR', (0, 1)), ('STF', (1, 0))):
            if vA[s] == a0 and vB[s] == b1:
                fB = ev(inB, {s: a0})
                if (fB['n11'], fB['n10'], inA['n4']) != good: first.setdefault(({'n2': 'PPI:c0', 'n3': 'PPI:c1'}.get(s, s), kind), p)
sim = {(l.split()[0], l.split()[1]): int(l.split()[2]) for l in open(f'{T}/out/tdf_detected.txt') if not l.startswith('#')}
ok = bad == 0 and sim == first
print(f'responses: {len(exs)} patterns, mismatches {bad}   transition faults: brute-force {len(first)} detected, '
      f'simulator {len(sim)} detected, first-pattern agreement {"yes" if sim == first else "NO"}')
print(f'=== TDF FAULT-SIM SELF-TEST: {"PASSED" if ok else "FAILED"} ===')
sys.exit(0 if ok else 1)
