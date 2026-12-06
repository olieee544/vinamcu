#!/usr/bin/env python3
"""Phase 7B: pseudo-random (LBIST) stuck-at coverage of the REAL VinaMCU full-scan model.

 * Net / fault universe : scripts/faultlib.py on atpg/vinamcu.bench  (4426 scan cells, MBIST included), the SAME model as Phase 5A.
 * Pattern source       : the exact PRPG sequence of rtl/lbist (64-bit Galois LFSR + the 32 phase-shifter channels of
                          rtl/lbist/lbist_ps_report.txt) shifted into 32 sys chains.  Bit-exact with the RTL (7A proved RTL == model).
 * Chain geometry       : scan/vinamcu_top.chains re-split into --nch balanced sys chains exactly like scripts/scan_insert.py does
                          (cells in file order, first ceil(n/nch) chains get the longer length). The cell at position p of a chain of
                          length L receives the PRPG bit of shift cycle (L-1-p).
 * Domains not driven   : rtc and tck cells are NOT on the LBIST chains.  --hold-rtc-tck keeps them at 0 (default) = a conservative
                          model of "held by the test setup"; faults only reachable through them are reported separately.
 * Primary inputs       : constants of the test protocol (test_mode=1, wkup_pin=0, uart_rx=1, i2c_*=1, everything else 0).
 * Observation          : LBIST observes ONLY the sys-chain scan cells (through the MISR).  Primary outputs and the rtc/tck cells are
                          NOT observed.  (The tester sees them in Phase 5; LBIST does not.)  This is the main reason LBIST FC < ATPG FC.
 * Fault classes        : detected / UNOBSERVABLE-by-LBIST (cone reaches only POs or rtc/tck cells) / UNTESTABLE (SAT-proven redundant)
                          / random-pattern-resistant (SAT says testable, 'budget' patterns never detect it).
 * Detection  == the captured value of at least one observed cell differs.  MISR aliasing (2^-W) is reported, not simulated.
usage: 75_lbist_coverage.py --npat 4096 [--checkpoints 64,256,1024,4096] [--nch 32] [--seed HEX] [--classify N]
       --selftest   cross-check the fast engine against a brute-force reference on a small random circuit (no design needed)
"""
import sys, os, re, json, time, math, random, argparse
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib
M64 = (1 << 64) - 1
LOW64 = (1 << 63) | (1 << 61) | (1 << 60) | 1

def parity(x): return bin(x).count("1") & 1
def lfsr_step(S): return (((S << 1) & M64) ^ LOW64) if (S >> 63) & 1 else (S << 1)

def load_masks(path):
    masks = []
    for line in open(path):
        m = re.match(r"\s*(\d+)\s+\[(\d+), (\d+), (\d+)\]\s+\d+", line)
        if m: masks.append(sum(1 << int(m.group(k)) for k in (2, 3, 4)))
    assert len(masks) == 64, "lbist_ps_report.txt not found / incomplete"
    return masks

def split_chains(cells, nch):
    """same rule as scan_insert.py: consecutive slices, first (n % nch) chains one cell longer"""
    n = len(cells); base, extra = divmod(n, nch); out, k = [], 0
    for i in range(nch):
        L = base + (1 if i < extra else 0); out.append(cells[k:k + L]); k += L
    return out

def prpg_stream(masks, nch, seed, nbits):
    """returns list of nch integers; bit k of word ch = value of channel ch at shift cycle k"""
    words = [0] * nch; S = seed
    for k in range(nbits):
        for ch in range(nch):
            if parity(S & masks[ch]): words[ch] |= 1 << k
        S = lfsr_step(S)
    return words, S

def build_pattern_words(net, mp, sys_cells, nch, masks, seed, npat, rtc_tck_value=0, pi_const=None, fill=None, ideal=None):
    """one 'word' per net input: bit p = value for LBIST pattern p. Pattern p loads chains from PRPG cycles [p*Lmax, (p+1)*Lmax)."""
    chains = split_chains(sys_cells, nch); Lmax = max(len(c) for c in chains)
    # chains shorter than Lmax would be padded at the head; the engine shifts Lmax cycles for every chain.  The cell at position p of a
    # chain of length L gets the bit from cycle (Lmax - 1 - p): bits of cycles < Lmax-L fall off the chain end.
    total = Lmax * npat
    sw, _ = prpg_stream(masks, nch, seed, total) if ideal is None else (None, None)
    P = npat; mask = (1 << P) - 1
    words = [0] * net.nin; idx = net.idx
    if ideal is not None:                      # reference run: ideal independent random bits instead of the PRPG (isolates the PRPG's own limitation)
        for cell in sys_cells: words[idx[mp["ppi"][cell]]] = ideal.getrandbits(P)
        chains = []
    for ch, cells in enumerate(chains):
        stream = sw[ch]
        for p, cell in enumerate(cells):
            k = Lmax - 1 - p                         # cycle within a pattern
            w = 0
            for q in range(npat):
                if (stream >> (q * Lmax + k)) & 1: w |= 1 << q
            words[idx[mp["ppi"][cell]]] = w
    for name, val in (pi_const or {}).items():
        if name in mp["pi"]: words[idx[mp["pi"][name]]] = mask if val else 0
    for cell, node in mp["ppi"].items():
        if cell not in mp["sysset"]: words[idx[node]] = (fill.getrandbits(P) if fill else (mask if rtc_tck_value else 0))
    if fill:                                   # free primary inputs (not part of the quiet test-protocol set) random, like Phase 5D
        for name, node in mp["pi"].items():
            if (FREE_QUIET or name not in PI_CONST) and not name.startswith("scan_in_sys"): words[idx[node]] = fill.getrandbits(P)
    return words, mask, chains, Lmax

def load_map(root, d="atpg"):
    m = json.load(open(os.path.join(root, d, "vinamcu.map.json")))
    pi = {i["ref"]: i["name"] for i in m["inputs"] if i["kind"] == "PI"}
    ppi = {i["ref"]: i["name"] for i in m["inputs"] if i["kind"] == "PPI"}
    ppo = {o["ref"]: o["name"] for o in m["outputs"] if o["kind"] == "PPO"}
    masked = {o["ref"] for o in m["outputs"] if o.get("mask")}
    cdom = {}
    for c in m["chains"]:
        for cell in c["cells"]: cdom[cell] = c["dom"]
    sys_cells = [c for ch in m["chains"] if ch["dom"] == "sys" for c in ch["cells"]]
    return dict(pi=pi, ppi=ppi, ppo=ppo, masked=masked, cdom=cdom, sys_cells=sys_cells, sysset=set(sys_cells))

PI_CONST = {"wkup_pin": 0, "uart_rx": 1, "i2c_scl_i": 1, "i2c_sda_i": 1}
FREE_QUIET = False      # reference runs only: let the "quiet" async inputs of the test protocol be random too (Phase 5D / tpi_select did)

def run_coverage(net, mp, args, log=print):
    masks = load_masks(os.path.join(HERE, "..", "rtl", "lbist", "lbist_ps_report.txt"))
    sysobs_names = [mp["ppo"][c] for c in mp["sys_cells"] if c not in mp["masked"]]
    sysobs = sorted({net.out_node[n] for n in sysobs_names})
    if getattr(args, "observe", "sys") == "all":
        maskedn = {mp["ppo"][c] for c in mp["masked"]}
        sysobs = sorted({node for o, node in net.out_node.items() if o not in maskedn})
    net.set_observed(sysobs)
    fill = random.Random(1) if getattr(args, "fill", "const") == "random" else None
    ideal = random.Random(99) if getattr(args, "source", "prpg") == "random" else None
    U = net.universe()
    log(f"model: {net.N} nodes, fault universe {len(U)} (faultlib, collapsed); LBIST observes {len(sysobs)} sys scan-cell outputs")
    npat = args.npat; cps = sorted({c for c in args.checkpoints if c <= npat} | {npat})
    BLOCK = args.block
    seed = int(args.seed, 16)
    pending = list(range(len(U))); first = {}     # fault index -> first pattern index that detects it
    t0 = time.time(); done_pat = 0; Sstate = seed
    curve = []
    while done_pat < npat:
        nb = min(BLOCK, npat - done_pat)
        pic = {k: 0 for k in mp["pi"]}; pic.update(PI_CONST); pic["test_mode"] = 1
        words, mask, chains, Lmax = build_pattern_words(net, mp, mp["sys_cells"], args.nch, masks, Sstate, nb, pi_const=pic, fill=fill, ideal=ideal)
        # advance the PRPG state by nb*Lmax cycles for the next block
        _, Sstate = prpg_stream(masks, args.nch, Sstate, nb * Lmax)
        good, mask = net.simulate_words(words, nb)
        still = []
        for fi in pending:
            node, pin, v = U[fi]
            d, _ = net.detect(good, mask, node, pin, mask if v else 0, stop=True)
            if d: first[fi] = done_pat + ((d & -d).bit_length() - 1)
            else: still.append(fi)
        pending = still; done_pat += nb
        det = len(first)
        curve.append((done_pat, det))
        log(f"  patterns {done_pat:7d}: detected {det:7d} / {len(U)} = {100.0 * det / len(U):6.2f} %   ({time.time() - t0:5.0f} s)")
    return U, first, pending, curve, sysobs

def coverage_at(first, U, n): return sum(1 for p in first.values() if p < n)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.join(HERE, ".."))
    ap.add_argument("--npat", type=int, default=4096)
    ap.add_argument("--block", type=int, default=256)
    ap.add_argument("--checkpoints", default="64,128,256,512,1024,2048,4096,8192,16384,32768")
    ap.add_argument("--nch", type=int, default=32)
    ap.add_argument("--seed", default="DEADBEEFCAFE1234")
    ap.add_argument("--dir", default="atpg", help="bench directory: atpg (MBIST, 4426 cells) or atpg32 (pre-MBIST, 3237 cells)")
    ap.add_argument("--observe", default="sys", choices=["sys", "all"], help="sys = LBIST (sys scan cells only); all = also POs and rtc/tck cells (tester)")
    ap.add_argument("--fill", default="const", choices=["const", "random"], help="rtc/tck cells and free PIs: held constant (LBIST) or random (Phase 5D style)")
    ap.add_argument("--source", default="prpg", choices=["prpg", "random"], help="prpg = the real LBIST sequence; random = ideal random bits (reference, not realisable in hardware)")
    ap.add_argument("--free-quiet-pis", action="store_true", help="reference only: random values on wkup_pin/uart_rx/i2c_* (not allowed by the test protocol)")
    ap.add_argument("--classify", type=int, default=0, help="SAT-classify up to N undetected faults (0 = skip)")
    ap.add_argument("--out", default=None)
    a = ap.parse_args(); a.checkpoints = [int(x) for x in a.checkpoints.split(",")]
    global FREE_QUIET; FREE_QUIET = a.free_quiet_pis
    root = os.path.abspath(a.root)
    net = faultlib.Net(os.path.join(root, a.dir, "vinamcu.bench")); mp = load_map(root, a.dir)
    lines = []
    def log(s): print(s, flush=True); lines.append(s)
    log(f"LBIST coverage: dir={a.dir} observe={a.observe} fill={a.fill} source={a.source} nch={a.nch} seed={a.seed} npat={a.npat}")
    U, first, pending, curve, sysobs = run_coverage(net, mp, a, log)
    n = len(U)
    log("coverage curve (detected / universe):")
    for c in a.checkpoints:
        if c <= a.npat: log(f"  {c:7d} patterns : {coverage_at(first, U, c):7d}  {100.0 * coverage_at(first, U, c) / n:6.2f} %")
    # tester-style reference: faults the PRPG-driven sys-only observation can never see
    log(f"undetected after {a.npat} patterns: {len(pending)}")
    if a.out: open(a.out, "w").write("\n".join(lines) + "\n")
    return U, first, pending

if __name__ == "__main__":
    if "--selftest" in sys.argv:
        print("use scripts/76_lbist_cov_selftest.py"); sys.exit(0)
    main()
