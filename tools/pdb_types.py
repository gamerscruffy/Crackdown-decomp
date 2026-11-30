"""Dump class/struct/union/enum layouts from an MSF 7.0 PDB's type stream (TPI), as C-like text with offsets.

Used on Burn's burn_release.pdb (cut CD2-based game with CD1 leftovers) for names, layouts and method signatures.
Burn is a different game and compiler: treat every layout as a hint to verify against the retail code.

Usage (from Decomp/):
  python -I tools/pdb_types.py <pdb> --list [regex]       # name<TAB>size of every defined UDT matching regex
  python -I tools/pdb_types.py <pdb> <regex> [...]        # full layouts of matching UDTs (regex on full name)
"""
import re
import struct
import sys

PRIM = {0x00: "<none>", 0x03: "void", 0x08: "HRESULT", 0x10: "signed char", 0x20: "unsigned char",
        0x68: "__int8", 0x69: "unsigned __int8", 0x70: "char", 0x71: "wchar_t", 0x7a: "char16_t",
        0x7b: "char32_t", 0x11: "short", 0x21: "unsigned short", 0x72: "__int16", 0x73: "unsigned __int16",
        0x12: "long", 0x22: "unsigned long", 0x74: "int", 0x75: "unsigned int", 0x13: "__int64",
        0x23: "unsigned __int64", 0x76: "__int64", 0x77: "unsigned __int64", 0x40: "float", 0x41: "double",
        0x42: "long double", 0x30: "bool", 0x31: "bool16", 0x32: "bool32", 0x33: "bool64"}
NUMSIZE = {0x8000: ("b", 1), 0x8001: ("h", 2), 0x8002: ("H", 2), 0x8003: ("i", 4), 0x8004: ("I", 4),
           0x8009: ("q", 8), 0x800a: ("Q", 8)}
ACCESS = {1: "private", 2: "protected", 3: "public"}


class Msf:
    def __init__(self, path):
        self.f = open(path, "rb")
        sb = self.f.read(56)
        assert sb.startswith(b"Microsoft C/C++ MSF 7.00"), "not an MSF 7.0 PDB"
        self.bs, _, _, dirbytes, _, bmap = struct.unpack_from("<6I", sb, 32)
        ndir = -(-dirbytes // self.bs)
        dblocks = struct.unpack("<%dI" % ndir, self.read_block(bmap)[:4 * ndir])
        d = b"".join(self.read_block(b) for b in dblocks)[:dirbytes]
        n = struct.unpack_from("<I", d)[0]
        sizes = struct.unpack_from("<%dI" % n, d, 4)
        pos, self.streams = 4 + 4 * n, []
        for s in sizes:
            s = 0 if s == 0xffffffff else s
            k = -(-s // self.bs)
            self.streams.append((s, struct.unpack_from("<%dI" % k, d, pos)))
            pos += 4 * k

    def read_block(self, b):
        self.f.seek(b * self.bs)
        return self.f.read(self.bs)

    def stream(self, i):
        size, blocks = self.streams[i]
        return b"".join(self.read_block(b) for b in blocks)[:size]


def numeric(d, p):
    v = struct.unpack_from("<H", d, p)[0]
    if v < 0x8000:
        return v, p + 2
    fmt, n = NUMSIZE[v]
    return struct.unpack_from("<" + fmt, d, p + 2)[0], p + 2 + n


def cstr(d, p):
    e = d.index(b"\0", p)
    return d[p:e].decode("latin1"), e + 1


class Types:
    def __init__(self, tpi):
        ver, hsz, self.begin, end = struct.unpack_from("<4I", tpi)
        self.recs = {}
        p, ti = hsz, self.begin
        while ti < end and p < len(tpi):
            ln, kind = struct.unpack_from("<HH", tpi, p)
            self.recs[ti] = (kind, tpi[p + 4:p + 2 + ln])
            p += 2 + ln
            ti += 1
        self.byname = {}
        for ti, (kind, d) in self.recs.items():
            if kind in (0x1504, 0x1505, 0x1506, 0x1507):
                u = self.udt(ti)
                if not u["fwd"]:
                    self.byname.setdefault(u["name"], ti)

    def udt(self, ti):
        kind, d = self.recs[ti]
        if kind == 0x1507:
            cnt, prop, utype, field = struct.unpack_from("<HHII", d)
            name, _ = cstr(d, 12)
            return dict(kind="enum", name=name, prop=prop, field=field, size=None, utype=utype, fwd=bool(prop & 0x80))
        if kind == 0x1506:
            cnt, prop, field = struct.unpack_from("<HHI", d)
            size, p = numeric(d, 8)
        else:
            cnt, prop, field, derived, vshape = struct.unpack_from("<HHIII", d)
            size, p = numeric(d, 16)
        name, _ = cstr(d, p)
        k = {0x1504: "class", 0x1505: "struct", 0x1506: "union"}[kind]
        return dict(kind=k, name=name, prop=prop, field=field, size=size, fwd=bool(prop & 0x80))

    def name(self, ti, inner=""):
        if ti < 0x1000:
            base = PRIM.get(ti & 0xff, "prim_%x" % (ti & 0xff))
            return base + (" *" if (ti >> 8) & 7 else "") + inner
        kind, d = self.recs.get(ti, (None, b""))
        if kind in (0x1504, 0x1505, 0x1506, 0x1507):
            return self.udt(ti)["name"] + inner
        if kind == 0x1001:
            t, attr = struct.unpack_from("<IH", d)
            q = ("const " if attr & 1 else "") + ("volatile " if attr & 2 else "")
            return q + self.name(t, inner)
        if kind == 0x1002:
            t, attr = struct.unpack_from("<II", d)
            mode = (attr >> 5) & 7
            sym = {0: "*", 1: "&", 2: "::*", 3: "::*", 4: "&&"}.get(mode, "*")
            if attr & 0x400:
                sym += " const"
            return self.name(t, " " + sym + inner.lstrip() if inner else " " + sym)
        if kind == 0x1503:
            t, idx = struct.unpack_from("<II", d)
            size, _ = numeric(d, 8)
            esz = self.sizeof(t)
            n = size // esz if esz else size
            return self.name(t, "%s[%d]" % (inner, n))
        if kind == 0x1205:
            t, ln, pos = struct.unpack_from("<IBB", d)
            return self.name(t, inner) + " : %d /*bit %d*/" % (ln, pos)
        if kind in (0x1008, 0x1009):
            return self.sig(ti, "(*%s)" % inner.strip() if inner else "(*)")
        return "type_%x%s" % (ti, inner)

    def sizeof(self, ti):
        if ti < 0x1000:
            if (ti >> 8) & 7:
                return 4
            b = ti & 0xff
            return {0x03: 0, 0x10: 1, 0x20: 1, 0x68: 1, 0x69: 1, 0x70: 1, 0x30: 1, 0x11: 2, 0x21: 2, 0x72: 2,
                    0x73: 2, 0x71: 2, 0x40: 4, 0x41: 8, 0x13: 8, 0x23: 8, 0x76: 8, 0x77: 8}.get(b, 4)
        kind, d = self.recs[ti]
        if kind in (0x1504, 0x1505, 0x1506):
            u = self.udt(ti)
            if u["fwd"] and u["name"] in self.byname:
                return self.udt(self.byname[u["name"]])["size"]
            return u["size"]
        if kind == 0x1001:
            return self.sizeof(struct.unpack_from("<I", d)[0])
        if kind == 0x1503:
            return numeric(d, 8)[0]
        if kind == 0x1507:
            return self.sizeof(struct.unpack_from("<I", d, 4)[0])
        return 4

    def args(self, ti):
        kind, d = self.recs[ti]
        n = struct.unpack_from("<I", d)[0]
        return [self.name(t) for t in struct.unpack_from("<%dI" % n, d, 4)]

    def sig(self, ti, name):
        kind, d = self.recs[ti]
        if kind == 0x1009:
            rv, cls, this, cc, attr, pc, al, adj = struct.unpack_from("<IIIBBHIi", d)
            tail = "" if this else " /*static*/"
        else:
            rv, cc, attr, pc, al = struct.unpack_from("<IBBHI", d)
            tail = ""
        return "%s %s(%s)%s" % (self.name(rv), name, ", ".join(self.args(al)), tail)

    def fields(self, ti):
        out = []
        while ti:
            kind, d = self.recs[ti]
            p, ti = 0, 0
            while p < len(d):
                if d[p] >= 0xf0:
                    p += d[p] & 0xf
                    continue
                k = struct.unpack_from("<H", d, p)[0]
                p += 2
                if k == 0x150d:
                    attr, t = struct.unpack_from("<HI", d, p)
                    off, p = numeric(d, p + 6)
                    nm, p = cstr(d, p)
                    out.append(("member", off, self.name(t, " " + nm), attr))
                elif k == 0x150e:
                    attr, t = struct.unpack_from("<HI", d, p)
                    nm, p = cstr(d, p + 6)
                    out.append(("static", None, "static " + self.name(t, " " + nm), attr))
                elif k == 0x1400:
                    attr, t = struct.unpack_from("<HI", d, p)
                    off, p = numeric(d, p + 6)
                    out.append(("base", off, self.name(t), attr))
                elif k in (0x1401, 0x1402):
                    attr, t, vbp = struct.unpack_from("<HII", d, p)
                    _, p = numeric(d, p + 10)
                    _, p = numeric(d, p)
                    out.append(("vbase", None, "virtual " + self.name(t), attr))
                elif k == 0x1409:
                    _, t = struct.unpack_from("<HI", d, p)
                    p += 6
                    out.append(("vfptr", None, "vfptr", 0))
                elif k == 0x1511:
                    attr, t = struct.unpack_from("<HI", d, p)
                    p += 6
                    mp = (attr >> 2) & 7
                    if mp in (4, 6):
                        p += 4
                    nm, p = cstr(d, p)
                    out.append(("method", None, self.method(t, nm, attr), attr))
                elif k == 0x150f:
                    cnt, ml = struct.unpack_from("<HI", d, p)
                    nm, p = cstr(d, p + 6)
                    md = self.recs[ml][1]
                    q = 0
                    for _ in range(cnt):
                        attr, _, t = struct.unpack_from("<HHI", md, q)
                        q += 8 + (4 if ((attr >> 2) & 7) in (4, 6) else 0)
                        out.append(("method", None, self.method(t, nm, attr), attr))
                elif k == 0x1510:
                    _, t = struct.unpack_from("<HI", d, p)
                    nm, p = cstr(d, p + 6)
                    out.append(("nested", None, "typedef %s %s" % (self.name(t), nm), 0))
                elif k == 0x1502:
                    attr = struct.unpack_from("<H", d, p)[0]
                    v, p = numeric(d, p + 2)
                    nm, p = cstr(d, p)
                    out.append(("enumerator", v, nm, attr))
                elif k == 0x1404:
                    _, ti = struct.unpack_from("<HI", d, p)
                    p += 6
                else:
                    out.append(("?", None, "unknown leaf 0x%x" % k, 0))
                    break
        return out

    def method(self, t, nm, attr):
        mp = (attr >> 2) & 7
        pre = {1: "virtual ", 2: "static ", 4: "virtual /*intro*/ ", 5: "virtual /*pure*/ ",
               6: "virtual /*intro pure*/ "}.get(mp, "")
        return pre + self.sig(t, nm)

    def dump(self, ti):
        u = self.udt(ti)
        lines = []
        if u["kind"] == "enum":
            lines.append("enum %s : %s {" % (u["name"], self.name(u["utype"])))
            for _, v, nm, _ in self.fields(u["field"]):
                lines.append("    %s = %d," % (nm, v))
            lines.append("};")
            return "\n".join(lines)
        flds = self.fields(u["field"])
        bases = ["%s %s /*+0x%x*/" % (ACCESS.get(a & 3, ""), n, o) for k, o, n, a in flds if k == "base"]
        bases += ["%s %s" % (ACCESS.get(a & 3, ""), n) for k, o, n, a in flds if k == "vbase"]
        lines.append("%s %s%s { // size 0x%x" % (u["kind"], u["name"], " : " + ", ".join(bases) if bases else "",
                                                 u["size"]))
        for k, o, n, a in flds:
            if k == "member":
                lines.append("    /*0x%04x*/ %s;" % (o, n))
            elif k in ("static", "method", "nested", "vfptr", "?"):
                lines.append("    %s; // %s" % (n, ACCESS.get(a & 3, "")) if k != "vfptr" else "    // has vfptr")
        lines.append("};")
        return "\n".join(lines)


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    t = Types(Msf(sys.argv[1]).stream(2))
    if sys.argv[2] == "--list":
        rx = re.compile(sys.argv[3] if len(sys.argv) > 3 else "")
        for nm, ti in sorted(t.byname.items()):
            if rx.search(nm):
                print("%s\t%s" % (nm, t.udt(ti)["size"]))
        return
    for pat in sys.argv[2:]:
        rx = re.compile(pat)
        for nm, ti in sorted(t.byname.items()):
            if rx.search(nm):
                print(t.dump(ti))
                print()


if __name__ == "__main__":
    main()
