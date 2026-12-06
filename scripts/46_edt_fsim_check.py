#!/usr/bin/env python3
"""
Independent soundness check of the EDT coverage claims (does NOT use faultlib / Model.detect):
  * bench parsed by benchsim.Bench (Phase 5A parser), faults injected by forcing a node / a gate input pin and re-evaluating
    the WHOLE network bit-parallel over all patterns;
  * the XOR compactor re-derived from edt_config (chain c cell j -> unload cycle u = len-1-j -> outputs out_of[c]);
  * for a random sample of faults reported DETECTED: the compacted outputs (or a directly observed output) must differ in >= 1 pattern;
  * for a sample of faults reported UNTESTABLE: no observed cell may differ in ANY pattern (consistency of the SAT proofs).
Usage: 46_edt_fsim_check.py --bench B --map M --edt C --dir DIR --faults-dir DIR [--n-det 200] [--n-unt 100] [--seed 5]
"""
import argparse, json, os, random, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import benchsim as B, edt_model as E
import edt_atpg as A                                          # only Model.vec (pattern -> input vector), not its fault simulator
ap = argparse.ArgumentParser()
for k in ('bench', 'map', 'edt', 'dir'): ap.add_argument('--' + k, required=True)
ap.add_argument('--faults-dir'); ap.add_argument('--n-det', type=int, default=200); ap.add_argument('--n-unt', type=int, default=100)
ap.add_argument('--seed', type=int, default=5); ap.add_argument('--max-pat', type=int, default=0)
a = ap.parse_args(); fdir = a.faults_dir or a.dir
rng = random.Random(a.seed)
M = A.Model(a.bench, a.map, a.edt, log=lambda s: None); cfg = M.cfg
meta = json.load(open(f'{a.dir}/tb_meta.json')); NPAT = meta['npat'] if not a.max_pat else min(a.max_pat, meta['npat'])
rd = lambda fn: [l.strip() for l in open(f'{a.dir}/{fn}')][:NPAT]
X, PI, DL = rd('tb_x.mem'), rd('tb_pi.mem'), rd('tb_dl.mem')
bit = lambda s, k: int(s[len(s) - 1 - k])
pats = [(int(X[p], 2), tuple(bit(PI[p], k) for k in range(len(M.pi_list))), tuple(bit(DL[p], k) for k in range(len(M.dl_order)))) for p in range(NPAT)]
vecs = [''.join(M.vec(p)) for p in pats]
bn = B.Bench(a.bench)
good, mask = bn.simulate(vecs)
mp = json.load(open(a.map))
# ---- independent observation model: node -> list of groups ----
loc = {cell: (ci, j) for ci, c in enumerate(M.sysch) for j, cell in enumerate(c['cells'])}
obs = []                                                     # (node_idx, kind, gid)  kind 'D' direct / 'G' compacted group
for o in mp['outputs']:
    if o.get('mask'): continue
    nidx = bn.idx[o['net']]
    if o['kind'] == 'PO' or o['ref'] not in loc: obs.append((nidx, 'D', None))
    else:
        ci, j = loc[o['ref']]; u = cfg.lens[ci] - 1 - j
        for k in cfg.out_of[ci]: obs.append((nidx, 'G', u * cfg.nout + k))
def evaluate(ovr_node=None, ovr_val=None, pin_gate=None, pin_k=None, pin_val=None):
    v = list(good); 
    if ovr_node is not None: v[ovr_node] = ovr_val
    for y, op, args in bn.gates:
        if y == ovr_node: continue
        if y == pin_gate:
            vals = [v[x] for x in args]; vals[pin_k] = pin_val
            tmp = list(v); r = None
            # evaluate gate with the overridden pin
            fake = {i: vv for i, vv in enumerate(vals)}
            r = bn.ev(op, fake, list(range(len(vals))), mask); v[y] = r; continue
        v[y] = bn.ev(op, v, args, mask)
    return v
def observed_diff(v):
    direct = 0; acc = {}
    for n, kd, gid in obs:
        d = v[n] ^ good[n]
        if not d: continue
        if kd == 'D': direct |= d
        else: acc[gid] = acc.get(gid, 0) ^ d
    comp = direct
    for w in acc.values(): comp |= w
    cell_level = direct | any_cell_diff(v)
    return comp, cell_level
def any_cell_diff(v):
    r = 0
    for n, kd, gid in obs: r |= v[n] ^ good[n]
    return r
def parse(name):
    mm = re.match(r'^(\S+)/sa([01])$', name)
    if not mm: return None
    site, val = mm.group(1), int(mm.group(2)); pm = re.match(r'^(\S+)\.pin(\d+)\((\S+)\)$', site)
    if pm: return ('pin', pm.group(1), int(pm.group(2)), val)
    return ('stem', site, None, val)
def load(fn):
    p = os.path.join(fdir, fn)
    return [l.strip() for l in open(p) if l.strip() and not l.startswith('#')] if os.path.exists(p) else []
det = load('faults_detected.txt'); unt = load('faults_untestable.txt')
print(f'sample from {len(det)} detected / {len(unt)} untestable faults; {NPAT} patterns; bench {len(bn.gates)} gates')
bad_det = bad_unt = 0; nd = nu = 0
for name in rng.sample(det, min(a.n_det, len(det))):
    f = parse(name); nd += 1
    if f[0] == 'stem': v = evaluate(ovr_node=bn.idx[f[1]], ovr_val=mask if f[3] else 0)
    else: v = evaluate(pin_gate=bn.idx[f[1]], pin_k=f[2], pin_val=mask if f[3] else 0)
    comp, cell = observed_diff(v)
    if not comp:
        bad_det += 1
        if bad_det <= 5: print('  UNSOUND: reported detected but outputs never differ:', name, '(cell-level diff exists)' if cell else '(no diff anywhere)')
for name in rng.sample(unt, min(a.n_unt, len(unt))):
    f = parse(name); nu += 1
    if f[0] == 'stem': v = evaluate(ovr_node=bn.idx[f[1]], ovr_val=mask if f[3] else 0)
    else: v = evaluate(pin_gate=bn.idx[f[1]], pin_k=f[2], pin_val=mask if f[3] else 0)
    comp, cell = observed_diff(v)
    if cell:
        bad_unt += 1
        if bad_unt <= 5: print('  INCONSISTENT: reported untestable but some pattern shows a difference:', name)
print(f'independent check: {nd} detected-faults re-simulated, {bad_det} not confirmed; {nu} untestable-faults re-simulated, {bad_unt} contradicted')
print(f'=== EDT FSIM CHECK: {"PASSED" if bad_det == 0 and bad_unt == 0 else "FAILED"} ===')
sys.exit(1 if bad_det or bad_unt else 0)
