#!/usr/bin/env python3
"""
Phase 5D.2 -- test-point (TPI) analysis driven by random-pattern fault simulation + SCOAP.

  tpi_select.py --mode sa|tdf --bench B --map M --out DIR [--npat 4096] [--op 32] [--cp 16] [--sample 20000]

 1. N pseudo-random patterns, fault simulation of the whole universe -> random-pattern-resistant faults (RPR).
 2. SCOAP (CC0, CC1, CO) of every net.
 3. OBSERVATION points: for every undetected fault the set of nets where its effect is visible (diff set) is
    recorded; a greedy set cover picks the K nets that would newly detect the most RPR faults
    (ties -> larger SCOAP CO).  An OP at a net costs one extra scan flip-flop (or an XOR into a shared one).
 4. CONTROL points (stuck-at mode only): near-constant nets (random signal probability < 1/32 or > 31/32), ranked by
    size of the fanout cone (path count) x SCOAP difficulty of the rare value; modelled as
        net' = enable ? value : net      (enable is 1 with probability 1/4, value random)
 5. WHAT-IF: coverage is re-computed for baseline / +OP / +CP / +OP+CP with the SAME patterns, in the engine
    (set_observed / override simulation).  28d_tpi_selftest.py proves the what-if equals an explicit modified bench.
 Outputs: DIR/tpi.rpt, tpi_op.txt, tpi_cp.txt, scoap.txt.   Nets are named as in the bench (n<bit>); with --model-json
 (atpg/18_model.json) hierarchical Yosys net names are added for the later netlist-level insertion.
 NOTE: this step does NOT modify any netlist. Insertion (needs LEC + scan re-run) is a separate, approved step.
"""
import argparse, heapq, json, os, random, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import faultlib as F
ap = argparse.ArgumentParser()
ap.add_argument('--mode', choices=['sa', 'tdf'], required=True); ap.add_argument('--bench', required=True)
ap.add_argument('--map', required=True); ap.add_argument('--out', required=True)
ap.add_argument('--npat', type=int, default=4096); ap.add_argument('--op', type=int, default=32)
ap.add_argument('--cp', type=int, default=16); ap.add_argument('--sample', type=int, default=20000,
    help='max undetected faults kept (with their diff sets) for the greedy OP selection')
ap.add_argument('--seed', type=int, default=1); ap.add_argument('--model-json', default='')
a = ap.parse_args()
t0 = time.time(); os.makedirs(a.out, exist_ok=True); rnd = random.Random(a.seed)
log = lambda s: print(f'[{time.time() - t0:6.1f}s] {s}', flush=True)
net = F.Net(a.bench); mp = json.load(open(a.map))
net.set_observed([net.out_node[o['name']] for o in mp['outputs'] if not o.get('mask')])
base_obs = list(net.obs); P = a.npat; mask = (1 << P) - 1
words = [rnd.getrandbits(P) for _ in range(net.nin)]
good, _ = net.simulate_words(words, P)
if a.mode == 'sa': faults = [('sa', f) for f in net.universe()]
else:
    faults = []
    for sa_, sb_, name in mp['sites']:
        A, B = net.idx[sa_], net.idx[sb_]; faults += [('STR', (A, B, name)), ('STF', (A, B, name))]
def fvw_of(ft, g, m):
    if ft[0] == 'sa': return ft[1][0], ft[1][1], (m if ft[1][2] else 0)
    A, B, _ = ft[1]; return B, -1, ((g[B] & g[A]) if ft[0] == 'STR' else (g[B] | g[A]))
bounds = [0]; sz = 64
while bounds[-1] < P: bounds.append(min(P, bounds[-1] + sz)); sz *= 4
def block_goods(cp=None):
    out = []
    for b0, b1 in zip(bounds[:-1], bounds[1:]):
        L = b1 - b0; m = (1 << L) - 1; w = [(x >> b0) & m for x in words]
        c = None if cp is None else {n: ((e >> b0) & m, (v >> b0) & m) for n, (e, v) in cp.items()}
        g, _ = net.simulate_words(w, L, cp=c); out.append((g, m, c))
    return out
def alive_after(blocks, extra_obs=()):
    """faults still undetected after all blocks (early exit + progressive dropping)"""
    if extra_obs: net.set_observed(base_obs + list(extra_obs))
    alive = list(range(len(faults)))
    for g, m, c in blocks:
        nxt = []
        for i in alive:
            s_, p_, fw = fvw_of(faults[i], g, m)
            if not net.detect(g, m, s_, p_, fw, cp=c, stop=True)[0]: nxt.append(i)
        alive = nxt
        if not alive: break
    if extra_obs: net.set_observed(base_obs)
    return alive
def coverage(blocks, extra_obs=()): return len(faults) - len(alive_after(blocks, extra_obs))
# ---------------- 1. random-pattern resistance ----------------
log(f'{a.mode}: {net.N} nodes, {len(faults)} faults, {P} random patterns')
base_blocks = block_goods()
undet = alive_after(base_blocks); ndet = len(faults) - len(undet); diffs = {}
for i in undet:                                   # full-length simulation only for the survivors (diff sets)
    s_, p_, fw = fvw_of(faults[i], good, mask)
    diffs[i] = net.detect(good, mask, s_, p_, fw, want_diff=True)[1]
base_cov = 100.0 * ndet / len(faults)
log(f'random coverage {base_cov:.2f} %  ({ndet}/{len(faults)}), undetected {len(undet)}')
cc0, cc1, co = F.scoap(net)
# ---------------- 3. observation points (greedy set cover) ----------------
sample = undet if len(undet) <= a.sample else rnd.sample(undet, a.sample)
cover = {}
for i in sample:
    for n in diffs[i]:
        if n not in net.obsset and net.op[n] not in F.CONST and n >= net.nin: cover.setdefault(n, set()).add(i)
heap = [(-len(v), -min(co[n], 10 ** 6), n) for n, v in cover.items()]; heapq.heapify(heap)
covered, ops, gain = set(), [], []
while heap and len(ops) < a.op:
    negc, nco, n = heapq.heappop(heap); cur = len(cover[n] - covered)
    if cur == 0: continue
    if cur != -negc: heapq.heappush(heap, (-cur, nco, n)); continue
    ops.append(n); gain.append(cur); covered |= cover[n]
log(f'OP greedy: {len(ops)} points cover {len(covered)} of {len(sample)} sampled RPR faults')
# ---------------- 4. control points (stuck-at only) ----------------
cps = []; cp_map = None
if a.mode == 'sa' and a.cp > 0:
    cone = [1] * net.N
    for g in range(net.N - 1, -1, -1):
        for g2, _ in net.fo[g]: cone[g] = min(10 ** 7, cone[g] + cone[g2])
    cand = []
    for n in range(net.N):
        if net.op[n] in F.CONST or net.nfo[n] < 1 or not net.reach[n]: continue
        p1 = bin(good[n]).count('1') / P
        if p1 < 1 / 32 or p1 > 31 / 32:
            rare = 1 if p1 < .5 else 0; diff = cc1[n] if rare else cc0[n]
            cand.append((cone[n] * (1 + min(diff, 10 ** 4)) , n, rare, p1))
    cand.sort(reverse=True); cps = cand[:a.cp]
    log(f'CP candidates: {len(cand)} near-constant nets, kept {len(cps)}')
    cp_map = {}
    for _, n, rare, _p in cps:
        en = rnd.getrandbits(P) & rnd.getrandbits(P)               # enable with probability 1/4
        cp_map[n] = (en, mask if rare else 0)                       # force the rare value
# ---------------- 5. what-if ----------------
res = [('baseline (random patterns only)', ndet)]
if ops: res.append((f'+ {len(ops)} observation points', coverage(base_blocks, ops)))
if cp_map:
    cp_blocks = block_goods(cp_map)
    res.append((f'+ {len(cps)} control points', coverage(cp_blocks)))
    if ops: res.append((f'+ {len(ops)} OP + {len(cps)} CP', coverage(cp_blocks, ops)))
curve = []
for k in sorted({1, 2, 4, 8, 16, 32, 64, 128, len(ops)} & set(range(1, len(ops) + 1))):
    curve.append((k, coverage(base_blocks, ops[:k])))
# ---------------- report ----------------
def nname(n): return net.names[n]
names = {}
if a.model_json and os.path.exists(a.model_json):
    m = json.load(open(a.model_json))['modules']['chk_top']; best = {}
    for wn, w in m['netnames'].items():
        for i, b in enumerate(w['bits']):
            if isinstance(b, int) and not wn.startswith('$'):
                nm = wn + (f'[{i}]' if len(w['bits']) > 1 else '')
                if b not in best or len(nm) < len(best[b]): best[b] = nm
    for n in ops + [c[1] for c in cps]:
        base = net.names[n].split('_')[0]
        if base.startswith('n') and base[1:].isdigit(): names[n] = best.get(int(base[1:]), '')
lab = [None] * net.nin
for k, i in enumerate(mp['inputs']): lab[k] = 'PI' if i['kind'] == 'PI' else str(i['ref']).split('.')[0]
for g in range(net.nin, net.N): lab.append(next((lab[x] for x in net.ins[g] if lab[x]), 'const'))
R = ['VinaMCU test-point analysis  (mode=%s)' % a.mode, '=' * 70,
     f'Random patterns {P} (seed {a.seed}); fault universe {len(faults)}; random-pattern-resistant (undetected) {len(undet)}',
     'What-if coverage with the same patterns (no netlist change):']
for nm, d in res: R.append(f'  {nm:38s}: {100.0 * d / len(faults):6.2f} %   ({d - ndet:+d} faults)')
if curve:
    R.append('Coverage vs number of observation points: ' + '  '.join(f'{k}:{100.0 * d / len(faults):.2f}%' for k, d in curve))
R += ['Cost: each observation point = 1 scan flip-flop (or one XOR input into a shared one); each control point = 1 scan flip-flop + 1 mux/AND-OR.',
      'SCOAP summary: see scoap.txt (run scoap_report.py).  Control points are only modelled for stuck-at mode.' if a.mode == 'sa'
      else 'Transition mode: only observation points are modelled (control points: not evaluated).',
      f'Run time {time.time() - t0:.1f} s']
open(os.path.join(a.out, 'tpi.rpt'), 'w').write('\n'.join(R) + '\n')
with open(os.path.join(a.out, 'tpi_op.txt'), 'w') as f:
    f.write('# rank net  newly_covered_RPR_faults  SCOAP_CO  module  yosys_name\n')
    for r, (n, g) in enumerate(zip(ops, gain), 1): f.write(f'{r} {nname(n)} {g} {co[n]} {lab[n]} {names.get(n, "")}\n')
with open(os.path.join(a.out, 'tpi_cp.txt'), 'w') as f:
    f.write('# rank net  force_value  signal_prob  SCOAP_CC0 CC1  module  yosys_name\n')
    for r, (sc, n, rare, p1) in enumerate(cps, 1): f.write(f'{r} {nname(n)} {rare} {p1:.4f} {cc0[n]} {cc1[n]} {lab[n]} {names.get(n, "")}\n')
print('\n'.join(R)); print('=== TPI ANALYSIS: DONE ===')
