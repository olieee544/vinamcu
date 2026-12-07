#!/usr/bin/env python3
"""Phase 8B: hand-assembled RV32I program that proves the MBIST-repair save / restore flow across a STANDBY power cycle (no RISC-V compiler needed).
 first boot (RST_CAUSE has no STBY_WAKE):
    write a repair signature through the MBIST APB window (REP_ROW0 = 0x80000123: valid, row 0x123; REP_COL0 = 0x80000007: valid, column 7)
    save both words in the ALWAYS-ON backup registers BKP0 / BKP1 (apb_aon_ctrl, reset by POR only)
    TEST_STATUS = 0x1111 (marker for the bench), clear RST_CAUSE, WAKE_EN = WKUP pin, request STANDBY (PMU_CTRL = 0x5AFE0001) and wait
 after the wake (reboot, RST_CAUSE.STBY_WAKE = 1):
    read REP_ROW0 / REP_COL0 immediately:  must be 0  (PD_CORE state is lost: the repair registers are plain flops)           -> proves the problem
    restore them from BKP0 / BKP1, read them back, compare with the ORIGINAL values (not with BKP: a corrupted BKP must fail)    -> proves the fix
    TEST_STATUS = 0x600D if everything matches, else 0xBAD0 + number of the failing check (0xBAD1 .. 0xBAD4)
Equivalent C (for the real firmware, NOT compiled here -- the project has no RISC-V compiler):
    if (!(AON_RST_CAUSE & CAUSE_STBY)) { MB_REP_ROW0 = row; MB_REP_COL0 = col; AON_BKP(0) = MB_REP_ROW0; AON_BKP(1) = MB_REP_COL0; AON_WAKE_EN = 2; AON_PMU_CTRL = 0x5AFE0001; for(;;); }
    else { MB_REP_ROW0 = AON_BKP(0); MB_REP_COL0 = AON_BKP(1); }          /* after every wake, BEFORE the first use of the SRAM banks */
usage: 84_mk_pwr_fw.py [out.hex] [--no-restore]      (--no-restore = mutation: the restore stores are replaced by nops; the check must then fail with 0xBAD3 / 0xBAD4)"""
import sys, importlib, os
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
F = importlib.import_module("62_mk_mbist_fw")
lui, addi, andi, lw, sw, br, jal = F.lui, F.addi, F.andi, F.lw, F.sw, F.br, F.jal
BNE, BEQ = 1, 0
def add(rd, rs1, rs2): return (rs2 << 20) | (rs1 << 15) | (rd << 7) | 0x33

def assemble(no_restore=False):
    nop = lambda pc, L: addi(0, 0, 0)
    P = [
        ("", lambda pc, L: lui(1, 0x40008)),                 # x1 = AON_CTRL base 0x40008000
        ("", lambda pc, L: lui(2, 0x40009)),                 # x2 = MBIST base   0x40009000
        ("", lambda pc, L: lui(3, 0x40003)),                 # x3 = SYSCTRL base 0x40003000 (TEST_STATUS at +8)
        ("", lambda pc, L: lw(4, 1, 0)),                     # RST_CAUSE
        ("", lambda pc, L: andi(5, 4, 4)),                   # STBY_WAKE bit
        ("", lambda pc, L: br(BNE, 5, 0, L["wake"] - pc)),
        # ---------------- first boot ----------------
        ("", lambda pc, L: lui(6, 0x80000)),
        ("", lambda pc, L: addi(6, 6, 0x123)),               # x6 = 0x80000123
        ("", lambda pc, L: sw(6, 2, 0x18)),                  # REP_ROW0
        ("", lambda pc, L: lui(7, 0x80000)),
        ("", lambda pc, L: addi(7, 7, 7)),                   # x7 = 0x80000007
        ("", lambda pc, L: sw(7, 2, 0x20)),                  # REP_COL0
        ("", lambda pc, L: lw(8, 2, 0x18)),
        ("", lambda pc, L: sw(8, 1, 0x10)),                  # BKP0 = REP_ROW0
        ("", lambda pc, L: lw(9, 2, 0x20)),
        ("", lambda pc, L: sw(9, 1, 0x14)),                  # BKP1 = REP_COL0
        ("", lambda pc, L: addi(16, 0, 0x111)),
        ("", lambda pc, L: lui(17, 0x1)),                    # x17 = 0x1000
        ("", lambda pc, L: addi(17, 17, 0x111)),             # x17 = 0x1111
        ("", lambda pc, L: sw(17, 3, 8)),                    # TEST_STATUS = 0x1111 (bench marker)
        ("", lambda pc, L: addi(10, 0, 7)),
        ("", lambda pc, L: sw(10, 1, 0)),                    # RST_CAUSE: write 1 to clear POR/WDT/STBY
        ("", lambda pc, L: addi(10, 0, 2)),
        ("", lambda pc, L: sw(10, 1, 8)),                    # WAKE_EN = WKUP pin
        ("", lambda pc, L: lui(10, 0x5AFE0)),
        ("", lambda pc, L: addi(10, 10, 1)),                 # 0x5AFE0001
        ("", lambda pc, L: sw(10, 1, 4)),                    # PMU_CTRL: enter STANDBY
        ("spin1", lambda pc, L: jal(0, 0)),
        # ---------------- after the wake ----------------
        ("wake", lambda pc, L: lui(6, 0x80000)),
        ("", lambda pc, L: addi(6, 6, 0x123)),               # x6 = 0x80000123 (the ORIGINAL value, recomputed: a corrupted BKP must not pass)
        ("", lambda pc, L: lui(7, 0x80000)),
        ("", lambda pc, L: addi(7, 7, 7)),                   # x7 = 0x80000007
        ("", lambda pc, L: lw(11, 2, 0x18)),                 # REP_ROW0 right after the wake: expect 0
        ("", lambda pc, L: lw(12, 2, 0x20)),                 # REP_COL0: expect 0
        ("", lambda pc, L: lw(8, 1, 0x10)),                  # BKP0
        ("", nop if no_restore else (lambda pc, L: sw(8, 2, 0x18))),     # restore REP_ROW0
        ("", lambda pc, L: lw(9, 1, 0x14)),                  # BKP1
        ("", nop if no_restore else (lambda pc, L: sw(9, 2, 0x20))),     # restore REP_COL0
        ("", lambda pc, L: lw(13, 2, 0x18)),
        ("", lambda pc, L: lw(14, 2, 0x20)),
        ("", lambda pc, L: addi(18, 0, 1)), ("", lambda pc, L: br(BNE, 11, 0, L["fail"] - pc)),      # check 1: REP_ROW0 was lost
        ("", lambda pc, L: addi(18, 0, 2)), ("", lambda pc, L: br(BNE, 12, 0, L["fail"] - pc)),      # check 2: REP_COL0 was lost
        ("", lambda pc, L: addi(18, 0, 3)), ("", lambda pc, L: br(BNE, 13, 6, L["fail"] - pc)),      # check 3: ROW0 restored == original value
        ("", lambda pc, L: addi(18, 0, 4)), ("", lambda pc, L: br(BNE, 14, 7, L["fail"] - pc)),      # check 4: COL0 restored == original value
        ("", lambda pc, L: lui(15, 0x6)),
        ("", lambda pc, L: addi(15, 15, 0x00D)),             # 0x600D
        ("", lambda pc, L: sw(15, 3, 8)),
        ("spin2", lambda pc, L: jal(0, 0)),
        ("fail", lambda pc, L: lui(15, 0xC)),
        ("", lambda pc, L: addi(15, 15, -0x530)),            # 0xBAD0
        ("", lambda pc, L: add(15, 15, 18)),                 # + number of the failing check (1..4)
        ("", lambda pc, L: sw(15, 3, 8)),
        ("spin3", lambda pc, L: jal(0, 0)),
    ]
    Lb = {}; pc = 0
    for lab, _ in P:
        if lab: Lb[lab] = pc
        pc += 4
    return [f(i * 4, Lb) for i, (lab, f) in enumerate(P)]

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else "build_p8/fw_pwr.hex"; os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    w = assemble(no_restore="--no-restore" in sys.argv); open(out, "w").write("\n".join(f"{x:08x}" for x in w) + "\n"); print(f"wrote {len(w)} words -> {out}")
