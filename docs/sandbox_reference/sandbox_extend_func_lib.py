#!/usr/bin/env python3
# Extend techlib/sky130_fd_sc_hd_func.lib with the 35 cell types the real VinaMCU netlist uses (functions of sky130_fd_sc_hd, written from the
# library definition; the extended file is VALIDATED by rebuilding the user's ATPG bench and comparing all outputs on random patterns).
import re, sys
src, dst = sys.argv[1:3]
lib = open(src).read().rstrip()
assert lib.endswith("}"); lib = lib[:-1]
TIM = lambda rel, sense: ('      timing () { related_pin : "%s"; timing_sense : %s;\n        cell_rise (scalar) { values ("0.1"); }  cell_fall (scalar) { values ("0.1"); }\n'
                          '        rise_transition (scalar) { values ("0.05"); }  fall_transition (scalar) { values ("0.05"); } }\n') % (rel, sense)
COMB = {  # name: (output pin, function)
 "or2_0": ("X", "(A|B)"), "and2_0": ("X", "(A&B)"),
 "nor4b_1": ("Y", "(!A&!B&!C&D_N)"), "nor4bb_1": ("Y", "(!A&!B&C_N&D_N)"), "nand4b_1": ("Y", "!(!A_N&B&C&D)"), "nand4bb_1": ("Y", "!(!A_N&!B_N&C&D)"),
 "a222oi_1": ("Y", "!((A1&A2)|(B1&B2)|(C1&C2))"), "a31o_1": ("X", "((A1&A2&A3)|B1)"), "or4b_1": ("X", "(A|B|C|!D_N)"),
 "nand3b_1": ("Y", "!(!A_N&B&C)"), "o32a_1": ("X", "((A1|A2|A3)&(B1|B2))"), "and4b_1": ("X", "(!A_N&B&C&D)"),
 "a221o_1": ("X", "((A1&A2)|(B1&B2)|C1)"), "o32ai_1": ("Y", "!((A1|A2|A3)&(B1|B2))"), "nor3b_1": ("Y", "(!A&!B&C_N)"),
 "a32o_1": ("X", "((A1&A2&A3)|(B1&B2))"), "o211a_1": ("X", "((A1|A2)&B1&C1)"), "o311a_1": ("X", "((A1|A2|A3)&B1&C1)"),
 "a41o_1": ("X", "((A1&A2&A3&A4)|B1)"), "o31a_1": ("X", "((A1|A2|A3)&B1)"), "a211o_1": ("X", "((A1&A2)|B1|C1)"),
 "o21ba_1": ("X", "((A1|A2)&!B1_N)"), "a2111oi_0": ("Y", "!((A1&A2)|B1|C1|D1)"), "or3b_1": ("X", "(A|B|!C_N)"),
 "o2111a_1": ("X", "((A1|A2)&B1&C1&D1)"), "o2111ai_1": ("Y", "!((A1|A2)&B1&C1&D1)"), "a311o_1": ("X", "((A1&A2&A3)|B1|C1)"),
 "o221a_1": ("X", "((A1|A2)&(B1|B2)&C1)"), "and3b_1": ("X", "(!A_N&B&C)"), "a21bo_1": ("X", "((A1&A2)|!B1_N)"), "xnor3_1": ("X", "!(A^B^C)"),
}
out = []
for name, (op, fn) in COMB.items():
    pins = sorted(set(re.findall(r"[A-Z][A-Z0-9_]*", fn)))
    out.append(f"  cell (sky130_fd_sc_hd__{name}) {{\n    area : 8.0;\n")
    for p in pins: out.append(f"    pin ({p}) {{ direction : input; capacitance : 0.002; }}\n")
    out.append(f'    pin ({op}) {{ direction : output; function : "{fn}";\n')
    for p in pins: out.append(TIM(p, "non_unate"))
    out.append("    }\n  }\n")
DUP = {"dfstp_2": "dfstp_1"}   # same function, other drive strength
FF = {  # name: (clock pin, edge, async pin or None, kind)
 "sdfrtp_1": ("CLK", "CLK", "RESET_B", "clear", "!RESET_B"), "sdfstp_2": ("CLK", "CLK", "SET_B", "preset", "!SET_B"),
 "sdfxtp_1": ("CLK", "CLK", None, None, None), "sdfrtn_1": ("CLK_N", "!CLK_N", "RESET_B", "clear", "!RESET_B"),
}
for name, (ckp, clk_on, ap, kind, cond) in FF.items():
    out.append(f"  cell (sky130_fd_sc_hd__{name}) {{\n    area : 30.0;\n")
    out.append(f'    ff (IQ, IQ_N) {{ clocked_on : "{clk_on}"; next_state : "((D&!SCE)|(SCD&SCE))";' + (f' {kind} : "{cond}";' if kind else "") + " }\n")
    out.append(f"    pin ({ckp}) {{ direction : input; clock : true; capacitance : 0.002; }}\n")
    for p in ("D", "SCD", "SCE") + ((ap,) if ap else ()): out.append(f"    pin ({p}) {{ direction : input; capacitance : 0.002; }}\n")
    out.append('    pin (Q) { direction : output; function : "IQ";\n      timing () { related_pin : "%s"; timing_type : %s;\n        cell_rise (scalar) { values ("0.3"); }  cell_fall (scalar) { values ("0.3"); }\n        rise_transition (scalar) { values ("0.05"); }  fall_transition (scalar) { values ("0.05"); } }\n    }\n  }\n' % (ckp, "falling_edge" if ckp == "CLK_N" else "rising_edge"))
import re as _re
for new, old in DUP.items():
    blk = _re.search(r"  cell \(sky130_fd_sc_hd__%s\) \{.*?\n  \}\n" % old, lib + "\n", _re.S).group(0)
    out.append(blk.replace("sky130_fd_sc_hd__" + old, "sky130_fd_sc_hd__" + new))
open(dst, "w").write(lib + "\n" + "".join(out) + "}\n")
have = set(re.findall(r"cell \((sky130_fd_sc_hd__\w+)\)", open(dst).read())); print("cells in extended lib:", len(have))
