"""Extract function boundaries from the Xbox 360 PE's .pdata section.

Usage: python -I pdata_funcs.py <default.pe> <out.csv>

Xenon .pdata entries are 8 bytes, big-endian:
  u32 BeginAddress
  u32 packed: bits 0-7 PrologLength (insns), bits 8-29 FunctionLength (insns),
              bit 30 Is32Bit, bit 31 ExceptionFlag
"""
import csv
import struct
import sys

BASE = 0x82000000


def sections(d):
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    so = pe + 24 + opt
    out = {}
    for i in range(nsec):
        s = d[so + 40 * i: so + 40 * i + 40]
        name = s[:8].rstrip(b"\0").decode()
        vsize, va, rawsize, rawptr = struct.unpack_from("<IIII", s, 8)
        out[name] = (va, vsize, rawptr)
    return out


def main(src, dst):
    d = open(src, "rb").read()
    va, vsize, rawptr = sections(d)[".pdata"]
    rows = []
    for off in range(0, vsize - 7, 8):
        begin, packed = struct.unpack_from(">II", d, rawptr + off)
        if begin == 0:
            continue
        rows.append((begin, (packed >> 8 & 0x3FFFFF) * 4, packed & 0xFF,
                     packed >> 31 & 1))
    rows.sort()
    with open(dst, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "size", "prolog_insns", "has_eh", "status", "name"])
        for b, size, prolog, eh in rows:
            w.writerow([f"0x{b:08X}", size, prolog, eh, "todo", f"sub_{b:08X}"])
    print(f"{len(rows)} functions, {sum(r[1] for r in rows)} bytes of code")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
