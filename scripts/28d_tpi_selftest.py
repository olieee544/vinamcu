#!/usr/bin/env python3
"""
Self-test of the TPI what-if machinery (Phase 5D.2).
Circuit with a built-in random-pattern-resistant structure: w = AND of 14 enable inputs (probability 2^-14) gates a
data cone  z_k = AND(w, f_k).  Faults inside the f_k cones are almost never observed by random patterns.
 (1) tpi_select.py must report a what-if coverage GAIN with observation points (and pick nets inside the f cones)
 (2) OP what-if  == explicit modified bench with extra OUTPUT(op_k) = BUF(node)        (same faults, same patterns)
 (3) CP what-if  == explicit modified bench with real mux gates (AND/OR/NOT) + extra inputs; compared FAULT BY FAULT
     (detection words must be identical) and node by node for the good values.
"""
import json, os, random, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib as F
rng = random.Random(5); T = tempfile.mkdtemp(prefix='tpi_selftest_'); bad = 0
NE, ND, NF = 14, 10, 6
ins = [f'e{k}' for k in range(NE)] + [f'd{k}' for k in range(ND)]
gl = [('w', 'AND', [f'e{k}' for k in range(NE)])]
pool = [f'd{k}' for k in range(ND)]
outs = []
for k in range(NF):
    cur = rng.sample(pool, 3); nm = f'f{k}_0'; gl.append((nm, 'XOR', cur)); last = nm
    for j in range(1, 4):
        nm2 = f'f{k}_{j}'; gl.append((nm2, rng.choice(['XOR', 'AND', 'OR', 'NAND']), [last, rng.choice(pool)])); last = nm2
    gl.append((f'z{k}', 'AND', ['w', last])); outs.append(f'z{k}')
gl.append(('y0', 'OR', ['e0', 'd0'])); outs.append('y0')

def write(path, ins_, gl_, outs_):
    L = [f'INPUT({i})' for i in ins_] + [f'OUTPUT(po_{k})' for k in range(len(outs_))]
    L += [f'{y} = {op}({", ".join(a)})' for y, op, a in gl_] + [f'po_{k} = BUF({o})' for k, o in enumerate(outs_)]
    open(path, 'w').write('\n'.join(L) + '\n')
write(f'{T}/c.bench', ins, gl, outs)
mp = {'inputs': [{'name': n, 'kind': 'PPI', 'ref': f'u_t.c{k}'} for k, n in enumerate(ins)],
      'outputs': [{'name': f'po_{k}', 'kind': 'PPO', 'ref': f'u_t.o{k}', 'mask': False} for k in range(len(outs))], 'chains': []}
json.dump(mp, open(f'{T}/c.map.json', 'w'))
P = 2048
# ---------- (1) CLI ----------
r = subprocess.run([sys.executable, f'{HERE}/tpi_select.py', '--mode', 'sa', '--bench', f'{T}/c.bench', '--map', f'{T}/c.map.json',
                    '--out', f'{T}/out', '--npat', str(P), '--op', '6', '--cp', '4', '--seed', '2'], capture_output=True, text=True)
if r.returncode != 0: print(r.stdout[-1200:], r.stderr[-1200:]); bad += 1
rep = open(f'{T}/out/tpi.rpt').read() if os.path.exists(f'{T}/out/tpi.rpt') else ''
def pct(label):
    for l in rep.splitlines():
        if label in l: return float(l.split(':')[1].split('%')[0])
base = pct('baseline'); withop = pct('observation points')
if base is None or withop is None or not withop > base + 5: bad += 1; print(f'(1) expected OP coverage gain > 5 points, got base={base} +OP={withop}')
ops = [l.split()[1] for l in open(f'{T}/out/tpi_op.txt') if not l.startswith('#')]
if not any(o.startswith('f') for o in ops): bad += 1; print('(1) no OP inside the f cones:', ops)
# ---------- (2) + (3) explicit-bench equivalence ----------
net = F.Net(f'{T}/c.bench'); net.set_observed([net.out_node[o['name']] for o in mp['outputs']])
words = [rng.getrandbits(P) for _ in range(net.nin)]; good, mask = net.simulate_words(words, P)
faults = net.universe()
def det_all(n, g, m, fl, cp=None): return [n.detect(g, m, s, p, (m if v else 0), cp=cp)[0] for (s, p, v) in fl]
# (2) OP: explicit extra outputs
opn = [net.idx[o] for o in ops[:4]]
write(f'{T}/op.bench', ins, gl, outs + [net.names[n] for n in opn])
n2 = F.Net(f'{T}/op.bench'); n2.set_observed(n2.obs)
fl2 = [(n2.idx[net.names[s]], p, v) for (s, p, v) in faults]
g2, m2 = n2.simulate_words(words, P); d2 = det_all(n2, g2, m2, fl2)
net.set_observed(net.obs + opn); d1 = det_all(net, good, mask, faults); net.set_observed([net.out_node[o['name']] for o in mp['outputs']])
if d1 != d2: bad += 1; print('(2) OP what-if differs from explicit bench:', sum(1 for a, b in zip(d1, d2) if a != b), 'faults')
# (3) CP: explicit mux gates
cpn = [net.idx[n] for n in ('f0_2', 'f1_1', 'w')]
en = {n: rng.getrandbits(P) & rng.getrandbits(P) for n in cpn}; val = {n: rng.getrandbits(P) for n in cpn}
cp = {n: (en[n], val[n]) for n in cpn}
gcp, _ = net.simulate_words(words, P, cp=cp)
gl3 = []; ren = {net.names[n]: net.names[n] + '__m' for n in cpn}
for y, op, a in gl: gl3.append((y, op, [ren.get(x, x) for x in a]))
for n in cpn:
    x = net.names[n]; gl3 += [(x + '__ne', 'NOT', [f'cpe_{x}']), (x + '__a', 'AND', [x, x + '__ne']),
                              (x + '__b', 'AND', [f'cpv_{x}', f'cpe_{x}']), (x + '__m', 'OR', [x + '__a', x + '__b'])]
outs3 = [ren.get(o, o) for o in outs]
ins3 = ins + [f'cpe_{net.names[n]}' for n in cpn] + [f'cpv_{net.names[n]}' for n in cpn]
write(f'{T}/cp.bench', ins3, gl3, outs3)
n3 = F.Net(f'{T}/cp.bench'); n3.set_observed(n3.obs)
words3 = words + [en[n] for n in cpn] + [val[n] for n in cpn]
g3, m3 = n3.simulate_words(words3, P)
for n in range(net.N):                                  # good values: override model == explicit mux (post-mux)
    nm = net.names[n]; explicit = g3[n3.idx[ren.get(nm, nm)]]
    if gcp[n] != explicit and not (nm in ren and gcp[n] != explicit and False): bad += 1; print('(3) good value differs at', nm); break
fl3 = [(n3.idx[net.names[s]], p, v) for (s, p, v) in faults]
d3 = det_all(n3, g3, m3, fl3); d4 = det_all(net, gcp, mask, faults, cp=cp)
diff = [net.fname(f) for f, a, b in zip(faults, d3, d4) if a != b]
if diff: bad += 1; print('(3) CP what-if differs from explicit bench at', len(diff), 'faults, e.g.', diff[:3])
print(f'TPI self-test: baseline {base} %, +OP {withop} %, OPs {ops[:4]}; OP and CP what-if checked fault-by-fault on {len(faults)} faults; mismatches {bad}')
print(f'=== TPI SELF-TEST: {"PASSED" if bad == 0 else "FAILED"} ===')
sys.exit(1 if bad else 0)
