#!/usr/bin/env python3
"""Phase 7B-2: insert LBIST observation points into the pre-scan flattened netlist (Yosys JSON, scan/pre_flat.json).

Each observation point = ONE flip-flop  sky130_fd_sc_hd__dfxtp_1  u_lbist_op_<k>:  D <- the observed net, CLK <- sys_clk, Q <- a new net with
NO load in mission mode.  Run BEFORE scripts/scan_insert.py: the new flops are then stitched into the sys_clk scan chains like every other
flop (Q reaches the next cell's SCD), so in LBIST the MISR sees what the net carried at the capture edge.
The functional behaviour is unchanged: only one more load on each observed net (+1 flop D pin).

usage: 82_lbist_tp_insert.py --ops tp/ops.txt --in scan/pre_flat.json --out scan_tp/pre_flat.json [--report FILE] [--prefix u_lbist_op_]
       82_lbist_tp_insert.py --verify --ops ... --in <original> --out <inserted>     structural proof that NOTHING else changed
exit code 0 = ok.  Net lookup is by (instance, input pin) -> cell connection, NOT by bit number, so the list stays valid if the netlist is regenerated."""
import sys, os, json, argparse, copy

def read_ops(path):
    ops = []
    for line in open(path):
        if not line.strip() or line.startswith("#"): continue
        f = line.split(); ops.append(dict(rank=int(f[0]), inst=f[1], pin=f[2], bit=int(f[3]), name=f[4]))
    return ops

def resolve(m, ops):
    cells = m["cells"]; res = []; seen = set(); problems = []
    for o in ops:
        c = cells.get(o["inst"])
        if c is None or o["pin"] not in c["connections"] or c["port_directions"].get(o["pin"]) != "input":
            problems.append(f"op {o['rank']}: {o['inst']}.{o['pin']} is not an input pin of an existing cell"); continue
        b = c["connections"][o["pin"]][0]
        if not isinstance(b, int): problems.append(f"op {o['rank']}: {o['inst']}.{o['pin']} is connected to a constant"); continue
        if b in seen: problems.append(f"op {o['rank']}: net bit {b} already observed by an earlier point (duplicate)"); continue
        seen.add(b); res.append((o, b))
    return res, problems

def insert(d, ops, prefix):
    m = d["modules"]["vinamcu_top"]; res, problems = resolve(m, ops)
    if problems: return None, problems
    clk = m["ports"]["sys_clk"]["bits"][0]
    nxt = 1 + max(b for w in m["netnames"].values() for b in w["bits"] if isinstance(b, int))
    for c in m["cells"].values():
        for bits in c["connections"].values():
            for b in bits:
                if isinstance(b, int) and b >= nxt: nxt = b + 1
    added = []
    for k, (o, b) in enumerate(res):
        name = f"{prefix}{k}"
        if name in m["cells"]: return None, [f"cell name {name} already exists"]
        q = nxt; nxt += 1
        m["cells"][name] = {"hide_name": 0, "type": "sky130_fd_sc_hd__dfxtp_1", "parameters": {}, "attributes": {},
                            "port_directions": {"CLK": "input", "D": "input", "Q": "output"},
                            "connections": {"CLK": [clk], "D": [b], "Q": [q]}}
        m["netnames"][f"{name}_q"] = {"hide_name": 0, "bits": [q], "attributes": {}}
        added.append((name, o, b, q))
    return added, []

def verify(orig_path, new_path, ops, prefix):
    A = json.load(open(orig_path))["modules"]["vinamcu_top"]; B = json.load(open(new_path))["modules"]["vinamcu_top"]
    res, problems = resolve(A, ops); errs = list(problems)
    if A["ports"] != B["ports"]: errs.append("ports changed")
    names = {f"{prefix}{k}" for k in range(len(res))}
    if set(B["cells"]) - set(A["cells"]) != names: errs.append("set of added cells differs from the expected OP flops")
    changed = [n for n in A["cells"] if A["cells"][n] != B["cells"].get(n)]
    if changed: errs.append(f"{len(changed)} existing cells changed, e.g. {changed[:3]}")
    extra_nets = set(B["netnames"]) - set(A["netnames"])
    if extra_nets != {f"{n}_q" for n in names}: errs.append("netnames: unexpected additions")
    if [n for n in A["netnames"] if A["netnames"][n] != B["netnames"].get(n)]: errs.append("existing netnames changed")
    clk = A["ports"]["sys_clk"]["bits"][0]; qbits = set()
    for k, (o, b) in enumerate(res):
        c = B["cells"].get(f"{prefix}{k}")
        if c is None: continue
        if c["type"] != "sky130_fd_sc_hd__dfxtp_1" or c["connections"]["D"] != [b] or c["connections"]["CLK"] != [clk]: errs.append(f"{prefix}{k}: wrong type/connection")
        q = c["connections"]["Q"][0]; qbits.add(q)
    loads = {}
    for n, c in B["cells"].items():
        for p, bits in c["connections"].items():
            if c["port_directions"].get(p) != "output":
                for x in bits:
                    if isinstance(x, int) and x in qbits: loads[x] = loads.get(x, 0) + 1
    if loads: errs.append(f"{len(loads)} OP Q nets have a load in mission mode before scan insertion")
    return errs, len(res)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--ops", required=True); ap.add_argument("--in", dest="inp", required=True); ap.add_argument("--out", required=True)
    ap.add_argument("--report", default=None); ap.add_argument("--prefix", default="u_lbist_op_"); ap.add_argument("--verify", action="store_true")
    a = ap.parse_args(); ops = read_ops(a.ops)
    if a.verify:
        errs, n = verify(a.inp, a.out, ops, a.prefix)
        print(f"structural check: {n} observation flops expected, original cells/ports/netnames untouched except the additions")
        for e in errs: print("  [FAIL]", e)
        print("=== LBIST OP INSERTION CHECK:", "PASSED ===" if not errs else "FAILED ==="); sys.exit(1 if errs else 0)
    d = json.load(open(a.inp)); added, problems = insert(d, ops, a.prefix)
    if problems:
        for p in problems: print("ERROR:", p)
        sys.exit(1)
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True); json.dump(d, open(a.out, "w"))
    lines = [f"LBIST observation points inserted: {len(added)}  ({a.inp} -> {a.out})", "cell                D (observed net)             <- cell.pin"]
    for name, o, b, q in added: lines.append(f"{name:20s}{o['name'][:27]:28s} <- {o['inst']}.{o['pin']}")
    txt = "\n".join(lines) + "\n"; print(txt.split("\n")[0])
    if a.report: open(a.report, "w").write(txt)
main()
