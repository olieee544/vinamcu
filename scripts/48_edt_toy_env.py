#!/usr/bin/env python3
"""
Self-contained end-to-end regression of the EDT tester protocol on a TOY design (RTL only, no PDK, no netlist):
  toy full-scan model : 32 sys chains x 6 cells + rtc0 (5) + rtc1 (4) + tck0 (5, two negedge cells at the head), random logic;
  EDT RTL             : generated for these chain lengths (gen_edt_rtl.py);
  ATPG                : scripts/edt_atpg.py on the toy bench -> tb_*.mem;
  DUT                 : the REAL wrapper rtl/chip/vinamcu_chip_edt.v (PLL model + OCC + EDT) around a behavioural toy core
                        (shift registers + the toy bench function) with the same port list as vinamcu_top;
  testbench           : scripts/gen_edt_tb.py (the SAME generator as for the real chip).
Usage: 48_edt_toy_env.py <workdir>      (then compile <workdir>/files.f with iverilog or verilator; see 48_edt_toy_sim.sh)
"""
import json, os, random, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..'))
W = sys.argv[1]; os.makedirs(W, exist_ok=True)
rng = random.Random(11)
LENS_SYS, RTC, TCK = [6] * 32, [5, 4], 5
# ---------------- toy chains / bench / map ----------------
chains = [{'name': f'sys{c}', 'dom': 'sys', 'si': f'scan_in_sys[{c}]', 'so': f'scan_out_sys[{c}]', 'cells': [f't_s{c}_{j}' for j in range(LENS_SYS[c])]} for c in range(32)]
for i, n in enumerate(RTC): chains.append({'name': f'rtc{i}', 'dom': 'rtc', 'si': f'scan_in_rtc[{i}]', 'so': f'scan_out_rtc[{i}]', 'cells': [f't_r{i}_{j}' for j in range(n)]})
chains.append({'name': 'tck0', 'dom': 'tck', 'si': 'scan_in_tck', 'so': 'scan_out_tck', 'cells': [f't_k_{j}' for j in range(TCK)]})
with open(f'{W}/toy.chains', 'w') as f:
    for c in chains:
        f.write(f'CHAIN {c["name"]} {c["dom"]} {c["si"]} {c["so"]} {len(c["cells"])} {2 if c["name"] == "tck0" else 0}\n')
        for x in c['cells']: f.write(f'  {x}\n')
NPI = 6; cells = [x for c in chains for x in c['cells']]
inputs = [f'n{i}' for i in range(NPI + len(cells))]
mp_in = [{'name': f'n{i}', 'kind': 'PI', 'ref': f'gpio_in[{i}]'} for i in range(NPI)] + [{'name': f'n{NPI + k}', 'kind': 'PPI', 'ref': cells[k]} for k in range(len(cells))]
gates, pool = [], list(inputs)
for g in range(900):
    op = rng.choice(['AND', 'OR', 'XOR', 'NOT', 'AND', 'OR', 'XOR'])
    a = [rng.choice(pool[-250:] if len(pool) > 250 else pool)] if op == 'NOT' else [rng.choice(pool[-250:] if len(pool) > 250 else pool) for _ in range(2)]
    gates.append((f'g{g}', op, a)); pool.append(f'g{g}')
cand = [p for p in pool if p.startswith('g')]
po = rng.sample(cand[-300:], 4); ppo = rng.sample(cand, len(cells))
masked = {f't_k_0', 't_k_1'}                                 # the two negedge cells
outs = [f'po_{k}' for k in range(4)] + [f'ppo_{4 + k}' for k in range(len(cells))]
with open(f'{W}/toy.bench', 'w') as f:
    f.write('\n'.join(f'INPUT({i})' for i in inputs) + '\n' + '\n'.join(f'OUTPUT({o})' for o in outs) + '\n')
    f.write('\n'.join(f'{y} = {op}({", ".join(a)})' for y, op, a in gates) + '\n')
    f.write('\n'.join([f'po_{k} = BUF({n})' for k, n in enumerate(po)] + [f'ppo_{4 + k} = BUF({n})' for k, n in enumerate(ppo)]) + '\n')
mp_out = [{'name': f'po_{k}', 'kind': 'PO', 'ref': f'gpio_out[{k}]', 'net': po[k], 'mask': False} for k in range(4)] + \
         [{'name': f'ppo_{4 + k}', 'kind': 'PPO', 'ref': cells[k], 'net': ppo[k], 'mask': cells[k] in masked} for k in range(len(cells))]
json.dump({'inputs': mp_in, 'outputs': mp_out, 'chains': chains}, open(f'{W}/toy.map.json', 'w'))
# ---------------- EDT RTL + config ----------------
subprocess.run([sys.executable, f'{HERE}/gen_edt_rtl.py', '--lens-file', f'{W}/toy.chains', '--out', W], check=True, capture_output=True)
# ---------------- ATPG ----------------
r = subprocess.run([sys.executable, f'{HERE}/edt_atpg.py', '--bench', f'{W}/toy.bench', '--map', f'{W}/toy.map.json', '--edt', f'{W}/edt/edt_config.json',
                    '--out', f'{W}/data', '--rand-max', '128', '--batch', '16'], capture_output=True, text=True)
if r.returncode != 0: sys.exit('ERROR: toy ATPG failed\n' + r.stdout[-800:] + r.stderr[-800:])
print([l for l in r.stdout.splitlines() if l.startswith(('Detected', 'Patterns'))])
# ---------------- behavioural toy core (same ports as vinamcu_top) ----------------
hdr = open(os.path.join(ROOT, 'syn', 'core32_bb.v')).read() if os.path.exists(os.path.join(ROOT, 'syn', 'core32_bb.v')) else None
PORTS = [('input', 1, 'sys_clk'), ('input', 1, 'rtc_clk'), ('input', 1, 'por_n'), ('input', 1, 'test_mode'), ('input', 1, 'wkup_pin'), ('input', 1, 'tck'),
         ('input', 1, 'tms'), ('input', 1, 'tdi'), ('input', 1, 'trst_n'), ('output', 1, 'tdo'), ('output', 1, 'tdo_oe'), ('output', 1, 'uart_tx'),
         ('input', 1, 'uart_rx'), ('output', 16, 'gpio_out'), ('output', 16, 'gpio_oe'), ('input', 16, 'gpio_in'), ('output', 1, 'spi_sclk'),
         ('output', 1, 'spi_mosi'), ('output', 1, 'spi_cs_n'), ('input', 1, 'spi_miso'), ('output', 1, 'i2c_scl_oe'), ('output', 1, 'i2c_sda_oe'),
         ('input', 1, 'i2c_scl_i'), ('input', 1, 'i2c_sda_i'), ('output', 1, 'core_pwr_en'), ('output', 1, 'core_iso_en'), ('output', 1, 'cpu_trap'),
         ('output', 32, 'test_status'), ('input', 1, 'scan_en'), ('input', 32, 'scan_in_sys'), ('input', 2, 'scan_in_rtc'), ('input', 1, 'scan_in_tck'),
         ('output', 32, 'scan_out_sys'), ('output', 2, 'scan_out_rtc'), ('output', 1, 'scan_out_tck')]
V = ['// toy behavioural core (generated by 48_edt_toy_env.py)', 'module vinamcu_top(' + ', '.join(n for _, _, n in PORTS) + ');']
for d, w, n in PORTS: V.append(f'  {d} {"[%d:0] " % (w - 1) if w > 1 else ""}{n};')
V.append('  wire se = scan_en & test_mode;')
for c in range(32): V.append(f'  reg [5:0] s{c};')
V += ['  reg [4:0] r0; reg [3:0] r1; reg [4:0] k0;']
def q(cell):
    m = re.match(r't_s(\d+)_(\d+)$', cell)
    if m: return f's{m.group(1)}[{m.group(2)}]'
    m = re.match(r't_r(\d)_(\d+)$', cell)
    if m: return f'r{m.group(1)}[{m.group(2)}]'
    return f'k0[{cell.split("_")[-1]}]'
for i in range(NPI): V.append(f'  wire n{i} = gpio_in[{i}];')
for k, cell in enumerate(cells): V.append(f'  wire n{NPI + k} = {q(cell)};')
for y, op, a in gates:
    V.append(f'  wire {y} = ' + {'AND': ' & '.join(a), 'OR': ' | '.join(a), 'XOR': ' ^ '.join(a), 'NOT': f'~{a[0]}'}[op] + ';')
for c in range(32): V.append(f'  always @(posedge sys_clk) if (se) s{c} <= {{s{c}[4:0], scan_in_sys[{c}]}}; else s{c} <= {{' + ', '.join(f'd{c}_{j}' for j in reversed(range(6))) + '};')
V += ['  always @(posedge rtc_clk) if (se) begin r0 <= {r0[3:0], scan_in_rtc[0]}; r1 <= {r1[2:0], scan_in_rtc[1]}; end else begin r0 <= {' + ', '.join(f'd_r0_{j}' for j in reversed(range(5))) + '}; r1 <= {' + ', '.join(f'd_r1_{j}' for j in reversed(range(4))) + '}; end']
V += ['  always @(negedge tck) if (se) begin k0[0] <= scan_in_tck; k0[1] <= k0[0]; end else begin k0[0] <= d_k_0; k0[1] <= d_k_1; end',
      '  always @(posedge tck) if (se) begin k0[2] <= k0[1]; k0[3] <= k0[2]; k0[4] <= k0[3]; end else begin k0[2] <= d_k_2; k0[3] <= d_k_3; k0[4] <= d_k_4; end']
dn = {}
for k, cell in enumerate(cells):
    m = re.match(r't_s(\d+)_(\d+)$', cell)
    dn[f'd{m.group(1)}_{m.group(2)}' if m else (f'd_r{cell[3]}_{cell.split("_")[-1]}' if cell.startswith('t_r') else f'd_k_{cell.split("_")[-1]}')] = ppo[k]
for name, net in dn.items(): V.append(f'  wire {name} = {net};')
for k in range(4): pass
V.append('  assign gpio_out = {12\'b0, ' + ', '.join(po[::-1]) + '};')
V += ['  assign scan_out_sys = {' + ', '.join(f's{c}[5]' for c in reversed(range(32))) + '};', '  assign scan_out_rtc = {r1[3], r0[4]};', '  assign scan_out_tck = k0[4];']
for n in ('tdo', 'tdo_oe', 'uart_tx', 'spi_sclk', 'spi_mosi', 'spi_cs_n', 'i2c_scl_oe', 'i2c_sda_oe', 'core_pwr_en', 'core_iso_en', 'cpu_trap'): V.append(f'  assign {n} = 1\'b0;')
V += ["  assign gpio_oe = 16'b0; assign test_status = 32'b0;", 'endmodule']
open(f'{W}/toy_core.v', 'w').write('\n'.join(V) + '\n')
# chip header (Yosys style) for the tb generator, ports taken from the real wrapper RTL
src = open(os.path.join(ROOT, 'rtl/chip/vinamcu_chip_edt.v')).read()
decl = re.findall(r'^\s*(input|output)\s+wire\s*(\[\d+:\d+\])?\s*([\w, ]+?)\s*[,)]?\s*(?://.*)?$', src, re.M)
names = []
H = []
for d, w, ns in decl:
    for n in [x.strip() for x in ns.split(',') if x.strip()]:
        names.append(n); H.append(f'  {d} {w} {n};')
open(f'{W}/chip_header.v', 'w').write('module vinamcu_chip_edt(' + ', '.join(names) + ');\n' + '\n'.join(H) + '\nendmodule\n')
subprocess.run([sys.executable, f'{HERE}/gen_edt_tb.py', f'{W}/chip_header.v', f'{W}/data', f'{W}/tb_edt.v'], check=True, env=dict(os.environ, NPAT='9999'), capture_output=True)
rel = lambda p: os.path.join(ROOT, p)
open(f'{W}/files.f', 'w').write('\n'.join([f'{W}/toy_core.v', rel('rtl/chip/vinamcu_chip_edt.v'), f'{W}/rtl/edt/edt_decomp.v', f'{W}/rtl/edt/edt_comp.v',
                                          f'{W}/rtl/edt/edt_top.v', rel('rtl/chip/vinamcu_occ.v'), rel('rtl/chip/sky130_clk_cells_sim.v'),
                                          rel('rtl/chip/vinamcu_pll.v'), f'{W}/tb_edt.v']) + '\n')
print(f'toy env ready: {W}  (cells {len(cells)}, {json.load(open(W + "/data/tb_meta.json"))["npat"]} patterns)')
