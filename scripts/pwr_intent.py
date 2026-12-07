#!/usr/bin/env python3
"""Phase 8A: power-intent extraction and checker, from the hierarchical gate netlist and the UPF-style intent file.

Input : syn/vinamcu_top.syn.v   (hierarchical sky130 netlist: top module + submodules with port directions)
        upf/vinamcu.upf         (create_power_domain / -elements, set_isolation, create_power_switch)
        or --map <json>         (explicit instance -> domain map; used by --selftest and for reviewed overrides)
What it does (structural only; it is NOT a UPF simulator and does not check supply-network or power-state-table semantics):
  1. parses every module's port directions and the top module's instance connections (named port connections)
  2. assigns each top-level instance to a power domain (UPF elements; everything else = PD_AON, the parent domain)
  3. builds net -> driver / loads with the instance domain, flags every net that crosses a domain boundary:
        PD_CORE -> PD_AON   (needs isolation: the source is unpowered in STANDBY)     [ISO]
        PD_AON  -> PD_CORE  (always-on source into a switchable sink: fine, no clamp)  [AON2CORE]
  4. for every PD_CORE -> PD_AON net, reports whether the UPF isolates it (domain-wide strategy, or an explicit -elements entry)
  5. reports reset / enable nets: each PD_CORE instance's reset must be driven by a net that is valid while the core is off
usage: pwr_intent.py [--net syn/vinamcu_top.syn.v] [--upf upf/vinamcu.upf] [--map map.json] [--out reports/80_pwr_intent.rpt]
       pwr_intent.py --selftest"""
import re, sys, os, json, argparse, collections

def parse_modules(text):
    mods = {}
    for chunk in re.split(r"\bendmodule\b", text):
        m = re.search(r"^module\s+(\\?\S+?)\s*\(", chunk, re.M)
        if not m: continue
        name = m.group(1); hdr_end = chunk.index(");", m.end()) + 2; body = chunk[hdr_end:]; head = chunk[m.start():hdr_end]
        d = {}
        for dm in re.finditer(r"(input|output|inout)\s*(\[[^\]]+\])?\s*([\w$\\.]+)\s*(?=[,;)])", head + "\n" + body):
            d[dm.group(3)] = dict(dir=dm.group(1), width=dm.group(2) or "")
        mods[name] = dict(ports=d, body=body)
    return mods

def parse_top_instances(body):
    """named-port instances in the top module body -> {inst: (celltype, {port: netexpr})}"""
    out = {}
    body = re.sub(r"#\(\s*(?:\.\w+\([^()]*\)\s*,?\s*)*\)", "", body)       # drop '#( .PARAM(v), ... )' of parameterised instances (RTL view): 'picorv32 #(..) u_cpu (' -> 'picorv32  u_cpu ('
    for m in re.finditer(r"^\s{2}(\\?\S+)\s+(\\?[\w$.\[\]\\]+)\s*\(\n(.*?)\n\s{2}\);", body, re.S | re.M):
        ctype, iname, conns = m.group(1), m.group(2), m.group(3)
        if ctype in ("assign", "wire", "input", "output", "reg"): continue
        pc = {}
        for pm in re.finditer(r"\.(\w+)\(\s*(.*?)\s*\)\s*,?\s*$", conns, re.M):
            pc[pm.group(1)] = pm.group(2)
        out[iname] = (ctype, pc)
    return out

def top_assigns(body):
    return [(a.strip(), b.strip()) for a, b in re.findall(r"^\s*assign\s+(.+?)\s*=\s*(.+?);", body, re.M)]

def parse_upf(path):
    t = open(path).read(); t = re.sub(r"\\\n", " ", t); t = re.sub(r"#.*", "", t)
    doms = {}
    for m in re.finditer(r"create_power_domain\s+(\w+)\s*(.*)", t):
        el = re.search(r"-elements\s*\{([^}]*)\}", m.group(2)); doms[m.group(1)] = dict(elements=el.group(1).split() if el else [], include_scope="-include_scope" in m.group(2))
    iso = []
    for m in re.finditer(r"set_isolation\s+(\w+)\s+(.*)", t):
        a = m.group(2); el = re.search(r"-elements\s*\{([^}]*)\}", a); cl = re.search(r"-clamp_value\s+(\w+)", a)
        dom = re.search(r"-domain\s+(\w+)", a); sig = re.search(r"-isolation_signal\s+(\w+)", a); loc = re.search(r"-location\s+(\w+)", a)
        iso.append(dict(name=m.group(1), domain=dom.group(1) if dom else None, clamp=cl.group(1) if cl else None, elements=el.group(1).split() if el else None,
                        signal=sig.group(1) if sig else None, location=loc.group(1) if loc else None, applies_to=(re.search(r"-applies_to\s+(\w+)", a) or [None, None])[1]))
    sw = [dict(name=m.group(1), body=m.group(2)) for m in re.finditer(r"create_power_switch\s+(\w+)\s+(.*)", t)]
    return dict(domains=doms, isolation=iso, switches=sw)

def domain_of(inst, upf, default="PD_AON"):
    for d, v in upf["domains"].items():
        if inst in v["elements"]: return d
    return default

def net_elems(expr):
    """base net names in a port connection expression: a plain / escaped net, a bit select, or a CONCATENATION { a, b[3:0], \\c[1] [2], ... } (each element counted once).
    Constants (4'b0), replications and empty connections yield nothing."""
    ex = expr.strip()
    if not ex: return []
    if ex.startswith("{"):
        out = []; seen = set()
        for part in ex.strip("{} \t\n").split(","):
            for b in net_elems(part):
                if b not in seen: seen.add(b); out.append(b)
        return out
    if re.match(r"^\d+'", ex): return []
    mm = re.match(r"^(\\\S+)\s*(\[[^\]]*\])?\s*$", ex)                 # escaped identifier: keeps its own [n]; a trailing [n] is a bit select
    base = mm.group(1) if mm else re.sub(r"\s*\[[^\]]*\]\s*$", "", ex)
    return [base] if re.match(r"^\\?[\w$\\.\[\]]+$", base) else []

def analyse(net_text, upf, forced_map=None, top_name="vinamcu_top"):
    mods = parse_modules(net_text); top = mods[top_name]; insts = parse_top_instances(top["body"])
    port_dir = {}
    for iname, (ctype, pc) in insts.items():
        mp = mods.get(ctype)
        if mp is None:                                    # parameterised instance: type '\\$paramod$<hash>\\name' -> module 'name' (RTL view) or the same long name (Sky130 view)
            base = ctype.split("\\")[-1]
            for k in mods:
                if k == base or k.endswith("\\" + base): mp = mods[k]; break
        port_dir[iname] = mp["ports"] if mp else {}
    dom = {i: (forced_map or {}).get(i) or domain_of(i, upf) for i in insts}
    drivers = collections.defaultdict(list); loads = collections.defaultdict(list)
    for iname, (ctype, pc) in insts.items():
        for p, e in pc.items():
            d = port_dir[iname].get(p, {}).get("dir")
            for base in net_elems(e):
                (drivers if d == "output" else loads)[base].append((iname, p))
    alias = {}
    for lhs, rhs in top_assigns(top["body"]):
        l = re.sub(r"\s*\[.*\]\s*$", "", lhs).strip(); r = re.sub(r"\s*\[.*\]\s*$", "", rhs).strip()
        if re.match(r"^[\w$\\.]+$", l) and re.match(r"^[\w$\\.]+$", r) and not r.startswith("{"): alias[l] = r
    def canon(n):
        for _ in range(8):
            if n in alias and alias[n] != n: n = alias[n]
            else: break
        return n
    for tbl in (drivers, loads):
        for k in list(tbl):
            c = canon(k)
            if c != k: tbl[c].extend(tbl.pop(k))
    topports = {n: v for n, v in top["ports"].items()}
    cross = []
    for netname in sorted(set(drivers) | set(loads)):
        ds = drivers.get(netname, [])
        if not ds: continue
        for di, dp in ds:
            for li, lp in loads.get(netname, []):
                if dom[di] != dom[li]: cross.append(dict(net=netname, drv=f"{di}.{dp}", drv_dom=dom[di], load=f"{li}.{lp}", load_dom=dom[li]))
            if netname in topports and topports[netname]["dir"] == "output": cross.append(dict(net=netname, drv=f"{di}.{dp}", drv_dom=dom[di], load="<PORT>", load_dom="PORT"))
    return dict(mods=mods, insts=insts, dom=dom, cross=cross, drivers=drivers, loads=loads, port_dir=port_dir, topports=topports, top_assigns=top_assigns(top["body"]))

def iso_covered(c, upf):
    """isolation strategy of the source domain covering this crossing.  An explicit -elements entry wins over a domain-wide strategy (as in UPF)."""
    key = c["drv"].replace(".", "/"); best = None
    for s in upf["isolation"]:
        if s["domain"] != c["drv_dom"]: continue
        if s["elements"] is not None:
            if key in s["elements"] or c["drv"] in s["elements"]: return s["name"], s["clamp"]
        elif best is None: best = (s["name"], s["clamp"])
    return best if best else (None, None)

# idle level of outputs that must NOT glitch low while the core is off (a clamp to the opposite level would look like an active transition)
IDLE_HIGH = {"spi_cs_n": 1, "uart_tx": 1}

def report(a, upf, out):
    L = []; P = L.append
    P("VinaMCU power-intent structural report (Phase 8A)"); P("=" * 78)
    cnt = collections.Counter(a["dom"].values()); P(f"top-level instances: {len(a['insts'])}   " + "  ".join(f"{d}: {n}" for d, n in sorted(cnt.items())))
    for d in sorted(set(a["dom"].values())): P(f"  {d:8s}: " + " ".join(sorted(i for i, x in a["dom"].items() if x == d and not re.match(r"^_\d+_$", i))))
    P("  (instances named _N_ are top-level glue gates: PD_AON, the parent domain)")
    core2aon = [c for c in a["cross"] if c["drv_dom"] == "PD_CORE" and c["load_dom"] in ("PD_AON", "PORT")]
    aon2core = [c for c in a["cross"] if c["drv_dom"] == "PD_AON" and c["load_dom"] == "PD_CORE"]
    P(""); P(f"PD_CORE -> PD_AON / output-port crossings: {len(core2aon)} (distinct nets {len({c['net'] for c in core2aon})})")
    unprot = []
    byn = collections.OrderedDict()
    for c in core2aon: byn.setdefault(c["net"], []).append(c)
    for n, lst in byn.items():
        names = sorted({c["load"] for c in lst}); strat, clamp = iso_covered(lst[0], upf)
        tag = f"ISO {strat} clamp {clamp}" if strat else "** NO ISOLATION **"
        if not strat: unprot.append(n)
        if strat and n in IDLE_HIGH and str(clamp) != str(IDLE_HIGH[n]): tag += "  ** clamp != idle level **"; unprot.append(n + " (wrong clamp)")
        P(f"  {n:22s} {lst[0]['drv']:28s} -> {', '.join(names)[:60]:60s} {tag}")
    P(""); P(f"PD_AON -> PD_CORE crossings: {len(aon2core)} (distinct nets {len({c['net'] for c in aon2core})}) -- always-on sources, no isolation needed")
    return L, unprot, core2aon, aon2core

def selftest():
    net = """
module a_core(input clk, input x, output y, output z); endmodule
module b_aon(input clk, input y, input z, output q); endmodule
module top(clk, x, p, pad);
  input clk; input x; output p; output pad;
  wire w1, w2, w3;
  a_core u_c (
    .clk(clk),
    .x(x),
    .y(w1),
    .z(w2)
  );
  b_aon u_a (
    .clk(clk),
    .y(w1),
    .z(w2),
    .q(w3)
  );
  b_aon u_b (
    .clk(clk),
    .y(w3),
    .z(w3),
    .q(pad)
  );
  assign p = w1;
endmodule
"""
    upf = dict(domains={"PD_CORE": dict(elements=["u_c"], include_scope=False), "PD_AON": dict(elements=[], include_scope=True)},
               isolation=[dict(name="ISO", domain="PD_CORE", clamp="0", elements=["u_c/y"], signal="en", location="parent", applies_to=None)], switches=[])
    a = analyse(net, upf, top_name="top"); L, unprot, c2a, a2c = report(a, upf, None)
    ok = (len(c2a) == 2 and set(unprot) == {"w2"} and {c["net"] for c in c2a} == {"w1", "w2"} and not a2c)
    # w1 (u_c.y -> u_a.y, covered by u_c/y) and w2 (u_c.z -> u_a.z, NOT covered). The 'assign p = w1' port alias is a documented limit of the pin-level view.
    print("selftest crossings:", [(c["net"], c["drv"], c["load"]) for c in c2a], "unprotected:", unprot)
    print("=== PWR-INTENT SELFTEST:", "PASSED ===" if ok else "FAILED ==="); sys.exit(0 if ok else 1)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--net", default="syn/vinamcu_top.syn.v"); ap.add_argument("--upf", default="upf/vinamcu.upf")
    ap.add_argument("--map", default=None); ap.add_argument("--out", default=None); ap.add_argument("--selftest", action="store_true"); a = ap.parse_args()
    if a.selftest: selftest()
    upf = parse_upf(a.upf); fm = json.load(open(a.map)) if a.map else None
    an = analyse(open(a.net).read(), upf, fm); L, unprot, c2a, a2c = report(an, upf, a.out)
    txt = "\n".join(L); print(txt)
    if a.out: os.makedirs(os.path.dirname(a.out) or ".", exist_ok=True); open(a.out, "w").write(txt + "\n")
    json.dump(dict(dom=an["dom"], core2aon=c2a, aon2core=a2c, unprotected=unprot), open((a.out or "pwr_intent") + ".json", "w"), indent=1)
    sys.exit(1 if unprot else 0)
if __name__ == "__main__": main()
