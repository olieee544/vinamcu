#!/usr/bin/env python3
"""
Phase 5.2: read the patterns written by `quaigh atpg` (Atalanta-style .test; parsed defensively),
fill X, compute expected responses with benchsim (independent of quaigh), cross-check quaigh's own
responses if present, estimate stuck-at coverage by sampled fault simulation, and write the
tester data used by gen_atpg_tb.py:
  atpg/patterns.txt   readable: pattern -> PI bits, per-chain load, per-chain expected unload, PO
  atpg/tb_{pi,ld,ex,mk,po}.mem   $readmemb data (one line per pattern)
Usage: atpg_patterns.py <quaigh.test> <bench> <map.json> <outdir> [--fsim N] [--seed S]
"""
import json, re, sys, random, argparse, os
sys.path.insert(0, os.path.dirname(__file__))
from benchsim import Bench
ap = argparse.ArgumentParser(); ap.add_argument('test'); ap.add_argument('bench'); ap.add_argument('map'); ap.add_argument('out')
ap.add_argument('--fsim', type=int, default=3000); ap.add_argument('--seed', type=int, default=1)
a = ap.parse_args()
b = Bench(a.bench); mp = json.load(open(a.map))
nin, nout = len(b.inputs), len(b.outputs)
assert [i['name'] for i in mp['inputs']] == b.inputs, 'map/bench input order mismatch'

# ---------------- parse quaigh/Atalanta patterns ----------------
pats, qresp, raw = [], [], open(a.test).read().splitlines()
tok = re.compile(r'^[01xX-]+$')
for line in raw:
    s = line.strip()
    if not s or s[0] in '*#': continue
    s = re.sub(r'^\s*\d+\s*:\s*', '', s)                 # "  12: <in> <out>"
    t = s.split()
    if len(t) == 1 and len(t[0]) > nin and tok.match(t[0]) and len(t[0]) == nin + nout:
        t = [t[0][:nin], t[0][nin:]]
    ins = [x for x in t if tok.match(x) and len(x) == nin]
    if not ins: continue
    pats.append(ins[0]); rest = [x for x in t[t.index(ins[0]) + 1:] if tok.match(x) and len(x) == nout]
    qresp.append(rest[0] if rest else None)
if not pats:
    print('ERROR: no pattern line of', nin, 'bits found in', a.test, '- first lines:'); [print('   |', l[:160]) for l in raw[:12]]
    sys.exit(1)
rng = random.Random(a.seed); nx = 0
filled = []
for p in pats:
    q = []
    for ch in p:
        if ch in '01': q.append(ch)
        else: q.append(rng.choice('01')); nx += 1
    filled.append(''.join(q))
resp = b.responses(filled)
# quaigh response cross-check (only if quaigh wrote responses)
agree = dis = 0
for p, (q, r) in enumerate(zip(qresp, resp)):
    if q is None: continue
    for k in range(nout):
        if q[k] in '01' and pats[p].count('x') + pats[p].count('X') + pats[p].count('-') == 0:
            if q[k] == r[k]: agree += 1
            else: dis += 1

# ---------------- tester data ----------------
outs = mp['outputs']; po_pos = [k for k, o in enumerate(outs) if o['kind'] == 'PO']
ppo_pos = [k for k, o in enumerate(outs) if o['kind'] == 'PPO']
pi_pos = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PI']
ppi_pos = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PPI']
masked = {k for k in ppo_pos if outs[k]['mask']}
os.makedirs(a.out, exist_ok=True)
w = lambda f, lines: open(os.path.join(a.out, f), 'w').write('\n'.join(lines) + '\n')
w('tb_pi.mem', [''.join(p[k] for k in pi_pos) for p in filled])
w('tb_ld.mem', [''.join(p[k] for k in ppi_pos) for p in filled])
w('tb_ex.mem', [''.join('0' if k in masked else r[k] for k in ppo_pos) for r in resp])
w('tb_mk.mem', [''.join('1' if k in masked else '0' for k in ppo_pos)] * len(resp))
w('tb_po.mem', [''.join(r[k] for k in po_pos) for r in resp])
json.dump({'npat': len(filled), 'pi': [mp['inputs'][k]['ref'] for k in pi_pos],
           'po': [outs[k]['ref'] for k in po_pos], 'chains': mp['chains']},
          open(os.path.join(a.out, 'tb_meta.json'), 'w'), indent=0)
with open(os.path.join(a.out, 'patterns.txt'), 'w') as f:
    f.write('# VinaMCU stuck-at scan patterns (full scan). Per pattern: PI values, chain load (scan_in side first),\n'
            '# expected chain unload after capture (scan_in side first, X = masked), expected PO before capture.\n')
    f.write('# PI order: ' + ' '.join(mp['inputs'][k]['ref'] for k in pi_pos) + '\n')
    off = 0; ch_off = []
    for ch in mp['chains']: ch_off.append((ch['name'], off, len(ch['cells']))); off += len(ch['cells'])
    for p, (s, r) in enumerate(zip(filled, resp)):
        f.write(f'PATTERN {p}\n  PI   {"".join(s[k] for k in pi_pos)}\n')
        ld = ''.join(s[k] for k in ppi_pos); ex = ''.join('X' if k in masked else r[k] for k in ppo_pos)
        for nm, o, n in ch_off: f.write(f'  LOAD   {nm:5s} {ld[o:o + n]}\n')
        for nm, o, n in ch_off: f.write(f'  UNLOAD {nm:5s} {ex[o:o + n]}\n')
        f.write(f'  PO   {"".join(r[k] for k in po_pos)}\n')

# ---------------- independent coverage estimate ----------------
observe = set(range(nout)) - masked
det, nf, undet = b.fault_sim_sample(filled, a.fsim, seed=a.seed, observe=observe) if a.fsim else (0, 0, [])
smax = max(len(c['cells']) for c in mp['chains'])
print('VinaMCU ATPG pattern report (stuck-at, full scan)\n' + '=' * 60)
print(f'Patterns: {len(filled)}   X bits filled: {nx}   inputs {nin}  outputs {nout} (masked PPO {len(masked)})')
if agree + dis: print(f'quaigh responses vs benchsim: agree {agree}  disagree {dis}')
else: print('quaigh responses: not present in pattern file (expected values computed by benchsim)')
if nf:
    cov = 100.0 * det / nf; err = 196.0 * (cov / 100 * (1 - cov / 100) / nf) ** 0.5
    print(f'Sampled stuck-at coverage (benchsim, {nf} faults on {nf // 2} random sites): {cov:.2f} % (+/- {err:.2f} % @95 %)')
print(f'Test time: {len(filled)} x ({smax} shift + 1 capture) + {smax} = {len(filled) * (smax + 1) + smax} tester cycles')
if dis: print('=== ATPG PATTERNS: FAILED (quaigh/benchsim response mismatch) ==='); sys.exit(1)
print('=== ATPG PATTERNS: WRITTEN ===')
