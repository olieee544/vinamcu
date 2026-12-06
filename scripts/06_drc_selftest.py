#!/usr/bin/env python3
"""Mutation self-test: inject known DFT/CDC bugs, the checker MUST flag each one."""
import os, shutil, subprocess, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
MUTANTS = [
  ('M1_wdt_reset_not_blocked', 'DFT-03', 'rtl/aon/rst_ctrl.v',
   'wire core_src_n = por_n & ~(core_rst_req & ~test_mode);', 'wire core_src_n = por_n & ~core_rst_req;'),
  ('M2_pwr_ctrl_not_static', 'DFT-04', 'rtl/top/vinamcu_top.v',
   'assign core_pwr_en = pmu_pwr_en | test_mode;', 'assign core_pwr_en = pmu_pwr_en;'),
  ('M3_generated_clock', 'DFT-02', 'rtl/periph/apb_gpio.v',
   "4'h8: PRDATA = {16'h0, s2};", "4'h8: PRDATA = {16'h0, slow};"),
  ('M4_rtc_data_unqualified', 'CDC-0', 'rtl/aon/apb_rtc.v',
   'if (sack_s[1] ^ sack_d) cnt_sys <= snap;', 'cnt_sys <= snap;'),
  ('M5_uart_rx_unsynchronized', 'CDC-03', 'rtl/periph/apb_uart.v',
   'wire rxd = rx_sync[1];', 'wire rxd = uart_rx;'),
]
fails = 0
for name, rule, f, old, new in MUTANTS:
    d = os.path.join(ROOT, 'reports', 'mutants', name)
    shutil.rmtree(d, ignore_errors=True)
    shutil.copytree(os.path.join(ROOT, 'rtl'), os.path.join(d, 'rtl'))
    p = os.path.join(d, f); s = open(p).read()
    assert old in s, f'{name}: pattern not found'
    s = s.replace(old, new, 1)
    if name.startswith('M3'):   # divided clock (FF output) used as a clock
        s = s.replace("assign PREADY = 1'b1;", "reg clkdiv; reg [15:0] slow;\n"
                      "  always @(posedge PCLK) clkdiv <= ~clkdiv;\n"
                      "  always @(posedge clkdiv) slow <= s2;\n  assign PREADY = 1'b1;", 1)
    open(p, 'w').write(s)
    env = dict(os.environ, RTL_ROOT=d, OUT=os.path.join(d, 'rep'))
    r = subprocess.run(['bash', os.path.join(ROOT, 'scripts', '05_dft_drc.sh')], env=env,
                       capture_output=True, text=True)
    out = r.stdout + r.stderr
    caught = r.returncode != 0 and f'[{rule}' in out
    print(f'{"[PASS]" if caught else "[FAIL]"} {name:28s} expect {rule:6s} -> '
          f'{"caught" if caught else "NOT caught"}')
    if caught:
        for line in out.splitlines():
            if f'[{rule}' in line: print('        ' + line.strip()); break
    fails += not caught
print(f'=== DRC/CDC SELF-TEST: {"PASSED" if fails == 0 else "FAILED"} ({len(MUTANTS) - fails}/{len(MUTANTS)} mutants caught) ===')
sys.exit(1 if fails else 0)
