#!/usr/bin/env python3
"""
Self-test of fault_classify.py (stuck-at and LOC transition). For NMOD random small scan models
(3 PI + 7 scan cells, 1 masked PPO, redundant logic) the classifier is run with a SMALL random pattern set and
its verdict is compared with exhaustive simulation of all 2^10 vectors:
   untestable classes (UNOBSERVABLE + TIED + REDUNDANT)  ==  faults no vector can detect        (exact set equality)
   TESTABLE(top-up) + detected                           ==  faults some vector detects           (exact set equality)
   top-up patterns + initial patterns detect every testable fault                                  (coverage proof)
Needs python-sat. For the transition part it uses scripts/tdf_model.py (Phase 5B).
Usage: 28c_classify_selftest.py [NMOD] [seed]
"""
import json, os, random, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib as F
NMOD = int(sys.argv[1]) if len(sys.argv) > 1 else 6; SEED = int(sys.argv[2]) if len(sys.argv) > 2 else 3
rng = random.Random(SEED); T = tempfile.mkdtemp(prefix='cls_selftest_'); bad = 0
NPI, NC = 3, 7

def make_model(d):
    names = [f'n{i}' for i in range(NPI + NC)]
    L = [f'INPUT({n})' for n in names]; pool = list(names); gl = []
    for g in range(rng.randint(30, 55)):
        op = rng.choice(['AND', 'OR', 'NAND', 'NOR', 'XOR', 'NOT', 'AND', 'OR'])
        args = [rng.choice(pool) for _ in range(1 if op == 'NOT' else rng.choice([2, 2, 3]))]
        if rng.random() < .2:
            x, y = rng.choice(pool), rng.choice(pool); t = f't{g}'
            gl.append(f'{t} = OR({x}, {y})'); args = [x, t]; op = 'AND'; pool.append(t)   # x & (x|y): redundant
        gl.append(f'g{g} = {op}({", ".join(args)})'); pool.append(f'g{g}')
    cand = [p for p in pool if p not in names]
    po = rng.sample(cand, 2); ppo = rng.sample(cand, NC)
    outs = [f'po_{k}' for k in range(2)] + [f'ppo_{k + 2}' for k in range(NC)]
    L += [f'OUTPUT({o})' for o in outs] + gl
    L += [f'po_{k} = BUF({n})' for k, n in enumerate(po)] + [f'ppo_{k + 2} = BUF({n})' for k, n in enumerate(ppo)]
    open(f'{d}/sa.bench', 'w').write('\n'.join(L) + '\n')
    cells = [f'u_x.c{k}' for k in range(NC)]
    mp = {'inputs': [{'name': f'n{i}', 'kind': 'PI', 'ref': f'gpio_in[{i}]'} for i in range(NPI)] +
                    [{'name': f'n{NPI + k}', 'kind': 'PPI', 'ref': cells[k]} for k in range(NC)],
          'outputs': [{'name': f'po_{k}', 'kind': 'PO', 'ref': f'out[{k}]', 'net': po[k], 'mask': False} for k in range(2)] +
                     [{'name': f'ppo_{k + 2}', 'kind': 'PPO', 'ref': cells[k], 'net': ppo[k], 'mask': (k == 0)} for k in range(NC)],
          'chains': [{'name': 'sys0', 'dom': 'sys', 'si': 'scan_in_sys[0]', 'so': 'scan_out_sys[0]', 'cells': cells}]}
    json.dump(mp, open(f'{d}/sa.map.json', 'w')); return mp

def write_patterns(d, mp, vecs):
    os.makedirs(d, exist_ok=True)
    pi = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PI']; ppi = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PPI']
    open(f'{d}/tb_pi.mem', 'w').write('\n'.join(''.join(v[k] for k in pi) for v in vecs) + '\n')
    open(f'{d}/tb_ld.mem', 'w').write('\n'.join(''.join(v[k] for k in ppi) for v in vecs) + '\n')

def run(mode, bench, mapf, pdir, out):
    r = subprocess.run([sys.executable, f'{HERE}/fault_classify.py', '--mode', mode, '--bench', bench, '--map', mapf,
                        '--patterns', pdir, '--out', out, '--conf-budget', '200000'], capture_output=True, text=True)
    if r.returncode != 0: print(r.stdout[-1500:], r.stderr[-1500:])
    return r.returncode == 0

def read_cls(out, net, mode, faults):
    names = {}
    for fn in os.listdir(out):
        if fn.startswith('faults_'):
            cl = open(f'{out}/{fn}').readline().strip('# \n')
            for l in open(f'{out}/{fn}').read().splitlines()[1:]: names[l] = cl
    return names

for mi in range(NMOD):
    d = f'{T}/m{mi}'; os.makedirs(d); mp = make_model(d)
    net = F.Net(f'{d}/sa.bench'); outs = mp['outputs']
    net.set_observed([net.out_node[o['name']] for o in outs if not o['mask']])
    allv = [format(v, '010b') for v in range(1 << (NPI + NC))]; gall, mall = net.simulate(allv)
    init = rng.sample(allv, 12)
    # ----------------- stuck-at -----------------
    pd = f'{d}/pat_sa'; write_patterns(pd, mp, init); out = f'{d}/out_sa'
    ok = run('sa', f'{d}/sa.bench', f'{d}/sa.map.json', pd, out)
    cl = read_cls(out, net, 'sa', None) if ok else {}
    truth_unt = set(); truth_t = set()
    for f in net.universe():
        (truth_t if net.detect(gall, mall, f[0], f[1], mall if f[2] else 0)[0] else truth_unt).add(net.fname(f))
    unt = {n for n, c in cl.items() if c in ('UNOBSERVABLE', 'TIED', 'REDUNDANT')}
    # detected-by-initial faults are not listed in files: untestable listed must equal truth_unt, and nothing testable may be listed untestable
    gi, mi_ = net.simulate(init); init_det = {net.fname(f) for f in net.universe() if net.detect(gi, mi_, f[0], f[1], mi_ if f[2] else 0)[0]}
    exp_unt = truth_unt - init_det                                    # (init_det subset of truth_t, so = truth_unt)
    if unt != truth_unt: bad += 1; print(f'SA model {mi}: untestable set differs: only-classifier {sorted(unt - truth_unt)[:3]} only-truth {sorted(truth_unt - unt)[:3]}')
    top = [l.strip() for l in open(f'{out}/topup/tb_ld.mem')] if os.path.exists(f'{out}/topup/tb_ld.mem') else []
    topv = []
    if top:
        tpi = [l.strip() for l in open(f'{out}/topup/tb_pi.mem')]
        pi = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PI']; ppi = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PPI']
        for a_, b_ in zip(tpi, top):
            v = ['0'] * (NPI + NC)
            for j, k in enumerate(pi): v[k] = a_[j]
            for j, k in enumerate(ppi): v[k] = b_[j]
            topv.append(''.join(v))
    gu, mu = net.simulate(init + topv)
    miss = [net.fname(f) for f in net.universe() if net.fname(f) in truth_t and not net.detect(gu, mu, f[0], f[1], mu if f[2] else 0)[0]]
    if miss: bad += 1; print(f'SA model {mi}: testable faults NOT covered by initial+top-up: {miss[:3]}')
    # ----------------- stuck-at again with the selective-random phase before SAT -----------------
    out2 = f'{d}/out_sa2'
    r2 = subprocess.run([sys.executable, f'{HERE}/fault_classify.py', '--mode', 'sa', '--bench', f'{d}/sa.bench', '--map', f'{d}/sa.map.json',
                         '--patterns', pd, '--out', out2, '--conf-budget', '200000', '--extra-random', '64', '--rand-block', '16'], capture_output=True, text=True)
    if r2.returncode != 0: bad += 1; print(r2.stdout[-800:], r2.stderr[-800:])
    cl2 = read_cls(out2, net, 'sa', None)
    unt2 = {n for n, c in cl2.items() if c in ('UNOBSERVABLE', 'TIED', 'REDUNDANT')}
    if unt2 != truth_unt: bad += 1; print(f'SA model {mi}: with extra-random the untestable set differs')
    top2 = [l.strip() for l in open(f'{out2}/topup/tb_ld.mem')] if os.path.exists(f'{out2}/topup/tb_ld.mem') else []
    tpi2 = [l.strip() for l in open(f'{out2}/topup/tb_pi.mem')] if top2 else []
    pi = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PI']; ppi = [k for k, i in enumerate(mp['inputs']) if i['kind'] == 'PPI']
    topv2 = []
    for a_, b_ in zip(tpi2, top2):
        v = ['0'] * (NPI + NC)
        for j, k in enumerate(pi): v[k] = a_[j]
        for j, k in enumerate(ppi): v[k] = b_[j]
        topv2.append(''.join(v))
    gu2, mu2 = net.simulate(init + topv2)
    miss2 = [net.fname(f) for f in net.universe() if net.fname(f) in truth_t and not net.detect(gu2, mu2, f[0], f[1], mu2 if f[2] else 0)[0]]
    if miss2: bad += 1; print(f'SA model {mi}: (extra-random) testable faults NOT covered: {miss2[:3]}')
    # ----------------- transition (LOC) -----------------
    tm = os.path.join(HERE, 'tdf_model.py')
    if not os.path.exists(tm): tm = '/home/oai/tdf_model_copy.py'
    subprocess.run([sys.executable, tm, f'{d}/sa.bench', f'{d}/sa.map.json', f'{d}/loc.bench', f'{d}/loc.map.json'], check=True)
    lmp = json.load(open(f'{d}/loc.map.json')); lnet = F.Net(f'{d}/loc.bench')
    lg, lm = lnet.simulate(allv)
    pdt = f'{d}/pat_tdf'; write_patterns(pdt, lmp, init); outt = f'{d}/out_tdf'
    ok = run('tdf', f'{d}/loc.bench', f'{d}/loc.map.json', pdt, outt)
    clt = read_cls(outt, lnet, 'tdf', None) if ok else {}
    truth_unt_t = set()
    for sa_, sb_, name in lmp['sites']:
        A, B = lnet.idx[sa_], lnet.idx[sb_]
        for kind in ('STR', 'STF'):
            fvw = (lg[B] & lg[A]) if kind == 'STR' else (lg[B] | lg[A])
            if not lnet.detect(lg, lm, B, -1, fvw)[0]: truth_unt_t.add(f'{name}/{kind}')
    unt_t = {n for n, c in clt.items() if c in ('UNOBSERVABLE', 'TIED', 'REDUNDANT')}
    if unt_t != truth_unt_t: bad += 1; print(f'TDF model {mi}: untestable set differs: only-classifier {sorted(unt_t - truth_unt_t)[:3]} only-truth {sorted(truth_unt_t - unt_t)[:3]}')
    print(f'model {mi}: SA universe {len(net.universe())} untestable {len(truth_unt)} top-up patterns {len(topv)} | TDF sites {len(lmp["sites"])} untestable {len(truth_unt_t)}')
print(f'=== CLASSIFY SELF-TEST: {"PASSED" if bad == 0 else "FAILED"} ({NMOD} models, stuck-at + transition, exact set equality vs exhaustive simulation) ===')
sys.exit(1 if bad else 0)
