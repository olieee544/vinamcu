#!/usr/bin/env python3
"""
VinaMCU RTL DFT-rule + CDC checker (Phase 2).
Inputs : two Yosys JSON netlists (flattened, coarse):
         --func  functional netlist (test_mode free)      -> CDC analysis
         --test  test-mode netlist (test_mode tied to 1)  -> clock/reset controllability
Rules  :
  DFT-01 no latches                         DFT-02 every FF/memory clock = primary clock input (test mode)
  DFT-03 every async set/reset = primary reset input (test mode)
  DFT-04 power controls static in test mode DFT-05 clock used as data
  INFO   negedge FFs, FFs without reset, memories (need bypass/MBIST)
  CDC-01 single-bit crossing must use 2-FF synchronizer (stage1 drives only stage2, no logic before stage1)
  CDC-02 multi-bit data must be captured with enable from same-domain (synchronized) control
  CDC-03 asynchronous inputs must be synchronized (2-FF) before use
Conservative: a combinational cell output depends on ALL its inputs.
"""
import json, sys, argparse, fnmatch, re
from collections import defaultdict

FF_TYPES = {'$dff','$dffe','$adff','$adffe','$sdff','$sdffe','$sdffce','$dffsr','$dffsre',
            '$aldff','$aldffe'}
LATCH_TYPES = {'$dlatch','$adlatch','$dlatchsr','$sr'}
MEM_TYPES = {'$mem_v2','$mem'}

def pint(v):
    if isinstance(v, int): return v
    try: return int(v, 2)
    except ValueError: return int(v)

FINE = re.compile(r'^\$_(DFF|DFFE|SDFF|SDFFE|SDFFCE|DFFSR|DFFSRE|ALDFF|ALDFFE)_([PN01]+)_$')
FINE_LATCH = re.compile(r'^\$_(DLATCH|DLATCHSR|SR)_')

def normalize_fine(mod):
    """Map Yosys fine-grained FF cells ($_DFF_PN0_ ...) of a gate netlist onto the coarse
    names/ports used by the checker ($adff with CLK/D/Q/ARST/EN ...)."""
    for cn, c in mod['cells'].items():
        t = c['type']
        if FINE_LATCH.match(t): c['type'] = '$dlatch'; continue
        m = FINE.match(t)
        if not m: continue
        kind, pol = m.groups(); con = c['connections']
        new = {'CLK': con['C'], 'D': con['D'], 'Q': con['Q']}
        if 'E' in con: new['EN'] = con['E']
        if kind in ('DFF', 'DFFE') and 'R' in con: new['ARST'] = con['R']; ct = '$adff'
        elif kind.startswith('SDFF'): new['SRST'] = con['R']; ct = '$sdff'
        elif kind.startswith('DFFSR'): new['SET'] = con['S']; new['CLR'] = con['R']; ct = '$dffsr'
        elif kind.startswith('ALDFF'): new['ALOAD'] = con['L']; ct = '$aldff'
        else: ct = '$dff'
        c['type'] = ct; c['connections'] = new
        c['parameters'] = {'WIDTH': 1, 'CLK_POLARITY': 1 if pol[0] == 'P' else 0}
        c['port_directions'] = {k: ('output' if k == 'Q' else 'input') for k in new}

def load(path, top):
    d = json.load(open(path))
    m = d['modules'][top]
    normalize_fine(m)
    return m

class Netlist:
    def __init__(self, mod):
        self.mod = mod
        self.pi = {}                       # bit -> (port name, index)
        self.po = {}
        for name, p in mod['ports'].items():
            for i, b in enumerate(p['bits']):
                if isinstance(b, int):
                    (self.pi if p['direction'] == 'input' else self.po)[b] = (name, i)
        self.cells = mod['cells']
        self.driver = {}                   # bit -> (cellname, port, idx)
        self.loads = defaultdict(list)
        for cn, c in self.cells.items():
            pd = c.get('port_directions', {})
            for port, bits in c['connections'].items():
                for i, b in enumerate(bits):
                    if not isinstance(b, int): continue
                    if pd.get(port) == 'output': self.driver[b] = (cn, port, i)
                    else: self.loads[b].append((cn, port, i))
        self.names = {}
        for wn, w in mod['netnames'].items():
            for i, b in enumerate(w['bits']):
                if isinstance(b, int) and (b not in self.names or wn.startswith('\\') is False and '$' not in wn):
                    if b not in self.names or len(wn) < len(self.names[b][0]):
                        self.names[b] = (wn, i)

    def through_buffers(self, b, want_inv=False):
        """follow inverter/buffer chains (gate netlists: liberty FF models invert RESET_B /
        CLK_N, clock trees use buffers) back to the real source net"""
        seen = 0; inv = 0
        while isinstance(b, int) and b in self.driver and seen < 64:
            cn, port, _ = self.driver[b]; c = self.cells[cn]
            if c['type'] not in ('$_NOT_', '$_BUF_', '$not', '$pos'): break
            nb = c['connections']['A'][0]
            if not isinstance(nb, int): break
            inv ^= c['type'] in ('$_NOT_', '$not'); b = nb; seen += 1
        return (b, inv) if want_inv else b

    def bitname(self, b):
        if b in self.pi: n, i = self.pi[b]; return f"{n}[{i}]"
        if b in self.names: n, i = self.names[b]; return f"{n}[{i}]"
        return f"net#{b}"

    def ff_clock(self, c):
        return c['connections'].get('CLK', [None])[0]

def is_ff(c):  return c['type'] in FF_TYPES
def is_mem(c): return c['type'] in MEM_TYPES

def mem_clock(c):
    for port in ('WR_CLK', 'RD_CLK'):
        for b in c['connections'].get(port, []):
            if isinstance(b, int): return b
    return None

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--func', required=True); ap.add_argument('--test', required=True)
    ap.add_argument('--cfg', required=True); ap.add_argument('--drc-out', required=True)
    ap.add_argument('--cdc-out', required=True)
    ap.add_argument('--title', default='RTL')
    a = ap.parse_args()
    cfg = json.load(open(a.cfg)); top = cfg['top']
    waivers = cfg.get('waivers', [])

    def waived(rule, obj):
        for w in waivers:
            if w['rule'] == rule and fnmatch.fnmatch(obj, w['match']): return w['reason']
        return None

    # ======================= DFT DRC on test-mode netlist =======================
    T = Netlist(load(a.test, top))
    drc, info = [], []
    clk_ports, rst_ports = set(cfg['clocks']), set(cfg['resets'])
    ffbits = defaultdict(int); negedge = defaultdict(int); noreset = defaultdict(int); mems = []
    def ffname(net, cn, c):
        q = c['connections'].get('Q') or c['connections'].get('RD_DATA') or []
        return net.bitname(q[0]) if q and isinstance(q[0], int) else cn
    for cn0, c in T.cells.items():
        t = c['type']; cn = ffname(T, cn0, c)
        if t in LATCH_TYPES: drc.append(('DFT-01', cn, f'latch {t}'))
        if is_ff(c):
            w = pint(c['parameters'].get('WIDTH', 1))
            ck, ckinv = T.through_buffers(T.ff_clock(c), True)
            if ck not in T.pi or T.pi[ck][0] not in clk_ports:
                drc.append(('DFT-02', cn, f'clock driven by {T.bitname(ck) if isinstance(ck,int) else ck}, not a primary clock'))
                dom = 'UNCONTROLLED'
            else: dom = T.pi[ck][0]
            ffbits[dom] += w
            if pint(c['parameters'].get('CLK_POLARITY', 1)) == ckinv: negedge[dom] += w
            arst = []
            for port in ('ARST', 'SET', 'CLR', 'ALOAD'):
                arst += [b for b in c['connections'].get(port, [])]
            if not arst and t not in ('$sdff','$sdffe','$sdffce'): noreset[dom] += w
            for b in set(T.through_buffers(x) for x in arst if isinstance(x, int)):
                if b not in T.pi or T.pi[b][0] not in rst_ports:
                    drc.append(('DFT-03', cn, f'async set/reset driven by internal net {T.bitname(b)}'))
        if is_mem(c):
            ck = T.through_buffers(mem_clock(c))
            dom = 'comb(ROM)' if ck is None else T.pi[ck][0] if ck in T.pi else 'UNCONTROLLED'
            if ck is not None and (ck not in T.pi or T.pi[ck][0] not in clk_ports):
                drc.append(('DFT-02', cn, 'memory clock not a primary clock'))
            mems.append((c['attributes'].get('src', cn).split('|')[0], pint(c['parameters']['SIZE']),
                         pint(c['parameters']['WIDTH']), dom))
    for port, val in cfg.get('test_mode_outputs', {}).items():
        bits = T.mod['ports'][port]['bits']
        if [str(b) for b in bits] != [val]:
            drc.append(('DFT-04', port, f'must be constant {val} in test mode, got {bits}'))

    # ======================= CDC on functional netlist =======================
    F = Netlist(load(a.func, top))
    in_dom = dict(cfg.get('input_domains', {}))
    for p in cfg['clocks']: in_dom[p] = 'CLOCK'
    for p in cfg['resets']: in_dom[p] = 'RESET'
    for p in cfg['static']: in_dom[p] = 'STATIC'
    for p in cfg['async_inputs']: in_dom[p] = 'ASYNC'

    def cell_domain(c):
        ck = F.through_buffers(F.ff_clock(c) if is_ff(c) else mem_clock(c))
        return F.pi[ck][0] if ck in F.pi else 'UNCONTROLLED'

    memo = {}
    def sources(bit):
        """set of domain labels feeding this bit through combinational logic"""
        if not isinstance(bit, int): return frozenset()
        stack = [bit]
        while stack:
            b = stack[-1]
            if b in memo: stack.pop(); continue
            if b in F.pi:
                memo[b] = frozenset([in_dom.get(F.pi[b][0], 'UNDECLARED:' + F.pi[b][0])]); stack.pop(); continue
            drv = F.driver.get(b)
            if drv is None: memo[b] = frozenset(); stack.pop(); continue
            c = F.cells[drv[0]]
            if is_ff(c) or (is_mem(c) and mem_clock(c) is not None):
                memo[b] = frozenset([cell_domain(c)]); stack.pop(); continue
            ins = [x for port, bits in c['connections'].items()
                   if c['port_directions'].get(port) != 'output' for x in bits if isinstance(x, int)]
            pend = [x for x in ins if x not in memo]
            if pend: stack.extend(pend); continue
            s = set()
            for x in ins: s |= memo[x]
            memo[b] = frozenset(s); stack.pop()
        return memo[bit]

    def direct_src(bit):
        """('FF', domain, cell) / ('PI', label) if bit is directly a register output / input pin"""
        if bit in F.pi: return ('PI', in_dom.get(F.pi[bit][0], 'UNDECLARED'))
        d = F.driver.get(bit)
        if d and is_ff(F.cells[d[0]]): return ('FF', cell_domain(F.cells[d[0]]), d[0])
        return None

    GATE_FN = {
      '$_NOT_': lambda v: 1 - v['A'], '$_BUF_': lambda v: v['A'],
      '$_AND_': lambda v: v['A'] & v['B'], '$_OR_': lambda v: v['A'] | v['B'],
      '$_XOR_': lambda v: v['A'] ^ v['B'], '$_XNOR_': lambda v: 1 - (v['A'] ^ v['B']),
      '$_NAND_': lambda v: 1 - (v['A'] & v['B']), '$_NOR_': lambda v: 1 - (v['A'] | v['B']),
      '$_ANDNOT_': lambda v: v['A'] & (1 - v['B']), '$_ORNOT_': lambda v: v['A'] | (1 - v['B']),
      '$_MUX_': lambda v: v['B'] if v['S'] else v['A'],
      '$mux': lambda v: v['B'] if v['S'] else v['A'], '$not': lambda v: 1 - v['A'],
    }
    def gate_qualified(dbit, dom, qbit):
        """Gate-level form of a qualified capture: hold logic is mapped to plain gates.
        Enumerate the D cone over its leaves; qualified if, for every assignment of the
        same-domain leaves, D is either independent of every foreign leaf or is a pure copy
        of exactly one foreign leaf (no combinational mixing of foreign bits)."""
        leaves, order, seen = [], [], set()
        def walk(b):
            if not isinstance(b, int) or b in seen: return True
            seen.add(b)
            d = F.driver.get(b)
            if b in F.pi or d is None or is_ff(F.cells[d[0]]) or is_mem(F.cells[d[0]]):
                leaves.append(b); return True
            c = F.cells[d[0]]
            if c['type'] not in GATE_FN: return False
            for port, bits in c['connections'].items():
                if c['port_directions'].get(port) != 'output' and not walk(bits[0]): return False
            order.append(b); return True
        if not walk(dbit) or len(leaves) > 14: return False
        foreign = [b for b in leaves if (sources(b) - {dom} - OKSET)]
        local = [b for b in leaves if b not in foreign]
        def ev(assign):
            v = dict(assign)
            for b in order:
                c = F.cells[F.driver[b][0]]
                ins = {p: (bits[0] if not isinstance(bits[0], int) else v[bits[0]])
                       for p, bits in c['connections'].items() if c['port_directions'].get(p) != 'output'}
                ins = {p: (int(x) if isinstance(x, str) and x in '01' else x) for p, x in ins.items()}
                v[b] = GATE_FN[c['type']](ins)
            return v[dbit] if dbit in v else assign[dbit]
        for k in range(1 << len(local)):
            la = {b: (k >> i) & 1 for i, b in enumerate(local)}
            outs = []
            for f in range(1 << len(foreign)):
                fa = {b: (f >> i) & 1 for i, b in enumerate(foreign)}
                outs.append((fa, ev({**la, **fa})))
            if len(set(o for _, o in outs)) == 1: continue          # independent of foreign
            if not any(all(o == fa[fb] for fa, o in outs) for fb in foreign): return False
        return True

    OKSET = {'STATIC', 'RESET'}
    cdc_v, sync1, qual, ok_sync = [], [], [], []
    for cn, c in F.cells.items():
        if not is_ff(c): continue
        dom = cell_domain(c)
        con = c['connections']
        en_bits = con.get('EN', []) + con.get('SRST', [])
        en_src = set()
        for b in en_bits: en_src |= sources(b)
        en_foreign = en_src - {dom} - OKSET
        q = con['Q']
        for i, b in enumerate(con['D']):
            s = sources(b) - {dom} - OKSET
            if 'CLOCK' in sources(b) or 'CLOCK' in en_src:
                cdc_v.append(('DFT-05', f'{cn} bit{i}', 'clock signal used as data')); continue
            if not s and not en_foreign: continue
            ds = direct_src(b)
            obj = f'{F.bitname(q[i])}'
            if ds and not en_foreign and len(s) == 1:
                has_en = any(isinstance(x, int) for x in con.get('EN', []))
                if not has_en:
                    # synchronizer stage 1: check stage 2
                    loads = F.loads.get(q[i], [])
                    good = len(loads) == 1 and loads[0][1] == 'D' and \
                           is_ff(F.cells[loads[0][0]]) and cell_domain(F.cells[loads[0][0]]) == dom and \
                           not any(isinstance(x, int) for x in F.cells[loads[0][0]]['connections'].get('EN', []))
                    src = next(iter(s))
                    if good: ok_sync.append((obj, src, dom))
                    else:
                        r = waived('CDC-01', obj)
                        cdc_v.append(('CDC-01', obj, f'{src}->{dom}: stage-1 output drives logic/multiple loads'
                                      + (f' [WAIVED: {r}]' if r else '')))
                    continue
                if 'ASYNC' in s:
                    cdc_v.append(('CDC-03', obj, 'async input captured with enable, not synchronized')); continue
                qual.append((obj, next(iter(s)), dom)); continue
            if 'ASYNC' not in s and not en_foreign and gate_qualified(b, dom, q[i]):
                qual.append((obj, next(iter(s)), dom)); continue
            r = waived('CDC-02', obj)
            what = 'ASYNC input reaches logic unsynchronized' if 'ASYNC' in s else \
                   f'{sorted(s)} -> {dom} through combinational logic' if s else \
                   f'enable from foreign domain {sorted(en_foreign)}'
            cdc_v.append(('CDC-03' if 'ASYNC' in s else 'CDC-02', obj, what + (f' [WAIVED: {r}]' if r else '')))
    # memory write ports
    for cn, c in F.cells.items():
        if not is_mem(c): continue
        dom = cell_domain(c)
        for port in ('WR_DATA', 'WR_ADDR', 'WR_EN'):
            for b in c['connections'].get(port, []):
                s = sources(b) - {dom} - OKSET
                if s: cdc_v.append(('CDC-02', cn, f'memory {port} from {sorted(s)}')); break

    hard_drc = [v for v in drc]
    hard_cdc = [v for v in cdc_v if 'WAIVED' not in v[2]]

    with open(a.drc_out, 'w') as f:
        f.write(f'VinaMCU {a.title} DFT DRC (test_mode = 1 netlist)\n' + '=' * 60 + '\n')
        f.write(f'Violations: {len(hard_drc)}\n')
        for r, o, m in hard_drc: f.write(f'  [{r}] {o}: {m}\n')
        f.write('\nScan-readiness summary (flip-flop bits per clock domain)\n')
        for d in sorted(ffbits):
            f.write(f'  {d:10s}: {ffbits[d]:5d} FF bits, {negedge[d]:3d} negedge, {noreset[d]:4d} without async/sync reset\n')
        f.write(f'  TOTAL     : {sum(ffbits.values()):5d} FF bits\n')
        f.write('\nMemories (need scan bypass / MBIST later)\n')
        for src, size, w, d in mems: f.write(f'  {size:5d} x {w:2d}  domain={d:8s} {src}\n')
    with open(a.cdc_out, 'w') as f:
        f.write(f'VinaMCU {a.title} CDC report (functional netlist)\n' + '=' * 60 + '\n')
        f.write(f'Violations: {len(hard_cdc)}   (waived: {len(cdc_v) - len(hard_cdc)})\n')
        for r, o, m in cdc_v: f.write(f'  [{r}] {o}: {m}\n')
        f.write(f'\n2-FF synchronizers recognised: {len(ok_sync)}\n')
        for o, s, d in sorted(ok_sync): f.write(f'  {s:8s} -> {d:8s}  {o}\n')
        f.write(f'\nQualified multi-bit captures (enable from synchronized control): {len(qual)}\n')
        grp = defaultdict(int)
        for o, s, d in qual: grp[(o.rsplit('[', 1)[0], s, d)] += 1
        for (o, s, d), n in sorted(grp.items()): f.write(f'  {s:8s} -> {d:8s}  {o} ({n} bits)\n')
    print(open(a.drc_out).read()); print(open(a.cdc_out).read())
    bad = len(hard_drc) + len(hard_cdc)
    print(f'=== {a.title} DFT-DRC/CDC: {"PASSED" if bad == 0 else "FAILED (%d violations)" % bad} ===')
    sys.exit(0 if bad == 0 else 1)

if __name__ == '__main__':
    main()
