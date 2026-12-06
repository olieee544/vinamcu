#!/usr/bin/env python3
"""Bit-parallel logic simulator + sampled stuck-at fault simulator for the ATPG .bench model.
Independent of quaigh: used to compute expected responses and to cross-check fault coverage."""
import re, random
OPS = {'AND', 'OR', 'XOR', 'NOT', 'BUF', 'NAND', 'NOR', 'XNOR', 'BUFF', 'VSS', 'VDD'}

class Bench:
    def __init__(self, path):
        self.inputs, self.outputs, gates = [], [], {}
        rx = re.compile(r'^\s*(\S+)\s*=\s*(\w+)\s*\(([^)]*)\)\s*$')
        for line in open(path):
            line = line.split('#')[0].strip()
            if not line: continue
            m = re.match(r'^(INPUT|OUTPUT)\s*\(\s*(\S+?)\s*\)$', line)
            if m: (self.inputs if m.group(1) == 'INPUT' else self.outputs).append(m.group(2)); continue
            m = rx.match(line)
            if not m or m.group(2) not in OPS: raise ValueError(f'bench parse error: {line}')
            gates[m.group(1)] = (m.group(2), [x.strip() for x in m.group(3).split(',') if x.strip()])
        self.idx = {n: i for i, n in enumerate(self.inputs)}
        order, state = [], {}
        for g in gates:                                        # iterative topological sort
            st = [(g, 0)]
            while st:
                x, k = st.pop()
                if x in self.idx or state.get(x) == 2: continue
                if k == 0:
                    if state.get(x) == 1: raise ValueError(f'combinational loop at {x}')
                    state[x] = 1; st.append((x, 1))
                    st += [(y, 0) for y in gates[x][1] if y not in self.idx and state.get(y) != 2]
                else:
                    state[x] = 2; order.append(x)
        for n in order: self.idx[n] = len(self.idx)
        self.gates = [(self.idx[n], gates[n][0], [self.idx[a] for a in gates[n][1]]) for n in order]
        self.out_idx = [self.idx[o] for o in self.outputs]
        self.fanout = [[] for _ in range(len(self.idx))]
        self.level = [0] * len(self.idx)
        for k, (y, op, a) in enumerate(self.gates):
            for x in a: self.fanout[x].append(k)
            self.level[y] = 1 + max((self.level[x] for x in a), default=0)

    @staticmethod
    def ev(op, v, a, mask):
        if op == 'AND': r = mask
        elif op in ('OR', 'XOR'): r = 0
        if op == 'AND':
            for x in a: r &= v[x]
        elif op == 'OR':
            for x in a: r |= v[x]
        elif op == 'XOR':
            for x in a: r ^= v[x]
        elif op == 'NOT': r = ~v[a[0]] & mask
        elif op in ('BUF', 'BUFF'): r = v[a[0]]
        elif op == 'VSS': r = 0
        elif op == 'VDD': r = mask
        elif op == 'NAND':
            r = mask
            for x in a: r &= v[x]
            r = ~r & mask
        elif op == 'NOR':
            r = 0
            for x in a: r |= v[x]
            r = ~r & mask
        elif op == 'XNOR':
            r = 0
            for x in a: r ^= v[x]
            r = ~r & mask
        return r

    def simulate(self, patterns):
        """patterns: list of '0'/'1' strings (len = #inputs). Returns (values, mask) bit-parallel."""
        P = len(patterns); mask = (1 << P) - 1
        v = [0] * len(self.idx)
        for i in range(len(self.inputs)):
            w = 0
            for p, s in enumerate(patterns):
                if s[i] == '1': w |= 1 << p
            v[i] = w
        for y, op, a in self.gates: v[y] = self.ev(op, v, a, mask)
        return v, mask

    def responses(self, patterns):
        v, mask = self.simulate(patterns)
        return [''.join('1' if (v[o] >> p) & 1 else '0' for o in self.out_idx) for p in range(len(patterns))]

    def fault_sim_sample(self, patterns, nfaults, seed=1, observe=None):
        """Sampled stuck-at fault simulation (stem faults on every input/gate output).
        observe: set of output positions that are observable (masked outputs excluded)."""
        v, mask = self.simulate(patterns)
        outs = [o for k, o in enumerate(self.out_idx) if observe is None or k in observe]
        outset = set(outs)
        sites = list(range(len(self.idx)))
        rng = random.Random(seed)
        faults = [(s, sv) for s in rng.sample(sites, min(nfaults, len(sites))) for sv in (0, 1)]
        gate_of = {g[0]: k for k, g in enumerate(self.gates)}
        import heapq
        det = 0; undet = []
        for site, sv in faults:
            fv = {site: mask if sv else 0}
            if fv[site] == v[site]: undet.append((site, sv)); continue    # never activated
            found = site in outset and fv[site] != v[site]
            heap = [(self.level[self.gates[k][0]], k) for k in self.fanout[site]]; heapq.heapify(heap); seen = set()
            while heap and not found:
                _, k = heapq.heappop(heap)
                if k in seen: continue
                seen.add(k); y, op, a = self.gates[k]
                nv = self.ev(op, {x: fv.get(x, v[x]) for x in a}, a, mask) if True else 0
                if nv == v[y]: continue
                fv[y] = nv
                if y in outset: found = True; break
                for k2 in self.fanout[y]: heapq.heappush(heap, (self.level[self.gates[k2][0]], k2))
            if found: det += 1
            else: undet.append((site, sv))
        return det, len(faults), undet
