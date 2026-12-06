#!/usr/bin/env python3
"""Phase 7A: LBIST PRPG polynomial / phase-shifter generator and checker.

PRPG   : 64-bit Galois LFSR, p(x) = x^64 + x^63 + x^61 + x^60 + 1   (primitive: verified here, not assumed)
         S' = (S << 1) ^ (S[63] ? P64_LOW : 0)         S(t) = x^t * seed  (mod p)
MISR   : width 8/16/32/64 Galois MISR, primitive polynomials verified here.
Phase shifter: channel i = XOR of 3 LFSR stages.  A tap set T is a linear functional L_T(y) = coeff_0(y*kappa_T) in GF(2^64);
         channel(t) = coeff_0(seed * x^t * kappa_T) = base_channel(t + d_T) with d_T = dlog_x(kappa_T).
         kappa_T is solved from a 64x64 Hankel system, d_T by Pohlig-Hellman (2^64-1 is a product of 7 small primes),
         so the phase separation between any two channels is EXACT, not estimated.
Usage:  python3 scripts/lbist_gen.py --gen      rewrite rtl/lbist/lbist_phase_shifter.v and rtl/lbist/lbist_ps_report.txt
        python3 scripts/lbist_gen.py --check    verify polynomials + file is up to date + algebra (exit 1 on any failure)
"""
import sys, os, math, random

# ----------------------------------------------------------------------------- GF(2^n)
class GF:
    def __init__(s, n, low):
        s.n, s.low, s.mask, s.N = n, low, (1 << n) - 1, (1 << n) - 1
    def mulx(s, a):
        a <<= 1
        return ((a & s.mask) ^ s.low) if (a >> s.n) else a
    def mul(s, a, b):
        r = 0
        while b:
            if b & 1: r ^= a
            b >>= 1; a = s.mulx(a)
        return r
    def pow(s, a, e):
        r = 1
        while e:
            if e & 1: r = s.mul(r, a)
            a = s.mul(a, a); e >>= 1
        return r
    def xpow(s, e): return s.pow(2, e % s.N)

# polynomial = x^n + LOW ;  (n, LOW, prime factors of 2^n - 1)
POLYS = {
    8:  (0x1D,                                         [3, 5, 17]),
    16: ((1 << 15) | (1 << 13) | (1 << 4) | 1,         [3, 5, 17, 257]),
    32: ((1 << 22) | (1 << 2) | (1 << 1) | 1,          [3, 5, 17, 257, 65537]),
    64: ((1 << 63) | (1 << 61) | (1 << 60) | 1,        [3, 5, 17, 257, 641, 65537, 6700417]),
}
MAXCH = 64
MINSEP = 1 << 48          # required minimum phase separation between any two channels (stream length < 2^48 patterns*chlen)

def check_primitive(n):
    low, fac = POLYS[n]; gf = GF(n, low); N = gf.N
    prod = 1
    for q in fac: prod *= q
    assert prod == N, f"factor list of 2^{n}-1 wrong"
    # order of x is exactly N  =>  ring GF(2)[x]/(p) has a unit of order 2^n-1  =>  it is a field and p is primitive
    ok = gf.xpow(N) == 1 and all(gf.xpow(N // q) != 1 for q in fac)
    return ok

# ----------------------------------------------------------------------------- discrete log (Pohlig-Hellman + BSGS)
def dlog(gf, fac, h):
    N = gf.N; res = []
    for q in fac:
        gq, hq = gf.pow(2, N // q), gf.pow(h, N // q)
        m = math.isqrt(q) + 1
        tab, cur = {}, 1
        for j in range(m):
            tab.setdefault(cur, j); cur = gf.mul(cur, gq)
        step = gf.pow(cur, N - 1)          # inverse of g_q^m
        gam, e = hq, None
        for i in range(m + 1):
            if gam in tab: e = i * m + tab[gam]; break
            gam = gf.mul(gam, step)
        assert e is not None and e < q, "dlog failed"
        res.append((e, q))
    d, M = 0, 1                              # CRT
    for e, q in res:
        t = ((e - d) * pow(M, -1, q)) % q
        d += M * t; M *= q
    d %= N
    assert gf.xpow(d) == h
    return d

# ----------------------------------------------------------------------------- tap set -> kappa -> delay
def kappa_of_taps(gf, taps_mask):
    n = gf.n
    s, st = [], 1
    for t in range(2 * n - 1):
        s.append(st & 1); st = gf.mulx(st)
    rows = []
    for i in range(n):
        r = 0
        for k in range(n):
            if s[i + k]: r |= 1 << k
        rows.append(r | (((taps_mask >> i) & 1) << n))
    piv = []
    for c in range(n):                       # gauss-jordan over GF(2)
        p = next((i for i in range(len(piv), n) if (rows[i] >> c) & 1), None)
        assert p is not None, "singular Hankel system"
        rows[len(piv)], rows[p] = rows[p], rows[len(piv)]
        for i in range(n):
            if i != len(piv) and (rows[i] >> c) & 1: rows[i] ^= rows[len(piv)]
        piv.append(c)
    kappa = 0
    for r, c in enumerate(piv):
        if (rows[r] >> n) & 1: kappa |= 1 << c
    for i in range(n):                       # verify: coeff0(x^i * kappa) == T_i
        assert (gf.mul(gf.xpow(i), kappa) & 1) == ((taps_mask >> i) & 1), "kappa verification failed"
    return kappa

def parity(x): return bin(x).count("1") & 1

def build_channels(seed=7, w=3):
    gf = GF(64, POLYS[64][0]); fac = POLYS[64][1]; rnd = random.Random(seed)
    chans, used = [], set()
    while len(chans) < MAXCH:
        taps = tuple(sorted(rnd.sample(range(64), w)))
        mask = sum(1 << t for t in taps)
        if mask in used: continue
        d = dlog(gf, fac, kappa_of_taps(gf, mask))
        if all(min((d - e) % gf.N, (e - d) % gf.N) >= MINSEP for _, e in chans):
            chans.append((taps, d)); used.add(mask)
    return chans

def gen_verilog(chans):
    L = ["// AUTO-GENERATED by scripts/lbist_gen.py --gen -- do not edit by hand",
         "// LBIST phase shifter: channel i = XOR of 3 LFSR stages. Delays/separations: see lbist_ps_report.txt",
         "module lbist_phase_shifter (", "  input  wire [63:0] s,", "  output wire [63:0] ch", ");"]
    for i, (taps, d) in enumerate(chans):
        L.append(f"  assign ch[{i}] = " + " ^ ".join(f"s[{t}]" for t in taps) + ";")
    L += ["endmodule", ""]
    return "\n".join(L)

def gen_report(chans):
    N = (1 << 64) - 1
    L = ["LBIST phase shifter report (delay d_i = steps by which channel i LEADS channel stage-0 style base sequence)",
         f"PRPG polynomial x^64+x^63+x^61+x^60+1, period 2^64-1 = {N}",
         f"required minimum separation: 2^48 = {MINSEP}", "ch  taps            delay d_i", ]
    for i, (taps, d) in enumerate(chans): L.append(f"{i:2d}  {str(list(taps)):15s} {d}")
    ds = sorted(d for _, d in chans)
    gaps = [(b - a) for a, b in zip(ds, ds[1:])] + [N - ds[-1] + ds[0]]
    L.append(f"minimum circular separation over all {len(chans)} channels: {min(gaps)}  (= 2^{math.log2(min(gaps)):.2f})")
    return "\n".join(L) + "\n"

def lfsr_step(S): return (((S << 1) & ((1 << 64) - 1)) ^ POLYS[64][0]) if (S >> 63) & 1 else (S << 1)

def algebra_check(chans, trials=48):
    """independent: bit-level LFSR + stage XOR must equal base channel advanced by d_i (field multiplication)"""
    gf = GF(64, POLYS[64][0]); rnd = random.Random(99); bad = 0
    for i, (taps, d) in enumerate(chans):
        xd = gf.xpow(d); mask = sum(1 << t for t in taps)
        S = rnd.getrandbits(64) | 1
        for _ in range(trials):
            if parity(S & mask) != (gf.mul(S, xd) & 1): bad += 1
            S = lfsr_step(S)
    return bad

def stats_check(chans, steps=1 << 14):
    """balance of every channel and pairwise correlation over `steps` bits (statistical sanity, not a proof)"""
    S = 0x0123456789ABCDEF; col = [[] for _ in chans]; masks = [sum(1 << t for t in tp) for tp, _ in chans]
    for _ in range(steps):
        for i, m in enumerate(masks): col[i].append(parity(S & m))
        S = lfsr_step(S)
    worst_bal = max(abs(sum(c) / steps - 0.5) for c in col)
    worst_cor = 0.0
    for i in range(0, len(col)):
        for j in range(i + 1, len(col)):
            agree = sum(1 for a, b in zip(col[i], col[j]) if a == b) / steps
            worst_cor = max(worst_cor, abs(agree - 0.5))
    return worst_bal, worst_cor

if __name__ == "__main__":
    here = os.path.dirname(os.path.abspath(__file__)); rtl = os.path.join(here, "..", "rtl", "lbist")
    vf, rf = os.path.join(rtl, "lbist_phase_shifter.v"), os.path.join(rtl, "lbist_ps_report.txt")
    if "--gen" in sys.argv or "--check" in sys.argv:
        errs = []
        for n in POLYS:
            ok = check_primitive(n); print(f"polynomial degree {n:2d} primitive: {'yes' if ok else 'NO'}")
            if not ok: errs.append(f"degree-{n} polynomial is not primitive")
        chans = build_channels()
        bad = algebra_check(chans); print(f"phase-shifter algebra (bit-level LFSR vs field delay), {MAXCH} channels: mismatches {bad}")
        if bad: errs.append("phase shifter algebra mismatch")
        wb, wc = stats_check(chans[:32]); print(f"statistics over 16384 bits, 32 channels: worst |ones-0.5| = {wb:.4f}, worst |agree-0.5| = {wc:.4f}")
        if wb > 0.02 or wc > 0.02: errs.append("channel statistics out of range")
        v, r = gen_verilog(chans), gen_report(chans)
        if "--gen" in sys.argv:
            open(vf, "w").write(v); open(rf, "w").write(r); print("wrote", vf, rf)
        else:
            cur = open(vf).read() if os.path.exists(vf) else None
            if cur != v: errs.append("rtl/lbist/lbist_phase_shifter.v is out of date (run --gen)")
        print(r.splitlines()[-1])
        print("GEN CHECK:", "PASSED" if not errs else "FAILED"); [print("  ", e) for e in errs]
        sys.exit(1 if errs else 0)
    print(__doc__)
