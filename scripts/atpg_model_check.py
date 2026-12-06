#!/usr/bin/env python3
"""Self-check of the ATPG model writer: evaluate the Yosys JSON cell network DIRECTLY (independent
code path: $_MUX_/$_NAND_/... evaluated natively, FF Q forced from the pattern) and compare every
PO/PPO with the .bench simulation for N random patterns. Any difference = converter bug."""
import json, re, sys, random
sys.path.insert(0, __import__('os').path.dirname(__file__))
from benchsim import Bench
js, bench_f, map_f = sys.argv[1:4]; N = int(sys.argv[4]) if len(sys.argv) > 4 else 64
m = json.load(open(js))['modules']['chk_top']; mp = json.load(open(map_f)); b = Bench(bench_f)
rng = random.Random(7); pats = [''.join(rng.choice('01') for _ in b.inputs) for _ in range(N)]
mask = (1 << N) - 1
val = {'0': 0, '1': mask, 'x': 0, 'z': 0}
def word(i): return sum(1 << p for p, s in enumerate(pats) if s[i] == '1')
# inputs: map bench input name -> word ; bench names are n<bit>
for i, inp in enumerate(mp['inputs']):
    val[int(inp['name'][1:])] = word(i)
F = {'$_AND_': lambda a: a['A'] & a['B'], '$_OR_': lambda a: a['A'] | a['B'], '$_XOR_': lambda a: a['A'] ^ a['B'],
     '$_NOT_': lambda a: ~a['A'] & mask, '$_BUF_': lambda a: a['A'], '$_NAND_': lambda a: ~(a['A'] & a['B']) & mask,
     '$_NOR_': lambda a: ~(a['A'] | a['B']) & mask, '$_XNOR_': lambda a: ~(a['A'] ^ a['B']) & mask,
     '$_ANDNOT_': lambda a: a['A'] & ~a['B'] & mask, '$_ORNOT_': lambda a: (a['A'] | ~a['B']) & mask,
     '$_MUX_': lambda a: (a['B'] & a['S']) | (a['A'] & ~a['S'] & mask)}
drv = {}
for cn, c in m['cells'].items():
    if c['type'] in F:
        o = [p for p, d in c['port_directions'].items() if d == 'output'][0]; drv[c['connections'][o][0]] = c
sys.setrecursionlimit(100000)
def get(bit):
    if bit in val: return val[bit]
    st = [bit]
    while st:
        x = st[-1]
        if x in val: st.pop(); continue
        c = drv.get(x)
        if c is None: val[x] = 0; st.pop(); continue
        ins = [c['connections'][p][0] for p, d in c['port_directions'].items() if d == 'input']
        pend = [i for i in ins if i not in val]
        if pend: st += pend; continue
        val[x] = F[c['type']]({p: val[c['connections'][p][0]] for p, d in c['port_directions'].items() if d == 'input'})
        st.pop()
    return val[bit]
ref = b.responses(pats); bad = 0
for k, o in enumerate(mp['outputs']):
    net = o['net']; bit = {'c0': '0', 'c1': '1'}.get(net) or int(net[1:])
    w = get(bit)
    for p in range(N):
        if ((w >> p) & 1) != int(ref[p][k]):
            bad += 1
            if bad <= 5: print(f'  MISMATCH {o["kind"]} {o["ref"]} pattern {p}: json={(w >> p) & 1} bench={ref[p][k]}')
print(f'ATPG model self-check: {len(mp["outputs"])} outputs x {N} patterns, mismatches {bad}')
print(f'=== ATPG MODEL CHECK: {"PASSED" if bad == 0 else "FAILED"} ===')
sys.exit(1 if bad else 0)
