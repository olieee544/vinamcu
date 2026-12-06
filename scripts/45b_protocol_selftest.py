#!/usr/bin/env python3
"""Self-test of 45_edt_protocol_check.py: flip ONE bit in each tester data file (x stream, expected EDT output, direct load,
expected PO, expected direct-chain output) of a window of patterns; the protocol check MUST fail every time.
Usage: 45b_protocol_selftest.py --bench B --map M --edt C --dir DIR"""
import argparse, os, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ap = argparse.ArgumentParser()
for k in ('bench', 'map', 'edt', 'dir'): ap.add_argument('--' + k, required=True)
a = ap.parse_args(); npat = sum(1 for _ in open(f'{a.dir}/tb_x.mem')); skip = max(0, min(npat // 2, npat - 14)); W = tempfile.mkdtemp(prefix='proto_selftest_')
FILES = ('tb_x.mem', 'tb_eo.mem', 'tb_dl.mem', 'tb_po.mem', 'tb_do.mem', 'tb_pi.mem', 'tb_dm.mem', 'tb_meta.json')
def run():
    r = subprocess.run([sys.executable, f'{HERE}/45_edt_protocol_check.py', '--bench', a.bench, '--map', a.map, '--edt', a.edt,
                        '--dir', W, '--npat', '12', '--skip', str(skip)], capture_output=True, text=True)
    return 'EDT PROTOCOL CHECK: PASSED' in r.stdout, [l.strip() for l in r.stdout.splitlines() if 'MISMATCH' in l][:1]
def restore():
    for f in FILES: shutil.copy(f'{a.dir}/{f}', f'{W}/{f}')
def flip(fn, row, pos):
    L = open(f'{W}/{fn}').read().split('\n'); r = L[row]; i = len(r) - 1 - pos
    L[row] = r[:i] + ('1' if r[i] == '0' else '0') + r[i + 1:]; open(f'{W}/{fn}', 'w').write('\n'.join(L))
restore(); ok, _ = run(); bad = 0
print(('[PASS] ' if ok else '[FAIL] ') + f'golden data window (patterns {skip}..{skip + 11}) passes the protocol check'); bad += not ok
for name, fn, off, pos in (('x stream bit', 'tb_x.mem', 3, 57), ('expected EDT output bit', 'tb_eo.mem', 4, 100), ('direct-chain load bit', 'tb_dl.mem', 2, 30),
                           ('expected PO bit', 'tb_po.mem', 5, 3), ('expected direct-chain output bit', 'tb_do.mem', 4, 10)):
    restore(); flip(fn, skip + off, pos); ok, msg = run()
    print(('[FAIL] ' if ok else '[PASS] ') + f'{name} flipped: ' + ('NOT caught' if ok else 'caught  ' + (msg[0] if msg else ''))); bad += ok
shutil.rmtree(W, ignore_errors=True)
print(f'=== EDT PROTOCOL SELF-TEST: {"PASSED (golden + 5/5 mutants caught)" if not bad else "FAILED"} ===')
sys.exit(1 if bad else 0)
