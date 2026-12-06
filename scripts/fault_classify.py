#!/usr/bin/env python3
"""
Phase 5D.1 -- classify the faults NOT detected by a pattern set, and (optionally) top them up with SAT-ATPG.

  fault_classify.py --mode sa|tdf --bench B --map M --patterns DIR --out OUT [options]

Pipeline (same for stuck-at and LOC transition faults):
  1. fault universe   sa : stem faults on every net + branch faults on fanout>=2 nets (locally collapsed)
                      tdf: slow-to-rise / slow-to-fall on every site listed in the map (LOC model)
  2. fault simulation with the given patterns (DIR/tb_pi.mem + tb_ld.mem)   -> DETECTED
  3. structural       UNOBSERVABLE (cone reaches no observed output) / TIED (site constant at the fault value)
  4. SAT-ATPG         per remaining fault: SAT = TESTABLE (new pattern, verified by simulation, fault dropping),
                      UNSAT = REDUNDANT (proof: no pattern can detect it), budget exhausted = ABORTED
  5. metrics          FC (fault coverage)  = detected / total
                      TC (test coverage)   = detected / (total - untestable)     untestable = unobservable+tied+redundant
Writes: OUT/classify.rpt, OUT/faults_<class>.txt, OUT/by_module.txt, OUT/topup/{tb_*.mem,tb_meta.json} (SAT patterns,
same format as Phase 5A/5B so gen_atpg_tb.py / gen_tdf_tb.py can apply them).
"""
import argparse, json, os, sys, time, random
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import faultlib as F

ap = argparse.ArgumentParser()
ap.add_argument('--mode', choices=['sa', 'tdf'], required=True)
ap.add_argument('--bench', required=True); ap.add_argument('--map', required=True)
ap.add_argument('--patterns', required=True, help='dir with tb_pi.mem / tb_ld.mem (atpg/ or atpg_tdf/)')
ap.add_argument('--out', required=True)
ap.add_argument('--no-sat', action='store_true', help='structural classification only')
ap.add_argument('--conf-budget', type=int, default=20000, help='SAT conflicts per fault before ABORT')
ap.add_argument('--max-sat', type=int, default=0, help='max SAT calls (0 = all)')
ap.add_argument('--time-budget', type=float, default=0, help='seconds for the SAT phase (0 = unlimited)')
ap.add_argument('--batch', type=int, default=16, help='fault-dropping batch size for SAT top-up patterns')
ap.add_argument('--extra-random', type=int, default=0, help='extra pseudo-random patterns tried BEFORE SAT (only patterns that newly detect faults are kept)')
ap.add_argument('--rand-block', type=int, default=512, help='block size of the extra-random phase')
ap.add_argument('--seed', type=int, default=1)
a = ap.parse_args()
t0 = time.time(); os.makedirs(a.out, exist_ok=True); rnd = random.Random(a.seed)
log = lambda s: print(f'[{time.time() - t0:6.1f}s] {s}', flush=True)

net = F.Net(a.bench); mp = json.load(open(a.map))
assert [i['name'] for i in mp['inputs']] == net.names[:net.nin], 'map/bench input order mismatch'
# ---------------- observed outputs (masked outputs are not observable) ----------------
outs = mp['outputs']
obs_nodes = [net.out_node[o['name']] for o in outs if not o.get('mask')]
net.set_observed(obs_nodes)
pi_pos = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PI']
ppi_pos = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PPI']
def rd(fn): return [l.strip() for l in open(os.path.join(a.patterns, fn)) if l.strip()]
PI, LD = rd('tb_pi.mem'), rd('tb_ld.mem')
npat = len(LD)
vecs = []
for p in range(npat):
    v = ['0'] * net.nin
    for j, k in enumerate(pi_pos): v[k] = PI[p][j] if PI else '0'
    for j, k in enumerate(ppi_pos): v[k] = LD[p][j]
    vecs.append(''.join(v))
log(f'{a.mode}: {net.N} nodes, {len(obs_nodes)} observed outputs, {npat} patterns')
# progressive blocks (64, 256, 1024, ... patterns): most faults die in the first small block
bounds = [0]; sz = 64
while bounds[-1] < npat: bounds.append(min(npat, bounds[-1] + sz)); sz *= 4
blocks = [net.simulate(vecs[b0:b1]) for b0, b1 in zip(bounds[:-1], bounds[1:])]

# ---------------- fault list ----------------
if a.mode == 'sa':
    faults = [('sa', f) for f in net.universe()]
else:
    faults = []
    for sa_, sb_, name in mp['sites']:
        A, B = net.idx[sa_], net.idx[sb_]
        faults += [('STR', (A, B, name)), ('STF', (A, B, name))]
total = len(faults)
fname = (lambda ft: net.fname(ft[1])) if a.mode == 'sa' else (lambda ft: f'{ft[1][2]}/{ft[0]}')
log(f'fault universe: {total} faults')

def sim_fault(ft, g, m):
    """nonzero iff the fault is detected by at least one pattern of g/m (early exit)"""
    if ft[0] == 'sa':
        node, pin, v = ft[1]; return net.detect(g, m, node, pin, m if v else 0, stop=True)[0]
    A, B, _ = ft[1]
    if ft[0] == 'STR': return net.detect(g, m, B, -1, g[B] & g[A], stop=True)[0]
    return net.detect(g, m, B, -1, g[B] | g[A], stop=True)[0]

# ---------------- 2. fault simulation ----------------
detected, undet = [], list(range(total))
for bi, (g_, m_) in enumerate(blocks):
    nxt = []
    for i in undet: (detected if sim_fault(faults[i], g_, m_) else nxt).append(i)
    undet = nxt
    log(f'  block {bi + 1}/{len(blocks)} ({bounds[bi + 1]} patterns): detected {len(detected)}, alive {len(undet)}')
    if not undet: break
undet.sort()
log(f'detected by the given patterns: {len(detected)} / {total}   undetected: {len(undet)}')

# ---------------- 3. structural classification ----------------
const = net.const_values()
cls = {}                       # fault index -> class
for i in undet:
    ft = faults[i]
    if a.mode == 'sa':
        node, pin, v = ft[1]; drv = node if pin < 0 else net.ins[node][pin]
        if not net.reach[node]: cls[i] = 'UNOBSERVABLE'
        elif const[drv] is not None and const[drv] == v: cls[i] = 'TIED'
    else:
        A, B, _ = ft[1]
        if not net.reach[B]: cls[i] = 'UNOBSERVABLE'
        elif const[B] is not None or const[A] is not None: cls[i] = 'TIED'
rest = [i for i in undet if i not in cls]
log(f'structural: UNOBSERVABLE {sum(1 for c in cls.values() if c == "UNOBSERVABLE")}, TIED {sum(1 for c in cls.values() if c == "TIED")}, '
    f'left for SAT {len(rest)}')

# ---------------- 3b. selective random top-up (cheap, before SAT) ----------------
newpats = []; topup_det = set(); nsat = 0; stop_reason = ''; n_rand_pats = 0
if rest and a.extra_random > 0:
    alive = set(rest); thr = max(1, int(0.002 * len(rest)))
    for r0 in range(0, a.extra_random, a.rand_block):
        L = min(a.rand_block, a.extra_random - r0)
        rv = [''.join(rnd.choice('01') for _ in range(net.nin)) for _ in range(L)]
        g_, m_ = net.simulate(rv); newly, keep = [], set()
        for i in alive:
            d = sim_fault(faults[i], g_, m_)
            if d: newly.append(i); keep.add((d & -d).bit_length() - 1)      # lowest detecting pattern of the block
        alive -= set(newly); topup_det |= set(newly)
        newpats += [rv[b] for b in sorted(keep)]; n_rand_pats += len(keep)
        log(f'  extra-random block {r0 // a.rand_block + 1}: +{len(newly)} faults with {len(keep)} kept patterns, alive {len(alive)}')
        if len(newly) < thr: break
    rest = [i for i in rest if i in alive]
    log(f'selective random top-up: {n_rand_pats} patterns detect {len(topup_det)} more faults; {len(rest)} left for SAT')
# ---------------- 4. SAT-ATPG with fault dropping ----------------
if rest and not a.no_sat:
    try: eng = F.SatEngine(net)
    except ImportError: sys.exit('ERROR: python-sat missing: pip install python-sat   (or run with --no-sat)')
    pending = []                                   # patterns waiting for batch fault dropping
    remaining = list(rest); todo = set(rest)
    def drop():
        global pending
        if not pending: return
        g, m = net.simulate(pending); pending = []
        for j in list(todo):
            if sim_fault(faults[j], g, m): todo.discard(j); topup_det.add(j)
    for n_i, i in enumerate(remaining):
        if i not in todo: continue
        if a.max_sat and nsat >= a.max_sat: stop_reason = f'--max-sat {a.max_sat}'; break
        if a.time_budget and time.time() - t0 > a.time_budget: stop_reason = f'--time-budget {a.time_budget}s'; break
        ft = faults[i]; nsat += 1
        if a.mode == 'sa':
            r, pat = eng.solve(ft[1], conf_budget=a.conf_budget)
        else:
            A, B, _ = ft[1]; sv, a0, b1 = (0, 0, 1) if ft[0] == 'STR' else (1, 1, 0)
            r, pat = eng.solve((B, -1, sv), extra=[(A, a0), (B, b1)], conf_budget=a.conf_budget)
        todo.discard(i)
        if r == 'UNSAT': cls[i] = 'REDUNDANT'
        elif r == 'ABORT': cls[i] = 'ABORTED'
        else:
            s = ''.join(map(str, pat)); g1, m1 = net.simulate([s])
            if not sim_fault(ft, g1, m1):
                cls[i] = 'SAT-VERIFY-FAIL'; continue            # must never happen (self-test guards it)
            newpats.append(s); pending.append(s); topup_det.add(i)
            if len(pending) >= a.batch: drop()
        if nsat % 500 == 0: log(f'SAT {nsat}/{len(rest)}  new patterns {len(newpats)}  redundant {sum(1 for c in cls.values() if c == "REDUNDANT")}')
    drop()
    for j in todo:                                   # not reached because of a budget stop
        if j not in topup_det: cls.setdefault(j, 'NOT-TRIED')
    log(f'SAT phase done: {nsat} SAT calls, {len(newpats)} top-up patterns, stop: {stop_reason or "complete"}')
for i in undet:
    if i in topup_det: cls[i] = 'TESTABLE (top-up)'
    elif i not in cls: cls[i] = 'NOT-TRIED' if not a.no_sat else 'UNCLASSIFIED (SAT skipped)'

# ---------------- 5. report ----------------
from collections import Counter
C = Counter(cls[i] for i in undet)
untest = C['UNOBSERVABLE'] + C['TIED'] + C['REDUNDANT']
det_total = len(detected) + C['TESTABLE (top-up)']
FC0 = 100.0 * len(detected) / total; TC0 = 100.0 * len(detected) / max(1, total - untest)
FC1 = 100.0 * det_total / total;     TC1 = 100.0 * det_total / max(1, total - untest)
# module attribution: label = scan-cell prefix of the first labelled fanin
lab = [None] * net.N
for k, i in enumerate(mp['inputs']):
    lab[k] = 'PI' if i['kind'] == 'PI' else str(i['ref']).split('.')[0]
for g in range(net.nin, net.N):
    lab[g] = next((lab[x] for x in net.ins[g] if lab[x]), 'const')
def site(ft): return ft[1][0] if ft[0] == 'sa' else ft[1][1]
by = {}
for i in undet: by.setdefault(lab[site(faults[i])], Counter())[cls[i]] += 1
rep = ['VinaMCU fault classification  (mode=%s)' % a.mode, '=' * 70,
       f'Patterns applied: {npat}     fault universe: {total}  ({"stem + branch, locally collapsed" if a.mode == "sa" else "STR + STF on LOC sites"})',
       f'Detected by the pattern set : {len(detected):7d}   FC = {FC0:6.2f} %   TC = {TC0:6.2f} %',
       f'Undetected                  : {len(undet):7d}']
for k in ('UNOBSERVABLE', 'TIED', 'REDUNDANT', 'TESTABLE (top-up)', 'ABORTED', 'NOT-TRIED', 'SAT-VERIFY-FAIL', 'UNCLASSIFIED (SAT skipped)'):
    if C[k]: rep.append(f'   {k:28s}: {C[k]:7d}')
rep += [f'Untestable (unobservable + tied + redundant): {untest}  ({100.0 * untest / total:.2f} % of the universe)',
        f'After top-up ({len(newpats)} patterns = {n_rand_pats} selective-random + {len(newpats) - n_rand_pats} SAT): FC = {FC1:6.2f} %   TC = {TC1:6.2f} %',
        f'Top-up detects {C["TESTABLE (top-up)"]} faults ({nsat} SAT calls)']
if a.mode == 'sa':
    rep.append('Note: counts are in THIS tool\'s fault universe (collapsed stem + branch faults); quaigh counts input/output pin faults of each gate,')
    rep.append('      so absolute numbers differ slightly (e.g. quaigh: 87644 / 89736 = 97.67 %). Compare the percentages / classes, not the counts.')
else:
    rep.append('Note: TIED/UNOBSERVABLE here are structural only; "REDUNDANT" = no LOC pattern (launch-on-capture, PI held) can detect it.')
rep.append(f'Run time: {time.time() - t0:.1f} s')
open(os.path.join(a.out, 'classify.rpt'), 'w').write('\n'.join(rep) + '\n')
with open(os.path.join(a.out, 'by_module.txt'), 'w') as f:
    f.write('# undetected faults by dominant source module (label = scan-cell prefix of the first labelled fanin)\n')
    keys = sorted({k for c in by.values() for k in c})
    f.write('module            total ' + ' '.join(f'{k[:14]:>14s}' for k in keys) + '\n')
    for m_, c in sorted(by.items(), key=lambda x: -sum(x[1].values())):
        f.write(f'{str(m_):16s} {sum(c.values()):6d} ' + ' '.join(f'{c[k]:14d}' for k in keys) + '\n')
for k in set(cls.values()):
    with open(os.path.join(a.out, 'faults_' + k.split()[0].lower().replace('(', '') + '.txt'), 'w') as f:
        f.write(f'# {k}\n'); [f.write(fname(faults[i]) + '\n') for i in undet if cls[i] == k]
# ---------------- top-up pattern files (Phase 5A/5B tester format) ----------------
if newpats:
    td = os.path.join(a.out, 'topup'); os.makedirs(td, exist_ok=True)
    g, m = net.simulate(newpats)
    po_pos = [k for k, o in enumerate(outs) if o['kind'] == 'PO']; ppo_pos = [k for k, o in enumerate(outs) if o['kind'] == 'PPO']
    masked = {k for k in ppo_pos if outs[k].get('mask')}
    resp = lambda p, k: (g[net.out_node[outs[k]['name']]] >> p) & 1
    W = lambda fn, L: open(os.path.join(td, fn), 'w').write('\n'.join(L) + '\n')
    W('tb_pi.mem', [''.join(s[k] for k in pi_pos) for s in newpats]); W('tb_ld.mem', [''.join(s[k] for k in ppi_pos) for s in newpats])
    W('tb_ex.mem', [''.join('0' if k in masked else str(resp(p, k)) for k in ppo_pos) for p in range(len(newpats))])
    W('tb_mk.mem', [''.join('1' if k in masked else '0' for k in ppo_pos)] * len(newpats))
    W('tb_po.mem', [''.join(str(resp(p, k)) for k in po_pos) or '0' for p in range(len(newpats))])
    json.dump({'npat': len(newpats), 'pi': [mp['inputs'][k]['ref'] for k in pi_pos], 'po': [outs[k]['ref'] for k in po_pos],
               'chains': mp['chains'], 'mode': 'topup-' + a.mode}, open(os.path.join(td, 'tb_meta.json'), 'w'), indent=0)
print('\n'.join(rep))
bad = C['SAT-VERIFY-FAIL']
print(f'=== FAULT CLASSIFY [{a.mode}]: {"DONE" if not bad else "FAILED (SAT-VERIFY-FAIL)"} ===')
sys.exit(1 if bad else 0)
