#!/usr/bin/env python3
"""Phase 7B: proves that the pattern-loading model of 75_lbist_coverage.py (cell position <-> PRPG cycle) equals what the REAL RTL
leaves in unequal-length scan chains.  Runs lbist_engine (Yosys CXXRTL) with chains of 129/128 cells, compares chains before capture 1 and 2."""
import sys, os, subprocess, re
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, "..")
sys.path.insert(0, HERE)
import importlib; cov = importlib.import_module("75_lbist_coverage")
def main():
    NCH, nbase, nextra = 32, 128, 13          # 13*129 + 19*128 = 4109 = number of sys cells of the MBIST design
    LMAX = nbase + 1; seed = 0xDEADBEEFCAFE1234
    masks = cov.load_masks(os.path.join(ROOT, "rtl", "lbist", "lbist_ps_report.txt"))
    cells = [f"c{i}" for i in range(NCH * 0 + nbase * NCH + nextra)]
    chains = cov.split_chains(cells, NCH)
    assert sum(len(c) for c in chains) == 4109 and all(len(c) in (128, 129) for c in chains)
    # model: pattern q loads chain ch, position p with PRPG cycle (q*LMAX + LMAX-1-p)
    npat = 2; sw, _ = cov.prpg_stream(masks, NCH, seed, LMAX * npat)
    exp = {}
    for q in range(npat):
        for ch, cc in enumerate(chains):
            exp[(q, ch)] = "".join(str((sw[ch] >> (q * LMAX + LMAX - 1 - p)) & 1) for p in range(len(cc)))
    out = subprocess.run([os.path.join(ROOT, "build_l7", "load_sim"), str(LMAX), str(nbase), str(nextra), f"{seed:x}"], capture_output=True, text=True, env={k: v for k, v in os.environ.items() if k != "LD_LIBRARY_PATH"}).stdout
    bad = 0; n = 0
    for line in out.splitlines():
        m = re.match(r"P(\d+) (\d+) (\d+) ([01]+)", line)
        if not m: continue
        q, ch, L, bits = int(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(4); n += 1
        if bits != exp[(q, ch)]: bad += 1; print(f"MISMATCH pattern {q} chain {ch} (len {L})")
    print(f"chain-load check: {n} chain images compared (2 patterns x 32 chains, lengths 128/129), mismatches {bad}")
    ok = bad == 0 and n == 64
    print("=== LBIST CHAIN-LOAD MODEL vs RTL:", "PASSED ===" if ok else "FAILED ===")
    sys.exit(0 if ok else 1)
main()
