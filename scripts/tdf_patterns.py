#!/usr/bin/env python3
"""
Phase 5B.2: LOC transition patterns + transition fault simulation (sampled) + tester data.
quaigh has no transition-fault model, so patterns are pseudo-random (seeded) and graded by an
event-driven 2-frame transition fault simulator (benchsim). Coverage is reported per pattern count.
Usage: tdf_patterns.py <tdf.bench> <tdf.map.json> <outdir> [--npat N] [--fsim SITES] [--seed S]
Writes <outdir>/tb_{pi,ld,ex,mk,po}.mem, tb_meta.json, tdf_undetected.txt, patterns.txt
"""
import json, sys, os, random, heapq, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from benchsim import Bench
ap = argparse.ArgumentParser(); ap.add_argument('bench'); ap.add_argument('map'); ap.add_argument('out')
ap.add_argument('--npat', type=int, default=2048); ap.add_argument('--fsim', type=int, default=3000)
ap.add_argument('--seed', type=int, default=1)
a = ap.parse_args()
b = Bench(a.bench); mp = json.load(open(a.map)); os.makedirs(a.out, exist_ok=True)
rng = random.Random(a.seed)
pats = [''.join(rng.choice('01') for _ in b.inputs) for _ in range(a.npat)]
v, mask = b.simulate(pats)
resp = [''.join('1' if (v[o] >> p) & 1 else '0' for o in b.out_idx) for p in range(a.npat)]

# ---------------- transition fault simulation (sampled sites, both polarities) ----------------
observed = set(b.out_idx)
sites = mp['sites']; pick = rng.sample(range(len(sites)), min(a.fsim, len(sites)))
first = []                       # first detecting pattern index per fault (or None)
undet, detlog = [], []
for si in pick:
    sa_, sb_, name = sites[si]
    ia, ib = b.idx[sa_], b.idx[sb_]
    for kind in ('STR', 'STF'):
        fb = (v[ib] & v[ia]) if kind == 'STR' else (v[ib] | v[ia])
        if fb == v[ib]: first.append(None); undet.append((name, kind, 'not activated')); continue
        fv = {ib: fb}; diff = (fb ^ v[ib]) if ib in observed else 0
        heap = [(b.level[b.gates[k][0]], k) for k in b.fanout[ib]]; heapq.heapify(heap); seen = set()
        while heap:
            _, k = heapq.heappop(heap)
            if k in seen: continue
            seen.add(k); y, op, args = b.gates[k]
            nv = Bench.ev(op, {x: fv.get(x, v[x]) for x in args}, args, mask)
            if nv == v[y]: continue
            fv[y] = nv
            if y in observed: diff |= nv ^ v[y]
            for k2 in b.fanout[y]: heapq.heappush(heap, (b.level[b.gates[k2][0]], k2))
        if diff:
            first.append((diff & -diff).bit_length() - 1); detlog.append((name, kind, first[-1]))
        else:
            first.append(None); undet.append((name, kind, 'not observed'))
nf = len(first)
def cov(n): return 100.0 * sum(1 for f in first if f is not None and f < n) / nf
cps = sorted({c for c in (64, 256, 1024, 2048, 4096, 8192, a.npat) if c <= a.npat})

# ---------------- tester data (same format as Phase 5A) ----------------
pi_pos = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PI']
ppi_pos = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PPI']
W = lambda fn, lines: open(os.path.join(a.out, fn), 'w').write('\n'.join(lines) + '\n')
W('tb_pi.mem', [''.join(p[k] for k in pi_pos) for p in pats])
W('tb_ld.mem', [''.join(p[k] for k in ppi_pos) for p in pats])
W('tb_ex.mem', resp)
W('tb_mk.mem', ['0' * len(b.outputs)] * a.npat)
W('tb_po.mem', ['0'] * a.npat)
json.dump({'npat': a.npat, 'pi': [mp['inputs'][k]['ref'] for k in pi_pos], 'po': [], 'chains': mp['chains'],
           'mode': 'tdf'}, open(os.path.join(a.out, 'tb_meta.json'), 'w'), indent=0)
with open(os.path.join(a.out, 'tdf_detected.txt'), 'w') as f:
    f.write('# sampled transition faults detected: site type first_pattern\n')
    for d in detlog: f.write(f'{d[0]} {d[1]} {d[2]}\n')
with open(os.path.join(a.out, 'tdf_undetected.txt'), 'w') as f:
    f.write('# sampled transition faults NOT detected by the LOC patterns (site, type, reason)\n')
    for u in undet: f.write(f'{u[0]} {u[1]} {u[2]}\n')
smax = max(len(c['cells']) for c in mp['chains'])
na = sum(1 for u in undet if u[2] == 'not activated')
print('VinaMCU LOC transition-fault report (pseudo-random patterns, sampled fault simulation)\n' + '=' * 70)
print(f'Patterns: {a.npat} (seed {a.seed})   sampled sites: {len(pick)}  faults: {nf}')
for c in cps:
    p = cov(c) / 100; err = 196.0 * (p * (1 - p) / nf) ** 0.5
    print(f'  coverage @ {c:6d} patterns : {100 * p:6.2f} %  (+/- {err:.2f} % @95 %)')
print(f'Undetected: {len(undet)}  (never activated {na}, activated but not observed {len(undet) - na}) -> {a.out}/tdf_undetected.txt')
print(f'Test time: {a.npat} x ({smax} shift + launch + capture) = {a.npat * (smax + 2) + smax} tester cycles')
print('=== TDF PATTERNS: WRITTEN ===')
