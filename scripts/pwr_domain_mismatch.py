#!/usr/bin/env python3
"""Phase 8A: find instances whose power domain in the UPF disagrees with their reset.
Rule (this design's convention, see rtl/aon/rst_ctrl.v): PD_CORE logic is reset by rst_core_n, PD_AON logic by rst_aon_n / trst_n / por_n.
An instance reset by rst_core_n but absent from the UPF elements of PD_CORE is treated as PD_AON by every UPF tool -> flagged.
usage: pwr_domain_mismatch.py --net syn/vinamcu_top.syn.v --upf upf/vinamcu.upf [--write-map map.json]"""
import sys, os, re, json, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pwr_intent as pi
ap = argparse.ArgumentParser(); ap.add_argument("--net", default="syn/vinamcu_top.syn.v"); ap.add_argument("--upf", default="upf/vinamcu.upf"); ap.add_argument("--write-map", default=None); a = ap.parse_args()
upf = pi.parse_upf(a.upf); an = pi.analyse(open(a.net).read(), upf)
CORE_RST = {"rst_core_n"}; AON_RST = {"rst_aon_n", "por_n", "trst_n"}
mism = []
for i, (ct, pc) in sorted(an["insts"].items()):
    if re.match(r"^_\d+_$", i): continue
    rs = {e.strip() for p, e in pc.items() if p.lower() in ("rst_n", "presetn", "hresetn", "resetn", "sys_rst_n", "trst_n")}
    uses_core = bool(rs & CORE_RST); uses_aon = bool(rs & AON_RST)
    dom = an["dom"][i]
    if uses_core and dom != "PD_CORE": mism.append((i, dom, "PD_CORE", sorted(rs), "MIXED (also has " + ",".join(sorted(rs & AON_RST)) + ")" if uses_aon else ""))
    if uses_aon and not uses_core and dom == "PD_CORE": mism.append((i, dom, "PD_AON", sorted(rs), ""))
mixed = [m for m in mism if m[4]]
for m in mism: print(f"  {m[0]:9s} UPF says {m[1]:8s} reset says {m[2]:8s} resets {m[3]} {m[4]}")
print(f"mismatching instances: {len(mism)}")
if mixed:
    print("MIXED-DOMAIN blocks (flops reset from BOTH rst_core_n and an always-on reset): " + ", ".join(m[0] for m in mixed))
    print("  -> a module cannot sit in two power domains: the part reset by rst_core_n loses power in STANDBY while the part reset by trst_n stays alive.")
    print("  -> in the UPF it must be split (sys-side flops into PD_CORE, tck-side flops + the tdo path into PD_AON) or its sys-side must move to an always-on reset. Phase 8B.")
if a.write_map: json.dump({m[0]: m[2] for m in mism}, open(a.write_map, "w"))
sys.exit(1 if mixed else 0)
