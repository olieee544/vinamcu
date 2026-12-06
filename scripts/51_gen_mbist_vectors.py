#!/usr/bin/env python3
"""Phase 6A: generate golden vectors for the RTL harness from the independent python fault model.
Line: algo bg apar stop init ftype a1 b1 a2 b2 val | exp_detect exp_first exp_nmism
ftype: 0 none, 1 saf(val), 2 tf (val 0=cannot rise,1=cannot fall), 3 cfin (val 0=agg rises,1=falls),
       4 cfid (val=tr*2+forced), 5 af0, 6 af1, 7 af2     (all on the real geometry: 1024 words x 32 bits)"""
import sys, os, random
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mbist_algo import ALGOS
from importlib import import_module
fm = import_module("50_mbist_faultmodel")
W, B = 1024, 32
FULL = (1 << B) - 1

def to_fault(ft, a1, b1, a2, b2, val):
    if ft == 0: return None
    if ft == 1: return ('saf', val, a1, b1)
    if ft == 2: return ('tf', 'd' if val else 'u', a1, b1)
    if ft == 3: return ('cfin', a1, b1, 'd' if val else 'u', a2, b2)
    if ft == 4: return ('cfid', a1, b1, 'd' if (val >> 1) else 'u', a2, b2, val & 1)
    if ft == 5: return ('af0', a1)
    if ft == 6: return ('af1', a1, a2)
    if ft == 7: return ('af2', a1, a2)

def main(n_per_class, seed, out):
    rnd = random.Random(seed); vec = []
    cfgs = [(0x00000000, 0), (0x55555555, 0), (0x0F0F0F0F, 1)]
    for algo in ALGOS:
        for bg, ap in cfgs:
            for init in (0, 1):
                vec.append((algo, bg, ap, 0, init, 0, 0, 0, 0, 0, 0))                   # fault-free, run to the end
            for ft in range(1, 8):
                for _ in range(n_per_class):
                    a1, a2 = rnd.randrange(W), rnd.randrange(W)
                    while a2 == a1: a2 = rnd.randrange(W)
                    b1, b2 = rnd.randrange(B), rnd.randrange(B)
                    if ft in (3, 4) and rnd.random() < 0.4: a2 = a1; b2 = (b1 + 1 + rnd.randrange(B - 1)) % B   # intra-word
                    val = rnd.randrange(2 if ft in (1, 2, 3) else 4) if ft in (1, 2, 3, 4) else 0
                    stop = rnd.randrange(2)
                    vec.append((algo, bg, ap, stop, rnd.randrange(2), ft, a1, b1, a2, b2, val))
    lines = []
    for (algo, bg, ap, stop, init, ft, a1, b1, a2, b2, val) in vec:
        m = fm.FMem(W, B, to_fault(ft, a1, b1, a2, b2, val), init=FULL if init else 0)
        det, first, nm = fm.run(algo, W, m, bg, bool(ap), stop=bool(stop))
        lines.append(f"{algo} {bg} {ap} {stop} {init} {ft} {a1} {b1} {a2} {b2} {val} {int(det)} {-1 if first is None else first} {nm}")
    open(out, "w").write("\n".join(lines) + "\n")
    print(f"wrote {len(lines)} vectors -> {out}; detected: {sum(1 for l in lines if l.split()[11]=='1')}")

if __name__ == "__main__":
    main(int(sys.argv[1]) if len(sys.argv) > 1 else 6, int(sys.argv[2]) if len(sys.argv) > 2 else 1,
         sys.argv[3] if len(sys.argv) > 3 else "tb/mbist/vectors.txt")
