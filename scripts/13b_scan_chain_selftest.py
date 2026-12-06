#!/usr/bin/env python3
"""Self-test of the scan-chain trace: 3 bugs injected into copies of the scan netlist; each MUST fail."""
import os, re, subprocess, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
NET = os.path.join(ROOT, 'syn', 'vinamcu_top.scan.v'); SRC = open(NET).read()
CH = [l.strip() for l in open(os.path.join(ROOT, 'scan', 'vinamcu_top.chains'))]
def cells_of(name):
    out, on = [], False
    for l in CH:
        if l.startswith('CHAIN'): on = l.split()[1] == name; continue
        if on and l and not l.startswith('#'): out.append(l)
    return out
def inst_block(s, cell):
    k = s.index(f'\\{cell} ') if f'\\{cell} ' in s else s.index(f' {cell} (')
    a = s.rindex('sky130_fd_sc_hd__', 0, k); b = s.index(');', k) + 2
    return a, b
def m_broken(s):            # cell #100 of sys3 takes SCD from scan_in_sys[3] (bypasses 99 cells)
    a, b = inst_block(s, cells_of('sys3')[100]); blk = s[a:b]
    return s[:a] + re.sub(r'\.SCD\([^)]*\)', '.SCD(scan_in_sys[3])', blk) + s[b:]
def m_se_pol(s):            # scan-enable gate becomes NOR (wrong polarity)
    a, b = inst_block(s, 'u_dft_scan_en_and'); blk = s[a:b]
    return s[:a] + blk.replace('sky130_fd_sc_hd__and2_1', 'sky130_fd_sc_hd__nor2_1').replace('.X(', '.Y(') + s[b:]
def m_wrong_clk(s):         # one sys5 cell clocked by rtc_clk
    a, b = inst_block(s, cells_of('sys5')[50]); blk = s[a:b]
    return s[:a] + blk.replace('.CLK(sys_clk)', '.CLK(rtc_clk)') + s[b:]
MUT = [('S1_chain_bypass', m_broken), ('S2_scan_en_polarity', m_se_pol), ('S3_wrong_clock', m_wrong_clk)]
only = sys.argv[1:]
fails = 0
for name, fn in MUT:
    if only and name not in only: continue
    d = os.path.join(ROOT, 'reports', 'chain_mutants', name); os.makedirs(d, exist_ok=True)
    net = os.path.join(d, 'mutant.scan.v'); open(net, 'w').write(fn(SRC))
    r = subprocess.run(['bash', os.path.join(ROOT, 'scripts', '13_scan_chain_check.sh')],
                       env=dict(os.environ, NET=net, OUT=d), capture_output=True, text=True)
    out = r.stdout + r.stderr; caught = r.returncode != 0 and 'FAILED' in out
    first = next((l.strip() for l in out.splitlines() if l.startswith('  ') and ':' in l and 'length' not in l), '')
    print(f'{"[PASS]" if caught else "[FAIL]"} {name:22s} -> {"caught" if caught else "NOT caught"}  {first[:110]}')
    fails += not caught
print(f'=== SCAN CHAIN SELF-TEST: {"PASSED" if not fails else "FAILED"} ===' if not only else '')
sys.exit(1 if fails else 0)
