#!/usr/bin/env python3
"""
Phase 5.1: Yosys JSON (flattened, test-mode constants applied, FFs kept) -> full-scan combinational
ATPG model in ISCAS .bench (gates: AND OR XOR NOT BUF VSS VDD, as emitted by nl2bench for quaigh).

  scan FF  Q  -> pseudo primary input  (PPI)       scan FF D -> pseudo primary output (PPO)
  liberty ff(IQ,IQ_N) gives 2 Yosys FFs per cell: the IQ one is kept, IQ_N dropped.
  negative-edge cells (clock through an inverter) are flagged: in a single capture pulse they
  capture AFTER the positive-edge cells -> their PPO is masked (X) when patterns are applied.
Writes <map.json>: ordered inputs/outputs with their meaning (pin bit or scan cell) for
pattern translation (atpg_patterns.py) and the tester testbench.
"""
import json, re, sys
from collections import defaultdict, Counter
js, chains_f, bench_f, map_f = sys.argv[1:5]
m = json.load(open(js))['modules']['chk_top']
CLOCKS = {'sys_clk', 'rtc_clk', 'tck'}

# ---------------- chains: scan cell order ----------------
chains, cell_chain = [], {}
for l in open(chains_f):
    if l.startswith('CHAIN'):
        f = l.split(); chains.append({'name': f[1], 'dom': f[2], 'si': f[3], 'so': f[4], 'cells': []})
    elif l.strip() and not l.startswith('#') and chains:
        cell_chain[l.strip()] = (len(chains) - 1, len(chains[-1]['cells'])); chains[-1]['cells'].append(l.strip())

# ---------------- netlist ----------------
drv, loads = {}, defaultdict(int)
for cn, c in m['cells'].items():
    for p, bits in c['connections'].items():
        d = c['port_directions'][p]
        for b in bits:
            if not isinstance(b, int): continue
            if d == 'output': drv[b] = cn
            else: loads[b] += 1
pi_bit, po_bits = {}, []
for pn, p in m['ports'].items():
    for i, b in enumerate(p['bits']):
        nm = pn if len(p['bits']) == 1 else f'{pn}[{i}]'
        if p['direction'] == 'input': pi_bit[b] = nm
        else: po_bits.append((nm, b))
for _, b in po_bits:
    if isinstance(b, int): loads[b] += 1

# ---------------- flip-flops -> scan cells ----------------
inst_re = re.compile(r'^\$flatten\\dut\.\\?(.+?)\.\$auto\$liberty\.cc:\d+:create_ff\$(\d+)$')
per_inst = defaultdict(list)
for cn, c in m['cells'].items():
    if 'DFF' not in c['type']: continue
    mm = inst_re.match(cn)
    if not mm: sys.exit(f'ERROR: unexpected FF cell name {cn}')
    per_inst[mm.group(1).rstrip()].append((int(mm.group(2)), cn, c))
ffs = {}            # inst -> (Q bit, D bit, negedge)
for inst, lst in per_inst.items():
    lst.sort()
    used = [x for x in lst if loads.get(x[2]['connections']['Q'][0], 0) > 0]
    _, cn, c = (used or lst)[0]                       # IQ (lowest id / the one with loads)
    if len(used) > 1: sys.exit(f'ERROR: both IQ and IQ_N of {inst} are used')
    ty = c['type']; mt = re.match(r'^\$_DFF_([PN])([PN])?([01])?_$', ty)
    if not mt: sys.exit(f'ERROR: {inst}: unsupported FF type {ty}')
    if mt.group(2):                                    # async set/reset must be constant-inactive
        r = c['connections']['R'][0]; inactive = '0' if mt.group(2) == 'P' else '1'
        if r != inactive: sys.exit(f'ERROR: {inst}: async {"set" if mt.group(3) == "1" else "reset"} pin '
                                   f'is {r!r}, not constant-inactive in test mode (DFT-03)')
    clk = c['connections']['C'][0]; neg = mt.group(1) == 'N'
    if clk not in pi_bit:                              # clock through inverter(s) -> negedge cell
        k = 0
        while clk not in pi_bit and k < 4:
            g = m['cells'][drv[clk]]
            if g['type'] != '$_NOT_' and g['type'] != '$_BUF_': sys.exit(f'ERROR: {inst}: clock not from a port')
            neg ^= g['type'] == '$_NOT_'; clk = g['connections']['A'][0]; k += 1
    if pi_bit.get(clk) not in CLOCKS: sys.exit(f'ERROR: {inst}: clock {pi_bit.get(clk)} is not a clock port')
    ffs[inst] = (c['connections']['Q'][0], c['connections']['D'][0], neg)
    for x in lst:                                      # remove both FF cells from the comb network
        for b in x[2]['connections']['Q']: drv.pop(b, None)
missing = [x for x in cell_chain if x not in ffs]; extra = [x for x in ffs if x not in cell_chain]
if missing or extra: sys.exit(f'ERROR: chain/netlist mismatch: missing {missing[:3]} extra {extra[:3]}')

# ---------------- combinational gates ----------------
name = {}
def nm(b):
    if b == '0': return 'c0'
    if b == '1': return 'c1'
    if b in ('x', 'z'): sys.exit('ERROR: X/Z constant inside the test-mode logic (unbounded X source)')
    return name.setdefault(b, f'n{b}')
gates, tmp = [], [0]
def t():
    tmp[0] += 1; return f't{tmp[0]}'
GT = {'$_AND_': 'AND', '$_OR_': 'OR', '$_XOR_': 'XOR', '$_NOT_': 'NOT', '$_BUF_': 'BUF'}
for cn, c in m['cells'].items():
    ty = c['type']
    if 'DFF' in ty: continue
    con = c['connections']; ins = lambda p: nm(con[p][0])
    outp = [p for p, d in c['port_directions'].items() if d == 'output'][0]
    y = nm(con[outp][0])
    if ty in GT:   gates.append((y, GT[ty], [ins(p) for p in ('A', 'B') if p in con]))
    elif ty == '$_NAND_': a = t(); gates += [(a, 'AND', [ins('A'), ins('B')]), (y, 'NOT', [a])]
    elif ty == '$_NOR_':  a = t(); gates += [(a, 'OR', [ins('A'), ins('B')]), (y, 'NOT', [a])]
    elif ty == '$_XNOR_': a = t(); gates += [(a, 'XOR', [ins('A'), ins('B')]), (y, 'NOT', [a])]
    elif ty == '$_ANDNOT_': a = t(); gates += [(a, 'NOT', [ins('B')]), (y, 'AND', [ins('A'), a])]
    elif ty == '$_ORNOT_':  a = t(); gates += [(a, 'NOT', [ins('B')]), (y, 'OR', [ins('A'), a])]
    elif ty == '$_MUX_':   # Y = S ? B : A
        s0, a1, a2 = t(), t(), t()
        gates += [(s0, 'NOT', [ins('S')]), (a1, 'AND', [s0, ins('A')]), (a2, 'AND', [ins('S'), ins('B')]),
                  (y, 'OR', [a1, a2])]
    else: sys.exit(f'ERROR: unsupported cell {ty} ({cn})')

# ---------------- I/O ordering ----------------
inputs, outputs = [], []        # (bench name, kind, ref)
for b, pn in sorted(pi_bit.items(), key=lambda x: x[1]):
    if pn.split('[')[0] in CLOCKS: continue
    inputs.append((nm(b), 'PI', pn))
for ch in chains:
    for cell in ch['cells']:
        q, d, neg = ffs[cell]; inputs.append((nm(q), 'PPI', cell))
for pn, b in po_bits: outputs.append((f'po_{len(outputs)}', 'PO', pn, nm(b)))
for ch in chains:
    for cell in ch['cells']:
        q, d, neg = ffs[cell]; outputs.append((f'ppo_{len(outputs)}', 'PPO', cell, nm(d), neg))

# keep only the cone feeding outputs
gdef = {g[0]: g for g in gates}
need, stack = set(), [o[3] for o in outputs]
while stack:
    s = stack.pop()
    if s in need or s not in gdef: continue
    need.add(s); stack += gdef[s][2]
used_const = {x for g in gates if g[0] in need for x in g[2] if x in ('c0', 'c1')} | \
             {o[3] for o in outputs if o[3] in ('c0', 'c1')}
innames = {i[0] for i in inputs}
undriven = {x for g in gates if g[0] in need for x in g[2]} | {o[3] for o in outputs}
undriven -= set(gdef) | innames | {'c0', 'c1'}
if undriven: sys.exit(f'ERROR: {len(undriven)} undriven nets in the cone, e.g. {sorted(undriven)[:5]}')

with open(bench_f, 'w') as f:
    f.write(f'# VinaMCU full-scan ATPG model (generated by atpg_model.py) -- {len(inputs)} inputs, {len(outputs)} outputs\n')
    for i in inputs: f.write(f'INPUT({i[0]})\n')
    for o in outputs: f.write(f'OUTPUT({o[0]})\n')
    for c in sorted(used_const): f.write(f'{c} = {"VSS" if c == "c0" else "VDD"}()\n')
    order, seen = [], set()                       # topological order
    def visit(s):
        st = [(s, 0)]
        while st:
            x, k = st.pop()
            if x in seen or x not in gdef or x not in need: continue
            if k == 0:
                st.append((x, 1)); st += [(y, 0) for y in gdef[x][2] if y not in seen]
            else:
                seen.add(x); order.append(gdef[x])
    for o in outputs: visit(o[3])
    for y, op, a in order: f.write(f'{y} = {op}({", ".join(a)})\n')
    for o in outputs: f.write(f'{o[0]} = BUF({o[3]})\n')
json.dump({'inputs': [{'name': i[0], 'kind': i[1], 'ref': i[2]} for i in inputs],
           'outputs': [{'name': o[0], 'kind': o[1], 'ref': o[2], 'net': o[3], 'mask': bool(o[4]) if len(o) > 4 else False}
                       for o in outputs],
           'chains': chains}, open(map_f, 'w'), indent=0)
neg = sum(1 for v in ffs.values() if v[2])
cnt = Counter(g[1] for g in order)
print('VinaMCU ATPG model (full scan, capture mode, stuck-at)\n' + '=' * 60)
print(f'Primary inputs (non-clock): {sum(1 for i in inputs if i[1] == "PI")}   scan cells (PPI/PPO): {len(ffs)}  (negedge, masked PPO: {neg})')
print(f'Primary outputs: {sum(1 for o in outputs if o[1] == "PO")}   bench gates: {len(order)}  {dict(cnt)}')
print(f'Written: {bench_f}, {map_f}')
