"""Compare functions of a linked XDK image (the .pe the linker leaves next to the .xex) with retail.

Retail was built with LTCG (/GL + /LTCG), so code is only final after linking: build/link.py links our
objects into build/<name>.pe + .map, and this script compares each of our functions with its retail copy.

Name -> retail address: functions.csv names (demangled, qualified) and tools/objdiff_map.txt overrides.
Linked images carry no per-instruction relocations, so address immediates are masked heuristically:
  - b/bl: equal when both targets name the same function (retail address from the map), else masked
    and counted as "unverified";
  - lis rX,hi and D-form instructions (addi/loads/stores) whose base register was last set by a lis:
    only the immediate may differ.
Usage: python -I tools/pediff.py build/X.pe [--fn substr] [--diff] [--all] [--update]
Default output is short (totals + closest misses); --all lists every function.
"""
import bisect
import csv
import glob
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
RETAIL = os.path.join(ROOT, "orig", "default.pe")
RBASE = 0x82000000
PPCDIS = os.path.join(ROOT, "tools", "ppcdis", "target", "release", "ppcdis.exe")
DFORM = {14, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55}
DSFORM = {58, 62}


class Image:
    def __init__(self, path):
        d = open(path, "rb").read()
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        nsec = struct.unpack_from("<H", d, pe + 6)[0]
        opt = struct.unpack_from("<H", d, pe + 20)[0]
        self.base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
        self.secs = []
        for i in range(nsec):
            o = pe + 24 + opt + i * 40
            vs, va, rs, rp = struct.unpack_from("<IIII", d, o + 8)
            self.secs.append((self.base + va, max(vs, rs), d[rp:rp + rs]))

    def read(self, va, n):
        for s, sz, data in self.secs:
            if s <= va < s + sz:
                b = data[va - s:va - s + n]
                return b + b"\0" * (n - len(b))
        return b"\0" * n


def read_map(path):
    syms = []
    for line in open(path, errors="replace"):
        m = re.match(r"\s*([0-9a-f]{4}):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s", line)
        if m and m.group(1) != "0000":
            syms.append((int(m.group(3), 16), m.group(2), m.group(4) == "f"))
    syms.sort()
    return syms


def undname(names):
    exe = sorted(glob.glob(r"C:\Program Files*\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\HostX64\x86\undname.exe"))[-1]
    res = {}
    batches, cur, ln = [], [], 0
    for n in names:  # stay under the 32k Windows command-line limit
        if cur and ln + len(n) > 24000:
            batches.append(cur)
            cur, ln = [], 0
        cur.append(n)
        ln += len(n) + 3
    if cur:
        batches.append(cur)
    for b in batches:  # 0x1000 = UNDNAME_NAME_ONLY
        out = subprocess.run([exe, "0x1000"] + b, capture_output=True, text=True).stdout
        cur = None
        for line in out.splitlines():
            m = re.match(r'Undecoration of :- "(.*)"', line)
            if m:
                cur = m.group(1)
            m = re.match(r'is :- "(.*)"', line)
            if m and cur:
                res[cur] = m.group(1)
    return res


def norm(n):
    return re.sub(r"\(.*\)$", "", n).replace(" ", "").replace(",", "")


def load_tracker():
    with open(os.path.join(ROOT, "functions.csv"), newline="") as f:
        return list(csv.reader(f))


MULTI = {}  # mangled name -> retail addresses, one per copy (our k-th copy by address -> k-th listed)


def resolve(names, rows):
    """mangled name -> retail address (or list of candidates)."""
    byname, out = {}, {}
    for r in rows[1:]:
        byname.setdefault(norm(r[5]), []).append(int(r[0], 16))
    manual = {}
    mp = os.path.join(ROOT, "tools", "objdiff_map.txt")
    if os.path.exists(mp):
        for line in open(mp):
            p = line.split("#")[0].split()
            if len(p) >= 2:
                if p[0] in manual:  # repeated name: per-TU copies of a header static, assigned in order
                    MULTI.setdefault(p[0], [manual[p[0]]]).append(int(p[1], 16))
                manual[p[0]] = int(p[1], 16)
    dem = undname(sorted(n for n in names if n.startswith("?")))
    # Suffix index: a scan of every tracker name per unmatched symbol made this the slowest step of a build.
    order = {k: i for i, k in enumerate(byname)}
    tails = {}
    for k in byname:
        parts = k.split("::")
        for i in range(1, len(parts)):
            tails.setdefault("::".join(parts[i:]), []).append(k)
    taken = set(manual.values())
    for n in names:
        if n in manual:
            out[n] = manual[n]
            continue
        q = norm(dem.get(n, n))
        c = byname.get(q, [])
        if not c and "::" in q:
            parts = q.split("::")
            keys = set(tails.get(q, ()))  # tracker names ending in "::q"
            keys.update(k for k in ("::".join(parts[i:]) for i in range(1, len(parts))) if k in byname)
            c = [a for k in sorted(keys, key=order.get) for a in byname[k]]
        c = [a for a in c if a not in taken]  # objdiff_map owns those addresses
        if len(c) == 1:
            out[n] = c[0]
        elif c:
            out[n] = c
    return out, dem


def compare(ours, oa, ret, ra, symat, sym2addr, rnames):
    """Return (bad word indices, unverified branch count)."""
    bad, unv = [], 0
    lis_regs = set()
    at_target = {}   # word index -> lis registers live on some forward branch into it
    dead = False     # previous word was an unconditional branch/return (fall-through unreachable)
    n = max(len(ours), len(ret)) // 4
    for i in range(n):
        if i in at_target:
            lis_regs = set(at_target[i]) if dead else lis_regs | at_target[i]
        dead = False
        if i * 4 >= len(ours) or i * 4 >= len(ret):
            bad.append(i)
            continue
        w1 = struct.unpack_from(">I", ours, i * 4)[0]
        w2 = struct.unpack_from(">I", ret, i * 4)[0]
        op = w1 >> 26
        rd, ra_ = (w1 >> 21) & 31, (w1 >> 16) & 31
        if op == 16 and not w1 & 3:  # bc: carry the lis state to a forward target
            d = w1 & 0xFFFC
            if d & 0x8000:
                d -= 0x10000
            if d > 0:
                at_target.setdefault(i + d // 4, set()).update(lis_regs)
        elif op == 18 and not w1 & 1:
            dead = True
        elif op == 19 and ((w1 >> 1) & 0x3FF) in (16, 528) and ((w1 >> 21) & 0x14) == 0x14 and not w1 & 1:
            dead = True  # blr / bctr (branch-always)
        if op == 18 and (w2 >> 26) == 18 and (w1 & 3) == (w2 & 3):
            def tgt(w, pc):
                d = w & 0x03FFFFFC
                if d & 0x02000000:
                    d -= 0x04000000
                return d if w & 2 else pc + d
            t1, t2 = tgt(w1, oa + i * 4), tgt(w2, ra + i * 4)
            name = symat.get(t1)
            if name is not None and name in sym2addr and not isinstance(sym2addr[name], list):
                if sym2addr[name] != t2:
                    bad.append(i)
            elif name is None and t1 - oa == t2 - ra:
                pass  # local branch
            elif t1 - oa == t2 - ra:
                pass
            else:
                unv += 1
            continue
        if w1 == w2:
            if op == 15 and ra_ == 0:
                lis_regs.add(rd)
            elif op not in DFORM | DSFORM or op >= 36 and op not in (40, 41, 42, 43, 46, 47, 48, 49, 50, 51, 58):
                lis_regs.discard(rd) if op not in (36, 37, 38, 39, 44, 45, 52, 53, 54, 55, 62) else None
            elif op in DFORM | DSFORM:
                if op in (14, 32, 33, 34, 35, 40, 41, 42, 43, 46, 47, 48, 49, 50, 51, 58):
                    lis_regs.discard(rd) if rd != ra_ else None
            continue
        # Switch jump tables (bctr) are absolute case-label addresses inside the function: equal when both
        # point at the same offset from their own function start.
        if oa <= w1 < oa + len(ours) and ra <= w2 < ra + len(ret) and w1 - oa == w2 - ra:
            continue
        if (w1 & 0xFFFF0000) == (w2 & 0xFFFF0000):
            if op == 15 and ra_ == 0:
                lis_regs.add(rd)
                continue
            if (op in DFORM or op in DSFORM) and ra_ in lis_regs:
                continue
        bad.append(i)
    return bad, unv


NEAR = 10        # closest misses listed in the default summary
CONTEXT = int(os.environ.get("PEDIFF_CONTEXT", "2"))  # unchanged words around each differing run in --diff
MAX_DIFF = int(os.environ.get("PEDIFF_MAX", "30"))  # cap on --diff lines per function


def show_diff(ours, ret, ra, bad):
    """Only the differing words, with CONTEXT words around each run (whole functions cost too many tokens)."""
    rasm = [l for l in subprocess.run([PPCDIS, RETAIL, "0x%08X" % ra], capture_output=True,
                                      text=True).stdout.splitlines() if not l.startswith("#")]
    n = max(len(ours), len(ret)) // 4
    bs = set(bad)
    keep = sorted({j for i in bs for j in range(i - CONTEXT, i + CONTEXT + 1) if 0 <= j < n})
    shown, prev = 0, -1
    for i in keep:
        if shown >= MAX_DIFF:
            print("  ... %d more differing words" % len([b for b in bad if b > prev]))
            break
        if prev >= 0 and i != prev + 1:
            print("  ...")
        w = "%08X" % struct.unpack_from(">I", ours, i * 4)[0] if i * 4 < len(ours) else "--------"
        print("  %s %s  %s" % ("!" if i in bs else " ", w, rasm[i] if i < len(rasm) else ""))
        shown, prev = shown + 1, i
    if os.environ.get("PEDIFF_OURS"):  # ours, disassembled in full: patch our bytes into a scratch copy of retail
        tmp = os.path.join(ROOT, "build", "_pediff_ours.bin")
        img = bytearray(open(RETAIL, "rb").read())
        img[ra - RBASE:ra - RBASE + len(ours)] = ours
        open(tmp, "wb").write(img)
        print("  --- OURS ---")
        for l in subprocess.run([PPCDIS, tmp, "0x%08X" % ra], capture_output=True, text=True).stdout.splitlines()[:len(ours) // 4 + 1]:
            if not l.startswith("#"):
                print("  " + l[10:].split(";")[0].strip())


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    only = None
    if "--fn" in sys.argv:
        only = sys.argv[sys.argv.index("--fn") + 1]
        args.remove(only)
    path = args[0]
    img = Image(path)
    syms = read_map(os.path.splitext(path)[0] + ".map")
    funcs = [s for s in syms if s[2]]
    starts = [s[0] for s in funcs]
    symat = {a: n for a, n, f in syms}
    rows = load_tracker()
    sizes = {int(r[0], 16): int(r[1]) for r in rows[1:]}
    rnames = {int(r[0], 16): r[5] for r in rows[1:]}
    objs = set()
    for line in open(os.path.splitext(path)[0] + ".map", errors="replace"):
        m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}\s+f?\s+(\S+\.obj)\s*$", line)
        if m and ":" not in m.group(2):
            objs.add(m.group(1))
    # Compiler-generated functions (map flag "f i", e.g. ??_G scalar deleting destructors) count only when
    # objdiff_map.txt names them.
    mp = os.path.join(ROOT, "tools", "objdiff_map.txt")
    if os.path.exists(mp):
        objs.update(p[0] for p in (l.split("#")[0].split() for l in open(mp)) if len(p) >= 2)
    sym2addr, dem = resolve([n for _, n, _ in syms], rows)
    rpe = open(RETAIL, "rb").read()
    tot = {"MATCH": 0, "DIFF": 0}
    matched, results = [], []
    seen = {}
    for k, (a, n, _) in enumerate(funcs):
        if n in MULTI:
            i = seen[n] = seen.get(n, -1) + 1
            if i >= len(MULTI[n]):
                continue
            sym2addr[n] = MULTI[n][i]
        elif n not in objs or n not in sym2addr:
            continue
        if only and only not in n and only not in dem.get(n, ""):
            continue
        end = funcs[k + 1][0] if k + 1 < len(funcs) else a + 0x1000
        ours = img.read(a, end - a)
        while ours.endswith(b"\0\0\0\0"):  # alignment padding
            ours = ours[:-4]
        # A function with an EH handler is preceded by (handler, handler data); strip the next one's.
        if len(ours) >= 8 and "Handler" in symat.get(struct.unpack_from(">I", ours, len(ours) - 8)[0], ""):
            ours = ours[:-8]
            while ours.endswith(b"\0\0\0\0"):
                ours = ours[:-4]
        ra = sym2addr[n]
        if isinstance(ra, list):
            ra = [x for x in ra if sizes[x] == len(ours)]
            if len(ra) != 1:
                continue
            ra = ra[0]
        ret = rpe[ra - RBASE:ra - RBASE + sizes[ra]]
        bad, unv = compare(ours, a, ret, ra, symat, sym2addr, rnames)
        st = "MATCH" if not bad and len(ours) == len(ret) else "DIFF"
        tot[st] += 1
        line = "%-5s %08X %4d/%4d  %s%s%s" % (st, ra, len(ours), len(ret), rnames[ra],
                                            "" if st == "MATCH" else "  (%d words differ)" % len(bad),
                                            "  [%d calls unverified]" % unv if unv else "")
        results.append((st, len(bad), line))
        if st == "MATCH":
            matched.append(ra)
        elif "--diff" in sys.argv:
            print(line)
            show_diff(ours, ret, ra, bad)
    # Token budget: by default print only the summary, the closest misses and newly listed matches.
    # --all prints every function; --fn narrows to a name (then everything for it is shown).
    if "--all" in sys.argv or only:
        for _, _, line in results:
            if "--diff" not in sys.argv or line.startswith("MATCH"):
                print(line)
    else:
        near = sorted((r for r in results if r[0] == "DIFF"), key=lambda r: r[1])[:NEAR]
        if near and "--diff" not in sys.argv:
            print("closest misses (--all for every function):")
            for _, _, line in near:
                print(line)
    print("total: %d match, %d diff" % (tot["MATCH"], tot["DIFF"]))
    if "--update" in sys.argv and matched:
        ms = set(matched)
        for r in rows[1:]:
            if int(r[0], 16) in ms:
                r[4] = "matched"
        with open(os.path.join(ROOT, "functions.csv"), "w", newline="") as f:
            csv.writer(f, lineterminator="\n").writerows(rows)
        print("functions.csv: %d marked matched" % len(ms))


if __name__ == "__main__":
    main()
