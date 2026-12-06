#!/usr/bin/env python3
"""Gate-level self-test of the DFT/CDC checker.
Each mutant is a copy of syn/vinamcu_top.syn.v with ONE structural bug injected directly into
the mapped sky130 netlist. The gate-level flow (11_gl_drc.sh) MUST report the expected rule.
Covers the gate-only features of the checker: through_buffers (reset/clock tracing),
gate_qualified (CDC capture recognition) and the gate-level synchronizer detection."""
import os, re, subprocess, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
NET = os.path.join(ROOT, 'syn', 'vinamcu_top.syn.v')
SRC = open(NET).read()

def in_module(src, mod, old, new, count=1):
    i = src.index(f'\nmodule {mod}('); j = src.index('\nendmodule', i)
    body = src[i:j]
    assert body.count(old) >= count, f'{mod}: pattern {old!r} not found'
    return src[:i] + body.replace(old, new, count) + src[j:]

def dff_block(src, mod, qnet):
    """return the full text of the flip-flop instance driving qnet inside mod"""
    i = src.index(f'\nmodule {mod}('); j = src.index('\nendmodule', i)
    body = src[i:j]; k = body.index(f'.Q({qnet})')
    a = body.rindex('sky130_fd_sc_hd__df', 0, k); b = body.index(');', k) + 2
    return body[a:b]

def m_g1(s):  # async reset of a WDT flop driven by an internal register (wdt_timeout)
    blk = dff_block(s, 'apb_wdt', 'wdt_timeout')
    other = s[s.index('\nmodule apb_wdt('):].split('.RESET_B(PRESETn)')[0]
    return in_module(s, 'apb_wdt', '.RESET_B(PRESETn)', '.RESET_B(wdt_timeout)')
def m_g2(s):  # gpio_out[1] flop clocked by gpio_out[0] (register output used as clock)
    blk = dff_block(s, 'apb_gpio', 'gpio_out[1]')
    return in_module(s, 'apb_gpio', blk, blk.replace('.CLK(PCLK)', '.CLK(gpio_out[0])'))
def m_g3(s):  # RTC snapshot captured without the synchronized enable (direct rtc_clk -> sys_clk)
    blk = dff_block(s, 'apb_rtc', 'cnt_sys[0]')
    d = re.search(r'\.D\(([^)]*)\)', blk).group(1)
    return in_module(s, 'apb_rtc', blk, blk.replace(f'.D({d})', '.D(snap[0])'))
def m_g4(s):  # two foreign bits mixed combinationally before capture (XOR snap[0]^snap[1])
    blk = dff_block(s, 'apb_rtc', 'cnt_sys[0]')
    d = re.search(r'\.D\(([^)]*)\)', blk).group(1)
    s = in_module(s, 'apb_rtc', blk, blk.replace(f'.D({d})', '.D(mut_mix)'))
    return in_module(s, 'apb_rtc', blk.replace(f'.D({d})', '.D(mut_mix)'),
        'wire mut_mix;\n  sky130_fd_sc_hd__xor2_1 mut_xor (.A(snap[0]), .B(snap[1]), .X(mut_mix));\n  '
        + blk.replace(f'.D({d})', '.D(mut_mix)'))
def m_g5(s):  # UART RX: first synchronizer stage bypassed (stage 2 samples the pad directly)
    return in_module(s, 'apb_uart', '.D(rx_sync[0])', '.D(uart_rx)')

MUTANTS = [
  ('G1_internal_async_reset', 'DFT-03', m_g1),
  ('G2_register_as_clock',    'DFT-02', m_g2),
  ('G3_rtc_capture_unqual',   'CDC-0',  m_g3),
  ('G4_foreign_bits_mixed',   'CDC-0',  m_g4),
  ('G5_uart_rx_one_flop',     'CDC-0',  m_g5),
]
fails = 0
for name, rule, fn in MUTANTS:
    d = os.path.join(ROOT, 'reports', 'gl_mutants', name); os.makedirs(d, exist_ok=True)
    net = os.path.join(d, 'mutant.syn.v'); open(net, 'w').write(fn(SRC))
    env = dict(os.environ, NET=net, OUT=d)
    r = subprocess.run(['bash', os.path.join(ROOT, 'scripts', '11_gl_drc.sh')], env=env,
                       capture_output=True, text=True)
    out = r.stdout + r.stderr
    caught = r.returncode != 0 and f'[{rule}' in out
    print(f'{"[PASS]" if caught else "[FAIL]"} {name:26s} expect {rule:6s} -> {"caught" if caught else "NOT caught"}')
    for line in out.splitlines():
        if f'[{rule}' in line: print('        ' + line.strip()[:150]); break
    else:
        if not caught: print('        ' + (out.strip().splitlines() or ['(no output)'])[-1][:150])
    fails += not caught
print(f'=== GATE DRC/CDC SELF-TEST: {"PASSED" if fails == 0 else "FAILED"} '
      f'({len(MUTANTS) - fails}/{len(MUTANTS)} mutants caught) ===')
sys.exit(1 if fails else 0)
