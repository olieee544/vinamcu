#!/usr/bin/env python3
"""
VinaMCU Phase 4.1-4.3: mux-D scan insertion on the flattened sky130 netlist (Yosys JSON).

What it does
  1. Replaces every flip-flop by its sky130 scan equivalent (same pins + SCD/SCE):
       dfxtp_N -> sdfxtp_N   dfrtp_N -> sdfrtp_N   dfstp_N -> sdfstp_N   dfrtn_N -> sdfrtn_N
  2. Groups flip-flops by clock domain (clock pin traced back to a top-level clock port).
     One chain group per domain -> no clock-domain crossing inside a chain -> no lockup latch.
  3. Balances each domain into N chains (sys_clk: --sys-chains, rtc_clk: --rtc-chains, tck: 1).
     Inside a chain: negative-edge flops FIRST, then positive-edge flops
     (neg->pos is a safe hand-off in one cycle; pos->neg would shoot through).
  4. Stitches SCD: first cell <- scan_in port, next cell <- Q of previous cell,
     scan_out port <- Q of last cell. SCE of every cell <- scan_en_int = scan_en & test_mode
     (functional mode cannot enter shift even if the scan_en pin floats).
  5. Writes the stitched JSON and a chain definition file (cell order per chain).
Cell names and Q nets are unchanged -> LEC pre/post scan matches registers by name.
"""
import json, re, sys, argparse
from collections import defaultdict

ap = argparse.ArgumentParser()
ap.add_argument('--in', dest='inp', required=True)
ap.add_argument('--out', required=True)
ap.add_argument('--chains', required=True)
ap.add_argument('--report', required=True)
ap.add_argument('--top', default='vinamcu_top')
ap.add_argument('--sys-chains', type=int, default=8)
ap.add_argument('--rtc-chains', type=int, default=1)
a = ap.parse_args()

d = json.load(open(a.inp)); m = d['modules'][a.top]
SCAN = {'dfxtp': 'sdfxtp', 'dfrtp': 'sdfrtp', 'dfstp': 'sdfstp', 'dfrtn': 'sdfrtn'}
FF_RE = re.compile(r'^sky130_fd_sc_hd__(dfxtp|dfrtp|dfstp|dfrtn)_(\d+)$')
CLOCKS = {'sys_clk': 'sys', 'rtc_clk': 'rtc', 'tck': 'tck'}

# ---------------- net helpers ----------------
next_bit = 1 + max(b for w in m['netnames'].values() for b in w['bits'] if isinstance(b, int))
def new_bit():
    global next_bit
    next_bit += 1; return next_bit - 1
port_of = {}
for pn, p in m['ports'].items():
    for i, b in enumerate(p['bits']):
        if isinstance(b, int): port_of[b] = (pn, i)
driver = {}
for cn, c in m['cells'].items():
    for pin, bits in c['connections'].items():
        if c.get('port_directions', {}).get(pin) == 'output':
            for b in bits:
                if isinstance(b, int): driver[b] = (cn, c)

def trace_clock(b):
    """follow buffers / inverters back to a port; return (port, inverted) or (None, None)"""
    inv = False
    for _ in range(64):
        if b in port_of: return port_of[b][0], inv
        if b not in driver: return None, None
        cn, c = driver[b]; t = c['type']
        if re.search(r'__(c?lk)?buf|__buf_', t): b = c['connections']['A'][0]; continue
        if re.search(r'__(clk)?inv', t): inv = not inv; b = c['connections']['A'][0]; continue
        return None, None
    return None, None

def add_port(name, direction, width):
    bits = [new_bit() for _ in range(width)]
    m['ports'][name] = {'direction': direction, 'bits': bits}
    m['netnames'][name] = {'hide_name': 0, 'bits': bits, 'attributes': {}}
    return bits

# ---------------- 1+2: classify flip-flops ----------------
groups = defaultdict(list); skipped = []; ntype = defaultdict(int)
for cn in sorted(m['cells']):
    c = m['cells'][cn]; mm = FF_RE.match(c['type'])
    if not mm: continue
    base, drv = mm.groups()
    is_neg = base == 'dfrtn'
    ck = c['connections']['CLK_N' if is_neg else 'CLK'][0]
    port, inv = trace_clock(ck)
    if port not in CLOCKS:
        skipped.append((cn, c['type'], f'clock not traced to a clock port ({port})')); continue
    neg = is_neg ^ bool(inv)
    groups[CLOCKS[port]].append((cn, neg))
    ntype[c['type']] += 1

# ---------------- 3: build chains ----------------
def split(lst, n):
    n = max(1, min(n, len(lst))); k, r = divmod(len(lst), n); out, i = [], 0
    for j in range(n):
        s = k + (1 if j < r else 0); out.append(lst[i:i + s]); i += s
    return out
plan = []   # (domain, index, [cells])
for dom, n in (('sys', a.sys_chains), ('rtc', a.rtc_chains), ('tck', 1)):
    cells = groups.get(dom, [])
    if not cells: continue
    for i, ch in enumerate(split(cells, n)):
        ch = [c for c, neg in ch if neg] + [c for c, neg in ch if not neg]   # neg-edge first
        plan.append((dom, i, ch))

# ---------------- ports ----------------
tm_bits = m['ports']['test_mode']['bits']
se_pin = add_port('scan_en', 'input', 1)[0]
width = {dom: sum(1 for p in plan if p[0] == dom) for dom in ('sys', 'rtc', 'tck')}
si = {dom: add_port(f'scan_in_{dom}', 'input', w) for dom, w in width.items() if w}
so = {dom: add_port(f'scan_out_{dom}', 'output', w) for dom, w in width.items() if w}

# scan_en_int = scan_en & test_mode
se_int = new_bit()
m['netnames']['scan_en_int'] = {'hide_name': 0, 'bits': [se_int], 'attributes': {}}
m['cells']['u_dft_scan_en_and'] = {
    'hide_name': 0, 'type': 'sky130_fd_sc_hd__and2_1', 'parameters': {}, 'attributes': {},
    'port_directions': {'A': 'input', 'B': 'input', 'X': 'output'},
    'connections': {'A': [se_pin], 'B': [tm_bits[0]], 'X': [se_int]}}

# ---------------- 4: replace + stitch ----------------
lines = ['# VinaMCU scan chain definition (generated by scripts/scan_insert.py)',
         '# CHAIN name domain scan_in scan_out length negedge_at_head  (shift latency = length - (negedge>0))', '#   then one cell per line, scan_in side first']
for dom, idx, cells in plan:
    prev = si[dom][idx]
    nneg = sum(1 for cn in cells if m['cells'][cn]['type'].startswith('sky130_fd_sc_hd__dfrtn'))
    lines.append(f'CHAIN {dom}{idx} {dom} scan_in_{dom}[{idx}] scan_out_{dom}[{idx}] {len(cells)} {nneg}')
    for cn in cells:
        c = m['cells'][cn]; base, drv = FF_RE.match(c['type']).groups()
        c['type'] = f'sky130_fd_sc_hd__{SCAN[base]}_{drv}'
        c['connections']['SCD'] = [prev]; c['connections']['SCE'] = [se_int]
        c['port_directions']['SCD'] = 'input'; c['port_directions']['SCE'] = 'input'
        prev = c['connections']['Q'][0]
        lines.append(f'  {cn}')
    # scan_out port bit: drive it with a buffer from the last Q (keeps port bit distinct)
    m['cells'][f'u_dft_so_buf_{dom}{idx}'] = {
        'hide_name': 0, 'type': 'sky130_fd_sc_hd__buf_1', 'parameters': {}, 'attributes': {},
        'port_directions': {'A': 'input', 'X': 'output'},
        'connections': {'A': [prev], 'X': [so[dom][idx]]}}

d['modules'] = {a.top: m}          # cell/macro definitions come from liberty + macros_bb.v
json.dump(d, open(a.out, 'w'))
open(a.chains, 'w').write('\n'.join(lines) + '\n')

tot = sum(len(c) for _, _, c in plan)
with open(a.report, 'w') as f:
    f.write('VinaMCU scan insertion report\n' + '=' * 60 + '\n')
    f.write(f'Scan flip-flops : {tot}   Non-scan : {len(skipped)}   '
            f'Coverage : {100.0 * tot / max(1, tot + len(skipped)):.2f} %\n')
    f.write('Replaced cell types:\n')
    for t, n in sorted(ntype.items()): f.write(f'  {t:28s} -> {t.replace("__d", "__sd"):30s} {n:5d}\n')
    f.write('\nChains (negative-edge flops placed first):\n')
    for dom, idx, cells in plan:
        nneg = sum(1 for cn in cells if m['cells'][cn]['type'].startswith('sky130_fd_sc_hd__sdfrtn'))
        f.write(f'  {dom}{idx:<3d} domain={dom:4s} length={len(cells):5d}  negedge={nneg}\n')
    f.write(f'\nTest ports added: scan_en, ' + ', '.join(f'scan_in_{k}[{w-1}:0]/scan_out_{k}[{w-1}:0]'
            for k, w in width.items() if w) + '\n')
    f.write('SCE = scan_en & test_mode (cell u_dft_scan_en_and)\n')
    if skipped:
        f.write('\nNON-SCAN flip-flops:\n')
        for s in skipped: f.write(f'  {s[0]} {s[1]}: {s[2]}\n')
print(open(a.report).read())
sys.exit(1 if skipped else 0)
