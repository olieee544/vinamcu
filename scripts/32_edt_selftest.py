#!/usr/bin/env python3
"""
EDT RTL self-test: random multi-pattern stimulus (scan_en low between patterns), expected chain_in / dout from the
Python model, compared cycle by cycle with the RTL.  Then 4 mutants of the emitted RTL (tap changed, injection
stage changed, compactor wire swapped, LFSR clear removed) -- the test MUST fail on each.
Back-ends: iverilog (if present) else Yosys CXXRTL (+ g++).  Env: YOSYS (default yosys), CXXRTL_INC, EDT_DIR (default .)
"""
import json, os, random, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import edt_model as E
def sh(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0: sys.exit('ERROR running: ' + ' '.join(cmd)[:200] + '\n' + (r.stdout + r.stderr)[-1500:])
    return r
ROOT = os.environ.get('EDT_DIR', os.path.abspath(os.path.join(HERE, '..')))
cfg = E.EdtConfig.from_json(json.load(open(f'{ROOT}/edt/edt_config.json')))
rng = random.Random(11); os.makedirs(f'{ROOT}/edt/work', exist_ok=True)
W = tempfile.mkdtemp(prefix='selftest_', dir=f'{ROOT}/edt/work')    # inside the project: yowasp-yosys cannot write to /tmp

# ---------------- stimulus + expected values from the model ----------------
vec = []; s = [0] * cfg.nl
def seq(se, din, cout):
    global s
    y = [0] * cfg.nch
    for c in range(cfg.nch):
        for k in cfg.taps[c]: y[c] ^= s[k]
    d = [0] * cfg.nout
    for c in range(cfg.nch):
        for k in cfg.out_of[c]: d[k] ^= cout[c]
    vec.append((se, din, cout, y, d))
    s = [0] * cfg.nl if not se else cfg.step(s, din)
for pat in range(6):
    for _ in range(rng.randint(1, 3)): seq(0, [rng.getrandbits(1) for _ in range(cfg.nin)], [rng.getrandbits(1) for _ in range(cfg.nch)])   # capture / clear
    for t in range(cfg.T): seq(1, [rng.getrandbits(1) for _ in range(cfg.nin)], [rng.getrandbits(1) for _ in range(cfg.nch)])
bs = lambda bits: ''.join(str(b) for b in reversed(bits))            # MSB first
with open(f'{W}/vectors.mem', 'w') as f:
    for se, din, cout, y, d in vec: f.write(f'{se}{bs(din)}{bs(cout)}{bs(y)}{bs(d)}\n')
N = len(vec)
TB = f"""`timescale 1ns/1ps
module tb_edt;
  localparam NIN = {cfg.nin}, NCH = {cfg.nch}, NOUT = {cfg.nout}, N = {N};
  reg clk = 0, scan_en = 0; reg [NIN-1:0] din = 0; reg [NCH-1:0] chain_out = 0;
  wire [NCH-1:0] chain_in; wire [NOUT-1:0] dout;
  edt_top dut (.clk(clk), .scan_en(scan_en), .edt_in(din), .edt_out(dout), .chain_in(chain_in), .chain_out(chain_out));
  reg [1+NIN+2*NCH+NOUT-1:0] v [0:N-1]; reg [NCH-1:0] e_in; reg [NOUT-1:0] e_out; integer i, err = 0;
  initial begin
    $readmemb("{W}/vectors.mem", v);
 scan_en = 0; #4 clk = 1; #5 clk = 0; // power-up clear: EDT state has no reset
    for (i = 0; i < N; i = i + 1) begin
      {{scan_en, din, chain_out, e_in, e_out}} = v[i]; #1;
      if (chain_in !== e_in || dout !== e_out) begin err = err + 1; if (err <= 5) $display("[edt] cycle %0d: chain_in %h exp %h  dout %b exp %b", i, chain_in, e_in, dout, e_out); end
      #4 clk = 1; #5 clk = 0;
    end
    if (err == 0) $display("EDT RTL VS MODEL: MATCH (%0d cycles)", N); else $display("EDT RTL VS MODEL: MISMATCH (%0d)", err);
    $finish;
  end
endmodule
"""
open(f'{W}/tb_edt.v', 'w').write(TB)
HARNESS = r'''
#include <cstdio>
#include <cstdint>
#include <string>
#include <fstream>
#include "edt.cpp"
using namespace cxxrtl_design;
int main() {
  p_edt__top d; std::ifstream f("VEC"); std::string l; long n = 0, err = 0;
  const int NIN = NINV, NCH = NCHV, NOUT = NOUTV;
  while (std::getline(f, l)) {
    size_t o = 0; auto bits = [&](int w) { uint64_t v = 0; for (int i = 0; i < w; i++) v = (v << 1) | (l[o++] == '1'); return v; };
    uint64_t se = bits(1), din = bits(NIN), cout = bits(NCH), ein = bits(NCH), eout = bits(NOUT);
    d.p_scan__en.set<uint32_t>(se); d.p_edt__in.set<uint32_t>(din); d.p_chain__out.set<uint32_t>(cout);
    d.step();
    if (d.p_chain__in.get<uint32_t>() != ein || d.p_edt__out.get<uint32_t>() != eout) err++;
    d.p_clk.set<bool>(true); d.step(); d.p_clk.set<bool>(false); d.step(); n++;
  }
  printf(err == 0 ? "EDT RTL VS MODEL: MATCH (%ld cycles)\n" : "EDT RTL VS MODEL: MISMATCH (%ld cycles, errors above)\n", n);
  return err != 0;
}
'''
def run_rtl(rtl_dir):
    files = [f'{rtl_dir}/edt_decomp.v', f'{rtl_dir}/edt_comp.v', f'{rtl_dir}/edt_top.v']
    out = None
    if shutil.which('iverilog') and not os.environ.get('FORCE_CXXRTL'):
        r = subprocess.run(['iverilog', '-g2012', '-s', 'tb_edt', '-o', f'{W}/tb.out'] + files + [f'{W}/tb_edt.v'], capture_output=True, text=True)
        if r.returncode == 0: out = subprocess.run(['vvp', f'{W}/tb.out'], capture_output=True, text=True).stdout
        else: print('  (iverilog could not compile the testbench -> falling back to CXXRTL: ' + (r.stdout + r.stderr).strip()[:160] + ')')
    if out is None:
        Y = os.environ.get('YOSYS', 'yosys'); inc = os.environ.get('CXXRTL_INC')
        if not inc:
            dd = subprocess.run([f'{Y}-config', '--datdir'], capture_output=True, text=True).stdout.strip()
            inc = f'{dd}/include/backends/cxxrtl/runtime'
        sh([Y, '-q', '-p', f'read_verilog {" ".join(files)}; hierarchy -top edt_top; proc; flatten; opt -fast; '
            f'write_cxxrtl {W}/edt.cpp'])
        open(f'{W}/h.cpp', 'w').write(HARNESS.replace('VEC', f'{W}/vectors.mem').replace('NINV', str(cfg.nin))
                                      .replace('NCHV', str(cfg.nch)).replace('NOUTV', str(cfg.nout)))
        sh(['g++', '-O1', '-std=c++14', f'-I{inc}', f'-I{W}', f'{W}/h.cpp', '-o', f'{W}/h'])
        out = subprocess.run([f'{W}/h'], capture_output=True, text=True).stdout
    return 'MATCH' in out and 'MISMATCH' not in out, out.strip().splitlines()[-1] if out.strip() else '(no output)'
ok, msg = run_rtl(f'{ROOT}/rtl/edt'); print(('[PASS] ' if ok else '[FAIL] ') + 'golden RTL: ' + msg)
bad = 0 if ok else 1
def mutant(name, fn, edit):
    global bad
    d = f'{W}/m_{name}'; shutil.copytree(f'{ROOT}/rtl/edt', d); p = f'{d}/{fn}'; t = open(p).read(); n = edit(t)
    if n == t: print(f'[FAIL] {name}: edit did not change the RTL'); bad = 1; return
    open(p, 'w').write(n); ok, msg = run_rtl(d)
    print(('[FAIL] ' if ok else '[PASS] ') + f'mutant {name}: ' + ('NOT caught' if ok else 'caught (' + msg + ')')); bad |= ok
def swap_tap(t):
    m = re.search(r'assign chain_in\[5\] = s\[(\d+)\] \^ s\[(\d+)\] \^ s\[(\d+)\];', t)
    return t.replace(m.group(0), f'assign chain_in[5] = s[{(int(m.group(1)) + 1) % 32}] ^ s[{m.group(2)}] ^ s[{m.group(3)}];')
mutant('M1_tap_changed', 'edt_decomp.v', swap_tap)
mutant('M2_injection_stage', 'edt_decomp.v', lambda t: t.replace('^ din[1]', '^ din[0]', 1))
mutant('M3_compactor_wire', 'edt_comp.v', lambda t: re.sub(r'(assign dout\[2\] = )chain_out\[(\d+)\]', lambda m: f'{m.group(1)}chain_out[{(int(m.group(2)) + 1) % 32}]', t, count=1))
mutant('M4_no_clear', 'edt_decomp.v', lambda t: t.replace('if (!scan_en) s <=', 'if (1\'b0) s <='))
shutil.rmtree(W, ignore_errors=True)
print(f'=== EDT RTL SELF-TEST: {"PASSED (golden match + 4/4 mutants caught)" if not bad else "FAILED"} ===')
sys.exit(1 if bad else 0)
