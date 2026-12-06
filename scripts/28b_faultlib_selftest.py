#!/usr/bin/env python3
"""
Self-test of faultlib (Phase 5D). For NCIRC random small circuits (<= 11 inputs, reconvergent fanout, n-ary
gates, constants, deliberately redundant structures) every fault of the universe is classified three ways:
  (1) exhaustive simulation of all 2^n input vectors   (ground truth: testable / untestable)
  (2) bit-parallel fault simulation of all vectors     (must agree with 1)
  (3) SatEngine                                         (SAT <=> testable; the SAT pattern must really detect)
Transition mode: for random node pairs (A,B) the transition fault (STR/STF) is checked the same way.
SCOAP: hand-computed values on a 3-gate circuit.   Usage: 28b_faultlib_selftest.py [NCIRC] [seed]
"""
import os, sys, random, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import faultlib as F
NCIRC = int(sys.argv[1]) if len(sys.argv) > 1 else 120; SEED = int(sys.argv[2]) if len(sys.argv) > 2 else 11
rng = random.Random(SEED)

def rand_bench(path):
    ni = rng.randint(4, 10); ng = rng.randint(12, 60)
    names = [f'i{k}' for k in range(ni)]; L = [f'INPUT({n})' for n in names]
    pool = list(names); gl = []
    for g in range(ng):
        op = rng.choice(['AND', 'OR', 'NAND', 'NOR', 'XOR', 'XNOR', 'NOT', 'BUF', 'AND', 'OR'])
        k = 1 if op in ('NOT', 'BUF') else rng.choice([2, 2, 3])
        args = [rng.choice(pool[-max(6, len(pool) // 2):] if rng.random() < .6 else pool) for _ in range(k)]
        if rng.random() < .15 and len(pool) > 3:          # redundancy: x & (x | y) and x | (x & y)
            x = rng.choice(pool); y = rng.choice(pool); t = f't{g}'
            gl.append(f'{t} = {"OR" if rng.random() < .5 else "AND"}({x}, {y})')
            op = 'AND' if gl[-1].split('=')[1].strip().startswith('OR') else 'OR'; args = [x, t]; pool.append(t)
        if rng.random() < .05: gl.append(f'k{g} = VSS()'); args = [args[0], f'k{g}'] if op in ('AND', 'OR', 'XOR', 'NAND', 'NOR', 'XNOR') else args; pool.append(f'k{g}')
        y = f'g{g}'; gl.append(f'{y} = {op}({", ".join(args)})'); pool.append(y)
    outs = rng.sample([p for p in pool if p not in names], k=min(4, ng // 4 + 1))
    L += [f'OUTPUT(po_{j})' for j in range(len(outs))] + gl + [f'po_{j} = BUF({o})' for j, o in enumerate(outs)]
    open(path, 'w').write('\n'.join(L) + '\n'); return ni

tmp = tempfile.mkdtemp(prefix='fl_selftest_'); bad = 0; nf = 0; ncls = {'SAT': 0, 'UNSAT': 0}
for c in range(NCIRC):
    p = f'{tmp}/c{c}.bench'; ni = rand_bench(p); net = F.Net(p)
    vecs = [format(v, f'0{ni}b') for v in range(1 << ni)]
    good, mask = net.simulate(vecs); sat = F.SatEngine(net)
    # ---- check good simulation against a naive evaluator on random vectors ----
    for v in rng.sample(vecs, min(8, len(vecs))):
        val = {f'i{k}': int(ch) for k, ch in enumerate(v)}
        for g in range(net.nin, net.N): val[net.names[g]] = F.ev(net.op[g], [val[net.names[x]] for x in net.ins[g]], 1)
        pidx = int(v, 2)
        for g in range(net.N):
            if ((good[g] >> pidx) & 1) != val[net.names[g]]: bad += 1; print('GOOD-SIM MISMATCH', p, net.names[g])
    # ---- equivalence collapsing must be EXACT: every removed fault has the same detection word as its representative ----
    kept = set(net.universe(True))
    def rep_of(f):
        n_, k_, v_ = f
        if k_ >= 0 and F.pin_equiv(net.op[n_], v_): return net.equiv_rep((n_, -1, (1 - v_) if net.op[n_] in ('NAND', 'NOR', 'NOT') else v_))
        return net.equiv_rep(f) if k_ < 0 else f
    for f in net.universe(False):
        if f in kept: continue
        r_ = rep_of(f)
        if r_ not in kept: bad += 1; print('COLLAPSE: representative not in kept universe', net.fname(f), net.fname(r_)); continue
        d_a = net.detect(good, mask, f[0], f[1], mask if f[2] else 0)[0]; d_b = net.detect(good, mask, r_[0], r_[1], mask if r_[2] else 0)[0]
        if d_a != d_b: bad += 1; print('COLLAPSE NOT EQUIVALENT', p, net.fname(f), net.fname(r_))
        nf += 1
    for f in net.universe():
        nf += 1; node, pin, v = f
        fvw = (mask if v else 0)
        det, _ = net.detect(good, mask, node, pin, fvw)
        d_stop, _ = net.detect(good, mask, node, pin, fvw, stop=True)
        if (d_stop != 0) != (det != 0): bad += 1; print('STOP-ON-DETECT disagrees', p, net.fname(f))
        # exhaustive reference: re-evaluate the whole circuit per vector
        ref = 0
        for pidx, vec in enumerate(vecs):
            val = {}
            for k in range(net.nin): val[k] = int(vec[k])
            if pin < 0 and node < net.nin: val[node] = v            # stuck input: applied BEFORE evaluating gates
            for g in range(net.nin, net.N):
                a = [val[x] for x in net.ins[g]]
                if pin >= 0 and g == node: a[pin] = v
                val[g] = F.ev(net.op[g], a, 1)
                if pin < 0 and g == node: val[g] = v
            gv = [(good[o] >> pidx) & 1 for o in net.obs]
            if [val[o] for o in net.obs] != gv: ref |= 1 << pidx
        if (det != 0) != (ref != 0) or det != ref:
            bad += 1; print(f'FSIM MISMATCH {p} {net.fname(f)} fsim={det:x} ref={ref:x}')
        r, pat = sat.solve(f)
        ncls[r] = ncls.get(r, 0) + 1
        if r == 'ABORT' or (r == 'SAT') != (ref != 0):
            bad += 1; print(f'SAT MISMATCH {p} {net.fname(f)} sat={r} exhaustive_testable={ref != 0}')
        elif r == 'SAT':
            d1, _ = net.detect(*net.simulate([''.join(map(str, pat))]), node, pin, 1 if v else 0)
            if not d1: bad += 1; print(f'SAT PATTERN DOES NOT DETECT {p} {net.fname(f)}')
    # ---- transition faults on random node pairs (A = value before, B = value after) ----
    for _ in range(6):
        gs = [g for g in range(net.nin, net.N) if net.op[g] not in F.CONST and net.reach[g]]
        if len(gs) < 2: continue
        A = rng.choice(gs); B = rng.choice(gs)
        for kind, (a0, b1, sv) in (('STR', (0, 1, 0)), ('STF', (1, 0, 1))):
            act = (~good[A] & good[B] & mask) if kind == 'STR' else (good[A] & ~good[B] & mask)
            fvw = (good[B] & good[A]) if kind == 'STR' else (good[B] | good[A])
            det, _ = net.detect(good, mask, B, -1, fvw)
            nf += 1
            r, pat = sat.solve((B, -1, sv), extra=[(A, a0), (B, b1)])
            if r == 'ABORT' or (r == 'SAT') != (det != 0):
                bad += 1; print(f'TDF MISMATCH {p} {kind} A={net.names[A]} B={net.names[B]} sat={r} fsim_testable={det != 0}')
            elif r == 'SAT':
                g1, m1 = net.simulate([''.join(map(str, pat))])
                a_ = g1[A] & 1; b_ = g1[B] & 1
                fv = (b_ & a_) if kind == 'STR' else (b_ | a_)
                d1, _ = net.detect(g1, m1, B, -1, fv)
                if not d1 or (a_, b_) != (a0, b1): bad += 1; print(f'TDF SAT PATTERN BAD {p} {kind}')
    sat.s.delete()
# ---- SCOAP hand check ----
open(f'{tmp}/s.bench', 'w').write("INPUT(a)\nINPUT(b)\nINPUT(c)\nOUTPUT(po_0)\ny = AND(a, b)\nz = OR(y, c)\npo_0 = BUF(z)\n")
n = F.Net(f'{tmp}/s.bench'); c0, c1, co = F.scoap(n); I = n.idx
exp = {'CC0 y': (c0[I['y']], 2), 'CC1 y': (c1[I['y']], 3), 'CC0 z': (c0[I['z']], 4), 'CC1 z': (c1[I['z']], 2),
       'CO y': (co[I['y']], 2), 'CO c': (co[I['c']], 3), 'CO a': (co[I['a']], 4), 'CO z': (co[I['z']], 0)}
for k, (got, e) in exp.items():
    if got != e: bad += 1; print(f'SCOAP MISMATCH {k}: got {got} expected {e}')
print(f'faultlib self-test: {NCIRC} circuits, {nf} faults/transitions checked, SAT results {ncls}, SCOAP 8 values, mismatches {bad}')
print(f'=== FAULTLIB SELF-TEST: {"PASSED" if bad == 0 else "FAILED"} ===')
sys.exit(1 if bad else 0)
