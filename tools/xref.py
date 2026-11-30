"""Find code references to data addresses or strings in a VA-laid-out Xenon PE (e.g. orig/default.pe).

Xenon code builds addresses as `lis rX,hi` followed (within a short window) by a D-form `addi/lwz/stw/lfs/...
rY,lo(rX)`. We scan .text for every such pair and report the containing .pdata function.

Usage:
  python -I tools/xref.py <pe> <string-substring | 0xADDR> [...]   (strings: case-insensitive, whole image)
  e.g. python -I tools/xref.py orig/default.pe crandmanager.cpp 0x82001234
"""
import bisect
import csv
import os
import struct
import sys

BASE = 0x82000000
WINDOW = 24  # instructions after lis to look for the low half
DFORM = {14, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 58, 62}


def load_funcs(pe):
    csvp = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "functions.csv")
    starts, rows = [], []
    if os.path.exists(csvp) and pe.replace("\\", "/").endswith("orig/default.pe"):
        for r in list(csv.reader(open(csvp)))[1:]:
            starts.append(int(r[0], 16))
            rows.append(r)
    return starts, rows


def func_of(starts, rows, a):
    i = bisect.bisect_right(starts, a) - 1
    if i < 0:
        return "?"
    s, n = starts[i], int(rows[i][1])
    return "%08X+%x %s" % (s, a - s, rows[i][5] if len(rows[i]) > 5 else "") if a < s + n else "(no pdata)"


def main():
    pe = sys.argv[1]
    d = open(pe, "rb").read()
    targets = {}
    for q in sys.argv[2:]:
        if q.lower().startswith("0x"):
            targets[int(q, 16)] = q
        else:
            b = q.encode("latin1")
            dl = d.lower()
            b = b.lower()
            i = dl.find(b)
            while i >= 0:
                # walk back to the start of the C string
                s = i
                while s > 0 and d[s - 1] not in (0,):
                    s -= 1
                targets[BASE + s] = d[s:d.index(b"\0", s)].decode("latin1")
                i = dl.find(b, i + 1)
    nt = struct.unpack_from("<I", d, 0x3C)[0]
    ns, opt = struct.unpack_from("<H", d, nt + 6)[0], struct.unpack_from("<H", d, nt + 20)[0]
    TEXT = None
    for i in range(ns):
        o = nt + 24 + opt + 40 * i
        if d[o:o + 8].rstrip(b"\0") == b".text":
            vsz, va = struct.unpack_from("<II", d, o + 8)
            TEXT = (BASE + va, BASE + va + vsz)
    starts, rows = load_funcs(pe)
    words = struct.unpack_from(">%dI" % ((TEXT[1] - TEXT[0]) // 4), d, TEXT[0] - BASE)
    hits = {t: [] for t in targets}
    for k, w in enumerate(words):
        if w >> 26 != 15 or (w >> 16) & 31 != 0:  # lis = addis rX,0,hi
            continue
        rx, hi = (w >> 21) & 31, (w & 0xFFFF) << 16
        for j in range(k + 1, min(k + 1 + WINDOW, len(words))):
            u = words[j]
            op = u >> 26
            if op in DFORM and (u >> 16) & 31 == rx:
                lo = u & 0xFFFF
                if op in (58, 62):
                    lo &= ~3
                a = (hi + (lo - 0x10000 if lo & 0x8000 else lo)) & 0xFFFFFFFF
                if a in hits:
                    hits[a].append(TEXT[0] + 4 * j)
            if op not in (14, 15) and (u >> 21) & 31 == rx and op in DFORM - {36, 37, 38, 39, 44, 45, 52, 53, 54, 55, 62}:
                break  # rX overwritten by a load/addi into it
    for t, desc in targets.items():
        print("%08X %r" % (t, desc[:100]))
        for a in sorted(set(hits[t])):
            print("    %08X  %s" % (a, func_of(starts, rows, a)))


if __name__ == "__main__":
    main()
