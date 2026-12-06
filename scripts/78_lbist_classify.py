#!/usr/bin/env python3
"""Phase 7B: WHY does LBIST miss faults?  Runs the exact LBIST pattern set (75_lbist_coverage.py), then SAT-classifies a random SAMPLE of the
undetected faults (faultlib.SatEngine = complete test generation, UNSAT is a proof):
   class A  LBIST-UNOBSERVABLE : SAT finds NO test when only the sys scan cells are observed, but a test exists when POs / rtc / tck cells are also observed
                                 -> the fault is testable by the tester (Phase 5) but invisible to LBIST by construction (observation limit)
   class B  REDUNDANT          : no test even with every output observed (also untestable in Phase 5; excluded from the test coverage)
   class C  RANDOM-RESISTANT   : a test exists under LBIST observation but the PRPG patterns never produced one (needs test points / reseeding / more patterns)
   class D  ABORTED            : SAT budget exhausted (counted as unknown)
Sampling: uniform over the undetected set, M faults; fractions are reported with a 95 % Wilson interval and scaled to the whole undetected set.
usage: 78_lbist_classify.py --npat 8192 --sample 600"""
import sys, os, time, math, random, argparse
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import importlib; cov = importlib.import_module("75_lbist_coverage"); import faultlib

def wilson(k, n, z=1.96):
    if n == 0: return 0, 0
    p = k / n; d = 1 + z * z / n; c = p + z * z / (2 * n); h = z * math.sqrt(p * (1 - p) / n + z * z / (4 * n * n))
    return (c - h) / d, (c + h) / d

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.join(HERE, ".."))
    ap.add_argument("--dir", default="atpg"); ap.add_argument("--npat", type=int, default=8192); ap.add_argument("--block", type=int, default=256)
    ap.add_argument("--nch", type=int, default=32); ap.add_argument("--seed", default="DEADBEEFCAFE1234")
    ap.add_argument("--sample", type=int, default=600); ap.add_argument("--budget", type=int, default=20000)
    ap.add_argument("--out", default=None)
    a = ap.parse_args(); a.observe = "sys"; a.fill = "const"; a.source = "prpg"; a.checkpoints = [a.npat]
    root = os.path.abspath(a.root)
    net = faultlib.Net(os.path.join(root, a.dir, "vinamcu.bench")); mp = cov.load_map(root, a.dir)
    L = []
    def log(s): print(s, flush=True); L.append(s)
    U, first, pending, curve, sysobs = cov.run_coverage(net, mp, a, lambda s: None)
    n = len(U); det = len(first); und = len(pending)
    log(f"LBIST {a.npat} patterns: detected {det}/{n} = {100.0 * det / n:.2f} %, undetected {und}")
    allobs = sorted({node for o, node in net.out_node.items() if o not in {mp['ppo'][c] for c in mp['masked']}})
    rnd = random.Random(7); sample = rnd.sample(pending, min(a.sample, und))
    cls = {"A": [], "B": [], "C": [], "D": []}
    # engine 1: LBIST observation
    net.set_observed(sysobs); e_sys = faultlib.SatEngine(net)
    t0 = time.time(); first_pass = {}
    for fi in sample: first_pass[fi] = e_sys.solve(U[fi], conf_budget=a.budget)[0]
    log(f"  SAT pass 1 (LBIST observation) {time.time() - t0:.0f} s")
    net.set_observed(allobs); e_all = faultlib.SatEngine(net)
    t0 = time.time()
    for fi in sample:
        r1 = first_pass[fi]
        if r1 == "SAT": cls["C"].append(fi)
        elif r1 == "ABORT": cls["D"].append(fi)
        else:
            r2 = e_all.solve(U[fi], conf_budget=a.budget)[0]
            (cls["A"] if r2 == "SAT" else cls["B"] if r2 == "UNSAT" else cls["D"]).append(fi)
    log(f"  SAT pass 2 (all outputs observed) {time.time() - t0:.0f} s")
    m = len(sample)
    names = {"A": "A  LBIST-unobservable (testable by tester ATPG, invisible to LBIST)", "B": "B  redundant (untestable even by the tester)",
             "C": "C  random-resistant (testable by LBIST, PRPG did not find a test)", "D": "D  SAT budget exhausted (unknown)"}
    log(f"sample of {m} undetected faults, scaled to {und} undetected ({n} total faults):")
    for k in "ABCD":
        c = len(cls[k]); lo, hi = wilson(c, m)
        log(f"  {names[k]:76s} {c:4d}/{m}  = {100.0 * c / m:5.1f} %  [{100 * lo:4.1f}, {100 * hi:4.1f}]  -> ~{int(round(und * c / m)):6d} faults = {100.0 * und * c / m / n:5.2f} points of the universe")
    cA, cB, cC = len(cls["A"]), len(cls["B"]), len(cls["C"])
    # attainable: tester-style ceiling of LBIST = universe - A - B
    log(f"coverage now {100.0 * det / n:.2f} %.  Ceiling of ANY pseudo-random test with this observation: {100.0 * (n - und * (cA + cB) / m) / n:.2f} %  (all class C found)")
    log(f"Test coverage (untestable-by-tester removed from the denominator): now {100.0 * det / (n - und * cB / m):.2f} %")
    if a.out: open(a.out, "w").write("\n".join(L) + "\n")
    # keep the faults for follow-up (test point selection)
    import json; os.makedirs(os.path.join(HERE, "..", "build_l7"), exist_ok=True)
    json.dump({"npat": a.npat, "undetected": pending, "sample_class": {k: v for k, v in cls.items()}}, open(os.path.join(HERE, "..", "build_l7", "classify_sample.json"), "w"))
main()
