#!/usr/bin/env python3
"""
VinaMCU EDT ATPG (stuck-at, full scan, compressed): generates compressed patterns for the sys_clk chains.

  model    : full-scan bench (atpg32/vinamcu.bench + map.json built from the 32-chain netlist) + EDT config.
  patterns : channel bits x (2 channels x T edges) for the decompressor; PIs and non-compressed chains (rtc, tck) direct.
  phase 1  : random EDT patterns (random x), compaction-aware fault simulation, keep patterns that detect something.
  phase 2  : deterministic. For each remaining fault: SAT cube (minimal care bits, exact), dynamic compaction under the
             current pattern's fixed bits, GF(2) encodability check; finalise x (free bits random = pseudo-random fill),
             fault-simulate (compaction-aware) and drop every fault detected, also by the fill.
  detection: a fault counts only if the COMPACTED outputs differ (exact aliasing of the XOR compactor).
Output (atpg32/edt/): tb_x.mem tb_pi.mem tb_dl.mem tb_eo.mem tb_do.mem tb_po.mem tb_meta.json, edt_atpg.rpt, faults_*.txt
Usage: edt_atpg.py --bench B --map M --edt C --out DIR [--seed 1] [--rand-batch 64] [--rand-max 4096] [--rand-stop 0.003]
                   [--batch 32] [--merge-fail 14] [--cap 196] [--time-budget SEC] [--sample N] [--max-patterns N] [--resume]
"""
import argparse, json, os, pickle, random, sys, time, heapq
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib as F, edt_model as E, edt_sat as S

LIVE, DET, REDUND, ABORT, UNENC, ALIAS = 0, 1, 2, 3, 4, 5
NAMES = {DET: 'detected', REDUND: 'untestable(redundant/unobservable)', ABORT: 'aborted(SAT budget)',
         UNENC: 'EDT-unencodable', ALIAS: 'aliased(compactor)'}

class Model:
    def __init__(self, bench, mapf, edtf, log=print, edt=True):
        self.log = log
        t = time.time(); self.net = F.Net(bench); net = self.net
        self.map = json.load(open(mapf)); self.cfg = E.EdtConfig.from_json(json.load(open(edtf))); cfg = self.cfg
        mp = self.map
        if [i['name'] for i in mp['inputs']] != net.names[:net.nin]:
            raise SystemExit('ERROR: map inputs do not match bench inputs (order)')
        sysch = [c for c in mp['chains'] if c['dom'] == 'sys'] if edt else []        # edt=False: baseline, every chain is direct
        if edt and (len(sysch) != cfg.nch or [len(c['cells']) for c in sysch] != cfg.lens):
            raise SystemExit(f'ERROR: sys chains in map ({[len(c["cells"]) for c in sysch][:4]}...) != EDT config lens ({cfg.lens[:4]}...)')
        self.sysch = sysch; self.dch = [c for c in mp['chains'] if (c['dom'] != 'sys' or not edt)]
        loc_sys = {cell: (ci, j) for ci, c in enumerate(sysch) for j, cell in enumerate(c['cells'])}
        loc_dir = {}; self.dl_order = []
        for c in self.dch:
            for j, cell in enumerate(c['cells']): loc_dir[cell] = (c['name'], j); self.dl_order.append(cell)
        # ---- inputs ----
        self.kind = [0] * net.nin; self.arg = [None] * net.nin; self.pi_list = []; self.sys_in = {}
        dl_pos = {cell: k for k, cell in enumerate(self.dl_order)}
        for i, inp in enumerate(mp['inputs']):
            if inp['kind'] == 'PI': self.kind[i] = 0; self.arg[i] = len(self.pi_list); self.pi_list.append(i)
            elif inp['ref'] in loc_sys:
                ci, j = loc_sys[inp['ref']]; self.kind[i] = 1; self.arg[i] = cfg.expr(ci, j); self.sys_in[i] = (ci, j)
            else: self.kind[i] = 2; self.arg[i] = dl_pos[inp['ref']]
        # ---- outputs / compaction groups ----
        nout = cfg.nout; self.obs_att = {}                           # node -> list of ('D',None) | ('G', gid)
        self.out_cells = {}                                          # cell -> node (for expected responses)
        obsn = []
        self.po_nodes = []; self.sysresp = [[None] * len(c['cells']) for c in sysch]; self.dresp = []
        for o in mp['outputs']:
            if o.get('mask'): continue
            node = net.out_node[o['name']]; obsn.append(node)
            if o['kind'] == 'PO': self.obs_att.setdefault(node, []).append(('D', None)); self.po_nodes.append(node)
            elif o['ref'] in loc_sys:
                ci, j = loc_sys[o['ref']]; u = cfg.lens[ci] - 1 - j
                for k in cfg.out_of[ci]: self.obs_att.setdefault(node, []).append(('G', u * nout + k))
                self.sysresp[ci][j] = node
            else: self.obs_att.setdefault(node, []).append(('D', None)); self.dresp.append((o['ref'], node))
        # directly observed non-sys chain cells must be reported in chain order for the tester
        dpos = {cell: k for k, cell in enumerate(self.dl_order)}
        self.dresp_nodes = [None] * len(self.dl_order)
        for cell, node in self.dresp: self.dresp_nodes[dpos[cell]] = node
        net.set_observed(obsn)
        self.att = [self.obs_att.get(n) for n in range(net.N)]
        self.nvar = cfg.nvar
        log(f'model: {net.N} nodes, {net.nin} inputs ({len(self.pi_list)} PI, {len(self.sys_in)} EDT cells, '
            f'{len(self.dl_order)} direct cells), {len(net.obs)} observed nodes, {len(self.po_nodes)} PO  [{time.time() - t:.1f}s]')

    # ---------------- pattern -> input vector ----------------
    def vec(self, p):
        x, pi, dl = p; v = []
        for i in range(self.net.nin):
            k = self.kind[i]
            if k == 1: v.append('1' if (self.arg[i] & x).bit_count() & 1 else '0')
            elif k == 0: v.append('1' if pi[self.arg[i]] else '0')
            else: v.append('1' if dl[self.arg[i]] else '0')
        return v

    # ---------------- compaction-aware fault simulation ----------------
    def detect(self, good, mask, site, pin, fvw):
        net = self.net; fv = {}
        if pin < 0:
            if fvw == good[site]: return 0
            fv[site] = fvw
        else:
            a = [good[x] for x in net.ins[site]]; a[pin] = fvw
            nv = F.ev(net.op[site], a, mask)
            if nv == good[site]: return 0
            fv[site] = nv
        heap = [(net.level[g], g) for g, _ in net.fo[site] if net.reach[g]]; heapq.heapify(heap); seen = set()
        while heap:
            _, g = heapq.heappop(heap)
            if g in seen: continue
            seen.add(g)
            nv = F.ev(net.op[g], [fv.get(x, good[x]) for x in net.ins[g]], mask)
            if nv == good[g]: continue
            fv[g] = nv
            for g2, _ in net.fo[g]:
                if net.reach[g2] and g2 not in seen: heapq.heappush(heap, (net.level[g2], g2))
        det = 0; acc = {}
        for n, val in fv.items():
            at = self.att[n]
            if at is None: continue
            d = val ^ good[n]
            if not d: continue
            for kd, gid in at:
                if kd == 'D': det |= d
                else: acc[gid] = acc.get(gid, 0) ^ d
        for w in acc.values(): det |= w
        return det

    def simulate(self, pats):
        return self.net.simulate([self.vec(p) for p in pats])

    # ---------------- expected tester data ----------------
    def expected(self, p, good, pidx):
        cfg = self.cfg; bit = lambda n: (good[n] >> pidx) & 1
        xb = [[(p[0] >> (ch * cfg.T + t)) & 1 for t in range(cfg.T)] for ch in range(cfg.nin)]
        y, _ = cfg.decompress(xb)
        eo = []
        for u in range(cfg.L):
            o = [0] * cfg.nout
            for c in range(cfg.nch):
                n = cfg.lens[c]
                v = bit(self.sysresp[c][n - 1 - u]) if u < n else y[c][u - n]        # past the chain end: known shifted-in bits
                for k in cfg.out_of[c]: o[k] ^= v
            eo.append(o)
        do = [bit(n) if n is not None else 0 for n in self.dresp_nodes]; po = [bit(n) for n in self.po_nodes]
        return eo, do, po

def parity(a, b): return (a & b).bit_count() & 1

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--bench', required=True); ap.add_argument('--map', required=True); ap.add_argument('--edt', required=True)
    ap.add_argument('--out', required=True); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--rand-batch', type=int, default=64); ap.add_argument('--rand-max', type=int, default=1024)
    ap.add_argument('--rand-stop', type=float, default=0.05, help='stop random phase when a batch detects < this fraction of the live faults')
    ap.add_argument('--batch', type=int, default=32); ap.add_argument('--merge-fail', type=int, default=14)
    ap.add_argument('--cap', type=int, default=196, help='max GF(2) rank (care bits) per pattern; free bits = nvar - cap')
    ap.add_argument('--time-budget', type=float, default=0); ap.add_argument('--sample', type=int, default=0)
    ap.add_argument('--max-patterns', type=int, default=0); ap.add_argument('--resume', action='store_true')
    ap.add_argument('--no-edt', action='store_true', help='baseline: same ATPG engine, NO compression (all cells loaded directly)')
    ap.add_argument('--trim', type=int, default=3); ap.add_argument('--delete-budget', type=int, default=0)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True); T0 = time.time(); rng = random.Random(a.seed)
    log = lambda s: print(f'[{time.time() - T0:7.1f}s] {s}', flush=True)
    M = Model(a.bench, a.map, a.edt, log, edt=not a.no_edt); net, cfg = M.net, M.cfg
    U = net.universe()
    if a.sample: U = random.Random(a.seed + 1).sample(U, a.sample)
    nf = len(U); state = [LIVE] * nf; attempts = [0] * nf; patterns = []; ck = os.path.join(a.out, 'edt_state.pkl')
    if a.resume and os.path.exists(ck):
        st = pickle.load(open(ck, 'rb'))
        if st['nf'] == nf: state, attempts, patterns = st['state'], st['att'], st['pats']; log(f'resumed: {len(patterns)} patterns, {state.count(DET)} detected')
    last_ck = time.time()
    def save():
        pickle.dump({'nf': nf, 'state': state, 'att': attempts, 'pats': patterns}, open(ck + '.tmp', 'wb')); os.replace(ck + '.tmp', ck)
    log(f'fault universe {nf}; EDT {cfg.nch} chains, T={cfg.T} edges, {cfg.nin} in / {cfg.nout} out, {cfg.nvar} free bits/pattern')

    def faultsim(pats, idxs):
        """compaction-aware fault sim of pats over fault indices idxs; returns first-detect pattern credit list"""
        good, mask = M.simulate(pats); credit = [0] * len(pats); n = 0
        for fi in idxs:
            node, pin, v = U[fi]
            d = M.detect(good, mask, node, pin, mask if v else 0)
            if d:
                state[fi] = DET; n += 1; credit[(d & -d).bit_length() - 1] += 1
        return credit, n

    def rand_pattern():
        return (rng.getrandbits(cfg.nvar), tuple(rng.getrandbits(1) for _ in M.pi_list), tuple(rng.getrandbits(1) for _ in M.dl_order))

    # ================= phase 1: random =================
    if not patterns:
        nrand = 0
        while nrand < a.rand_max:
            live = [i for i in range(nf) if state[i] == LIVE]
            if not live: break
            pats = [rand_pattern() for _ in range(a.rand_batch)]
            credit, nd = faultsim(pats, live)
            keep = [p for p, c in zip(pats, credit) if c > 0]; patterns += keep; nrand += a.rand_batch
            log(f'random: +{a.rand_batch} patterns tried, kept {len(keep)}, detected {nd} of {len(live)} live '
                f'({100 * nd / len(live):.2f} %), total detected {state.count(DET)}/{nf}')
            if nd < a.rand_stop * len(live): break
        log(f'random phase done: {len(patterns)} patterns, {state.count(DET)}/{nf} detected ({100 * state.count(DET) / nf:.2f} %)')
        save()

    # ================= phase 2: deterministic =================
    eng = S.CubeEngine(net, rebuild_every=700)
    order = [i for i in range(nf) if state[i] == LIVE]; rng.shuffle(order); ptr = 0
    nsat = ncube = 0; cube_bits = []; t_sat = 0.0; verify_n = 0
    def build_pattern():
        nonlocal ptr, nsat, ncube, t_sat, verify_n
        fixed = {}; sv = E.Solver(cfg); nfail = 0; targets = []
        scanned = 0
        while ptr < len(order) and nfail < a.merge_fail and sv.rank < a.cap:
            fi = order[ptr]; ptr += 1; scanned += 1
            if state[fi] != LIVE: continue
            node, pin, v = U[fi]; t = time.time()
            stt, cube, test = eng.cube((node, pin, v), fixed, trim=a.trim, delete_budget=a.delete_budget)
            t_sat += time.time() - t; nsat += 1
            if stt == 'UNSAT':
                if not fixed: state[fi] = REDUND
                else: nfail += 1; order.append(fi)
                continue
            if stt == 'ABORT':
                if not fixed: state[fi] = ABORT
                else: nfail += 1; order.append(fi)
                continue
            mk = sv.mark(); ok = True
            for i, val in cube.items():
                loc = M.sys_in.get(i)
                if loc is not None and not sv.try_add(loc[0], loc[1], val): ok = False; break
            if not ok:
                sv.rollback(mk); nfail += 1
                if not fixed: state[fi] = UNENC
                else: order.append(fi)
                continue
            fixed.update(cube); targets.append(fi); ncube += 1; cube_bits.append(len(cube)); attempts[fi] += 1
        if not targets: return None
        x = sv.solve(rng)
        pi = tuple(fixed[i] if i in fixed else rng.getrandbits(1) for i in M.pi_list)
        inp_of_dl = {M.arg[i]: i for i in range(net.nin) if M.kind[i] == 2}
        dl = tuple(fixed[inp_of_dl[k]] if inp_of_dl[k] in fixed else rng.getrandbits(1) for k in range(len(M.dl_order)))
        p = (x, pi, dl)
        for i, val in fixed.items():                                   # the encoding must reproduce every care bit
            if M.kind[i] == 1: assert parity(M.arg[i], x) == val, 'EDT encoding violates a care bit'
        return p, targets

    while ptr < len(order) or any(s == LIVE for s in state):
        if a.time_budget and time.time() - T0 > a.time_budget: log('time budget reached'); break
        if a.max_patterns and len(patterns) >= a.max_patterns: log('max patterns reached'); break
        batch = []; tg = []
        while len(batch) < a.batch and ptr < len(order):
            r = build_pattern()
            if r is None: continue
            batch.append(r[0]); tg += r[1]
        if not batch:
            rest = [i for i in range(nf) if state[i] == LIVE]
            if not rest: break
            order = rest; rng.shuffle(order); ptr = 0
            if all(attempts[i] >= 3 for i in rest):
                for i in rest: state[i] = ALIAS
                break
            continue
        live = [i for i in range(nf) if state[i] == LIVE]
        credit, nd = faultsim(batch, live); patterns += batch
        for fi in tg:
            if state[fi] == LIVE and attempts[fi] >= 3: state[fi] = ALIAS
        left = sum(1 for s in state if s == LIVE)
        log(f'deterministic: +{len(batch)} patterns (total {len(patterns)}), cubes {ncube} (mean {sum(cube_bits) / max(1, len(cube_bits)):.1f} bits), '
            f'SAT {nsat} ({1000 * t_sat / max(1, nsat):.0f} ms), detected {state.count(DET)}/{nf}, live {left}, '
            f'redundant {state.count(REDUND)}, unencodable {state.count(UNENC)}, aborted {state.count(ABORT)}')
        order = [i for i in order[ptr:] if state[i] == LIVE] + [i for i in order[:ptr] if state[i] == LIVE and attempts[i] > 0]
        ptr = 0
        if time.time() - last_ck > 120: save(); last_ck = time.time()
    save()

    # ================= results =================
    det = state.count(DET); unt = state.count(REDUND); unenc = state.count(UNENC); ab = state.count(ABORT); al = state.count(ALIAS)
    live = nf - det - unt - unenc - ab - al
    fc = 100.0 * det / nf; tc = 100.0 * det / max(1, nf - unt)
    if a.no_edt:
        rep = ['VinaMCU ATPG BASELINE (same engine, NO compression, every cell loaded directly)', '=' * 70,
               f'Fault universe: {nf}   Detected: {det}  FC = {fc:.2f} %  TC = {tc:.2f} %   untestable {unt}  aborted {ab}',
               f'Patterns: {len(patterns)}   cubes {ncube} (mean care bits {sum(cube_bits) / max(1, len(cube_bits)):.1f})   run time {time.time() - T0:.0f} s']
        open(os.path.join(a.out, 'baseline.rpt'), 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep)); print('=== BASELINE ATPG: DONE ==='); return
    # expected tester data
    log('computing expected tester data ...')
    W = lambda fn, lines: open(os.path.join(a.out, fn), 'w').write('\n'.join(lines) + '\n')
    rows = {k: [] for k in ('x', 'pi', 'dl', 'eo', 'do', 'po')}
    for s in range(0, len(patterns), 64):
        chunk = patterns[s:s + 64]; good, mask = M.simulate(chunk)
        for pidx, p in enumerate(chunk):
            eo, do, po = M.expected(p, good, pidx)
            rows['x'].append(format(p[0], f'0{cfg.nvar}b')); rows['pi'].append(''.join(str(b) for b in reversed(p[1])))
            rows['dl'].append(''.join(str(b) for b in reversed(p[2]))); rows['po'].append(''.join(str(b) for b in reversed(po)))
            rows['do'].append(''.join(str(b) for b in reversed(do)))
            rows['eo'].append(''.join(str(o[k]) for o in reversed(eo) for k in reversed(range(cfg.nout))))
    W('tb_dm.mem', [''.join('1' if n is None else '0' for n in reversed(M.dresp_nodes))])      # masked direct cells (not compared)
    # candidates for the injected-defect self-test: sys cells whose response toggles over the first patterns
    good8, _ = M.simulate(patterns[:8]) if patterns else (None, 0)
    with open(os.path.join(a.out, 'inject_candidates.txt'), 'w') as f:
        f.write('# cell stuck_value  (stuck value = opposite of the expected response in pattern 0; response toggles in patterns 0..7)\n')
        cnt = 0
        for ci, ch in enumerate(M.sysch):
            for j, cell in enumerate(ch['cells']):
                nd = M.sysresp[ci][j]
                if nd is None or good8 is None: continue
                bits = [(good8[nd] >> q) & 1 for q in range(min(8, len(patterns)))]
                if len(set(bits)) == 2 and cnt < 40: f.write(f'{cell} {1 - bits[0]}\n'); cnt += 1
    for k, fn in (('x', 'tb_x.mem'), ('pi', 'tb_pi.mem'), ('dl', 'tb_dl.mem'), ('eo', 'tb_eo.mem'), ('do', 'tb_do.mem'), ('po', 'tb_po.mem')):
        W(fn, rows[k] if rows[k] else [''])
    meta = {'npat': len(patterns), 'nvar': cfg.nvar, 'T': cfg.T, 'L': cfg.L, 'nin': cfg.nin, 'nout': cfg.nout, 'nch': cfg.nch,
            'pi': [M.map['inputs'][i]['ref'] for i in M.pi_list], 'po': [o['ref'] for o in M.map['outputs'] if o['kind'] == 'PO' and not o.get('mask')],
            'direct_cells': M.dl_order, 'direct_chains': [{'name': c['name'], 'dom': c['dom'], 'si': c['si'], 'so': c['so'], 'cells': c['cells']} for c in M.dch],
            'edt_chains': [{'name': c['name'], 'n': len(c['cells'])} for c in M.sysch], 'seed': a.seed}
    json.dump(meta, open(os.path.join(a.out, 'tb_meta.json'), 'w'))
    for st, nm in NAMES.items():
        with open(os.path.join(a.out, f'faults_{nm.split("(")[0]}.txt'), 'w') as f:
            f.write(f'# {nm}\n'); [f.write(net.fname(U[i]) + '\n') for i in range(nf) if state[i] == st]
    T = cfg.T; cyc = len(patterns) * (T + 1) + T + 2
    rep = ['VinaMCU EDT ATPG report (stuck-at, full scan, compressed sys chains)', '=' * 70,
           f'Fault universe         : {nf}' + (f'   (SAMPLE of the full universe)' if a.sample else ''),
           f'Detected (compacted)   : {det}   FC = {fc:.2f} %   TC = {tc:.2f} %',
           f'Untestable (SAT UNSAT) : {unt}   EDT-unencodable {unenc}   aborted {ab}   aliased {al}   live {live}',
           f'Patterns               : {len(patterns)}   (cubes {ncube}, mean care bits {sum(cube_bits) / max(1, len(cube_bits)):.1f})',
           f'EDT                    : {cfg.nch} chains (<= {cfg.L} cells), {cfg.nin} in / {cfg.nout} out channels, {T} shift edges per pattern',
           f'Tester cycles          : {len(patterns)} x ({T} shift + 1 capture) + unload = {cyc}',
           f'Reference (Phase 5A)   : 5649 patterns x (381 + 1) + 381 = 2158299 cycles (+26 top-up)',
           (f'Cycle reduction        : n/a (fault SAMPLE, compare only full-universe runs)' if a.sample else
            f'Cycle reduction        : {2158299 / max(1, cyc):.2f} x   pattern count ratio {len(patterns) / 5649:.2f}'),
           f'Run time               : {time.time() - T0:.0f} s']
    open(os.path.join(a.out, 'edt_atpg.rpt'), 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep))
    print('=== EDT ATPG: DONE ===')

if __name__ == '__main__': main()
