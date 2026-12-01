"""Pair call targets of our build with retail's: for every function of ours that resolves to a retail
address (functions.csv / objdiff_map.txt) and has the same size, each `bl` at the same offset links our
callee symbol to retail's callee address. Prints callees whose retail row is still `sub_*` (todo), as
"mangled 0xADDR  demangled" lines ready for tools/objdiff_map.txt (plus a functions.csv rename).

Usage: python -I tools/callpairs.py [--apply]   (--apply appends to objdiff_map.txt and renames rows)
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pediff import Image, read_map, load_tracker, resolve, ROOT  # noqa: E402

OUT = os.path.join(ROOT, "build", "cd")


class Raw:
    """orig/default.pe is laid out by VA (file offset = VA - 0x82000000)."""
    def __init__(self, path):
        self.d = open(path, "rb").read()

    def read(self, va, n):
        return self.d[va - 0x82000000:va - 0x82000000 + n]


def bl_targets(img, va, size):
    out = {}
    for off in range(0, size, 4):
        w = struct.unpack(">I", img.read(va + off, 4))[0]
        if (w & 0xFC000003) == 0x48000001:
            d = w & 0x03FFFFFC
            if d & 0x02000000:
                d -= 0x04000000
            out[off] = (va + off + d) & 0xFFFFFFFF
    return out


LOOSE = "--loose" in sys.argv


def main():
    ours = Image(OUT + ".pe")
    ret = Raw(os.path.join(ROOT, "orig", "default.pe"))
    syms = read_map(OUT + ".map")
    funcs = [(a, n) for a, n, f in syms if f]
    size = {}
    for i, (a, n) in enumerate(funcs):
        size[n] = (funcs[i + 1][0] - a) if i + 1 < len(funcs) else 0
    at = {a: n for a, n in funcs}
    rows = load_tracker()
    rsize = {int(r[0], 16): int(r[1]) for r in rows[1:]}
    rrow = {int(r[0], 16): r for r in rows[1:]}
    addr, dem = resolve([n for _, n in funcs], rows)
    ouraddr = {n: a for a, n in funcs}
    found = {}
    for n, ra in addr.items():
        if not isinstance(ra, int) or ra not in rsize:
            continue
        sz = rsize[ra]
        if rrow[ra][4] == "matched":
            ot = bl_targets(ours, ouraddr[n], min(sz, size.get(n, sz)))
            rt = bl_targets(ret, ra, sz)
        elif LOOSE:
            # not byte-identical: pair the calls by order when both have the same number of calls
            ol = sorted(bl_targets(ours, ouraddr[n], size.get(n, 0)).items())
            rl = sorted(bl_targets(ret, ra, sz).items())
            if len(ol) != len(rl):
                continue
            ot = dict((i, t) for i, (_, t) in enumerate(ol))
            rt = dict((i, t) for i, (_, t) in enumerate(rl))
        else:
            continue
        for off, t in ot.items():
            if off in rt and t in at and rt[off] in rrow:
                callee = at[t]
                if callee in addr:
                    continue
                found.setdefault(callee, set()).add(rt[off])
    claims = {}
    for callee, ras in found.items():
        for ra in ras:
            claims.setdefault(ra, set()).add(callee)
    new = []
    for callee, ras in sorted(found.items()):
        if len(ras) != 1:
            print("# ambiguous", callee, " ".join("%08X" % a for a in sorted(ras)))
            continue
        ra = next(iter(ras))
        if len(claims[ra]) != 1:
            print("# shared %08X" % ra, callee)
            continue
        r = rrow[ra]
        if r[5].startswith("sub_"):
            new.append((callee, ra))
            print("%s %08X  # %s" % (callee, ra, dem.get(callee, callee)[:120]))
    if "--apply" in sys.argv and new:
        import csv
        with open(os.path.join(ROOT, "tools", "objdiff_map.txt"), "a") as f:
            f.write("# from tools/callpairs.py (call targets of matched functions)" + chr(10))
            for callee, ra in new:
                f.write(("%s %08X" % (callee, ra)) + ("  # loose" if LOOSE else "") + chr(10))
        for callee, ra in new:
            rrow[ra][5] = dem.get(callee, callee).replace(",", ";")
            if rrow[ra][4] == "todo" and not LOOSE:
                rrow[ra][4] = "functional"
        with open(os.path.join(ROOT, "functions.csv"), "w", newline="") as f:
            csv.writer(f, lineterminator=chr(10)).writerows(rows)
        print("applied %d" % len(new))


if __name__ == "__main__":
    main()
