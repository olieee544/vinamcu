#!/usr/bin/env python3
"""Phase 7B: self-test of the LBIST coverage engine (75_lbist_coverage.py) against a brute-force reference.
Random full-scan circuits (some with wide AND/OR cones) in .bench format; the engine's pattern generation, chain loading and
fault detection are compared with an independent bit-serial simulator that applies the SAME PRPG bits one pattern at a time,
injects every fault explicitly (no event-driven shortcuts) and observes ONLY the declared scan cells.  Any difference in the
detected-fault set fails."""
import sys, os, random, json, tempfile, itertools
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import importlib; cov = importlib.import_module("75_lbist_coverage"); import faultlib

def make_circuit(rnd, ncell, npi, ngate):
    names = [f"c{i}" for i in range(ncell)] + [f"p{i}" for i in range(npi)]
    lines = [f"INPUT(q_{n})" for n in names]
    avail = [f"q_{n}" for n in names]; gates = []
    for g in range(ngate):
        op = rnd.choice(["AND", "OR", "XOR", "NAND", "NOR", "NOT", "AND", "OR"])
        k = 1 if op == "NOT" else (rnd.choice([2, 3, 5, 6]) if op in ("AND", "OR") else 2)
        ins = [rnd.choice(avail) for _ in range(k)]
        gates.append(f"g{g} = {op}({', '.join(ins)})"); avail.append(f"g{g}")
    outs = []
    for i in range(ncell):                                  # next state of each scan cell
        src = rnd.choice(avail[-max(8, ngate // 2):]); outs.append(f"OUTPUT(d_c{i})"); gates.append(f"d_c{i} = BUF({src})")
    for j in range(3):                                      # primary outputs (NOT observed by LBIST)
        src = rnd.choice(avail[-8:]); outs.append(f"OUTPUT(o{j})"); gates.append(f"o{j} = BUF({src})")
    return "\n".join(lines + outs + gates) + "\n", names

def reference(path, ncell, names, nch, masks, seed, npat, observed_cells):
    """bit-serial: build every pattern from the PRPG one shift at a time, simulate with explicit fault injection"""
    net = faultlib.Net(path); U = net.universe()
    chains = cov.split_chains([f"c{i}" for i in range(ncell)], nch); Lmax = max(len(c) for c in chains)
    S = seed; det = set()
    obs = [net.idx[f"d_c{i}"] if f"d_c{i}" in net.idx else net.out_node[f"d_c{i}"] for i in observed_cells]
    for q in range(npat):
        regs = [[0] * len(c) for c in chains]
        for k in range(Lmax):                               # real shifting, like the hardware
            for ch in range(nch):
                bit = cov.parity(S & masks[ch])
                for p in range(len(regs[ch]) - 1, 0, -1): regs[ch][p] = regs[ch][p - 1]
                regs[ch][0] = bit
            S = cov.lfsr_step(S)
        val = {}
        for ch, c in enumerate(chains):
            for p, cell in enumerate(c): val[cell] = regs[ch][p]
        vec = [str(val.get(n, 0)) for n in [x for x in names]]        # PIs (p*) held at 0
        good, mask = net.simulate([vec[:len(names)]])
        for fi, (node, pin, v) in enumerate(U):
            if fi in det: continue
            d, _ = net.detect(good, 1, node, pin, 1 if v else 0)   # full propagation, no early stop
            if d & 1 and any(((good[o] ^ 0) is not None) for o in obs):
                d2, diff = net.detect(good, 1, node, pin, 1 if v else 0, want_diff=True)
                if diff and any(o in diff for o in obs): det.add(fi)
    return U, det

def main():
    rnd = random.Random(2024); bad = 0; tot = 0
    masks = cov.load_masks(os.path.join(HERE, "..", "rtl", "lbist", "lbist_ps_report.txt"))
    for trial in range(6):
        ncell, npi, ngate = rnd.choice([(37, 3, 120), (70, 4, 200), (33, 2, 90)]); nch = rnd.choice([4, 5, 8])
        text, names = make_circuit(rnd, ncell, npi, ngate)
        with tempfile.NamedTemporaryFile("w", suffix=".bench", delete=False) as f: f.write(text); path = f.name
        observed = [i for i in range(ncell) if i % 7 != 3]          # some scan cells deliberately NOT observed
        npat = 40; seed = rnd.getrandbits(64) | 1
        # ---- engine under test (same code path as the chip run)
        net = faultlib.Net(path)
        mp = dict(ppi={f"c{i}": f"q_c{i}" for i in range(ncell)}, pi={f"p{i}": f"q_p{i}" for i in range(npi)}, sysset={f"c{i}" for i in range(ncell)})
        cells = [f"c{i}" for i in range(ncell)]
        words, mask, chains, Lmax = cov.build_pattern_words(net, mp, cells, nch, masks, seed, npat, pi_const={f"p{i}": 0 for i in range(npi)})
        net.set_observed(sorted({net.out_node[f"d_c{i}"] for i in observed}))
        U = net.universe(); good, mask = net.simulate_words(words, npat)
        det_engine = set()
        for fi, (node, pin, v) in enumerate(U):
            d, _ = net.detect(good, mask, node, pin, mask if v else 0, stop=True)
            if d: det_engine.add(fi)
        # ---- independent reference (bit-serial, explicit shifting, explicit propagation)
        net2 = faultlib.Net(path); net2.set_observed(sorted({net2.out_node[f"d_c{i}"] for i in observed}))
        obs = sorted({net2.out_node[f"d_c{i}"] for i in observed}); obsset = set(obs)
        chains2 = cov.split_chains(cells, nch); L2 = max(len(c) for c in chains2); S = seed; det_ref = set()
        U2 = net2.universe(); assert U2 == U
        for q in range(npat):
            regs = [[0] * len(c) for c in chains2]
            for k in range(L2):
                for ch in range(nch):
                    bit = cov.parity(S & masks[ch])
                    for p in range(len(regs[ch]) - 1, 0, -1): regs[ch][p] = regs[ch][p - 1]
                    regs[ch][0] = bit
                S = cov.lfsr_step(S)
            val = {}
            for ch, c in enumerate(chains2):
                for p, cell in enumerate(c): val[cell] = regs[ch][p]
            vec = ["1" if val.get(n, 0) else "0" for n in names]
            g1, _ = net2.simulate([vec])
            for fi, (node, pin, v) in enumerate(U2):
                if fi in det_ref: continue
                dd, diff = net2.detect(g1, 1, node, pin, 1 if v else 0, want_diff=True)
                if diff and (diff & obsset): det_ref.add(fi)
        tot += 1; same = det_engine == det_ref; bad += (not same)
        print(f"circuit {trial}: cells {ncell} chains {nch} gates {ngate} faults {len(U)} | engine detects {len(det_engine)}, reference {len(det_ref)}  -> {'identical sets' if same else 'MISMATCH ' + str(len(det_engine ^ det_ref))}")
        os.unlink(path)
    print("=== LBIST COVERAGE ENGINE SELF-TEST:", "PASSED ===" if bad == 0 else f"FAILED ({bad}/{tot}) ===")
    sys.exit(1 if bad else 0)
main()
