"""Byte-compare functions in XDK (Xenon cl 14.00.4404) COFF objects against retail default.pe.

Each function symbol in an .obj is mapped to a retail address by name (functions.csv), then its bytes are
compared with the relocated fields masked on both sides: REL24 branch targets (low 26 bits minus AA/LK),
REFHI/REFLO/ADDR16 halves (low 16 bits) and ADDR32 words. A masked match whose relocation targets also agree
(where both targets are known by name) is reported as MATCH.

Usage:
  python -I tools/objdiff.py build/obj/*.obj            # summary per function
  python -I tools/objdiff.py X.obj --fn Create --diff   # side-by-side asm of non-matching functions
  python -I tools/objdiff.py ... --update               # set status=matched in functions.csv for MATCHes
Name mapping: exact demangled qualified name, then `tools/objdiff_map.txt` (lines "mangled_symbol 0xADDR")
for overloads and templates.
"""
import csv
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
PE = os.path.join(ROOT, "orig", "default.pe")
BASE = 0x82000000

# IMAGE_REL_PPC_* (winnt.h)
R_ABSOLUTE, R_ADDR64, R_ADDR32, R_ADDR24, R_ADDR16, R_ADDR14 = 0, 1, 2, 3, 4, 5
R_REL24, R_REL14, R_TOCREL16, R_TOCREL14, R_ADDR32NB, R_SECREL = 6, 7, 8, 9, 0xA, 0xB
R_SECTION, R_IFGLUE, R_IMGLUE, R_SECREL16, R_REFHI, R_REFLO, R_PAIR = 0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12


def parse_coff(path):
    d = open(path, "rb").read()
    mach, nsec, _, symoff, nsym, opt, _ = struct.unpack_from("<HHIIIHH", d, 0)
    strtab = symoff + nsym * 18
    secs = []
    for i in range(nsec):
        o = 20 + opt + i * 40
        name = d[o:o + 8].rstrip(b"\0").decode("latin1")
        vsz, va, rsz, rptr, relptr, _, nrel, _, ch = struct.unpack_from("<IIIIIIHHI", d, o + 8)
        if name.startswith("/"):
            so = strtab + int(name[1:])
            name = d[so:d.index(b"\0", so)].decode("latin1")
        if ch & 0x01000000 and nrel == 0xFFFF:  # IMAGE_SCN_LNK_NRELOC_OVFL
            nrel = struct.unpack_from("<I", d, relptr)[0]
            relptr += 10
        rels = []
        for r in range(nrel):
            va_, si, ty = struct.unpack_from("<IIH", d, relptr + r * 10)
            rels.append((va_, si, ty))
        secs.append(dict(name=name, data=d[rptr:rptr + rsz] if rptr else b"", rels=rels, ch=ch))
    syms = {}
    i = 0
    while i < nsym:
        o = symoff + i * 18
        raw = d[o:o + 8]
        if raw[:4] == b"\0\0\0\0":
            so = strtab + struct.unpack_from("<I", raw, 4)[0]
            name = d[so:d.index(b"\0", so)].decode("latin1")
        else:
            name = raw.rstrip(b"\0").decode("latin1")
        val, sec, typ, cls, naux = struct.unpack_from("<IhHBB", d, o + 8)
        syms[i] = dict(name=name, value=val, sec=sec, type=typ, cls=cls)
        i += 1 + naux
    return secs, syms


def functions(path):
    """Yield (symbol, code bytes, [(offset, type, target symbol name)])."""
    secs, syms = parse_coff(path)
    bysec = {}
    for s in syms.values():
        if s["sec"] > 0 and (s["type"] & 0xF0) == 0x20 and s["cls"] in (2, 3):
            bysec.setdefault(s["sec"], []).append(s)
    for si, fl in bysec.items():
        sec = secs[si - 1]
        if not sec["ch"] & 0x20:  # IMAGE_SCN_CNT_CODE
            continue
        fl.sort(key=lambda s: s["value"])
        for k, s in enumerate(fl):
            end = fl[k + 1]["value"] if k + 1 < len(fl) else len(sec["data"])
            rels = [(o - s["value"], t, syms[x]["name"] if x in syms else "?")
                    for o, x, t in sec["rels"] if s["value"] <= o < end and t != R_PAIR]
            yield s["name"], sec["data"][s["value"]:end], rels


def mask_word(w, ty):
    if ty == R_REL24 or ty == R_ADDR24:
        return w & 0xFC000003
    if ty in (R_REL14, R_ADDR14):
        return w & 0xFFFF0003
    if ty in (R_REFHI, R_REFLO, R_ADDR16, R_TOCREL16, R_SECREL16):
        return w & 0xFFFF0000
    if ty in (R_ADDR32, R_ADDR32NB, R_SECREL):
        return 0
    return w


def undname(names):
    if not names:
        return {}
    import glob  # the XDK has no undname.exe; the host VS BuildTools one demangles the same scheme
    exe = sorted(glob.glob(r"C:\Program Files*\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\HostX64\x86\undname.exe"))[-1]
    out = ""
    for i in range(0, len(names), 40):  # 0x1000 = UNDNAME_NAME_ONLY; small batches stay under 32k chars
        out += subprocess.run([exe, "0x1000"] + names[i:i + 40], capture_output=True, text=True).stdout
    res = {}
    for line in out.splitlines():
        m = re.match(r'Undecoration of :- "(.*)"', line)
        if m:
            cur = m.group(1)
        m = re.match(r'is :- "(.*)"', line)
        if m:
            res[cur] = m.group(1)
    return res


def load_tracker():
    with open(os.path.join(ROOT, "functions.csv"), newline="") as f:
        r = list(csv.reader(f))
    return r


def norm(n):
    n = re.sub(r"\(.*\)$", "", n).replace(" ", "")
    return n


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    flags = [a for a in sys.argv[1:] if a.startswith("--")]
    only = None
    if "--fn" in sys.argv:
        only = sys.argv[sys.argv.index("--fn") + 1]
        args.remove(only)
    pe = open(PE, "rb").read()
    rows = load_tracker()
    byname = {}
    sizes = {}
    names = {}
    for r in rows[1:]:
        a = int(r[0], 16)
        sizes[a] = int(r[1])
        names[a] = r[5]
        byname.setdefault(norm(r[5]), []).append(a)
    manual = {}
    mp = os.path.join(ROOT, "tools", "objdiff_map.txt")
    if os.path.exists(mp):
        for line in open(mp):
            p = line.split("#")[0].split()
            if len(p) >= 2:
                manual[p[0]] = int(p[1], 16)
    objs = [(o, list(functions(o))) for o in args]
    allnames = sorted({n for _, fl in objs for n, _, _ in fl})
    dem = undname(allnames)
    sym2addr = {}
    for n in allnames:
        if n in manual:
            sym2addr[n] = manual[n]
            continue
        q = norm(dem.get(n, n)).replace("`scalardeletingdestructor'", "`scalar deleting destructor'")
        cands = byname.get(q, [])
        if not cands and "::" in q:  # namespace in obj but not in tracker, or vice versa
            cands = [a for k, v in byname.items() if k.endswith("::" + q) or q.endswith("::" + k) for a in v]
        if len(cands) == 1:
            sym2addr[n] = cands[0]
        elif len(cands) > 1:
            sym2addr[n] = cands  # resolve by size/bytes below
    matched = []
    total = {"MATCH": 0, "DIFF": 0}
    for o, fl in objs:
        for n, code, rels in fl:
            a = sym2addr.get(n)
            if a is None:
                continue
            if isinstance(a, list):
                a = [x for x in a if sizes[x] == len(code)]
                if len(a) != 1:
                    continue
                a = a[0]
            if only and only not in n and only not in dem.get(n, ""):
                continue
            ret = pe[a - BASE:a - BASE + sizes[a]]
            rm = {off: ty for off, ty, _ in rels}
            nw = max(len(code), len(ret)) // 4
            bad = []
            for i in range(nw):
                w1 = struct.unpack_from(">I", code, i * 4)[0] if i * 4 < len(code) else None
                w2 = struct.unpack_from(">I", ret, i * 4)[0] if i * 4 < len(ret) else None
                ty = rm.get(i * 4, rm.get(i * 4 + 2))
                if w1 is None or w2 is None or mask_word(w1, ty) != mask_word(w2, ty):
                    bad.append(i)
            # relocation targets that are named functions must land on the right retail address
            tbad = []
            for off, ty, tgt in rels:
                if ty != R_REL24 or tgt not in sym2addr or isinstance(sym2addr[tgt], list):
                    continue
                if off + 4 > len(ret):
                    continue
                w = struct.unpack_from(">I", ret, off)[0]
                disp = w & 0x03FFFFFC
                if disp & 0x02000000:
                    disp -= 0x04000000
                if a + off + disp != sym2addr[tgt]:
                    tbad.append((off, tgt, a + off + disp))
            st = "MATCH" if not bad and not tbad and len(code) == len(ret) else "DIFF"
            total[st] += 1
            print("%-5s %08X %4d/%4d  %s%s" % (st, a, len(code), len(ret), names[a],
                                             "" if st == "MATCH" else "  (%d words differ%s)" % (
                                                 len(bad), ", %d call targets" % len(tbad) if tbad else "")))
            if st == "MATCH":
                matched.append(a)
            elif "--diff" in flags:
                show_diff(code, ret, rm, bad, a)
    print("total: %d match, %d diff" % (total["MATCH"], total["DIFF"]))
    if "--update" in flags and matched:
        ms = set(matched)
        for r in rows[1:]:
            if int(r[0], 16) in ms:
                r[4] = "matched"
        with open(os.path.join(ROOT, "functions.csv"), "w", newline="") as f:
            csv.writer(f, lineterminator="\n").writerows(rows)
        print("functions.csv: %d marked matched" % len(ms))


def show_diff(code, ret, rm, bad, a):
    exe = os.path.join(ROOT, "tools", "ppcdis", "target", "release", "ppcdis.exe")
    rasm = subprocess.run([exe, PE, "0x%08X" % a], capture_output=True, text=True).stdout.splitlines()
    rasm = [l for l in rasm if not l.startswith("#")]
    tmp = os.path.join(ROOT, "build", "_objdiff_tmp.bin")
    # disassemble ours by placing the bytes at the retail address in a scratch copy is costly; show words
    bs = set(bad)
    for i in range(max(len(code), len(ret)) // 4):
        w1 = "%08X" % struct.unpack_from(">I", code, i * 4)[0] if i * 4 < len(code) else "--------"
        r = rasm[i] if i < len(rasm) else ""
        print("  %s %s  %s" % ("!" if i in bs else " ", w1, r))


if __name__ == "__main__":
    main()
