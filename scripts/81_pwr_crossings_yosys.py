#!/usr/bin/env python3
"""Phase 8A/8B: INDEPENDENT extraction of the power-domain crossings.  pwr_intent.py reads the netlist TEXT; this script lets Yosys read it (bit-exact
connectivity: concatenations, assigns, constants) and rebuilds the crossing set from the JSON.  The two must give the same set of
(driver instance.port -> load instance.port) pairs.   usage: 81_pwr_crossings_yosys.py [--net ..] [--upf ..] [--map map.json] [--compare pwr_intent.json]"""
import sys, os, re, json, argparse, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); import pwr_intent as pi
ap = argparse.ArgumentParser(); ap.add_argument("--net", default="syn/vinamcu_top.syn.v"); ap.add_argument("--upf", default="upf/vinamcu.upf")
ap.add_argument("--map", default=None); ap.add_argument("--compare", default=None); ap.add_argument("--top", default="vinamcu_top"); ap.add_argument("--rtl-top", default=None, help="RTL view: read this top file with every other RTL module as blackbox (rtl/filelist.f) instead of a netlist"); ap.add_argument("--yosys", default=os.environ.get("YOSYS", "yosys")); a = ap.parse_args()
upf = pi.parse_upf(a.upf); fm = json.load(open(a.map)) if a.map else {}
tmp = os.path.abspath(os.environ.get("PWR_TMP", "build_p8")); os.makedirs(tmp, exist_ok=True); js = os.path.join(tmp, "h.json")
if a.rtl_top:
    root = os.path.join(HERE, "..")
    libs = [f for f in open(os.path.join(root, "rtl/filelist.f")).read().split() if f != "rtl/top/vinamcu_top.v"]
    ys = "".join(f"read_verilog -lib -DSYNTHESIS {os.path.join(root, f)}\n" for f in libs) + f"read_verilog -DSYNTHESIS {a.rtl_top}\nhierarchy -top {a.top}\nproc\nopt_clean\nwrite_json {js}\n"
else:
    ys = f"read_verilog -lib {os.path.join(HERE, '..', 'rtl/mem/macros/macros_bb.v')}\nread_verilog {a.net}\nhierarchy -top {a.top}\nproc\nopt_clean\nwrite_json {js}\n"
open(os.path.join(tmp, "r.ys"), "w").write(ys)
r = subprocess.run([a.yosys, "-q", os.path.join(tmp, "r.ys")], capture_output=True, text=True)
if r.returncode: print(r.stderr[-800:]); sys.exit(2)
mods = json.load(open(js))["modules"]; top = mods[a.top]
dom = lambda inst: fm.get(inst) or pi.domain_of(inst, upf)
drv = {}; loads = collections.defaultdict(list)
for iname, c in top["cells"].items():
    if (c["type"].startswith("$") and not c["type"].startswith("$paramod")) or c["type"].startswith("sky130"): continue   # Yosys internal cells and top-level glue gates (PD_AON, no hierarchy); parameterised modules ($paramod...) ARE instances
    for port, bits in c["connections"].items():
        d = c["port_directions"].get(port)
        for b in bits:
            if not isinstance(b, int): continue
            (drv.__setitem__(b, (iname, port)) if d == "output" else loads[b].append((iname, port)))
pairs = set()
for b, (di, dp) in drv.items():
    for li, lp in loads.get(b, []):
        if dom(di) != dom(li): pairs.add((f"{di}.{dp}", dom(di), f"{li}.{lp}", dom(li)))
for pn, p in top["ports"].items():                                                     # outputs of the top module
    if p["direction"] == "output":
        for b in p["bits"]:
            if isinstance(b, int) and b in drv and dom(drv[b][0]) != "PD_AON": pairs.add((f"{drv[b][0]}.{drv[b][1]}", dom(drv[b][0]), "<PORT>", "PORT"))
c2a = {p for p in pairs if p[1] == "PD_CORE" and p[3] in ("PD_AON", "PORT")}; a2c = {p for p in pairs if p[1] == "PD_AON" and p[3] == "PD_CORE"}
print(f"yosys bit-level extraction: PD_CORE -> PD_AON/port pairs {len(c2a)}, PD_AON -> PD_CORE pairs {len(a2c)}")
rc = 0
if a.compare:
    j = json.load(open(a.compare))
    mine = {(c["drv"], c["drv_dom"], c["load"], c["load_dom"]) for c in j["core2aon"]}
    mine_a2c = {(c["drv"], c["drv_dom"], c["load"], c["load_dom"]) for c in j["aon2core"]}
    # pwr_intent loads on glue gates (_N_) are PD_AON loads; the yosys view skips glue cells: compare on non-glue loads
    glue = lambda t: re.match(r"^_\d+_\.", t[2])
    m1 = {t for t in mine if not glue(t)}; m2 = {t for t in mine_a2c if not glue(t)}
    print(f"text analyser (non-glue): PD_CORE -> PD_AON/port {len(m1)}, PD_AON -> PD_CORE {len(m2)}")
    only_y = c2a - m1; only_t = m1 - c2a; only_y2 = a2c - m2; only_t2 = m2 - a2c
    for x in sorted(only_y)[:8]: print("  only in yosys (core->aon):", x)
    for x in sorted(only_t)[:8]: print("  only in text  (core->aon):", x)
    for x in sorted(only_y2)[:8]: print("  only in yosys (aon->core):", x)
    for x in sorted(only_t2)[:8]: print("  only in text  (aon->core):", x)
    rc = 0 if not (only_y or only_t or only_y2 or only_t2) else 1
    print("=== CROSSING EXTRACTION: text analyser == yosys bit-level:", "PASSED ===" if rc == 0 else "FAILED ===")
json.dump(dict(core2aon=sorted(c2a), aon2core=sorted(a2c)), open(os.path.join(tmp, "y.json"), "w"))
sys.exit(rc)
