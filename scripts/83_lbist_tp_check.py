#!/usr/bin/env python3
"""Phase 7B-2: end-to-end proof that the inserted observation points do what the selection assumed.

Compares the ATPG bench of the design WITHOUT the points (atpg/) with the bench rebuilt from the netlist WITH the points (atpg_tp/),
both made by the same scripts/18_atpg_model.sh.  Inputs/outputs are matched by their map.json 'ref' (pin name or scan-cell name).
 (1) MISSION/CAPTURE BEHAVIOUR UNCHANGED : every output of the old bench (all POs and all scan-cell D inputs) is identical in the new bench on
     N random patterns, whatever value the new scan cells (the OP flops) hold.
 (2) EACH POINT OBSERVES THE INTENDED NET : the pseudo-primary output of flop u_lbist_op_<k> equals, on every pattern, the node of the OLD bench
     that the selection chose (bench_node column of ops.txt).  This validates the whole chain: node -> (inst,pin) -> net bit -> inserted flop.
 (3) The new bench has exactly the old inputs plus one scan cell per point, and one new output per point.
usage: 83_lbist_tp_check.py --old atpg --new atpg_tp --ops tp/ops.txt [--npat 1024] [--prefix u_lbist_op_]"""
import sys, os, json, random, argparse
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib
def load(d):
    n = faultlib.Net(os.path.join(d, "vinamcu.bench")); m = json.load(open(os.path.join(d, "vinamcu.map.json")))
    return n, {i["ref"]: i["name"] for i in m["inputs"]}, {o["ref"]: o["name"] for o in m["outputs"]}
def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--old", required=True); ap.add_argument("--new", required=True); ap.add_argument("--ops", required=True)
    ap.add_argument("--npat", type=int, default=1024); ap.add_argument("--prefix", default="u_lbist_op_"); a = ap.parse_args()
    ops = [l.split() for l in open(a.ops) if l.strip() and not l.startswith("#")]
    A, ia, oa = load(a.old); B, ib, ob = load(a.new); N = a.npat; errs = []
    extra_in = sorted(set(ib) - set(ia)); gone_in = set(ia) - set(ib); extra_out = sorted(set(ob) - set(oa)); gone_out = set(oa) - set(ob)
    exp_cells = {f"{a.prefix}{k}" for k in range(len(ops))}
    print(f"old bench: {len(ia)} inputs / {len(oa)} outputs;  new bench: {len(ib)} inputs / {len(ob)} outputs")
    if gone_in or gone_out: errs.append(f"{len(gone_in)} inputs / {len(gone_out)} outputs of the old bench disappeared")
    if set(extra_in) != exp_cells or set(extra_out) != exp_cells: errs.append(f"new inputs/outputs are not exactly the {len(exp_cells)} OP flops (in {len(extra_in)}, out {len(extra_out)})")
    rnd = random.Random(11); val = {ref: rnd.getrandbits(N) for ref in ib}
    def run(net, ins):
        w = [0] * net.nin
        for ref, nm in ins.items(): w[net.idx[nm]] = val[ref]
        return net.simulate_words(w, N)[0]
    ga, gb = run(A, {r: ia[r] for r in ia}), run(B, ib)
    diff_all = [r for r in oa if r in ob and ga[A.out_node[oa[r]]] != gb[B.out_node[ob[r]]]]
    chain_out = [r for r in diff_all if r.startswith("scan_out")]; bad = [r for r in diff_all if not r.startswith("scan_out")]
    print(f"(1) old outputs compared {len([r for r in oa if r in ob])}, different in the new bench: {len(bad)} functional + {len(chain_out)} scan_out chain-end pins  ({N} random patterns, OP flops random)")
    if bad: errs.append(f"{len(bad)} old outputs changed, e.g. {bad[:3]}")
    # scan_out pins are the Q of the LAST cell of each chain: they legitimately change when new flops move the chain ends.  Check them against the chain files.
    mB = json.load(open(os.path.join(a.new, "vinamcu.map.json"))); wrong = 0; nchk = 0
    for ch in mB["chains"]:
        ref = f"scan_out_{ch['dom']}" if sum(1 for c in mB["chains"] if c["dom"] == ch["dom"]) == 1 else f"scan_out_{ch['dom']}[{ch['name'][len(ch['dom']):]}]"
        if ref not in ob: continue
        nchk += 1
        if gb[B.out_node[ob[ref]]] != gb[B.idx[ib[ch["cells"][-1]]]]: wrong += 1
    print(f"(1b) scan_out pins checked against the last cell of their chain in the new design: {nchk}, wrong: {wrong}")
    if wrong or nchk == 0: errs.append("scan_out pin does not equal the last scan cell of its chain")
    nbad = 0
    for k, o in enumerate(ops):
        ref = f"{a.prefix}{k}"; node = o[6]
        if ref not in ob or node not in A.idx: nbad += 1; continue
        if gb[B.out_node[ob[ref]]] != ga[A.idx[node]]: nbad += 1
    print(f"(2) observation points checked {len(ops)}, observing a different net than selected: {nbad}")
    if nbad: errs.append(f"{nbad} points do not observe the selected bench node")
    print("=== LBIST OP END-TO-END CHECK:", "PASSED ===" if not errs else "FAILED ==="); [print("  [FAIL]", e) for e in errs]
    sys.exit(1 if errs else 0)
main()
