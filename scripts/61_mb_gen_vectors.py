#!/usr/bin/env python3
"""Phase 6B: random fault sets + an INDEPENDENT repairability oracle (plain set-cover, not the RTL algorithm).
Fault types (same codes as tb/mbist/fi_func.vh): 1 SAF cell, 2 TF-up, 3 TF-down, 4 column SAF, 5 row SAF.
Oracle: with NSR spare rows and NSC spare columns, the fault set is repairable iff there is a column set C (|C|<=NSC)
such that, after removing C, no column fault is left and the number of distinct rows still containing a faulty cell
(cell faults outside C, row faults) is <= NSR.   Every injected fault is detected by March C- (SAF/TF/CF classes), so the
oracle needs no visibility model.
Line: bank nf {typ val row col}*nf exp_repairable
"""
import sys, random, itertools
NSR, NSC = 2, 1

def oracle(faults):
    colf = {c for (t, v, r, c) in faults if t == 4}
    for k in range(NSC + 1):
        for C in itertools.combinations(range(32), k):
            Cs = set(C)
            if colf - Cs: continue
            rows = set()
            for (t, v, r, c) in faults:
                if t in (1, 2, 3) and c not in Cs: rows.add(r)
                if t == 5: rows.add(r)
            if len(rows) <= NSR: return 1
    return 0

def gen(n, seed):
    rnd = random.Random(seed); out = []
    for _ in range(n):
        nf = rnd.randint(1, 5); faults = []; seen = set()
        rpool = [rnd.randrange(1024) for _ in range(3)]; cpool = [rnd.randrange(32) for _ in range(3)]
        while len(faults) < nf:
            t = rnd.choices([1, 2, 3, 4, 5], [40, 12, 12, 15, 15])[0]
            r = rnd.choice(rpool) if rnd.random() < 0.6 else rnd.randrange(1024)
            c = rnd.choice(cpool) if rnd.random() < 0.6 else rnd.randrange(32)
            v = rnd.randrange(2)
            key = (t, r, c) if t in (1, 2, 3) else (t, 0, c) if t == 4 else (t, r, 0)
            if key in seen: continue
            if t in (1, 2, 3) and any(f[0] in (1, 2, 3) and f[2] == r and f[3] == c for f in faults): continue
            if t == 5 and any(f[0] == 5 and f[2] == r for f in faults): continue
            if t == 4 and any(f[0] == 4 and f[3] == c for f in faults): continue
            seen.add(key); faults.append((t, v, r, c))
        out.append((rnd.randrange(2), faults, oracle(faults)))
    return out

if __name__ == "__main__":
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 60
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 7
    path = sys.argv[3] if len(sys.argv) > 3 else "build_mbist/repair_vectors.txt"
    vecs = gen(n, seed)
    with open(path, "w") as f:
        for b, fl, e in vecs:
            f.write(f"{b} {len(fl)} " + " ".join(f"{t} {v} {r} {c}" for t, v, r, c in fl) + f" {e}\n")
    print(f"wrote {len(vecs)} repair vectors -> {path}; repairable: {sum(e for _,_,e in vecs)}, unrepairable: {sum(1-e for _,_,e in vecs)}")
