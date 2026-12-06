#!/usr/bin/env python3
"""Phase 4.4 DRC X-01: in the test_mode=1 netlist (constants propagated) no macro output bit may
reach any logic. Input: Yosys JSON of the flattened test-mode netlist."""
import json, sys
m = json.load(open(sys.argv[1]))['modules'][sys.argv[2] if len(sys.argv) > 2 else 'vinamcu_top']
loads = {}
for cn, c in m['cells'].items():
    for p, bits in c['connections'].items():
        if c['port_directions'].get(p) != 'output':
            for b in bits:
                if isinstance(b, int): loads.setdefault(b, []).append(f'{cn}.{p}')
po = {b for p in m['ports'].values() if p['direction'] == 'output' for b in p['bits'] if isinstance(b, int)}
viol = []; nmac = 0
for cn, c in m['cells'].items():
    if c['type'] not in ('sram_sp_1024x32', 'flash_rom_4096x32', 'sram_col_1024x1'): continue
    nmac += 1
    for i, b in enumerate(c['connections']['Q']):
        if b in po or loads.get(b): viol.append(f'[X-01] {cn}.Q[{i}] reaches {(loads.get(b) or ["PO"])[0]}')
print(f'VinaMCU X-source DRC (test_mode=1): macros={nmac}  violations={len(viol)}')
for v in viol[:20]: print('  ' + v)
print(f'=== X-SOURCE DRC: {"PASSED" if not viol and nmac else "FAILED"} ===')
sys.exit(0 if not viol and nmac else 1)
