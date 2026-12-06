#!/usr/bin/env python3
"""Phase 6B: tiny hand-assembled RV32I test program (no toolchain needed) -> readmemh hex for the flash model.
Behaviour (selected by GPIO_IN[0], driven by the test bench):
  GPIO_IN[0]=0 : idle loop (CPU stays quiet, used for the JTAG/test_mode scenario)
  GPIO_IN[0]=1 : read MBIST ID -> TEST_STATUS, START March C- with BIRA on bank 0 through the APB slave (key 0xA5),
                 poll STATUS.BUSY, require DONE & PASS, then TEST_STATUS = 0x600D, else 0xBAD0.
Uses no SRAM (no stack): safe to run a destructive test on bank 0."""
import sys
R = {f"x{i}": i for i in range(32)}
def lui(rd, imm20):        return ((imm20 & 0xFFFFF) << 12) | (rd << 7) | 0x37
def addi(rd, rs, imm):     return ((imm & 0xFFF) << 20) | (rs << 15) | (0 << 12) | (rd << 7) | 0x13
def andi(rd, rs, imm):     return ((imm & 0xFFF) << 20) | (rs << 15) | (7 << 12) | (rd << 7) | 0x13
def lw(rd, rs, off):       return ((off & 0xFFF) << 20) | (rs << 15) | (2 << 12) | (rd << 7) | 0x03
def sw(rs2, rs, off):      return (((off >> 5) & 0x7F) << 25) | (rs2 << 20) | (rs << 15) | (2 << 12) | ((off & 0x1F) << 7) | 0x23
def br(f3, a, b, off):
    o = off & 0x1FFF
    return (((o >> 12) & 1) << 31) | (((o >> 5) & 0x3F) << 25) | (b << 20) | (a << 15) | (f3 << 12) | (((o >> 1) & 0xF) << 8) | (((o >> 11) & 1) << 7) | 0x63
def jal(rd, off):
    o = off & 0x1FFFFF
    return (((o >> 20) & 1) << 31) | (((o >> 1) & 0x3FF) << 21) | (((o >> 11) & 1) << 20) | (((o >> 12) & 0xFF) << 12) | (rd << 7) | 0x6F

def assemble():
    # (label, kind, args)
    prog = [
        ("", lambda pc, L: lui(1, 0x40009)),              # x1 = MBIST APB base
        ("", lambda pc, L: lui(2, 0x40003)),              # x2 = SYSCTRL (TEST_STATUS at +8)
        ("", lambda pc, L: lui(10, 0x40001)),             # x10 = GPIO
        ("", lambda pc, L: lw(11, 10, 8)),                # GPIO_IN
        ("", lambda pc, L: andi(11, 11, 1)),
        ("", lambda pc, L: br(0, 11, 0, L["idle"] - pc)),  # beq x11,x0,idle
        ("", lambda pc, L: lw(3, 1, 0x24)),               # ID
        ("", lambda pc, L: sw(3, 2, 8)),                  # TEST_STATUS = ID (marker 1)
        ("", lambda pc, L: lui(4, 0xA5001)),
        ("", lambda pc, L: addi(4, 4, -0x7DD)),           # 0xA5000823 = key | REP_EN | BIRA | algo1 | GO
        ("", lambda pc, L: sw(4, 1, 0)),                  # START
        ("poll", lambda pc, L: lw(5, 1, 4)),              # STATUS
        ("", lambda pc, L: andi(6, 5, 1)),
        ("", lambda pc, L: br(1, 6, 0, L["poll"] - pc)),   # bne x6,x0,poll
        ("", lambda pc, L: andi(6, 5, 6)),
        ("", lambda pc, L: addi(7, 0, 6)),
        ("", lambda pc, L: br(1, 6, 7, L["fail"] - pc)),   # bne x6,x7,fail
        ("", lambda pc, L: lui(9, 0x6)),
        ("", lambda pc, L: addi(9, 9, 0x00D)),
        ("", lambda pc, L: sw(9, 2, 8)),                  # TEST_STATUS = 0x600D
        ("done", lambda pc, L: jal(0, 0)),
        ("fail", lambda pc, L: lui(9, 0xC)),
        ("", lambda pc, L: addi(9, 9, -0x530)),           # 0xBAD0
        ("", lambda pc, L: sw(9, 2, 8)),
        ("fail2", lambda pc, L: jal(0, 0)),
        ("idle", lambda pc, L: jal(0, 0)),
    ]
    L = {}; pc = 0
    for lab, _ in prog:
        if lab: L[lab] = pc
        pc += 4
    return [f(i * 4, L) for i, (lab, f) in enumerate(prog)]

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else "build_mbist/fw_mbist.hex"
    words = assemble()
    open(out, "w").write("\n".join(f"{w:08x}" for w in words) + "\n")
    print(f"wrote {len(words)} words -> {out}")
