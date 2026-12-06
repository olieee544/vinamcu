#!/usr/bin/env python3
"""Phase 7B-2: functional equivalence of two ATPG benches (same design, possibly different gate decomposition).
Inputs/outputs are matched by their map.json 'ref' (PI/PO name or scan-cell name).  N random patterns, every output compared.
usage: 80_bench_equiv.py benchA mapA benchB mapB [N]       exit 0 = identical on all patterns"""
import sys, os, json, random
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib
def load(bench, mp):
    n = faultlib.Net(bench); m = json.load(open(mp))
    ins = {i["ref"]: i["name"] for i in m["inputs"]}; outs = {o["ref"]: o["name"] for o in m["outputs"]}
    return n, ins, outs
def main():
    ba, ma, bb, mb = sys.argv[1:5]; N = int(sys.argv[5]) if len(sys.argv) > 5 else 1024
    A, ia, oa = load(ba, ma); B, ib, ob = load(bb, mb)
    assert set(ia) == set(ib), f"input sets differ: {len(set(ia) ^ set(ib))} refs"
    miss_o = set(oa) ^ set(ob)
    rnd = random.Random(5); P = N; mask = (1 << P) - 1
    val = {ref: rnd.getrandbits(P) for ref in ia}
    def run(net, ins):
        words = [0] * net.nin
        for ref, nm in ins.items(): words[net.idx[nm]] = val[ref]
        good, _ = net.simulate_words(words, P); return good
    ga, gb = run(A, ia), run(B, ib)
    bad = []; common = sorted(set(oa) & set(ob))
    for ref in common:
        if ga[A.out_node[oa[ref]]] != gb[B.out_node[ob[ref]]]: bad.append(ref)
    print(f"inputs matched {len(ia)}, outputs: {len(oa)} / {len(ob)}, only in one bench: {len(miss_o)}, compared {len(common)}, MISMATCHING outputs: {len(bad)}  ({N} random patterns)")
    for r in bad[:10]: print("  mismatch:", r)
    ok = not bad and not miss_o
    print("=== BENCH EQUIVALENCE:", "PASSED ===" if ok else "FAILED ===")
    sys.exit(0 if ok else 1)
main()
