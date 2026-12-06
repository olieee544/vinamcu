#!/usr/bin/env python3
"""Phase 7A: independent bit-level model of the LBIST engine + synthetic scan design + vector generator + MISR theory checks.
 --selfcheck            theory checks that need no RTL: LFSR/MISR maximal period (8,16 bit brute force), single-error never aliases,
                        MISR aliasing rate ~ 2^-W (W=8, Monte Carlo), model determinism
 --vectors DIR          write DIR/lbist_vec_<cfg>.txt for the CXXRTL harness (cfg A: 32x24/W32, B: 16x10/W16, C: 32x144/W32)
The model uses the tap sets of rtl/lbist/lbist_ps_report.txt (the RTL uses rtl/lbist/lbist_phase_shifter.v: any disagreement shows up as a sim mismatch).
Synthetic design: NCH*CHLEN scan cells, capture function of 4 gate types over random cells (some with 4-5 input AND/OR = random-pattern-resistant)."""
import sys, os, re, random
HERE = os.path.dirname(os.path.abspath(__file__))
M64 = (1 << 64) - 1
LOW64 = (1 << 63) | (1 << 61) | (1 << 60) | 1
MISR_LOW = {8: 0x1D, 16: 0xA011, 32: 0x400007, 64: LOW64}

def parity(x): return bin(x).count("1") & 1
def lfsr_step(S): return (((S << 1) & M64) ^ LOW64) if (S >> 63) & 1 else (S << 1)
def misr_step(m, din, w):
    mask = (1 << w) - 1
    return (((m << 1) & mask) ^ (MISR_LOW[w] if (m >> (w - 1)) & 1 else 0) ^ din) & mask

def load_taps(path=os.path.join(HERE, "..", "rtl", "lbist", "lbist_ps_report.txt")):
    masks = []
    for line in open(path):
        m = re.match(r"\s*(\d+)\s+\[(\d+), (\d+), (\d+)\]\s+\d+", line)
        if m: masks.append(sum(1 << int(m.group(k)) for k in (2, 3, 4)))
    assert len(masks) == 64, "phase-shifter report not found / incomplete (run lbist_gen.py --gen)"
    return masks

class Dut:
    """synthetic full-scan design: capture(cells) -> new cells; cell index = chain*CHLEN + pos (pos 0 = nearest scan-in)"""
    def __init__(s, nch, chlen, seed):
        s.nch, s.chlen, s.n = nch, chlen, nch * chlen
        r = random.Random(seed); s.tab = []
        for i in range(s.n):
            t = i % 4; k = 2 if t in (0, 1) else 3 if t == 2 else 5
            s.tab.append((t,) + tuple(r.randrange(s.n) for _ in range(4)))
    def capture(s, c, fault=None):
        out = [0] * s.n
        for i, (t, a, b, cc, d) in enumerate(s.tab):
            if t == 0: v = c[a] ^ c[b]
            elif t == 1: v = c[a] & c[b]
            elif t == 2: v = (c[a] & c[b]) ^ c[cc]
            else: v = c[a] | c[b] | (c[cc] & c[d])
            out[i] = v
        if fault is not None: out[fault[0]] = fault[1]
        return out

def run(masks, nch, chlen, w, seed, npat, dut, fault=None):
    """exact model of lbist_engine + synthetic chains. returns (signature, captured responses list).
    A shift phase is evaluated in bulk (identical to chlen single shifts): cycle k outputs old chain cell chlen-1-k and
    inserts PRPG bits of cycle k, so after the phase cell pos holds the bit inserted at cycle chlen-1-pos."""
    S, M = seed, 0
    chains = [[0] * chlen for _ in range(nch)]; resp = []
    for ph in range(npat + 1):
        ins = []
        for k in range(chlen):
            if ph != 0:
                din = 0
                for ch in range(nch):
                    if chains[ch][chlen - 1 - k]: din |= 1 << ch
                M = misr_step(M, din, w)
            ins.append([parity(S & masks[ch]) for ch in range(nch)])
            S = lfsr_step(S)
        chains = [[ins[chlen - 1 - pos][ch] for pos in range(chlen)] for ch in range(nch)]
        if ph < npat:
            flat = dut.capture([b for c in chains for b in c], fault)
            chains = [flat[ch * chlen:(ch + 1) * chlen] for ch in range(nch)]
            resp.append(tuple(flat))
    return M, resp

def cycles_expected(chlen, npat): return (npat + 1) * chlen + npat + 2

def write_vectors(dirn, name, nch, chlen, w, npw, npat, nseeds, nfault, rnd):
    masks = load_taps(); dut = Dut(nch, chlen, 12345 + nch + chlen)
    lines = [f"CFG {nch} {chlen} {w} {npw} {dut.n}"]
    for i, t in enumerate(dut.tab): lines.append("T %d %d %d %d %d %d" % ((i,) + t))
    stats = dict(v=0, det=0, diff=0)
    for sd in range(nseeds):
        seed = rnd.getrandbits(64) | 1
        ff, ffresp = run(masks, nch, chlen, w, seed, npat, dut)
        mk = lambda fc, fv, gold, sig, diff: f"V {seed:x} {npat} {fc} {fv} {gold:x} {sig:x} {ff:x} {int(sig == gold)} {int(diff)} {cycles_expected(chlen, npat)}"
        lines.append(mk(-1, 0, ff, ff, 0)); stats["v"] += 1                      # fault free, right golden -> pass
        lines.append(mk(-1, 0, ff ^ 1, ff, 0)); stats["v"] += 1                  # fault free, wrong golden  -> fail
        for _ in range(nfault):
            fc, fv = rnd.randrange(dut.n), rnd.randrange(2)
            sig, resp = run(masks, nch, chlen, w, seed, npat, dut, (fc, fv))
            diff = resp != ffresp
            lines.append(mk(fc, fv, ff, sig, diff)); stats["v"] += 1; stats["diff"] += diff; stats["det"] += (sig != ff)
    for sd, npt in ((rnd.getrandbits(64) | 1, 0), (0, npat)):
        lines.append(f"E {sd:x} {npt}")
    open(os.path.join(dirn, f"lbist_vec_{name}.txt"), "w").write("\n".join(lines) + "\n")
    return stats

def selfcheck():
    errs = []
    # 1. maximal period of the 8/16-bit MISR polynomials used as plain LFSRs
    for w in (8, 16):
        m, n = 1, 0
        while True:
            m = misr_step(m, 0, w); n += 1
            if m == 1: break
        ok = n == (1 << w) - 1; print(f"MISR W={w}: period of the autonomous register = {n} (expect {(1 << w) - 1}) {'ok' if ok else 'BAD'}")
        if not ok: errs.append(f"W={w} period")
    # 2. single-bit error never aliases (exhaustive for W=8, stream length 64, every position and input)
    bad = 0
    for pos in range(64):
        for i in range(8):
            m = 0
            for t in range(64): m = misr_step(m, (1 << i) if t == pos else 0, 8)
            bad += (m == 0)
    print(f"W=8 single-bit errors: {8*64} cases, aliased {bad}"); 
    if bad: errs.append("single-bit error aliased")
    # 3. aliasing probability of random multi-bit error streams ~ 2^-W (W=8): MISR is linear, so alias <=> response of the error stream is 0
    r = random.Random(5); trials, alias, L = 150000, 0, 48
    for _ in range(trials):
        m, nz = 0, False
        for t in range(L):
            e = 0
            for b in range(8):
                if r.random() < 0.25: e |= 1 << b
            nz |= e != 0; m = misr_step(m, e, 8)
        alias += (m == 0)
    exp = trials / 256; sd = (exp * (1 - 1 / 256)) ** 0.5
    ok = abs(alias - exp) < 4 * sd
    print(f"W=8 random error streams: {alias} aliased of {trials}, expected {exp:.0f} +/- {sd:.0f} (2^-8)  {'ok' if ok else 'OUT OF RANGE'}")
    if not ok: errs.append("aliasing rate")
    # 4. determinism / sanity of the session model: fault-free signature non-trivial, fault changes it
    masks = load_taps(); dut = Dut(32, 24, 1)
    a, _ = run(masks, 32, 24, 32, 0xDEADBEEFCAFE1234, 20, dut); b, _ = run(masks, 32, 24, 32, 0xDEADBEEFCAFE1234, 20, dut)
    c, _ = run(masks, 32, 24, 32, 0xDEADBEEFCAFE1235, 20, dut)
    ok = a == b and a != 0 and a != c
    print(f"model determinism / seed sensitivity: {'ok' if ok else 'BAD'} (sig {a:08x} vs {c:08x})")
    if not ok: errs.append("model sanity")
    print("MODEL SELF-CHECK:", "PASSED" if not errs else "FAILED"); [print("  ", e) for e in errs]
    return not errs

if __name__ == "__main__":
    if "--selfcheck" in sys.argv: sys.exit(0 if selfcheck() else 1)
    if "--vectors" in sys.argv:
        d = sys.argv[sys.argv.index("--vectors") + 1]; os.makedirs(d, exist_ok=True); r = random.Random(11)
        for name, a in (("A", (32, 24, 32, 24, 40, 3, 120)), ("B", (16, 10, 16, 24, 30, 3, 80)), ("C", (32, 144, 32, 24, 12, 2, 20))):
            st = write_vectors(d, name, *a, r)
            print(f"cfg {name}: nch={a[0]} chlen={a[1]} W={a[2]} npat={a[4]}: {st['v']} runs, faults with response difference {st['diff']}, signature differs {st['det']}")
        sys.exit(0)
    print(__doc__)
