#!/usr/bin/env python3
"""
CubeEngine: SAT test generation that returns a CUBE (minimal set of care bits), not a full vector.
Built on faultlib.SatEngine (same good-circuit encoding + faulty-cone miter, shared incremental solver).

For a fault f the faulty cone is encoded once under guard a. Two queries share it:
   Q1 (find a test)      assume [a, c, -b, activation, fixed care bits]            c enables  "some observed output differs"
   Q2 (generalise it)    assume [a, b, -c] + [input_i = t_i for all inputs i]      b enables  "all observed outputs equal"
Q2 is UNSAT (t detects f). The solver's assumption CORE is a set of input literals that already forces
detection for ANY value of the other inputs (exact, not X-pessimistic). The core is trimmed by re-solving with
the core as assumptions (and optionally by deletion). The care bits returned = core minus bits that were already fixed.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import faultlib as F

class CubeEngine(F.SatEngine):
    def cube(self, fault, fixed=None, conf_budget=20000, trim=3, delete_budget=0):
        """fault=(node,pin,value); fixed={input_idx: 0/1} bits already committed in the current pattern.
        returns (status, cube{input_idx: val} (new bits only), full_test list|None)"""
        net = self.net; node, pin, v = fault; fixed = fixed or {}
        if self._count >= self.rebuild_every:
            self.s.delete(); self._build()
        self._count += 1
        if not net.reach[node]: return 'UNSAT', None, None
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
        if not obs_in: return 'UNSAT', None, None
        a = self._new(); b = self._new(); c = self._new(); guard = -a
        fvar = {}
        if pin < 0:
            fvar[node] = self._new(); self.s.add_clause([fvar[node] if v else -fvar[node], guard])
        cv = None
        if pin >= 0:
            cv = self._new(); self.s.add_clause([cv if v else -cv, guard])
        for n in sorted(cone):
            fvar[n] = self._new(); ins = []
            for k, x in enumerate(net.ins[n]):
                if pin >= 0 and n == node and k == pin: ins.append(cv)
                else: ins.append(fvar[x] if x in fvar else x + 1)
            self._enc(net.op[n], fvar[n], ins, guard)
        ds = []
        for o in obs_in:
            d = self._new(); ds.append(d); f, g = fvar[o], o + 1
            self.s.add_clause([-d, f, g, guard]); self.s.add_clause([-d, -f, -g, guard])
            self.s.add_clause([f, -g, -b]); self.s.add_clause([-f, g, -b])          # b: outputs equal
        self.s.add_clause(ds + [-c])                                                  # c: some output differs
        drv = node if pin < 0 else net.ins[node][pin]
        act = (drv + 1) if v == 0 else -(drv + 1)
        fixl = [((i + 1) if val else -(i + 1)) for i, val in fixed.items()]
        self.s.conf_budget(conf_budget)
        r = self.s.solve_limited(assumptions=[a, c, -b, act] + fixl)
        out = ('ABORT', None, None)
        if r is True:
            model = self.s.get_model(); pos = {x for x in model if x > 0}
            t = [1 if (i + 1) in pos else 0 for i in range(net.nin)]
            lits = {i: ((i + 1) if t[i] else -(i + 1)) for i in range(net.nin)}
            core = list(lits.values())
            for _ in range(max(1, trim)):
                self.s.conf_budget(conf_budget)
                rr = self.s.solve_limited(assumptions=[a, b, -c] + core)
                if rr is False:
                    nc = [l for l in (self.s.get_core() or []) if abs(l) <= net.nin]
                    if len(nc) >= len(core): core = nc; break
                    core = nc
                else:
                    core = list(lits.values()); break                 # budget exhausted: keep the full vector (safe)
            if delete_budget and len(core) > 1:
                keep = list(core)
                for l in list(core)[:delete_budget]:
                    if abs(l) - 1 in fixed: continue
                    trial = [x for x in keep if x != l]
                    self.s.conf_budget(2000)
                    if self.s.solve_limited(assumptions=[a, b, -c] + trial) is False: keep = trial
                core = keep
            cube = {abs(l) - 1: (1 if l > 0 else 0) for l in core if (abs(l) - 1) not in fixed}
            out = ('SAT', cube, t)
        elif r is False: out = ('UNSAT', None, None)
        self.s.add_clause([-a])
        return out
