#!/usr/bin/env python3
"""Phase 7B-2: build a PROBE netlist (pre-scan, observation flops kept alive) so the project's gate-level DFT-DRC/CDC checker really analyses them.
Why: in the normal scan netlist the checker ties scan_en=0; the Q of an observation flop then has no load, opt_clean removes the flop, and the
checker never sees it.  Here every observation flop Q drives a dummy output port op_q[k] -> the flop survives.
--neg N adds N NEGATIVE CONTROL flops that observe nets which MUST be flagged (cone contains an rtc_clk flop / an async input): the checker has to
report them, proving it is able to see this class of violation on these flops.
usage: 85_lbist_tp_cdc_probe.py --in scan_tp/pre_flat.json --out scan_tp/probe.json [--neg 3]"""
import sys, os, json, argparse, importlib
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
sel = importlib.import_module("81_lbist_tp_select")
def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--in", dest="inp", required=True); ap.add_argument("--out", required=True)
    ap.add_argument("--neg", type=int, default=0); ap.add_argument("--cfg", default="dft/dft_config.json"); ap.add_argument("--prefix", default="u_lbist_op_"); a = ap.parse_args()
    d = json.load(open(a.inp)); m = d["modules"]["vinamcu_top"]
    qs = [c["connections"]["Q"][0] for n, c in sorted(m["cells"].items(), key=lambda kv: int(kv[0][len(a.prefix):]) if kv[0].startswith(a.prefix) and kv[0][len(a.prefix):].isdigit() else -1) if n.startswith(a.prefix)]
    if not qs: sys.exit("no observation flops found in " + a.inp)
    nxt = 1 + max(b for w in m["netnames"].values() for b in w["bits"] if isinstance(b, int))
    clk = m["ports"]["sys_clk"]["bits"][0]; negs = []
    if a.neg:
        nl = sel.analyse_netlist(a.inp, a.cfg); cells = m["cells"]
        # tainted combinational nets, preferring one cone with an rtc flop and one with an async input
        picks = []
        for cn, c in sorted(cells.items()):
            if cn in nl["flop_dom"] or "sky130_fd_sc_hd__" not in c["type"] or cn.startswith("u_dft"): continue
            for pin, bits in c["connections"].items():
                if c["port_directions"].get(pin) != "output": continue
                b = bits[0]
                if isinstance(b, int) and b not in nl["forbidden"] and nl["tainted"](b): picks.append((cn, pin, b))
            if len(picks) >= 4000: break
        step = max(1, len(picks) // a.neg); chosen = picks[::step][:a.neg]
        for i, (cn, pin, b) in enumerate(chosen):
            q = nxt; nxt += 1
            m["cells"][f"u_probe_neg_{i}"] = {"hide_name": 0, "type": "sky130_fd_sc_hd__dfxtp_1", "parameters": {}, "attributes": {},
                                              "port_directions": {"CLK": "input", "D": "input", "Q": "output"}, "connections": {"CLK": [clk], "D": [b], "Q": [q]}}
            m["netnames"][f"u_probe_neg_{i}_q"] = {"hide_name": 0, "bits": [q], "attributes": {}}; qs.append(q); negs.append((f"u_probe_neg_{i}", f"{cn}.{pin}"))
    m["ports"]["op_q"] = {"direction": "output", "bits": qs}; m["netnames"]["op_q"] = {"hide_name": 0, "bits": qs, "attributes": {}}
    d["modules"] = {"vinamcu_top": m}            # like scan_insert.py: cell / macro definitions come from liberty + macros_bb.v
    json.dump(d, open(a.out, "w"))
    print(f"probe netlist: {len(qs) - len(negs)} observation flops kept alive, {len(negs)} negative controls -> {a.out}")
    for n, src in negs: print(f"  negative control {n} observes {src}")
main()
