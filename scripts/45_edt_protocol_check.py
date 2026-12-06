#!/usr/bin/env python3
"""
Cycle-level protocol check of the EDT pattern files (no RTL, no simulator): re-plays what the tester + chip do,
clock edge by clock edge, and compares with the data the testbench will use.
  * decompressor LFSR stepped bit by bit (edt_model.step), chain shift registers shifted one cell per edge,
    non-compressed chains (rtc/tck) driven from tb_dl.mem exactly like the testbench;
  * after T edges the content of every cell must equal the full input vector used for fault simulation (Model.vec);
  * capture: bench simulation of that vector -> every scan cell takes its D value, POs are recorded;
  * the NEXT pattern's shift phase reads chain outputs: compactor outputs must equal tb_eo.mem (u < L), direct chains
    tb_do.mem (u < len, masked cells skipped), POs must equal tb_po.mem.
Usage: 45_edt_protocol_check.py --bench B --map M --edt C --dir DIR [--npat N]
"""
import argparse, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import edt_atpg as A, edt_model as E
ap = argparse.ArgumentParser(); ap.add_argument('--bench', required=True); ap.add_argument('--map', required=True)
ap.add_argument('--edt', required=True); ap.add_argument('--dir', required=True); ap.add_argument('--npat', type=int, default=24); ap.add_argument('--skip', type=int, default=0, help='first pattern index to replay (checks a window of the pattern list)')
a = ap.parse_args()
M = A.Model(a.bench, a.map, a.edt, log=lambda s: None); cfg = M.cfg; net = M.net
meta = json.load(open(f'{a.dir}/tb_meta.json')); NP = min(a.npat, meta['npat'] - a.skip)
rd = lambda fn: [l.strip() for l in open(f'{a.dir}/{fn}')][a.skip:a.skip + NP]
X, PI, DL, EO, DO, PO = rd('tb_x.mem'), rd('tb_pi.mem'), rd('tb_dl.mem'), rd('tb_eo.mem'), rd('tb_do.mem'), rd('tb_po.mem')
DM = open(f'{a.dir}/tb_dm.mem').readline().strip()
bit = lambda s, k: int(s[len(s) - 1 - k])                       # bit k (LSB = 0) of an MSB-first string
T, L, nout, nch = cfg.T, cfg.L, cfg.nout, cfg.nch
# direct chains: offsets into dl_order
offs = []; o = 0
for c in M.dch: offs.append(o); o += len(c['cells'])
cells = [[0] * n for n in cfg.lens]; dcells = [[0] * len(c['cells']) for c in M.dch]; popo = None
errors = 0; checks = 0
def err(msg):
    global errors
    errors += 1
    if errors <= 8: print('  MISMATCH', msg)
# the PO values captured with the previous pattern are strobed in the capture phase of THAT pattern (before the pulse)
for p in range(NP + 1):
    s = [0] * cfg.nl                                             # LFSR cleared by the capture pulse (scan_en = 0)
    for t in range(T):
        # ---- unload side (before the edge): compare with the previous pattern's expected outputs ----
        if p > 0:
            o = [0] * nout
            for c in range(nch):
                n = cfg.lens[c]; v = cells[c][n - 1]
                for k in cfg.out_of[c]: o[k] ^= v
            if t < L:
                for k in range(nout):
                    checks += 1
                    if o[k] != bit(EO[p - 1], t * nout + k): err(f'pattern {p - 1} EDT out u={t} k={k}: got {o[k]} exp {bit(EO[p - 1], t * nout + k)}')
            for di, c in enumerate(M.dch):
                n = len(c['cells'])
                if t < n and not bit(DM, offs[di] + n - 1 - t):
                    checks += 1
                    if dcells[di][n - 1] != bit(DO[p - 1], offs[di] + n - 1 - t): err(f'pattern {p - 1} chain {c["name"]} u={t}')
        # ---- shift edge ----
        if p < NP:
            din = [bit(X[p], ch * T + t) for ch in range(cfg.nin)]
            y = [0] * nch
            for c in range(nch):
                for k in cfg.taps[c]: y[c] ^= s[k]
            dy = [(bit(DL[p], offs[di] + (T - 1 - t)) if (T - 1 - t) < len(c['cells']) else 0) for di, c in enumerate(M.dch)]
        else:
            din = [0] * cfg.nin; y = [0] * nch; dy = [0] * len(M.dch)
        for c in range(nch): cells[c] = [y[c]] + cells[c][:-1]
        for di in range(len(M.dch)): dcells[di] = [dy[di]] + dcells[di][:-1]
        s = cfg.step(s, din)
    if p == NP: break
    # ---- check the loaded state == vector used by fault simulation ----
    pat = (int(X[p], 2), tuple(bit(PI[p], k) for k in range(len(M.pi_list))), tuple(bit(DL[p], k) for k in range(len(M.dl_order))))
    vec = M.vec(pat)
    for i in range(net.nin):
        k = M.kind[i]
        if k == 1:
            c, j = M.sys_in[i]; checks += 1
            if cells[c][j] != int(vec[i]): err(f'pattern {p} cell sys{c}[{j}] loaded {cells[c][j]} != vector {vec[i]}')
        elif k == 2:
            cell = M.dl_order[M.arg[i]]
            for di, c in enumerate(M.dch):
                if cell in c['cells']:
                    j = c['cells'].index(cell); checks += 1
                    if dcells[di][j] != int(vec[i]): err(f'pattern {p} cell {cell} loaded {dcells[di][j]} != vector {vec[i]}')
    # ---- capture ----
    good, mask = net.simulate([vec])
    for c in range(nch):
        for j in range(cfg.lens[c]): cells[c][j] = good[M.sysresp[c][j]] & 1
    for di in range(len(M.dch)):
        for j in range(len(M.dch[di]['cells'])):
            nd = M.dresp_nodes[offs[di] + j]
            if nd is not None: dcells[di][j] = good[nd] & 1
    pov = ''.join(str(good[n] & 1) for n in reversed(M.po_nodes))
    checks += len(M.po_nodes)
    if pov != PO[p]: err(f'pattern {p}: PO values differ from tb_po.mem')
print(f'protocol check: patterns {a.skip}..{a.skip + NP - 1}: {NP} patterns replayed cycle by cycle ({T} edges each), {checks} comparisons, mismatches {errors}')
print(f'=== EDT PROTOCOL CHECK: {"PASSED" if errors == 0 else "FAILED"} ===')
sys.exit(1 if errors else 0)
