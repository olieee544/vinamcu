#!/usr/bin/env python3
"""SCOAP report of a .bench ATPG model: CC0/CC1/CO distributions and the hardest nets. Usage: scoap_report.py <bench> <out.txt> [map.json]"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import faultlib as F
net = F.Net(sys.argv[1]); cc0, cc1, co = F.scoap(net)
nodes = [i for i in range(net.nin, net.N) if net.op[i] not in F.CONST]
def pct(vals, q):
    v = sorted(x for x in vals if x < F.INF); return v[min(len(v) - 1, int(q * len(v)))] if v else 0
L = ['SCOAP report', '=' * 60, f'nodes {net.N} (inputs {net.nin}, gates {len(nodes)}), observed outputs {len(net.obs)}']
for nm, arr in (('CC0', cc0), ('CC1', cc1), ('CO', co)):
    vals = [arr[i] for i in nodes]
    L.append(f'{nm}: median {pct(vals, .5)}  p90 {pct(vals, .9)}  p99 {pct(vals, .99)}  max {max((x for x in vals if x < F.INF), default=0)}  unreachable {sum(1 for x in vals if x >= F.INF)}')
L += ['', 'Hardest to OBSERVE (largest CO):']
for i in sorted((i for i in nodes if co[i] < F.INF), key=lambda i: -co[i])[:25]: L.append(f'  {net.names[i]:24s} CO {co[i]:6d}  CC0 {cc0[i]:6d}  CC1 {cc1[i]:6d}')
L += ['', 'Hardest to CONTROL (largest max(CC0,CC1)):']
for i in sorted((i for i in nodes if max(cc0[i], cc1[i]) < F.INF), key=lambda i: -max(cc0[i], cc1[i]))[:25]:
    L.append(f'  {net.names[i]:24s} CC0 {cc0[i]:6d}  CC1 {cc1[i]:6d}  CO {co[i]:6d}')
open(sys.argv[2], 'w').write('\n'.join(L) + '\n'); print('\n'.join(L[:8]))
