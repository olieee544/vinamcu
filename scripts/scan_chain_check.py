#!/usr/bin/env python3
"""
VinaMCU Phase 4: independent scan-chain trace (shift-mode connectivity).

Input : Yosys JSON of the scan netlist with REAL liberty cell functions, flattened, with
        test_mode=1 and scan_en=1 tied and constants propagated (opt). In that netlist the
        sdf next_state "(D&!SCE)|(SCD&SCE)" has collapsed to SCD, so every flip-flop's D pin
        must be driven (through buffers only, no inversion) by the previous flip-flop's Q.
Checks: each scan_in reaches its scan_out through exactly the cells listed in the chain
        definition file, in order; every cell on a chain is clocked by that chain's clock port
        with the expected edge; every flip-flop of the design is on exactly one chain.
This does NOT reuse the insertion script's data structures -> it really checks the netlist.
"""
import json, re, sys, argparse
from collections import defaultdict
ap = argparse.ArgumentParser()
ap.add_argument('--json', required=True); ap.add_argument('--chains', required=True)
ap.add_argument('--report', required=True); ap.add_argument('--top', default='vinamcu_top')
a = ap.parse_args()
m = json.load(open(a.json))['modules'][a.top]
CLK = {'sys': 'sys_clk', 'rtc': 'rtc_clk', 'tck': 'tck'}

port_of = {}
for pn, p in m['ports'].items():
    for i, b in enumerate(p['bits']):
        if isinstance(b, int): port_of[b] = (pn, i)
port_bits = {pn: p['bits'] for pn, p in m['ports'].items()}
drv, ffs = {}, {}
for cn, c in m['cells'].items():
    pd = c.get('port_directions', {})
    for pin, bits in c['connections'].items():
        if pd.get(pin) == 'output':
            for b in bits:
                if isinstance(b, int): drv[b] = (cn, c)
    if c['type'].startswith('$_DFF') or c['type'].startswith('$_SDFF') or c['type'].startswith('$_ALDFF'):
        ffs[cn] = c
q_to_ff = {c['connections']['Q'][0]: cn for cn, c in ffs.items()}
def owner(cn):   # '$flatten\u_cpu.\_19082_.$auto$...' or 'u_cpu._19082_.$auto' -> u_cpu._19082_
    s = cn.replace('$flatten', '').replace('\\', '')
    s = s.split('.$auto')[0].split('.$')[0]
    return s[4:] if s.startswith('dut.') else s           # wrapper instance prefix

def back(b):
    """follow BUF (no inversion allowed) back to a FF Q or a port; returns ('ff',name)/('port',name,i)/('x',why)"""
    for _ in range(64):
        if not isinstance(b, int): return ('x', f'constant {b}')
        if b in q_to_ff: return ('ff', q_to_ff[b])
        if b in port_of: return ('port',) + port_of[b]
        if b not in drv: return ('x', 'undriven')
        cn, c = drv[b]
        if c['type'] == '$_BUF_': b = c['connections']['A'][0]; continue
        return ('x', f'driven by {c["type"]} ({cn}) -> not a pure shift path')
    return ('x', 'loop')

# chain definition
chains, cur = [], None
for line in open(a.chains):
    if line.startswith('#') or not line.strip(): continue
    if line.startswith('CHAIN'):
        _, name, dom, si, so, n = line.split()[:6]
        cur = {'name': name, 'dom': dom, 'si': si, 'so': so, 'n': int(n), 'cells': []}; chains.append(cur)
    else: cur['cells'].append(line.strip())
def pbit(ref):
    pn, i = re.match(r'(\w+)\[(\d+)\]', ref).groups(); return port_bits[pn][int(i)]

by_owner = defaultdict(list)
for cn in ffs: by_owner[owner(cn)].append(cn)
errors, ok, negs = [], 0, {}
on_chain = set()
for ch in chains:
    exp = ch['cells']; got = []
    # walk backwards from scan_out
    src = back(pbit(ch['so']))
    while src[0] == 'ff':
        cn = src[1]; got.append(cn); on_chain.add(cn)
        if len(got) > ch['n'] + 5: break
        src = back(ffs[cn]['connections']['D'][0])
    got.reverse()
    head_ok = src[0] == 'port' and f'{src[1]}[{src[2]}]' == ch['si']
    got_o = [owner(x) for x in got]
    if not head_ok: errors.append(f'{ch["name"]}: head is {src}, expected {ch["si"]}')
    if got_o != exp:
        k = next((i for i, (x, y) in enumerate(zip(got_o, exp)) if x != y), min(len(got_o), len(exp)))
        errors.append(f'{ch["name"]}: traced {len(got_o)} cells, expected {len(exp)}; first mismatch at #{k}: '
                      f'traced={got_o[k] if k < len(got_o) else None} expected={exp[k] if k < len(exp) else None}')
    # clock check: clock pin must come from this chain's clock port (buffers / inverters allowed);
    # effective edge = FF polarity xor number of inversions. Negative-edge cells must come first.
    seen_pos = False
    for cn in got:
        c = ffs[cn]; b = c['connections']['C'][0]; inv = False
        for _ in range(64):
            if b in port_of or b not in drv: break
            dc = drv[b][1]
            if dc['type'] in ('$_BUF_', '$_NOT_'):
                inv ^= dc['type'] == '$_NOT_'; b = dc['connections']['A'][0]
            else: break
        if not (b in port_of and port_of[b][0] == CLK[ch['dom']]):
            errors.append(f'{ch["name"]}: {owner(cn)} clock not from {CLK[ch["dom"]]}'); break
        pos_cell = c['type'].startswith('$_DFF_P') or c['type'].startswith('$_SDFF_P')
        neg = pos_cell == inv
        if neg and seen_pos:
            errors.append(f'{ch["name"]}: negative-edge {owner(cn)} after a positive-edge cell (shoot-through)'); break
        seen_pos |= not neg
        if neg: negs[ch['name']] = negs.get(ch['name'], 0) + 1
    if head_ok and got_o == exp: ok += 1
missing = [owner(cn) for cn in ffs if cn not in on_chain]
if missing: errors.append(f'{len(missing)} flip-flops not on any chain, e.g. {missing[:5]}')

with open(a.report, 'w') as f:
    f.write('VinaMCU scan chain trace (test_mode=1, scan_en=1, real liberty functions)\n' + '=' * 60 + '\n')
    for ch in chains: f.write(f'  {ch["name"]:6s} {ch["si"]:16s} -> {ch["so"]:17s} length {ch["n"]:4d}  negedge {negs.get(ch["name"], 0)}\n')
    f.write(f'\nChains traced OK: {ok}/{len(chains)}   flip-flops: {len(ffs)}   on chains: {len(on_chain)}\n')
    f.write(f'Errors: {len(errors)}\n' + ''.join(f'  {e}\n' for e in errors[:30]))
    f.write(f'=== SCAN CHAIN TRACE: {"PASSED" if not errors else "FAILED"} ===\n')
print(open(a.report).read()); sys.exit(1 if errors else 0)
