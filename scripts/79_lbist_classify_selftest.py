#!/usr/bin/env python3
"""Phase 7B: classifier self-test. Small random scan circuits (<= 14 free inputs) where the TRUTH is computed by exhaustive simulation of ALL input vectors:
   testable-with-LBIST-observation / testable-only-with-all-outputs / redundant.  The SAT classes A/B/C must equal the truth for EVERY fault."""
import sys, os, random, itertools, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import importlib; sel = importlib.import_module("77_lbist_cov_selftest") if False else None
import faultlib
def make(rnd, ncell, npo, ngate):
    names = [f"c{i}" for i in range(ncell)]; lines = [f"INPUT(q_{n})" for n in names]; avail = [f"q_{n}" for n in names]; gates = []
    for g in range(ngate):
        op = rnd.choice(["AND", "OR", "XOR", "NAND", "NOR", "NOT"]); k = 1 if op == "NOT" else rnd.choice([2, 2, 3, 4])
        gates.append(f"g{g} = {op}({', '.join(rnd.choice(avail) for _ in range(k))})"); avail.append(f"g{g}")
    outs = []
    for i in range(ncell): outs.append(f"OUTPUT(d_c{i})"); gates.append(f"d_c{i} = BUF({rnd.choice(avail[-max(6, ngate // 2):])})")
    for j in range(npo): outs.append(f"OUTPUT(o{j})"); gates.append(f"o{j} = BUF({rnd.choice(avail[-6:])})")
    return "\n".join(lines + outs + gates) + "\n"
def truth(path, ncell, obs_scan):
    """per fault: (testable with scan-cell observation, testable with all outputs) by exhaustive simulation"""
    net = faultlib.Net(path); U = net.universe(); n = net.nin; P = 1 << n; mask = P - 1
    words = [sum(((p >> i) & 1) << p for p in range(P)) for i in range(n)]
    good, mask = net.simulate_words(words, P)
    scan = sorted({net.out_node[f"d_c{i}"] for i in obs_scan}); allo = sorted(set(net.out_node.values()))
    res = []
    for (node, pin, v) in U:
        r = []
        for obs in (scan, allo):
            net.set_observed(obs); d, _ = net.detect(good, mask, node, pin, mask if v else 0); r.append(d != 0)
        res.append(tuple(r))
    return net, U, res, scan, allo
def main():
    rnd = random.Random(31); bad = 0; tot = 0
    for t in range(8):
        ncell = rnd.choice([8, 10, 12]); text = make(rnd, ncell, 2, rnd.choice([30, 45, 60]))
        with tempfile.NamedTemporaryFile("w", suffix=".bench", delete=False) as f: f.write(text); path = f.name
        obs_scan = [i for i in range(ncell) if i % 4 != 1]
        net, U, tr, scan, allo = truth(path, ncell, obs_scan)
        net.set_observed(scan); e1 = faultlib.SatEngine(net); r1 = [e1.solve(f)[0] for f in U]
        net.set_observed(allo); e2 = faultlib.SatEngine(net); r2 = [e2.solve(f)[0] for f in U]
        for f, (ts, ta), a1, a2 in zip(U, tr, r1, r2):
            tot += 1
            truth_cls = "C" if ts else ("A" if ta else "B")
            sat_cls = "C" if a1 == "SAT" else ("A" if a2 == "SAT" else "B" if a2 == "UNSAT" else "D")
            if truth_cls != sat_cls: bad += 1
        print(f"circuit {t}: {ncell} cells, {len(U)} faults, classes (truth) A/B/C = " + "/".join(str(sum(1 for ts, ta in tr if (("C" if ts else "A" if ta else "B") == k))) for k in "ABC"))
        os.unlink(path)
    print(f"faults compared: {tot}, class mismatches: {bad}")
    print("=== LBIST CLASSIFIER SELF-TEST:", "PASSED ===" if bad == 0 else "FAILED ===")
    sys.exit(1 if bad else 0)
main()
