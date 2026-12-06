#!/usr/bin/env python3
"""(value 'open' leaves an output unconnected)
Write a wrapper 'chk_top' that instantiates vinamcu_top with some inputs tied to constants.
More robust than 'delete -port X; connect -set X' after flatten (that can leave flattened
alias nets of X undriven = X).  Usage: make_tie_wrapper.py <netlist.v> <out.v> name=val ..."""
import re, sys
src = open(sys.argv[1]).read(); out = sys.argv[2]
ties = dict(t.split('=') for t in sys.argv[3:])
i = src.index('module vinamcu_top'); j = src.index(');', i)
body = src[j:j + 200000]
decl = re.findall(r'^\s*(input|output)\s*(\[\d+:\d+\])?\s*([\w$]+)\s*;', body, re.M)
L = ['module chk_top ('] ; ports = [n for _, _, n in decl if n not in ties]
L[0] += ', '.join(ports) + ');'
for d, w, n in decl:
    if n not in ties: L.append(f'  {d} {w or ""} {n};')
L.append('  vinamcu_top dut (' + ', '.join(
    f'.{n}({"" if ties.get(n) == "open" else ties.get(n, n)})' for _, _, n in decl) + ');')
L.append('endmodule')
open(out, 'w').write('\n'.join(L) + '\n'); print(out, 'ties:', ties)
