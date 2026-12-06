#!/usr/bin/env python3
"""
Quick structural check of a stitched scan JSON (scan_insert.py / xbound_insert.py output; no Yosys, no liberty).
Independent of scan_insert's data structures: re-reads the chain definition file and re-traces the JSON.
  * every scan flip-flop is in exactly one chain; chain file order == SCD wiring order
  * first SCD = chain scan_in port bit; scan_out port bit driven (through the scan_out buffer) by the LAST Q
  * SCE of every flip-flop = the same net (scan_en & test_mode AND cell)
  * (EDT) chain lengths: sys chains differ by at most 1; max sys chain length reported
Usage: 41_chain_json_check.py <scan.json> <chains> [top]
"""
import json, re, sys
js, chf = sys.argv[1], sys.argv[2]; top = sys.argv[3] if len(sys.argv) > 3 else 'vinamcu_top'
m = json.load(open(js))['modules'][top]
port = {pn: p['bits'] for pn, p in m['ports'].items()}
ch, cur = [], None
for l in open(chf):
    if l.startswith('CHAIN'):
        f = l.split(); cur = {'name': f[1], 'dom': f[2], 'si': f[3], 'so': f[4], 'n': int(f[5]), 'cells': []}; ch.append(cur)
    elif l.strip() and not l.startswith('#') and cur: cur['cells'].append(l.strip())
def bit(pin):
    mm = re.match(r'(\w+)\[(\d+)\]$', pin)
    return port[mm.group(1)][int(mm.group(2))] if mm else port[pin][0]
drv = {}
for cn, c in m['cells'].items():
    for p, bits in c['connections'].items():
        if c['port_directions'].get(p) == 'output':
            for b in bits:
                if isinstance(b, int): drv[b] = (cn, p)
err = []; seen = {}; sce = set()
for c in ch:
    if len(c['cells']) != c['n']: err.append(f'{c["name"]}: header length {c["n"]} != {len(c["cells"])} cells listed')
    prev = bit(c['si'])
    for k, cn in enumerate(c['cells']):
        if cn in seen: err.append(f'{cn} in chains {seen[cn]} and {c["name"]}')
        seen[cn] = c['name']
        cell = m['cells'].get(cn)
        if cell is None: err.append(f'{cn}: missing in netlist'); continue
        if not re.search(r'__sdf(xtp|rtp|stp|rtn)_', cell['type']): err.append(f'{cn}: type {cell["type"]} is not a scan flop')
        if cell['connections']['SCD'][0] != prev: err.append(f'{c["name"]}[{k}] {cn}: SCD not driven by previous cell / scan_in')
        sce.add(cell['connections']['SCE'][0]); prev = cell['connections']['Q'][0]
    so = bit(c['so']); d = drv.get(so)
    if d is None: err.append(f'{c["name"]}: scan_out undriven')
    else:
        buf = m['cells'][d[0]]
        if buf['connections']['A'][0] != prev: err.append(f'{c["name"]}: scan_out buffer not fed by last Q')
allff = [cn for cn, c in m['cells'].items() if re.search(r'__sdf(xtp|rtp|stp|rtn)_', c['type'])]
missing = [x for x in allff if x not in seen]
if missing: err.append(f'{len(missing)} scan flops not on any chain, e.g. {missing[:3]}')
if len(sce) != 1: err.append(f'SCE nets: {len(sce)} (expected 1)')
sysl = [len(c['cells']) for c in ch if c['dom'] == 'sys']
if sysl and max(sysl) - min(sysl) > 1: err.append(f'sys chains unbalanced: {min(sysl)}..{max(sysl)}')
print(f'chains {len(ch)}  scan flops {len(allff)}  on chains {len(seen)}  sys chains {len(sysl)} (len {min(sysl)}..{max(sysl)})  SCE nets {len(sce)}')
for e in err[:10]: print('  ERROR', e)
print(f'=== SCAN JSON CHECK: {"PASSED" if not err else "FAILED (%d)" % len(err)} ===')
sys.exit(1 if err else 0)
