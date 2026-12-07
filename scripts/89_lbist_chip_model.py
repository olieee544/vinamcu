#!/usr/bin/env python3
"""Phase 7B-3: INDEPENDENT golden-signature model of the real chip.

The full-chip simulation (88_lbist_chip_build.sh / lbist_chip_main.cpp) runs the gate netlist of the 32-chain core.  This model computes the signature a
second, unrelated way: the combinational ATPG bench of the SAME netlist (atpg32tp/vinamcu.bench, built by 18_atpg_model.sh) is the capture function,
the PRPG / chain shifting / MISR are python bit-level models (rtl/lbist/lbist_ps_report.txt taps, 70_lbist_model.py MISR).  Agreement of the two
means: chain order, chain lengths, PRPG channel wiring, scan_en / capture timing, X-bounding, held rtc/tck/PI values and the MISR all behave as modelled.
 * every cycle is shifted explicitly (chains have unequal length 132/133; the engine shifts 133 cycles for all of them)
 * rtc / tck cells are NOT shifted (their clocks are held low): they keep their reset values (dfrtp/dfrtn 0, dfstp 1)
 * primary inputs of the bench = the quiet test protocol values (wkup 0, uart_rx 1, i2c 1, everything else 0)
 * phase 0 (unloading the power-up state) is masked in the MISR, exactly like the engine
usage: 89_lbist_chip_model.py --dir atpg32tp --pre-flat scan_tp/pre_flat.json --npat 64 --seeds DEADBEEFCAFE1234,123456789ABCDEF1
prints "MODEL SIG <seed-hex> <npat> <sig-hex>" per seed."""
import sys, os, json, argparse, importlib
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib
cov = importlib.import_module("75_lbist_coverage"); lm = importlib.import_module("70_lbist_model")

def reset_value(cell_type):
    t = cell_type.split("__")[-1]
    return 1 if t.startswith("dfstp") or t.startswith("sdfstp") else 0

def build(dirn, preflat):
    net = faultlib.Net(os.path.join(dirn, "vinamcu.bench")); m = json.load(open(os.path.join(dirn, "vinamcu.map.json")))
    cells = json.load(open(preflat))["modules"]["vinamcu_top"]["cells"]
    sys_chains = [c["cells"] for c in m["chains"] if c["dom"] == "sys"]
    other = [cell for c in m["chains"] if c["dom"] != "sys" for cell in c["cells"]]
    ppi = {i["ref"]: i["name"] for i in m["inputs"] if i["kind"] == "PPI"}; pi = {i["ref"]: i["name"] for i in m["inputs"] if i["kind"] == "PI"}
    ppo = {o["ref"]: o["name"] for o in m["outputs"] if o["kind"] == "PPO"}
    const = {k: 0 for k in pi}; const.update(cov.PI_CONST)
    return net, sys_chains, other, ppi, pi, ppo, const, {c: reset_value(cells[c]["type"]) for c in other}

def session(ctx, seed, npat, masks):
    net, chains, other, ppi, pi, ppo, const, rv = ctx
    nch = len(chains); L = [len(c) for c in chains]; Lmax = max(L)
    cell_idx = {cell: net.idx[ppi[cell]] for c in chains for cell in c}
    out_node = {cell: net.out_node[ppo[cell]] for c in chains for cell in c}
    base = [0] * net.nin
    for name, v in const.items():
        if name in pi: base[net.idx[pi[name]]] = v
    for cell, v in rv.items(): base[net.idx[ppi[cell]]] = v
    S = seed; M = 0; regs = [[0] * l for l in L]
    for ph in range(npat + 1):
        for k in range(Lmax):
            if ph != 0:
                din = 0
                for ch in range(nch):
                    if regs[ch][L[ch] - 1]: din |= 1 << ch
                M = lm.misr_step(M, din, 32)
            for ch in range(nch):
                r = regs[ch]; r.insert(0, lm.parity(S & masks[ch])); r.pop()      # shift one position towards the scan-out end
            S = lm.lfsr_step(S)
        if ph < npat:
            words = list(base)
            for ch, cc in enumerate(chains):
                for p, cell in enumerate(cc): words[cell_idx[cell]] = regs[ch][p]
            good, _ = net.simulate_words(words, 1)
            for ch, cc in enumerate(chains):
                for p, cell in enumerate(cc): regs[ch][p] = good[out_node[cell]] & 1
    return M

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--dir", default="atpg32tp"); ap.add_argument("--pre-flat", default="scan_tp/pre_flat.json")
    ap.add_argument("--npat", type=int, default=64); ap.add_argument("--seeds", default="DEADBEEFCAFE1234,123456789ABCDEF1"); ap.add_argument("--out", default=None); a = ap.parse_args()
    root = os.path.join(HERE, ".."); ctx = build(os.path.join(root, a.dir), os.path.join(root, a.pre_flat))
    masks = cov.load_masks(os.path.join(root, "rtl", "lbist", "lbist_ps_report.txt")); lines = []
    print(f"model: {len(ctx[1])} sys chains, lengths {sorted({len(c) for c in ctx[1]})}, {len(ctx[2])} rtc/tck cells held at reset values ({sum(ctx[7].values())} of them 1)")
    for s in a.seeds.split(","):
        sig = session(ctx, int(s, 16), a.npat, masks); lines.append(f"MODEL SIG {int(s, 16):x} {a.npat} {sig:08x}"); print(lines[-1])
    if a.out: open(a.out, "w").write("\n".join(lines) + "\n")
main()
