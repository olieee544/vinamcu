#!/usr/bin/env python3
"""
VinaMCU EDT (embedded deterministic test) -- reference model, GF(2) encoder and RTL emitter.

Hardware (sys_clk domain, driven by the OCC clock, NOT part of the scan chains):
  decompressor : 32-bit Galois LFSR (x^32+x^22+x^2+x+1, primitive) with NIN input channels XOR-injected at
                 fixed stages, synchronously cleared while scan_en = 0 (the capture pulses clear it, so every
                 pattern starts from state 0), plus a phase shifter (each chain input = XOR of 3 LFSR stages).
  compactor    : each of the NCH chain outputs feeds exactly 2 of NOUT outputs (XOR trees, combinational);
                 two simultaneous errors cancel only if both chains share the same output pair.
Shift protocol: T = L + I shift edges per pattern (L = longest chain, I = init cycles that fill the LFSR).
  edge t drives chain input  y[c][t] = XOR_{k in taps[c]} s_t[k]   (s_0 = 0),  s_{t+1} = A s_t ^ B x_t
  cell j of chain c (j = 0 nearest to scan-in) finally holds y[c][T-1-j]  (valid for j < len(c)).
  unload: chain output at shift cycle u is cell len(c)-1-u of the previous capture response.

Everything here is symbolic over GF(2): an expression is a Python int whose bit v is the coefficient of
channel variable v = ch * T + t. The same matrices are used to emit the Verilog, so RTL == model by construction
(and tests/25_edt_selftest.py checks the emitted RTL against this model cycle by cycle).
"""
import random, itertools

POLY_TAPS = (22, 2, 1, 0)        # f(x) = x^32 + x^22 + x^2 + x + 1 (primitive, verified); Galois LFSR, left shift:
NL = 32                          #   s' = (s << 1) ^ (s[31] ? g : 0),  g = bits {22, 2, 1, 0}  (= multiplication by x mod f)

class EdtConfig:
    def __init__(self, nch=32, nin=2, nout=4, init=8, lens=None, inj=None, seed=1, nl=NL, spread=8, taps=None, out_of=None):
        self.nch, self.nin, self.nout, self.init, self.nl = nch, nin, nout, init, nl
        self.lens = list(lens) if lens else [96] * nch
        assert len(self.lens) == nch
        self.L = max(self.lens); self.T = self.L + self.init
        # inj[c] = LFSR stages that receive channel c (the same bit is XORed into all of them -> the state fills faster)
        self.spread = spread
        self.inj = [list(v) for v in inj] if inj else \
            [[(c * nl) // nin + (k * nl) // (nin * spread) for k in range(spread)] for c in range(nin)]
        self.seed = seed
        if taps is not None: self.taps = [tuple(t) for t in taps]
        else:
            rng = random.Random(seed); seen = set(); self.taps = []
            while len(self.taps) < nch:                # phase shifter: 3 distinct stages per chain, all sets distinct
                t = tuple(sorted(rng.sample(range(nl), 3)))
                if t not in seen: seen.add(t); self.taps.append(t)
        pairs = list(itertools.combinations(range(nout), 2))
        self.out_of = [tuple(t) for t in out_of] if out_of is not None else [pairs[c % len(pairs)] for c in range(nch)]
        self.nvar = nin * self.T
        self._build()

    # ------------- LFSR step as a matrix: state = list of GF(2) expressions (ints) -------------
    def step(self, s, x):
        """s: list of nl GF(2) expressions (ints), x: list of nin channel expressions at this edge."""
        nl = self.nl; n = [0] * nl; top = s[nl - 1]
        for i in range(1, nl): n[i] = s[i - 1]
        for t in POLY_TAPS: n[t] ^= top                    # feedback x^32 -> taps 22, 2, 1, 0
        for c, sts in enumerate(self.inj):                 # channel injection (possibly into several stages)
            for st in sts: n[st] ^= x[c]
        return n

    def _build(self):
        nl, T = self.nl, self.T
        s = [0] * nl; self.y = [[0] * T for _ in range(self.nch)]; self.states = []
        for t in range(T):
            self.states.append(list(s))
            for c in range(self.nch):
                e = 0
                for k in self.taps[c]: e ^= s[k]
                self.y[c][t] = e
            x = [1 << (ch * T + t) for ch in range(self.nin)]
            s = self.step(s, x)

    def to_json(self):
        return {'nch': self.nch, 'nin': self.nin, 'nout': self.nout, 'init': self.init, 'nl': self.nl, 'lens': self.lens,
                'inj': self.inj, 'taps': [list(t) for t in self.taps], 'out_of': [list(t) for t in self.out_of], 'poly': 'x^32+x^22+x^2+x+1'}
    @staticmethod
    def from_json(d):
        return EdtConfig(nch=d['nch'], nin=d['nin'], nout=d['nout'], init=d['init'], lens=d['lens'], inj=d['inj'],
                         nl=d['nl'], taps=d['taps'], out_of=d['out_of'])

    # ------------- equation for a cell -------------
    def expr(self, c, j):
        assert 0 <= j < self.lens[c]
        return self.y[c][self.T - 1 - j]

    # ------------- concrete decompressor (reference for the RTL) -------------
    def decompress(self, xbits):
        """xbits[ch][t] -> chain input sequence y[c][t] and final loads load[c][j]."""
        nl, T = self.nl, self.T
        s = [0] * nl; y = [[0] * T for _ in range(self.nch)]
        for t in range(T):
            for c in range(self.nch):
                v = 0
                for k in self.taps[c]: v ^= s[k]
                y[c][t] = v
            s = self.step(s, [xbits[ch][t] for ch in range(self.nin)])
        load = [[y[c][T - 1 - j] for j in range(self.lens[c])] for c in range(self.nch)]
        return y, load

    def load_from_vars(self, xvec):
        """xvec: int, bit (ch*T+t) = channel value.  Returns load[c][j] (via the symbolic expressions)."""
        return [[bin(self.expr(c, j) & xvec).count('1') & 1 for j in range(self.lens[c])] for c in range(self.nch)]

    # ------------- compactor model -------------
    def compact(self, resp):
        """resp[c][j] (cell values after capture). returns outputs[u][k] for unload cycles u = 0..L-1."""
        out = []
        for u in range(self.L):
            o = [0] * self.nout
            for c in range(self.nch):
                if u < self.lens[c]:
                    v = resp[c][self.lens[c] - 1 - u]
                    for k in self.out_of[c]: o[k] ^= v
            out.append(o)
        return out

class Solver:
    """Incremental GF(2) elimination: add care bits (cell == value); pop to undo; solve for channel bits."""
    def __init__(self, cfg): self.cfg = cfg; self.piv = {}; self.log = []; self.rank = 0
    def try_add(self, c, j, val):
        """returns True if the equation is consistent (and keeps it); False -> unchanged."""
        e = self.cfg.expr(c, j); rhs = val & 1
        for p, (m, r) in self.piv.items():
            pass
        # reduce by pivots (highest bit pivot)
        while e:
            hb = e.bit_length() - 1
            if hb in self.piv:
                m, r = self.piv[hb]; e ^= m; rhs ^= r
            else: break
        if e == 0:
            return rhs == 0                         # redundant (ok) or contradictory
        hb = e.bit_length() - 1; self.piv[hb] = (e, rhs); self.log.append(hb); self.rank += 1
        return True
    def mark(self): return len(self.log)
    def rollback(self, mk):
        while len(self.log) > mk: del self.piv[self.log.pop()]; self.rank -= 1
    def solve(self, rng=None):
        """free variables random (rng) or 0; returns xvec int."""
        nvar = self.cfg.nvar; x = 0
        free = [v for v in range(nvar) if v not in self.piv]
        if rng:
            for v in free:
                if rng.random() < .5: x |= 1 << v
        for hb in sorted(self.piv):                  # ascending: lower pivots first (they only reference lower bits)
            m, r = self.piv[hb]; rest = m & ~(1 << hb)
            val = r ^ (bin(rest & x).count('1') & 1)
            if val: x |= 1 << hb
        return x

# ---------------------------------------------------------------- RTL emitter
def emit_decomp(cfg, name='edt_decomp'):
    nl, nin, nch = cfg.nl, cfg.nin, cfg.nch
    # next-state equations from the SAME step(): use unit expressions s_i -> bit i, x_c -> bit nl + c
    s = [1 << i for i in range(nl)]; x = [1 << (nl + c) for c in range(nin)]
    n = cfg.step(s, x)
    def term(bit): return f's[{bit}]' if bit < nl else f'din[{bit - nl}]'
    L = [f'// GENERATED by scripts/edt_model.py -- do not edit.  EDT decompressor: {nl}-bit Galois LFSR (x^32+x^22+x^2+x+1),',
         f'// {nin} input channels injected at stages {cfg.inj}, {nch} chain inputs through a 3-tap phase shifter.',
         f'module {name} (', '  input  wire clk,', '  input  wire scan_en,',
         f'  input  wire [{nin - 1}:0] din,', f'  output wire [{nch - 1}:0] chain_in', ');',
         f'  reg [{nl - 1}:0] s;', f'  wire [{nl - 1}:0] nxt;']
    for i in range(nl):
        terms = [term(b) for b in range(nl + nin) if (n[i] >> b) & 1]
        L.append(f'  assign nxt[{i}] = {" ^ ".join(terms) if terms else "1" + chr(39) + "b0"};')
    L += ['  always @(posedge clk) if (!scan_en) s <= {' + str(nl) + "{1'b0}}; else s <= nxt;"]
    for c in range(nch):
        L.append(f'  assign chain_in[{c}] = ' + ' ^ '.join(f's[{k}]' for k in cfg.taps[c]) + ';')
    L.append('endmodule')
    return '\n'.join(L) + '\n'

def emit_comp(cfg, name='edt_comp'):
    L = [f'// GENERATED by scripts/edt_model.py -- do not edit.  EDT compactor: {cfg.nch} chain outputs -> {cfg.nout} XOR outputs',
         '// (each chain feeds exactly 2 outputs; purely combinational).',
         f'module {name} (', f'  input  wire [{cfg.nch - 1}:0] chain_out,', f'  output wire [{cfg.nout - 1}:0] dout', ');']
    for k in range(cfg.nout):
        src = [c for c in range(cfg.nch) if k in cfg.out_of[c]]
        L.append(f'  assign dout[{k}] = ' + ' ^ '.join(f'chain_out[{c}]' for c in src) + ';')
    L.append('endmodule')
    return '\n'.join(L) + '\n'
