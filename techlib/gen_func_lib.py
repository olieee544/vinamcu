#!/usr/bin/env python3
"""
Generate techlib/sky130_fd_sc_hd_func.lib : a FUNCTIONAL-ONLY liberty subset of sky130_fd_sc_hd.
 - Cell names, pin names and Boolean functions follow the SkyWater sky130_fd_sc_hd library
   (functions re-written by hand and cross-checked against the PDK *.functional.v models).
 - Areas are taken from the PDK LEF SIZE (W x H, um^2).
 - Timing is a FLAT placeholder (0.1 ns per arc) so ABC can map. It is NOT characterised:
   never use this file for STA / timing sign-off. Use the real
   sky130_fd_sc_hd__tt_025C_1v80.lib from the PDK whenever it is available.
Source data: SkyWater SKY130 PDK (Apache-2.0).
"""
import json, sys, re
spec = json.load(open(sys.argv[1]))
cells, area = spec['cells'], spec['area']

def pins(expr): return sorted(set(re.findall(r'[A-Z][A-Z0-9_]*', expr)))

out = ['library (sky130_fd_sc_hd_func) {',
       '  /* FUNCTIONAL-ONLY subset, placeholder timing. NOT for STA. See gen_func_lib.py */',
       '  delay_model : table_lookup;', '  time_unit : "1ns";', '  voltage_unit : "1V";',
       '  current_unit : "1mA";', '  capacitive_load_unit (1, pf);', '  pulling_resistance_unit : "1kohm";',
       '  leakage_power_unit : "1nW";', '  nom_voltage : 1.8;', '  nom_temperature : 25;', '  nom_process : 1;',
       '  default_max_transition : 1.5;', '  default_input_pin_cap : 0.002;',
       '  default_output_pin_cap : 0.0;', '  default_inout_pin_cap : 0.002;', '  default_fanout_load : 1;']
def arc(rel, sense):
    return [f'      timing () {{ related_pin : "{rel}"; timing_sense : {sense};',
            '        cell_rise (scalar) { values ("0.1"); }  cell_fall (scalar) { values ("0.1"); }',
            '        rise_transition (scalar) { values ("0.05"); }  fall_transition (scalar) { values ("0.05"); } }']
for c, (o, f) in cells.items():
    n = f'sky130_fd_sc_hd__{c}'
    out += [f'  cell ({n}) {{', f'    area : {area[c]};']
    if c == 'clkbuf_1': out.append('    dont_use : true;')
    for p in pins(f): out.append(f'    pin ({p}) {{ direction : input; capacitance : 0.002; }}')
    out += [f'    pin ({o}) {{ direction : output; function : "{f}";']
    for p in pins(f): out += arc(p, 'non_unate')
    out += ['    }', '  }']
out += ['  cell (sky130_fd_sc_hd__conb_1) {', f'    area : {area["conb_1"]};',
        '    pin (HI) { direction : output; function : "1"; }',
        '    pin (LO) { direction : output; function : "0"; }', '  }']
ffs = {  # name: (clock pin, clocked_on, clear, preset)
  'dfxtp_1': ('CLK',   'CLK',    None,       None),
  'dfrtp_1': ('CLK',   'CLK',    '!RESET_B', None),
  'dfstp_1': ('CLK',   'CLK',    None,       '!SET_B'),
  'dfrtn_1': ('CLK_N', '!CLK_N', '!RESET_B', None),
}
for c, (ck, con, clr, pre) in ffs.items():
    out += [f'  cell (sky130_fd_sc_hd__{c}) {{', f'    area : {area[c]};',
            f'    ff (IQ, IQ_N) {{ clocked_on : "{con}"; next_state : "D";'
            + (f' clear : "{clr}";' if clr else '') + (f' preset : "{pre}";' if pre else '') + ' }',
            f'    pin ({ck}) {{ direction : input; clock : true; capacitance : 0.002; }}',
            '    pin (D) { direction : input; capacitance : 0.002; }']
    if clr: out.append('    pin (RESET_B) { direction : input; capacitance : 0.002; }')
    if pre: out.append('    pin (SET_B) { direction : input; capacitance : 0.002; }')
    out += ['    pin (Q) { direction : output; function : "IQ";',
            f'      timing () {{ related_pin : "{ck}"; timing_type : {"falling_edge" if con.startswith("!") else "rising_edge"};',
            '        cell_rise (scalar) { values ("0.3"); }  cell_fall (scalar) { values ("0.3"); }',
            '        rise_transition (scalar) { values ("0.05"); }  fall_transition (scalar) { values ("0.05"); } }',
            '    }', '  }']
out.append('}')
open(sys.argv[2], 'w').write('\n'.join(out) + '\n')
print(f'{sys.argv[2]}: {len(cells) + 1 + len(ffs)} cells')
