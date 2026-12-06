#!/usr/bin/env python3
"""Phase 7B-2: choose LBIST OBSERVATION POINTS (test points) for the real VinaMCU design.

Differences to Phase 5D's tpi_select.py (which stays untouched):
  * pattern source  : the EXACT LBIST sequence (64-bit PRPG + phase shifter, 32 sys chains), not a software random generator;
  * observation     : only the sys scan cells are observed (what the MISR sees); an observation point (OP) adds one more observed net;
  * candidates      : ONLY real nets of the pre-scan netlist (scan/pre_flat.json) that can be tapped by a flop without creating a
                      CDC / DFT-DRC violation: the net's functional fan-in cone may contain only sys_clk-domain flops, macro outputs,
                      static / reset inputs and constants (no rtc_clk / tck flops, no async or tck-domain inputs, no clocks);
                      nets that drive clock / async-reset pins are excluded.  A bench node is a real net only if the model JSON
                      kept a name of an INPUT pin of a load cell ('dut.<inst>.<PIN>': the output-pin names are purged by opt_clean):
                      the net is then cell[<inst>].connections[<PIN>] in pre_flat.json.
  * selection       : greedy set cover over the faults the pseudo-random patterns miss (same method as tpi_select, lazy heap);
  * evaluation      : EXACT coverage of the whole fault universe with the points added (not only the sample), at several pattern counts.
usage: 81_lbist_tp_select.py --nop 128 [--dir atpg] [--npat 8192] [--sample 15000] [--out tp] [--ban FILE]
outputs (DIR): ops.txt  (rank inst pin net_bit net_name gain bench_node), tp_report.rpt
"""
import sys, os, re, json, time, random, argparse, collections, heapq, importlib
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import faultlib
cov = importlib.import_module("75_lbist_coverage")
FF_RE = re.compile(r"^sky130_fd_sc_hd__(dfxtp|dfrtp|dfstp|dfrtn|sdfxtp|sdfrtp|sdfstp|sdfrtn)_\d+$")
MACRO_RE = re.compile(r"^(sram_sp_1024x32|sram_col_1024x1|flash_rom_4096x32)$")
ASYNC_PINS = ("CLK", "CLK_N", "RESET_B", "SET_B", "GATE", "GATE_N")

# ----------------------------------------------------------------------------- structural taint analysis on the pre-scan netlist
def analyse_netlist(pf_path, cfg_path):
    pf = json.load(open(pf_path)); m = pf["modules"]["vinamcu_top"]; cfg = json.load(open(cfg_path))
    cells = m["cells"]; ports = m["ports"]
    port_of = {}
    for pn, p in ports.items():
        for i, b in enumerate(p["bits"]):
            if isinstance(b, int): port_of[b] = (pn, p["direction"])
    driver = {}                                   # bit -> (cell name, output pin)
    for cn, c in cells.items():
        for pin, bits in c["connections"].items():
            if c["port_directions"].get(pin) == "output":
                for b in bits:
                    if isinstance(b, int): driver[b] = (cn, pin)
    def trace_clock(b):
        for _ in range(64):
            if b in port_of: return port_of[b][0]
            d = driver.get(b)
            if not d: return None
            c = cells[d[0]]; t = c["type"]
            if re.search(r"__(c?lk)?buf|__buf_|__(clk)?inv", t): b = c["connections"]["A"][0]; continue
            return None
        return None
    clocks, resets, static = set(cfg["clocks"]), set(cfg["resets"]), set(cfg["static"])
    async_in = set(cfg["async_inputs"]); in_dom = dict(cfg.get("input_domains", {}))
    def port_taint(name):
        base = re.sub(r"\[\d+\]$", "", name)
        if base in clocks: return True                      # clock used as data
        if base in resets or base in static: return False
        if base in async_in: return True
        d = in_dom.get(base)
        if d is not None: return d != "sys_clk"
        return True                                         # unknown port: conservative
    flop_dom = {}
    for cn, c in cells.items():
        if FF_RE.match(c["type"]):
            ck = c["connections"].get("CLK_N") or c["connections"].get("CLK"); flop_dom[cn] = trace_clock(ck[0])
    taint = {}                                              # bit -> bool, iterative memoised DFS
    def tainted(b0):
        stack = [b0]; order = []
        while stack:
            b = stack[-1]
            if b in taint: stack.pop(); continue
            if b in port_of:
                nm, dr = port_of[b]
                taint[b] = port_taint(nm) if dr == "input" else False; stack.pop(); continue
            d = driver.get(b)
            if d is None: taint[b] = False; stack.pop(); continue        # constant / undriven
            cn, pin = d; c = cells[cn]; t = c["type"]
            if cn in flop_dom: taint[b] = flop_dom[cn] != "sys_clk"; stack.pop(); continue
            if MACRO_RE.match(t.replace("sky130_fd_sc_hd__", "")) or t in ("sram_sp_1024x32", "sram_col_1024x1", "flash_rom_4096x32"):
                taint[b] = False; stack.pop(); continue
            ins = [x for p2, bits in c["connections"].items() if c["port_directions"].get(p2) == "input" for x in bits if isinstance(x, int)]
            pend = [x for x in ins if x not in taint]
            if pend: stack.extend(pend); continue
            taint[b] = any(taint[x] for x in ins); stack.pop()
        return taint[b0]
    forbidden = set()                                       # nets that drive clock / async pins
    for cn, c in cells.items():
        for pin in ASYNC_PINS:
            if pin in c["connections"]:
                for b in c["connections"][pin]:
                    if isinstance(b, int): forbidden.add(b)
    bit_name = {}
    for nn, w in m["netnames"].items():
        if w.get("hide_name") == 1: continue
        for i, b in enumerate(w["bits"]):
            if isinstance(b, int) and (b not in bit_name or len(nn) < len(bit_name[b])): bit_name[b] = nn if len(w["bits"]) == 1 else f"{nn}[{i}]"
    return dict(cells=cells, tainted=tainted, forbidden=forbidden, bit_name=bit_name, flop_dom=flop_dom, driver=driver)

def map_candidates(net, model_json, nl, ban):
    """bench gate node -> (inst, pin, bit) of a real, tappable net"""
    mj = json.load(open(model_json))["modules"]["chk_top"]; cells = nl["cells"]
    bitnames = collections.defaultdict(list)
    for k, w in mj["netnames"].items():
        if k.startswith("$"): continue
        for i, b in enumerate(w["bits"]):
            if isinstance(b, int): bitnames[b].append(k if len(w["bits"]) == 1 else f"{k}[{i}]")
    stats = collections.Counter(); cand = {}
    for n in range(net.nin, net.N):
        nm = net.names[n]
        if not (nm.startswith("n") and nm[1:].isdigit()) or net.op[n] in faultlib.CONST: continue
        hit = None
        for x in bitnames.get(int(nm[1:]), []):
            mm = re.match(r"^dut\.(.+)\.(\w+)$", x)
            if not mm: continue
            inst, pin = mm.groups(); inst = inst.replace("\\", "").strip(); c = cells.get(inst)
            if c and c["port_directions"].get(pin) == "input" and isinstance(c["connections"][pin][0], int):
                hit = (inst, pin, c["connections"][pin][0]); break
        if hit is None: stats["no real net name"] += 1; continue
        inst, pin, bit = hit
        if f"{inst}.{pin}" in ban: stats["banned"] += 1; continue
        if bit in nl["forbidden"]: stats["clock/reset net"] += 1; continue
        if nl["tainted"](bit): stats["cone has rtc/tck/async/clock source"] += 1; continue
        stats["candidate"] += 1; cand[n] = hit
    return cand, stats

# ----------------------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.join(HERE, ".."))
    ap.add_argument("--dir", default="atpg"); ap.add_argument("--pre-flat", default="scan/pre_flat.json"); ap.add_argument("--cfg", default="dft/dft_config.json")
    ap.add_argument("--model-json", default=None); ap.add_argument("--npat", type=int, default=8192); ap.add_argument("--nop", type=int, default=128)
    ap.add_argument("--sample", type=int, default=15000); ap.add_argument("--nch", type=int, default=32); ap.add_argument("--seed", default="DEADBEEFCAFE1234")
    ap.add_argument("--out", default="tp"); ap.add_argument("--ban", default=None, help="file with 'inst.pin' per line to exclude")
    ap.add_argument("--checkpoints", default="1024,4096,8192")
    a = ap.parse_args(); root = os.path.abspath(a.root)
    def P(p): return p if os.path.isabs(p) else os.path.join(root, p)
    bdir = P(a.dir); out = P(a.out); os.makedirs(out, exist_ok=True)
    mjson = a.model_json or os.path.join(bdir, "18_model.json")
    t0 = time.time(); L = []
    def log(s): s = f"[{time.time() - t0:6.1f}s] {s}"; print(s, flush=True); L.append(s)
    ban = set(l.split()[0] for l in open(a.ban)) if a.ban and os.path.exists(a.ban) else set()
    net = faultlib.Net(os.path.join(bdir, "vinamcu.bench")); mp = cov.load_map("/", bdir)
    masks = cov.load_masks(os.path.join(HERE, "..", "rtl", "lbist", "lbist_ps_report.txt"))
    sysobs = sorted({net.out_node[mp["ppo"][c]] for c in mp["sys_cells"] if c not in mp["masked"]}); net.set_observed(sysobs); base_obs = list(net.obs)
    U = net.universe(); npat = a.npat; mask = (1 << npat) - 1
    log(f"bench {net.N} nodes, {len(U)} faults, LBIST observes {len(sysobs)} sys scan cells, {npat} patterns, {a.nch} chains")
    nl = analyse_netlist(P(a.pre_flat), P(a.cfg))
    cand, st = map_candidates(net, mjson, nl, ban)
    log("candidate nets: " + ", ".join(f"{k} {v}" for k, v in st.most_common()))
    if len(cand) < 10 * a.nop:
        sample = [k for k in json.load(open(mjson))["modules"]["chk_top"]["netnames"] if not k.startswith("$")][:12]
        log(f"ERROR: only {len(cand)} candidate nets (need at least {10 * a.nop}).  The names in {mjson} are probably formatted differently from the "
            f"expected 'dut.<instance>.<PIN>'.  First non-$ names: {sample}.  Send this line and the first 3 cell names of {P(a.pre_flat)} for a fix.")
        sys.exit(2)
    # ---- pattern words (exact PRPG sequence), simulation
    pic = {k: 0 for k in mp["pi"]}; pic.update(cov.PI_CONST); pic["test_mode"] = 1
    # patterns are built in blocks of 256 (a 1-million-bit integer shift per cell would be quadratic) and concatenated: bit q of a word = pattern q
    BLK = 256; words = [0] * net.nin; Sst = int(a.seed, 16); done = 0
    while done < npat:
        nb = min(BLK, npat - done)
        wb, _m, chains, Lmax = cov.build_pattern_words(net, mp, mp["sys_cells"], a.nch, masks, Sst, nb, pi_const=pic)
        _, Sst = cov.prpg_stream(masks, a.nch, Sst, nb * Lmax)
        for i, w in enumerate(wb):
            if w: words[i] |= w << done
        done += nb
    good, _ = net.simulate_words(words, npat); log(f"patterns built + simulated (chain length {Lmax})")
    def fv(f, m): return f[0], f[1], (m if f[2] else 0)
    undet, ndet = [], 0
    for i, f in enumerate(U):
        s_, p_, fw = fv(f, mask)
        if net.detect(good, mask, s_, p_, fw, stop=True)[0]: ndet += 1
        else: undet.append(i)
    log(f"baseline coverage {100.0 * ndet / len(U):.2f} %  ({ndet}/{len(U)}), undetected {len(undet)}")
    rnd = random.Random(1); sample = undet if len(undet) <= a.sample else rnd.sample(undet, a.sample)
    cover = collections.defaultdict(set)
    for i in sample:
        s_, p_, fw = fv(U[i], mask); diff = net.detect(good, mask, s_, p_, fw, want_diff=True)[1]
        for n in diff:
            if n in cand and n not in net.obsset: cover[n].add(i)
    log(f"{len(cover)} candidate nets can newly detect at least one of the {len(sample)} sampled undetected faults")
    heap = [(-len(v), n) for n, v in cover.items()]; heapq.heapify(heap); covered, ops, gain = set(), [], []
    while heap and len(ops) < a.nop:
        negc, n = heapq.heappop(heap); cur = len(cover[n] - covered)
        if cur == 0: continue
        if cur != -negc: heapq.heappush(heap, (-cur, n)); continue
        ops.append(n); gain.append(cur); covered |= cover[n]
    log(f"greedy: {len(ops)} observation points cover {len(covered)} of {len(sample)} sampled faults")
    # ---- exact evaluation on the whole universe
    cps = [int(x) for x in a.checkpoints.split(",") if int(x) <= npat]; rows = []
    for c in cps:
        mc = (1 << c) - 1; wc = [w & mc for w in words]; gc, _ = net.simulate_words(wc, c)
        res = []
        for extra in ([], ops):
            net.set_observed(base_obs + list(extra)); d = 0
            for f in U:
                s_, p_, fw = fv(f, mc)
                if net.detect(gc, mc, s_, p_, fw, stop=True)[0]: d += 1
            res.append(d)
        rows.append((c, res[0], res[1])); log(f"  {c:6d} patterns: no OP {res[0]:7d} = {100.0 * res[0] / len(U):6.2f} %   with {len(ops)} OP {res[1]:7d} = {100.0 * res[1] / len(U):6.2f} %")
    net.set_observed(base_obs)
    curve = []
    for k in sorted({1, 2, 4, 8, 16, 32, 64, 96, len(ops)} & set(range(1, len(ops) + 1))):
        net.set_observed(base_obs + ops[:k]); d = 0
        for f in U:
            s_, p_, fw = fv(f, mask)
            if net.detect(good, mask, s_, p_, fw, stop=True)[0]: d += 1
        curve.append((k, d)); log(f"  first {k:3d} OP: {d} = {100.0 * d / len(U):.2f} % at {npat} patterns")
    with open(os.path.join(out, "ops.txt"), "w") as f:
        f.write("# rank inst pin net_bit net_name gain bench_node   (net = cell[inst].connections[pin] in scan/pre_flat.json)\n")
        for r, (n, g) in enumerate(zip(ops, gain), 1):
            inst, pin, bit = cand[n]; f.write(f"{r} {inst} {pin} {bit} {nl['bit_name'].get(bit, '-')} {g} {net.names[n]}\n")
    rep = ["LBIST observation-point selection report", "=" * 70,
           f"faults {len(U)}, patterns {npat}, chains {a.nch}, PRPG seed {a.seed}", f"candidates: " + ", ".join(f"{k} {v}" for k, v in st.most_common()),
           f"selected {len(ops)} points (greedy set cover on {len(sample)} sampled undetected faults)", "", "coverage (exact, whole universe):"]
    rep += [f"  {c:6d} patterns: no OP {100.0 * x / len(U):6.2f} %   with OP {100.0 * y / len(U):6.2f} %   gain {100.0 * (y - x) / len(U):+.2f} points" for c, x, y in rows]
    rep += ["", f"coverage vs number of OP at {npat} patterns: " + "  ".join(f"{k}:{100.0 * d / len(U):.2f}%" for k, d in curve)]
    open(os.path.join(out, "tp_report.rpt"), "w").write("\n".join(rep) + "\n")
    json.dump({"ops": [{"rank": r, "inst": cand[n][0], "pin": cand[n][1], "bit": cand[n][2], "node": net.names[n]} for r, n in enumerate(ops, 1)]}, open(os.path.join(out, "ops.json"), "w"), indent=1)
    log(f"wrote {out}/ops.txt, tp_report.rpt")
if __name__ == "__main__":
    main()
