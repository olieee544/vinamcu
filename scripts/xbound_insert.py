#!/usr/bin/env python3
"""
VinaMCU Phase 4.4: memory X-bounding / bypass on the scan netlist (Yosys JSON).

Problem: in test mode the SRAM/flash macros are black boxes for ATPG -> their Q outputs are
X sources that corrupt captured responses, and the logic driving A/D/WEN/CEN is unobservable.
Fix (per output bit Q[i] of every macro):
    Q_used[i] = test_mode ? BYP[i] : Q_macro[i]          (sky130 mux2_1, S = test_mode)
    SRAM : BYP[i] = D[i] ^ A[i % 10] ^ (i < 28 ? WEN[i % 4] : CEN)      (xor3_1)
    SPARE COLUMN (Phase 6B, 1 bit): BYP[0] = D ^ A[0] ^ WEN                (xor3_1)
    FLASH: BYP[i] = A[i % 12] ^ CEN                                     (xor2_1)
-> X blocked (DRC check 16b) AND the macro input cone becomes observable through Q.
Functional mode (test_mode=0) is unchanged (proved by LEC step 17).
Inputs of the macro bypass come from registers (HWDATA, address regs) -> no new comb loop.
"""
import json, sys, argparse
ap = argparse.ArgumentParser()
ap.add_argument('--in', dest='inp', required=True); ap.add_argument('--out', required=True)
ap.add_argument('--report', required=True); ap.add_argument('--top', default='vinamcu_top')
ap.add_argument('--skip-bit', default='', help='mutant: "inst:bit" left unbounded')
a = ap.parse_args()
d = json.load(open(a.inp)); m = d['modules'][a.top]
nb = 1 + max(b for w in m['netnames'].values() for b in w['bits'] if isinstance(b, int))
def new():
    global nb; nb += 1; return nb - 1
tm = m['ports']['test_mode']['bits'][0]
def cell(name, typ, conn, outs):
    m['cells'][name] = {'hide_name': 0, 'type': 'sky130_fd_sc_hd__' + typ, 'parameters': {},
        'attributes': {}, 'connections': conn,
        'port_directions': {p: ('output' if p in outs else 'input') for p in conn}}
rep = []
macros = {cn: c for cn, c in m['cells'].items() if c['type'] in ('sram_sp_1024x32', 'flash_rom_4096x32', 'sram_col_1024x1')}
for cn, c in sorted(macros.items()):
    con = c['connections']; q = con['Q']; new_q = []; nmux = 0
    tag = cn.replace('.', '_').replace('\\', '')
    for i, qb in enumerate(q):
        raw = new(); new_q.append(raw)
        if a.skip_bit == f'{cn}:{i}':                     # mutant: keep raw Q on the functional net
            cell(f'u_dft_xb_{tag}_buf{i}', 'buf_1', {'A': [raw], 'X': [qb]}, {'X'}); continue
        byp = new()
        if c['type'] == 'sram_sp_1024x32':
            third = con['WEN'][i % 4] if i < 28 else con['CEN'][0]
            cell(f'u_dft_xb_{tag}_x{i}', 'xor3_1',
                 {'A': [con['D'][i]], 'B': [con['A'][i % 10]], 'C': [third], 'X': [byp]}, {'X'})
        elif c['type'] == 'sram_col_1024x1':                # Phase 6B spare column: 1 output bit
            cell(f'u_dft_xb_{tag}_x{i}', 'xor3_1',
                 {'A': [con['D'][0]], 'B': [con['A'][i % 10]], 'C': [con['WEN'][0]], 'X': [byp]}, {'X'})
        else:
            cell(f'u_dft_xb_{tag}_x{i}', 'xor2_1',
                 {'A': [con['A'][i % 12]], 'B': [con['CEN'][0]], 'X': [byp]}, {'X'})
        cell(f'u_dft_xb_{tag}_m{i}', 'mux2_1', {'A0': [raw], 'A1': [byp], 'S': [tm], 'X': [qb]}, {'X'})
        nmux += 1
    con['Q'] = new_q
    m['netnames'][f'u_dft_xb_{tag}_qraw'] = {'hide_name': 0, 'bits': new_q, 'attributes': {}}
    rep.append((cn, c['type'], nmux))
json.dump(d, open(a.out, 'w'))
with open(a.report, 'w') as f:
    f.write('VinaMCU memory X-bound / bypass report\n' + '=' * 60 + '\n')
    for cn, t, n in rep: f.write(f'  {cn:22s} {t:20s} {n:3d} outputs bounded (mux2 S=test_mode)\n')
    f.write(f'Total: {sum(r[2] for r in rep)} bounded outputs on {len(rep)} macros\n')
print(open(a.report).read())
