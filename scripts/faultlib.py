#!/usr/bin/env python3
"""
faultlib -- ATPG analysis library for the full-scan .bench models of VinaMCU (Phase 5D).
  Net        : bench parser, topological order, bit-parallel good simulation, event-driven fault simulation
               (stem faults, pin/branch faults, arbitrary faulty-value words -> stuck-at and transition)
  SatEngine  : SAT (pysat/Glucose4) test generation per fault: SAT = new pattern, UNSAT = redundant
               (proof of untestability), budget exhausted = aborted
  scoap()    : SCOAP controllability / observability
Independent of quaigh and of benchsim.py (Phase 5A).
Fault = (node, pin, value): pin = -1 -> stem fault on the node output (all fanouts);
                            pin >= 0 -> only input pin 'pin' of gate 'node' is stuck.
Output buffers (po_*/ppo_*/q2_* = BUF(x) driving only an OUTPUT) are stripped: x itself is observed;
faults on them are not part of the universe (same convention as quaigh: outputs are signals, not gates).
"""
import re, heapq, random
INF = 10 ** 9
CONST = ('VSS', 'VDD')

def ev(op, a, mask):
    if op == 'AND':
        r = mask
        for x in a: r &= x
        return r
    if op == 'OR':
        r = 0
        for x in a: r |= x
        return r
    if op == 'XOR':
        r = 0
        for x in a: r ^= x
        return r
    if op == 'NOT': return ~a[0] & mask
    if op in ('BUF', 'BUFF'): return a[0]
    if op == 'NAND':
        r = mask
        for x in a: r &= x
        return ~r & mask
    if op == 'NOR':
        r = 0
        for x in a: r |= x
        return ~r & mask
    if op == 'XNOR':
        r = 0
        for x in a: r ^= x
        return ~r & mask
    if op == 'VSS': return 0
    if op == 'VDD': return mask
    raise ValueError('unknown op ' + op)

# local equivalence of an input-pin fault with the output stem fault of the same gate (for collapsing)
def pin_equiv(op, v):
    if op in ('AND', 'NAND'): return v == 0
    if op in ('OR', 'NOR'): return v == 1
    if op in ('NOT', 'BUF', 'BUFF'): return True
    return False

class Net:
    def __init__(self, path):
        inputs, outputs, gates = [], [], {}
        rx = re.compile(r'^\s*(\S+)\s*=\s*(\w+)\s*\(([^)]*)\)\s*$')
        for line in open(path):
            line = line.split('#')[0].strip()
            if not line: continue
            m = re.match(r'^(INPUT|OUTPUT)\s*\(\s*(\S+?)\s*\)$', line)
            if m: (inputs if m.group(1) == 'INPUT' else outputs).append(m.group(2)); continue
            m = rx.match(line)
            if not m: raise ValueError('bench parse error: ' + line)
            gates[m.group(1)] = (m.group(2).upper(), [x.strip() for x in m.group(3).split(',') if x.strip()])
        used = {a for (_, args) in gates.values() for a in args}
        src, stripped = {}, set()
        for o in outputs:
            g = gates.get(o)
            if g and g[0] in ('BUF', 'BUFF') and len(g[1]) == 1 and o not in used:
                src[o] = g[1][0]; stripped.add(o)
            else: src[o] = o
        idx = {n: i for i, n in enumerate(inputs)}
        order, state = [], {}
        for g in gates:
            if g in stripped or g in idx: continue
            st = [(g, 0)]
            while st:
                x, k = st.pop()
                if x in idx or state.get(x) == 2: continue
                if k == 0:
                    if state.get(x) == 1: raise ValueError('combinational loop at ' + x)
                    if x not in gates: raise ValueError('undefined signal ' + x)
                    state[x] = 1; st.append((x, 1))
                    st += [(y, 0) for y in gates[x][1] if y not in idx and state.get(y) != 2]
                else:
                    state[x] = 2; order.append(x)
        for n in order: idx[n] = len(idx)
        self.names = list(inputs) + order; self.idx = idx; self.N = len(self.names); self.nin = len(inputs)
        self.op = [None] * len(inputs) + [gates[n][0] for n in order]
        self.ins = [[] for _ in inputs] + [[idx[a] for a in gates[n][1]] for n in order]
        self.fo = [[] for _ in range(self.N)]
        for g in range(self.nin, self.N):
            for k, x in enumerate(self.ins[g]): self.fo[x].append((g, k))
        self.level = [0] * self.N
        for g in range(self.nin, self.N):
            self.level[g] = 1 + max((self.level[x] for x in self.ins[g]), default=0)
        self.out_names = outputs; self.out_node = {o: idx[src[o]] for o in outputs}
        self.obs = []
        for o in outputs:
            if self.out_node[o] not in self.obs: self.obs.append(self.out_node[o])
        self.obsset = set(self.obs)
        self.set_observed(self.obs)
        self.consts = [i for i in range(self.nin, self.N) if self.op[i] in CONST]

    def set_observed(self, nodes):
        """(re)define the observed nodes (e.g. exclude masked outputs); recomputes reachability"""
        self.obs = list(dict.fromkeys(nodes)); self.obsset = set(self.obs)
        self.reach = [False] * self.N; st = list(self.obs)
        for n in st: self.reach[n] = True
        while st:
            n = st.pop()
            for x in self.ins[n]:
                if not self.reach[x]: self.reach[x] = True; st.append(x)
        self.nfo = [len(self.fo[i]) + (1 if i in self.obsset else 0) for i in range(self.N)]

    # ---------------- simulation ----------------
    def simulate(self, vecs):
        P = len(vecs); mask = (1 << P) - 1
        v = [0] * self.N
        cols = list(zip(*vecs)) if P else []
        for i in range(self.nin):
            v[i] = int(''.join(cols[i])[::-1], 2) if P else 0
        for g in range(self.nin, self.N): v[g] = ev(self.op[g], [v[x] for x in self.ins[g]], mask)
        return v, mask

    def simulate_words(self, words, P, cp=None):
        """good simulation from pre-built input words (bit p = pattern p). cp = {node: (enable_word, value_word)}:
        control point  out = (node & ~enable) | (value & enable)  applied to the node output."""
        mask = (1 << P) - 1; v = list(words) + [0] * (self.N - self.nin)
        if cp:
            for n in cp:
                if n < self.nin: e, c = cp[n]; v[n] = (v[n] & ~e & mask) | (c & e)
        for g in range(self.nin, self.N):
            x = ev(self.op[g], [v[i] for i in self.ins[g]], mask)
            if cp and g in cp: e, c = cp[g]; x = (x & ~e & mask) | (c & e)
            v[g] = x
        return v, mask

    def response(self, good, node, p): return (good[node] >> p) & 1

    def detect(self, good, mask, site, pin, fvw, want_diff=False, cp=None, stop=False):
        """Event-driven fault simulation. Returns (det_word, diff_nodes or None).
        cp: control-point overrides (same dict as simulate_words) applied on every recomputed node output.
        stop=True: return as soon as any observed node differs (detection only; diff set then incomplete)."""
        fv = {}
        if pin < 0:
            if cp and site in cp: e, c = cp[site]; fvw = (fvw & ~e & mask) | (c & e)
            if fvw == good[site]: return 0, (set() if want_diff else None)
            fv[site] = fvw
        else:
            a = [good[x] for x in self.ins[site]]; a[pin] = fvw
            nv = ev(self.op[site], a, mask)
            if cp and site in cp: e, c = cp[site]; nv = (nv & ~e & mask) | (c & e)
            if nv == good[site]: return 0, (set() if want_diff else None)
            fv[site] = nv
        det = (fv[site] ^ good[site]) if site in self.obsset else 0
        if det and stop: return det, (set() if want_diff else None)
        heap = [(self.level[g], g) for g, _ in self.fo[site] if self.reach[g]]
        heapq.heapify(heap); seen = set()
        while heap:
            _, g = heapq.heappop(heap)
            if g in seen: continue
            seen.add(g)
            nv = ev(self.op[g], [fv.get(x, good[x]) for x in self.ins[g]], mask)
            if cp and g in cp: e, c = cp[g]; nv = (nv & ~e & mask) | (c & e)
            if nv == good[g]: continue
            fv[g] = nv
            if g in self.obsset:
                det |= nv ^ good[g]
                if stop: return det, (set() if want_diff else None)
            for g2, _ in self.fo[g]:
                if self.reach[g2] and g2 not in seen: heapq.heappush(heap, (self.level[g2], g2))
        if want_diff: return det, {n for n in fv if fv[n] != good[n] and self.reach[n]}
        return det, None

    # ---------------- fault universe ----------------
    def universe(self, collapse=True):
        """Fault universe. collapse=True removes faults that are EQUIVALENT (identical detection for every
        pattern) to a kept fault: gate-local pin/output equivalence, and stem faults of fanout-free nets."""
        F = []
        for i in range(self.N):
            if self.op[i] in CONST: continue
            for v in (0, 1):
                if collapse and self.equiv_rep((i, -1, v)) != (i, -1, v): continue
                F.append((i, -1, v))
        for g in range(self.nin, self.N):
            op = self.op[g]
            if op in CONST: continue
            for k, x in enumerate(self.ins[g]):
                if self.nfo[x] < 2 or self.op[x] in CONST: continue
                for v in (0, 1):
                    if not (collapse and pin_equiv(op, v)): F.append((g, k, v))
        return F

    def equiv_rep(self, f):
        """representative (stem fault) of the equivalence class of a stem fault of a fanout-free net"""
        n, k, v = f
        if k >= 0: return f
        while self.nfo[n] == 1 and n not in self.obsset and self.fo[n]:
            g = self.fo[n][0][0]; op = self.op[g]
            if not pin_equiv(op, v): break
            v = (1 - v) if op in ('NAND', 'NOR', 'NOT') else v; n = g
        return (n, -1, v)

    def fname(self, f):
        n, k, v = f
        return f'{self.names[n]}/sa{v}' if k < 0 else f'{self.names[n]}.pin{k}({self.names[self.ins[n][k]]})/sa{v}'

    def const_values(self):
        """3-valued constant propagation from VSS/VDD gates only (inputs unknown). Returns list of 0/1/None."""
        c = [None] * self.N
        for g in range(self.nin, self.N):
            op = self.op[g]
            if op == 'VSS': c[g] = 0; continue
            if op == 'VDD': c[g] = 1; continue
            a = [c[x] for x in self.ins[g]]
            if op in ('AND', 'NAND'):
                r = 0 if 0 in a else (1 if all(x == 1 for x in a) else None)
                if r is not None and op == 'NAND': r = 1 - r
            elif op in ('OR', 'NOR'):
                r = 1 if 1 in a else (0 if all(x == 0 for x in a) else None)
                if r is not None and op == 'NOR': r = 1 - r
            elif op in ('NOT',): r = None if a[0] is None else 1 - a[0]
            elif op in ('BUF', 'BUFF'): r = a[0]
            elif op in ('XOR', 'XNOR'):
                r = None if any(x is None for x in a) else sum(a) % 2
                if r is not None and op == 'XNOR': r = 1 - r
            else: r = None
            c[g] = r
        return c

# =====================================================================================
class SatEngine:
    """Per-fault SAT test generation on top of an incremental solver holding the good circuit."""
    def __init__(self, net, rebuild_every=1500):
        from pysat.solvers import Glucose4
        self._S = Glucose4; self.net = net; self.rebuild_every = rebuild_every; self._count = 0
        self._build()

    def _build(self):
        net = self.net; self.s = self._S(); self.nv = net.N
        for g in range(net.nin, net.N):
            self._enc(net.op[g], g + 1, [x + 1 for x in net.ins[g]], None)
        self._count = 0

    def _new(self): self.nv += 1; return self.nv

    def _enc(self, op, y, a, guard):
        add = (lambda c: self.s.add_clause(c + [guard])) if guard else self.s.add_clause
        if op in ('NAND', 'NOR', 'XNOR'):
            t = self._new(); self._enc({'NAND': 'AND', 'NOR': 'OR', 'XNOR': 'XOR'}[op], t, a, guard)
            add([y, t]); add([-y, -t]); return
        if op == 'AND':
            for x in a: add([-y, x])
            add([y] + [-x for x in a])
        elif op == 'OR':
            for x in a: add([y, -x])
            add([-y] + list(a))
        elif op == 'NOT': add([y, a[0]]); add([-y, -a[0]])
        elif op in ('BUF', 'BUFF'): add([-y, a[0]]); add([y, -a[0]])
        elif op == 'XOR':
            cur = a[0]
            for j in range(1, len(a)):
                o = y if j == len(a) - 1 else self._new(); b = a[j]
                add([-o, cur, b]); add([-o, -cur, -b]); add([o, -cur, b]); add([o, cur, -b]); cur = o
            if len(a) == 1: add([-y, a[0]]); add([y, -a[0]])
        elif op == 'VSS': add([-y])
        elif op == 'VDD': add([y])
        else: raise ValueError(op)

    def solve(self, fault, extra=(), conf_budget=20000):
        """fault=(node,pin,value). extra=[(node,value)] good-circuit constraints (transition activation).
        returns ('SAT', input_values list[0/1]) | ('UNSAT', None) | ('ABORT', None)"""
        net = self.net; node, pin, v = fault
        if self._count >= self.rebuild_every:
            self.s.delete(); self._build()
        self._count += 1
        # cone of the fault
        if not net.reach[node]: return 'UNSAT', None           # fault site cannot reach any observed output
        start = [node] if pin >= 0 else [g for g, _ in net.fo[node] if net.reach[g]]
        cone, st = set(), list(start)
        while st:
            n = st.pop()
            if n in cone: continue
            cone.add(n)
            for g, _ in net.fo[n]:
                if net.reach[g] and g not in cone: st.append(g)
        if pin < 0: cone.discard(node)
        obs_in = [o for o in net.obs if o in cone or (pin < 0 and o == node)]
        if not obs_in: return 'UNSAT', None
        a = self._new(); guard = -a
        fvar = {}
        if pin < 0:
            fvar[node] = self._new(); self.s.add_clause([fvar[node] if v else -fvar[node], guard])
        cv = None
        if pin >= 0:
            cv = self._new(); self.s.add_clause([cv if v else -cv, guard])
        for n in sorted(cone):
            fvar[n] = self._new()
            ins = []
            for k, x in enumerate(net.ins[n]):
                if pin >= 0 and n == node and k == pin: ins.append(cv)
                else: ins.append(fvar[x] if x in fvar else x + 1)
            self._enc(net.op[n], fvar[n], ins, guard)
        ds = []
        for o in obs_in:
            d = self._new(); ds.append(d); f, g = fvar[o], o + 1
            self.s.add_clause([-d, f, g, guard]); self.s.add_clause([-d, -f, -g, guard])
        self.s.add_clause(ds + [guard])
        drv = node if pin < 0 else net.ins[node][pin]
        assume = [a, (drv + 1) if v == 0 else -(drv + 1)]
        for nd, val in extra: assume.append((nd + 1) if val else -(nd + 1))
        self.s.conf_budget(conf_budget)
        r = self.s.solve_limited(assumptions=assume)
        res = ('ABORT', None)
        if r is True:
            model = self.s.get_model(); pos = {x for x in model if x > 0}
            res = ('SAT', [1 if (i + 1) in pos else 0 for i in range(net.nin)])
        elif r is False: res = ('UNSAT', None)
        self.s.add_clause([-a])
        return res

# =====================================================================================
def scoap(net):
    """SCOAP combinational controllability CC0/CC1 and observability CO (observed nodes CO=0)."""
    N = net.N; CC0 = [1] * N; CC1 = [1] * N; add = lambda a, b: INF if a >= INF or b >= INF else a + b
    def s(vals):
        t = 0
        for x in vals:
            if x >= INF: return INF
            t += x
        return t
    for g in range(net.nin, N):
        op = net.op[g]; a = net.ins[g]
        c0 = [CC0[x] for x in a]; c1 = [CC1[x] for x in a]
        if op == 'VSS': CC0[g], CC1[g] = 0, INF
        elif op == 'VDD': CC0[g], CC1[g] = INF, 0
        elif op == 'AND': CC1[g] = min(INF, s(c1) + 1); CC0[g] = min(c0) + 1
        elif op == 'NAND': CC0[g] = min(INF, s(c1) + 1); CC1[g] = min(c0) + 1
        elif op == 'OR': CC0[g] = min(INF, s(c0) + 1); CC1[g] = min(c1) + 1
        elif op == 'NOR': CC1[g] = min(INF, s(c0) + 1); CC0[g] = min(c1) + 1
        elif op == 'NOT': CC0[g], CC1[g] = min(INF, c1[0] + 1), min(INF, c0[0] + 1)
        elif op in ('BUF', 'BUFF'): CC0[g], CC1[g] = min(INF, c0[0] + 1), min(INF, c1[0] + 1)
        elif op in ('XOR', 'XNOR'):
            p0, p1 = c0[0], c1[0]
            for j in range(1, len(a)):
                q0, q1 = c0[j], c1[j]
                p0, p1 = min(add(p0, q0), add(p1, q1)), min(add(p0, q1), add(p1, q0))
            CC0[g], CC1[g] = (min(INF, p0 + 1), min(INF, p1 + 1)) if op == 'XOR' else (min(INF, p1 + 1), min(INF, p0 + 1))
    CO = [INF] * N
    for o in net.obs: CO[o] = 0
    for g in range(N - 1, net.nin - 1, -1):
        if CO[g] >= INF: continue
        op = net.op[g]; a = net.ins[g]
        for k, x in enumerate(a):
            oth = [j for j in range(len(a)) if j != k]
            if op in ('AND', 'NAND'): side = s(CC1[a[j]] for j in oth)
            elif op in ('OR', 'NOR'): side = s(CC0[a[j]] for j in oth)
            elif op in ('XOR', 'XNOR'): side = s(min(CC0[a[j]], CC1[a[j]]) for j in oth)
            else: side = 0
            if side >= INF: continue
            CO[x] = min(CO[x], CO[g] + side + 1)
    return CC0, CC1, CO
