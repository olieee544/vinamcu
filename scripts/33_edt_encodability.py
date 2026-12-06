#!/usr/bin/env python3
"""
EDT encodability study (uses edt/edt_config.json; independent of the netlist).
 (a) P(encodable) for k random care bits in ONE pattern (care bits at uniformly random cells);
 (b) merging capacity: random cubes of m care bits are added to the same pattern until the first one that does not fit
     -> mean number of cubes per pattern and mean care bits when the pattern is full.
Every successful solution is decompressed with the concrete model and checked against ALL its care bits.
Usage: 33_edt_encodability.py [trials]      (default 100)
"""
import json, os, random, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import edt_model as E
ROOT = os.environ.get('EDT_DIR', os.path.abspath(os.path.join(HERE, '..')))
trials = int(sys.argv[1]) if len(sys.argv) > 1 else 100
cfg = E.EdtConfig.from_json(json.load(open(f'{ROOT}/edt/edt_config.json')))
cells = [(c, j) for c in range(cfg.nch) for j in range(cfg.lens[c])]; rng = random.Random(7)
print(f'EDT {cfg.nch} chains, {len(cells)} cells, {cfg.nin} in-channels x {cfg.T} edges = {cfg.nvar} free bits/pattern')
print('(a) P(all k care bits encodable in one pattern):')
row = []
for k in (20, 60, 100, 140, 170, 190, 200):
    ok = 0
    for _ in range(trials):
        care = rng.sample(cells, k); sv = E.Solver(cfg); vals = {}; good = True
        for (c, j) in care:
            v = rng.getrandbits(1); vals[(c, j)] = v
            if not sv.try_add(c, j, v): good = False; break
        if good:
            load = cfg.load_from_vars(sv.solve(rng)); assert all(load[c][j] == v for (c, j), v in vals.items()); ok += 1
    row.append(f'k={k}: {100 * ok / trials:.0f}%')
print('    ' + '   '.join(row))
print('(b) merging capacity (random cubes of m care bits per fault):')
for m in (3, 5, 10, 20, 40):
    cubes, bits = [], []
    for _ in range(trials // 2):
        sv = E.Solver(cfg); n = tot = 0; used = {}
        while True:
            care = rng.sample(cells, m); mk = sv.mark(); good = True; tmp = {}
            for (c, j) in care:
                if (c, j) in used or (c, j) in tmp: continue
                v = rng.getrandbits(1); tmp[(c, j)] = v
                if not sv.try_add(c, j, v): good = False; break
            if not good: sv.rollback(mk); break
            used.update(tmp); n += 1; tot += len(tmp)
        load = cfg.load_from_vars(sv.solve(rng)); assert all(load[c][j] == v for (c, j), v in used.items())
        cubes.append(n); bits.append(tot)
    print(f'    m={m:2d}: {sum(cubes) / len(cubes):6.1f} cubes / pattern, pattern full at {sum(bits) / len(bits):5.0f} care bits  '
          f'(vars {cfg.nvar})')
print('All solutions verified against every care bit.')
