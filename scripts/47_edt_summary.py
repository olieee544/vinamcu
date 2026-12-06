#!/usr/bin/env python3
"""Summary of Phase 5E: EDT run vs the same ATPG engine WITHOUT compression vs Phase 5A (quaigh).
Usage: 47_edt_summary.py <edt dir> <baseline dir> <out file>"""
import re, sys
edt, base, out = sys.argv[1:4]
E = open(f'{edt}/edt_atpg.rpt').read(); B = open(f'{base}/baseline.rpt').read()
num = lambda rx, s: float(re.search(rx, s).group(1).replace(',', ''))
pe = int(num(r'Patterns\s*:\s*(\d+)', E)); pb = int(num(r'Patterns:\s*(\d+)', B))
fce, tce = num(r'FC = ([\d.]+) %', E), num(r'TC = ([\d.]+) %', E); fcb, tcb = num(r'FC = ([\d.]+) %', B), num(r'TC = ([\d.]+) %', B)
T = int(num(r'(\d+) shift edges per pattern', E))
c_edt = pe * (T + 1) + T + 2; c_base8 = pb * (381 + 1) + 381; c_5a = 5649 * 382 + 381
L = ['VinaMCU Phase 5E summary: scan compression (EDT) for the sys_clk domain (stuck-at, 93 160-fault universe)', '=' * 78,
     f'{"":34s}{"patterns":>10s}{"FC %":>8s}{"TC %":>8s}{"cycles/pattern":>16s}{"tester cycles":>16s}',
     f'{"Phase 5A: quaigh, 8 chains":34s}{5649:10d}{97.67:8.2f}{"-":>8s}{382:16d}{c_5a:16d}',
     f'{"same engine, NO compression, 8 ch":34s}{pb:10d}{fcb:8.2f}{tcb:8.2f}{382:16d}{c_base8:16d}',
     f'{"EDT (32 chains, 2 in / 4 out)":34s}{pe:10d}{fce:8.2f}{tce:8.2f}{T + 1:16d}{c_edt:16d}', '',
     f'Pattern count vs the same engine without compression : {pe / pb:5.2f} x   (cost of encoding constraints + compactor)',
     f'Shift cycles per pattern                              : {(T + 1) / 382:5.2f} x   ({T + 1} vs 382)',
     f'Tester cycles, EDT vs uncompressed (same engine)      : {c_base8 / c_edt:5.2f} x fewer',
     f'Tester cycles, EDT vs Phase 5A (quaigh patterns)      : {c_5a / c_edt:5.2f} x fewer   (also includes the better pattern merging of this engine)',
     f'Coverage change due to compression (TC)               : {tce - tcb:+.2f} points']
open(out, 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))
