"""List retail's cClass accessors: small functions that build a class descriptor on first use
(guard bit, operator new 82381650, cClass::cClass 8237D588), like cGameManager::StaticCreateClass (82388120).
Decodes memory type, __FILE__, __LINE__, class ID, name and size from the instructions.

Usage: python -I tools/classaccessors.py   (prints addr status memtype line id size name file)
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pediff import load_tracker, ROOT  # noqa: E402

PE = os.path.join(ROOT, "orig", "default.pe")
NEW, CCLASS = 0x82381650, 0x8237D588


def main():
    d = open(PE, "rb").read()
    rd = lambda va, n: d[va - 0x82000000:va - 0x82000000 + n]
    cstr = lambda va: rd(va, 256).split(b"\0")[0].decode("latin-1")
    rows = load_tracker()
    for r in rows[1:]:
        va, size = int(r[0], 16), int(r[1])
        if size > 200:
            continue
        regs, calls, args = {}, [], []
        for off in range(0, size, 4):
            w = struct.unpack(">I", rd(va + off, 4))[0]
            op, rt, ra, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            simm = imm - 0x10000 if imm & 0x8000 else imm
            if op == 14:  # addi / li
                regs[rt] = (regs.get(ra, 0) if ra else 0) + simm
            elif op == 15:  # addis / lis
                regs[rt] = ((regs.get(ra, 0) if ra else 0) + (simm << 16)) & 0xFFFFFFFF
            elif op == 24:  # ori
                regs[ra] = regs.get(rt, 0) | imm
            elif (w & 0xFC000003) == 0x48000001:
                t = w & 0x03FFFFFC
                if t & 0x02000000:
                    t -= 0x04000000
                t = (va + off + t) & 0xFFFFFFFF
                calls.append(t)
                args.append(dict(regs))
        if calls[:2] != [NEW, CCLASS]:
            continue
        a, b = args
        try:
            print("%08X %-10s mem=%d line=%d id=%d size=0x%X %s | %s" % (
                va, r[4], a.get(4, -1), a.get(6, -1), b.get(4, -1), b.get(6, -1) & 0xFFFFFFFF,
                cstr(b[5] & 0xFFFFFFFF), cstr(a[5] & 0xFFFFFFFF)))
        except KeyError:
            print("%08X %-10s (args not decoded)" % (va, r[4]))


if __name__ == "__main__":
    main()
