#!/usr/bin/env python3
"""First difference between RTL and gate bus traces.
Line: <n> <cycle> <instr> <addr> <wstrb> <wdata> <rdata>"""
import sys, itertools, collections
ctx = collections.deque(maxlen=6); first_data = None; n = 0
with open(sys.argv[1]) as fa, open(sys.argv[2]) as fb:
    for la, lb in itertools.zip_longest(fa, fb):
        n += 1
        if lb is None:
            print(f'GATE trace ENDED after {n-1} transfers while RTL continues -> gate run stalls here')
            for l in ctx: print('   ok  ', l)
            print('   next RTL transfer:', la.strip()); break
        if la is None:
            print(f'RTL trace ended after {n-1} transfers, gate continues'); break
        a, b = la.split(), lb.split()
        if first_data is None and a != b: first_data = (n, la.strip(), lb.strip())
        if a[1:5] != b[1:5]:
            print(f'FIRST CONTROL DIVERGENCE at transfer #{n} (cycle/instr/addr/wstrb)')
            for l in ctx: print('   ok  ', l)
            print('   RTL :', la.strip()); print('   GATE:', lb.strip()); break
        ctx.append(la.strip())
    else:
        print('traces identical')
if first_data:
    print(f'first DATA difference at transfer #{first_data[0]}:\n   RTL : {first_data[1]}\n   GATE: {first_data[2]}')
