#!/usr/bin/env python3
"""Phase 6A: functional-fault coverage of the MBIST march algorithms.
Independent python model (NOT derived from the RTL): word-oriented RAM with injectable faults.
Fault classes: SAF0/1, TF(up/down), CFin, CFid (inter-word and intra-word), AF (no-access, alias, multi-access).
Exhaustive over a reduced array (default 8 words x 8 bits = 64 cells): march coverage is size independent for these
classes (all are per cell / per pair); the full 1024x32 instance is exercised by the CXXRTL harness (sampled faults).
Detection = at least one read mismatch while following exactly the RTL op order (mbist_algo.ops_seq).
Usage: python3 scripts/50_mbist_faultmodel.py [--words 8] [--bits 8] [--out reports/50_mbist_faultmatrix.rpt]"""
import sys, os, argparse, itertools, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mbist_algo import ALGOS, NAME, ops_seq, complexity, W0, W1, R0, R1

class FMem:
    """fault tuple kinds:
       ('saf',v,w,b) ('tf',dirn,w,b) dirn 'u': cannot rise, 'd': cannot fall
       ('cfin',aw,ab,tr,vw,vb) aggressor transition tr ('u'/'d') inverts victim
       ('cfid',aw,ab,tr,vw,vb,val) aggressor transition forces victim to val
       ('af0',a) address a reaches no cell   ('af1',a,a2) a reaches only cell-word a2
       ('af2',a,a2) a reaches both words (reads OR-ed)"""
    def __init__(self, words, bits, fault=None, init=0):
        self.W, self.B, self.f = words, bits, fault
        self.m = [init] * words
        self.full = (1 << bits) - 1
        if fault and fault[0] == 'saf': self._saf()
    def _saf(self):
        _, v, w, b = self.f
        self.m[w] = (self.m[w] | (1 << b)) if v else (self.m[w] & ~(1 << b))
    def targets(self, a):
        f = self.f
        if f and f[0] == 'af0' and f[1] == a: return []
        if f and f[0] == 'af1' and f[1] == a: return [f[2]]
        if f and f[0] == 'af2' and f[1] == a: return [a, f[2]]
        return [a]
    def write(self, a, val):
        for t in self.targets(a):
            old = self.m[t]; new = val & self.full
            f = self.f
            if f and f[0] == 'tf' and f[2] == t:
                bit = 1 << f[3]
                if f[1] == 'u' and not (old & bit) and (new & bit): new = (new & ~bit)
                if f[1] == 'd' and (old & bit) and not (new & bit): new |= bit
            self.m[t] = new
            if f and f[0] == 'saf': self._saf()
            if f and f[0] in ('cfin', 'cfid') and f[1] == t:
                ab = 1 << f[2]
                rose = not (old & ab) and (new & ab); fell = (old & ab) and not (new & ab)
                if (f[3] == 'u' and rose) or (f[3] == 'd' and fell):
                    vw, vb = f[4], 1 << f[5]
                    if f[0] == 'cfin': self.m[vw] ^= vb
                    else: self.m[vw] = (self.m[vw] | vb) if f[6] else (self.m[vw] & ~vb)
                    if f[0] == 'saf': self._saf()
    def read(self, a):
        t = self.targets(a)
        if not t: return 0
        r = 0
        for x in t: r |= self.m[x]
        return r

def run(algo, depth, mem, bg, apar, stop=True):
    """returns (detected, first_fail_addr, n_mismatch)"""
    full = mem.full; first = None; nm = 0
    for e, i, a, op in ops_seq(algo, depth):
        d0 = (bg ^ (full if (apar and (a & 1)) else 0)) & full
        d = (~d0 & full) if op in (W1, R1) else d0
        if op in (W0, W1): mem.write(a, d)
        else:
            if mem.read(a) != d:
                nm += 1
                if first is None: first = a
                if stop: return True, first, nm
    return nm > 0, first, nm

def enum_faults(W, B):
    cells = [(w, b) for w in range(W) for b in range(B)]
    F = {}
    F['SAF0'] = [('saf', 0, w, b) for w, b in cells]
    F['SAF1'] = [('saf', 1, w, b) for w, b in cells]
    F['TF_up'] = [('tf', 'u', w, b) for w, b in cells]
    F['TF_down'] = [('tf', 'd', w, b) for w, b in cells]
    pairs_inter = [(a, v) for a in cells for v in cells if a[0] != v[0]]
    pairs_intra = [(a, v) for a in cells for v in cells if a[0] == v[0] and a[1] != v[1]]
    for nm, prs in (('inter', pairs_inter), ('intra', pairs_intra)):
        F['CFin_' + nm] = [('cfin', a[0], a[1], tr, v[0], v[1]) for a, v in prs for tr in 'ud']
        F['CFid_' + nm] = [('cfid', a[0], a[1], tr, v[0], v[1], val) for a, v in prs for tr in 'ud' for val in (0, 1)]
    F['AF_noaccess'] = [('af0', a) for a in range(W)]
    F['AF_alias'] = [('af1', a, a2) for a in range(W) for a2 in range(W) if a != a2]
    F['AF_multi'] = [('af2', a, a2) for a in range(W) for a2 in range(W) if a != a2]
    return F

def backgrounds(B):
    """solid + log2(B) 'column stripe' backgrounds needed for intra-word coupling"""
    bgs = [0]; k = 1
    while k < B:
        pat = 0
        for b in range(B):
            if (b // k) % 2: pat |= 1 << b
        bgs.append(pat); k *= 2
    return bgs

def coverage(W, B, algo, bgs, apar=False, init=0):
    if algo == 4:   # Checkerboard is only meaningful with address-parity data (cfg_apar=1) and a 0101.. background
        apar = True; bgs = [int('01' * B, 2) & ((1 << B) - 1)]
    F = enum_faults(W, B); res = {}
    for cls, lst in F.items():
        det = 0
        for f in lst:
            hit = False
            for bg in bgs:
                ok, _, _ = run(algo, W, FMem(W, B, f, init), bg, apar)
                if ok: hit = True; break
            det += hit
        res[cls] = (det, len(lst))
    return res

if __name__ == "__main__":
    ap = argparse.ArgumentParser(); ap.add_argument('--words', type=int, default=8)
    ap.add_argument('--bits', type=int, default=8); ap.add_argument('--out', default='reports/50_mbist_faultmatrix.rpt')
    a = ap.parse_args(); W, B = a.words, a.bits
    bgs_all = backgrounds(B)
    lines = [f"MBIST march fault-coverage matrix -- exhaustive on {W} words x {B} bits ({W*B} cells), memory powers up to all-0",
             f"Checkerboard column always uses bg=0101.. with cfg_apar=1 (address-parity data); other algos: solid bg=0 / multi-bg.",
             f"backgrounds for 'multi-bg' column: {[hex(x) for x in bgs_all]}  (solid + column stripes)", ""]
    classes = list(enum_faults(W, B).keys())
    table = {}
    for algo in ALGOS:
        table[algo] = {'solid': coverage(W, B, algo, [0]), 'multi': coverage(W, B, algo, bgs_all)}
    for mode in ('solid', 'multi'):
        lines.append(f"=== {'SOLID background (bg=0)' if mode == 'solid' else 'MULTI background (all stripes)'} : detected/total (%) ===")
        hdr = f"{'fault class':14s}" + "".join(f"{NAME[x] + ' ' + str(complexity(x)) + 'N':>18s}" for x in ALGOS)
        lines.append(hdr)
        for c in classes:
            row = f"{c:14s}"
            for x in ALGOS:
                d, n = table[x][mode][c]; row += f"{d}/{n} ({100.0*d/n:5.1f}%)".rjust(18)
            lines.append(row)
        lines.append("")
    out = "\n".join(lines); print(out)
    os.makedirs(os.path.dirname(a.out) or '.', exist_ok=True); open(a.out, 'w').write(out + "\n")
    json.dump({str(x): {m: {c: list(v) for c, v in table[x][m].items()} for m in table[x]} for x in table},
              open(a.out.replace('.rpt', '.json'), 'w'), indent=1)
    # Hard assertions = textbook guarantees (fail the script if the model/algorithms disagree with theory)
    errs = []
    for x in ALGOS:
        for c in (('SAF0', 'SAF1', 'AF_noaccess') if x == 4 else ('SAF0', 'SAF1', 'AF_noaccess', 'AF_alias', 'AF_multi')):
            d, n = table[x]['solid'][c]
            if d != n: errs.append(f"{NAME[x]} must detect all {c}, got {d}/{n}")
    for x in (1, 2, 3):   # March C-/A/B: TF and inter-word CFin/CFid fully covered (theory: C- covers unlinked CFs)
        for c in ('TF_up', 'TF_down', 'CFin_inter'):
            d, n = table[x]['solid'][c]
            if d != n: errs.append(f"{NAME[x]} must detect all {c}, got {d}/{n}")
    d, n = table[1]['solid']['CFid_inter']
    if d != n: errs.append(f"March C- must detect all CFid_inter, got {d}/{n}")
    d, n = table[1]['multi']['CFid_intra']
    if d != n: errs.append(f"March C- with multi-background must detect all CFid_intra, got {d}/{n}")
    print("MODEL SELF-CHECK:", "PASSED" if not errs else "FAILED"); [print("  ", e) for e in errs]
    sys.exit(1 if errs else 0)
