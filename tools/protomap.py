"""Map retail functions to their counterparts in the prototype builds, with name hints from strings.

Matching (per prototype build):
  1. hash: masked bytes are identical and the hash is unique in both builds. Masked = branch displacements
     (b/bl) and lis-based address immediates zeroed, so relocation differences don't matter.
  2. calls: for every hash-matched pair, the i-th bl target in retail maps to the i-th bl target in the
     prototype (repeated until nothing new). Catches functions whose bodies changed but whose callers didn't.
Hints: strings each function references (lis + D-form pairs; C strings and UTF-16BE wide strings, which the
Release builds use for ASSERT text), from retail and every matched prototype function. `Class::Method`
strings and source-file names come first.

Usage: python -I tools/protomap.py            -> writes work/protomap.csv (gitignored: derived from originals)
Query: python -I tools/protomap.py 0x823780A8 -> prints that function's row
"""
import csv
import hashlib
import os
import struct
import sys
from collections import Counter, defaultdict

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
BASE = 0x82000000
RETAIL = "orig/default.pe"
PROTOS = [  # (column, path)
    ("final07", "orig/proto_2007-04-30/CW_RW4_Final.pe"),
    ("test07", "orig/proto_2007-04-30/CW_RW4_Test.pe"),
    ("release07", "orig/proto_2007-04-30/CW_RW4_Release.pe"),
    ("release06", "orig/proto_2006-03-21/Release.pe"),
]
OUT = os.path.join(ROOT, "work", "protomap.csv")
INFO = os.path.join(ROOT, "work", "retail_info.csv")
DFORM = {14, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 58, 62}


class Image:
    def __init__(self, path):
        self.d = open(os.path.join(ROOT, path), "rb").read()
        d = self.d
        nt = struct.unpack_from("<I", d, 0x3C)[0]
        rva, size = struct.unpack_from("<II", d, nt + 24 + 96 + 3 * 8)
        self.funcs = sorted(
            (s, ((w >> 8) & 0x3FFFFF) * 4)
            for s, w in struct.iter_unpack(">II", d[rva:rva + size])
            if s and (w >> 8) & 0x3FFFFF)
        self.starts = {s for s, _ in self.funcs}
        # strings only come from initialized read-only data sections (not code, not writable)
        ns, opt = struct.unpack_from("<HxxxxxxxxxxxxH", d, nt + 6)
        self.ro = []
        for i in range(ns):
            o = nt + 24 + opt + 40 * i
            vsz, va, raw = struct.unpack_from("<III", d, o + 8)
            ch = struct.unpack_from("<I", d, o + 36)[0]
            if ch & 0x40 and not ch & 0xA0000020:  # initialized data, not writable/executable/code
                self.ro.append((BASE + va, BASE + va + min(vsz, raw)))
        self.info = {}  # start -> (hash, [bl targets], [strings])
        for s, n in self.funcs:
            self.info[s] = self.scan(s, n)

    def string(self, va):
        if not any(a <= va < b for a, b in self.ro):
            return None
        o = va - BASE
        d = self.d
        if not (0 < o < len(d) - 4) or d[o - 1] != 0:
            return None
        e = d.find(b"\0", o)
        s = d[o:e]
        if 3 <= len(s) < 160 and all(32 <= c < 127 for c in s):
            return s.decode()
        # UTF-16BE: 00 xx pairs up to 00 00
        if d[o] == 0 and 32 <= d[o + 1] < 127:
            out = []
            while o + 1 < len(d) and d[o] == 0 and 32 <= d[o + 1] < 127 and len(out) < 160:
                out.append(chr(d[o + 1]))
                o += 2
            if len(out) >= 3 and d[o:o + 2] == b"\0\0":
                return "L\"" + "".join(out) + "\""
        return None

    def scan(self, s, n):
        words = struct.unpack_from(">%dI" % (n // 4), self.d, s - BASE)
        lis, hi = {}, set()  # lis: live address bases (for strings); hi: regs ever loaded by lis (for masking)
        masked, calls, strs = [], [], []
        for k, w in enumerate(words):
            op = w >> 26
            m = w
            if op == 18:
                m = w & 0xFC000003
                if w & 1:
                    li = w & 0x03FFFFFC
                    if li & 0x02000000:
                        li -= 0x04000000
                    calls.append((s + 4 * k + li) & 0xFFFFFFFF if not w & 2 else li & 0xFFFFFFFF)
            elif op == 15 and (w >> 16) & 31 == 0:
                lis[(w >> 21) & 31] = (w & 0xFFFF) << 16
                hi.add((w >> 21) & 31)
                m = w & 0xFFFF0000
            elif op in DFORM and (w >> 16) & 31 in hi and (w >> 16) & 31 not in (0, 1):
                m = w & 0xFFFF0000
            if op in DFORM and (w >> 16) & 31 in lis and (w >> 16) & 31 not in (0, 1):
                lo = w & 0xFFFF
                if op in (58, 62):
                    lo &= ~3
                a = (lis[(w >> 16) & 31] + (lo - 0x10000 if lo & 0x8000 else lo)) & 0xFFFFFFFF
                t = self.string(a)
                if t and t not in strs:
                    strs.append(t)
            # forget a lis base once its register is overwritten (rough: any write to rD/rA, any call)
            if op == 18 and w & 1:
                lis = {k: v for k, v in lis.items() if not 3 <= k <= 12}
            elif op in (14, 32, 34, 40, 42, 48, 50, 58, 7, 12, 13, 24, 25, 28, 29):
                lis.pop((w >> 21) & 31, None) if op in (14, 32, 34, 40, 42, 58, 7, 12, 13) else lis.pop((w >> 16) & 31, None)
            elif op in (21, 23, 30, 31):
                lis.pop((w >> 21) & 31, None)
                lis.pop((w >> 16) & 31, None)
            masked.append(m)
        h = hashlib.sha1(struct.pack(">%dI" % len(masked), *masked)).hexdigest()[:16]
        return h, calls, strs


def match(r, p):
    rc = Counter(v[0] for v in r.info.values())
    pc = Counter(v[0] for v in p.info.values())
    pby = {v[0]: s for s, v in p.info.items() if pc[v[0]] == 1}
    m, how = {}, {}
    for s, v in r.info.items():
        if rc[v[0]] == 1 and v[0] in pby:
            m[s] = pby[v[0]]
            how[s] = "hash"
    used = set(m.values())
    queue = list(m)
    while queue:
        s = queue.pop()
        if r.info[s][0] != p.info[m[s]][0]:
            continue  # only identical (masked) bodies have aligned call lists
        rcalls, pcalls = r.info[s][1], p.info[m[s]][1]
        for a, b in zip(rcalls, pcalls):
            if a in r.starts and b in p.starts and a not in m and b not in used:
                m[a], how[a] = b, "calls"
                used.add(b)
                queue.append(a)
    return m, how


def hints(strs):
    def rank(t):
        if "::" in t:
            return 0
        if t.lower().endswith((".cpp", ".h", ".c", ".inl")):
            return 1
        return 2
    seen, out = set(), []
    for t in sorted(strs, key=rank):
        if rank(t) == 1:
            t = t.replace("\\", "/").rsplit("/", 1)[-1]
        if t not in seen:
            seen.add(t)
            out.append(t[:60])
    return " | ".join(out[:4])


def build():
    r = Image(RETAIL)
    cols, maps = [], []
    imgs = {}
    for col, path in PROTOS:
        p = imgs[col] = Image(path)
        m, how = match(r, p)
        cols.append(col)
        maps.append((m, how))
        print("%-10s %6d/%d matched (%d by hash, %d by calls)" % (
            col, len(m), len(r.funcs), sum(1 for x in how.values() if x == "hash"),
            sum(1 for x in how.values() if x == "calls")), file=sys.stderr)
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["retail"] + cols + ["how", "hints"])
        for s, _ in r.funcs:
            row, how, strs = ["%08X" % s], [], list(r.info[s][2])
            for col, (m, hw) in zip(cols, maps):
                if s in m:
                    row.append("%08X" % m[s])
                    how.append(col + ":" + hw[s])
                    strs += imgs[col].info[m[s]][2]
                else:
                    row.append("")
            w.writerow(row + [" ".join(how), hints(strs)])
    # retail call graph + referenced strings, for tools/fn.py
    with open(INFO, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["retail", "calls", "strings"])
        for s, _ in r.funcs:
            w.writerow(["%08X" % s, " ".join("%08X" % c for c in r.info[s][1]), " | ".join(r.info[s][2])])
    print("wrote " + OUT + " and " + INFO, file=sys.stderr)


def query(addrs):
    with open(OUT) as f:
        rows = list(csv.reader(f))
    head = rows[0]
    idx = {int(x[0], 16): x for x in rows[1:]}
    starts = sorted(idx)
    import bisect
    for q in addrs:
        a = int(q, 16)
        s = starts[max(0, bisect.bisect_right(starts, a) - 1)]
        print(", ".join("%s=%s" % (h, v) for h, v in zip(head, idx[s]) if v))


if __name__ == "__main__":
    if len(sys.argv) > 1:
        query(sys.argv[1:])
    else:
        build()
