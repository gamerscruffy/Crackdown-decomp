"""Map a class's STL/template COMDATs in build/cd.map to retail addresses without dumping mangled names.

List:  python -I tools/comdat_map.py <Substring>
    prints one numbered line per linked function symbol containing <Substring>:
    "N  short-name  our-address  ...tail" (tail = last mangled chars, enough to tell overloads apart).
Add:   python -I tools/comdat_map.py <Substring> N=ADDR [N=ADDR ...]
    appends "mangled ADDR" lines to tools/objdiff_map.txt. ADDR must be a functions.csv row
    (pediff.py raises KeyError otherwise), so rows without one are refused.
Run after a build (needs build/cd.map).
"""
import csv
import os
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
TAIL = 24


def short(mangled):
    """?insert@?$_Tree@... -> _Tree::insert; ??1?$_Tree@... -> _Tree::~; ??_E/??__E kept as the special prefix."""
    special = {"??0": "ctor", "??1": "~"}
    if mangled[:3] in special:
        member, rest = special[mangled[:3]], mangled[3:]
    elif mangled.startswith("??"):
        member, rest = mangled[:mangled.find("@")], ""
    else:
        member, _, rest = mangled[1:].partition("@")
    owner = rest[2:].split("@", 1)[0] if rest.startswith("?$") else rest.split("@", 1)[0]
    return "%s::%s" % (owner, member) if owner else member


def symbols(sub):
    out, seen = [], set()
    with open(os.path.join(ROOT, "build", "cd.map"), errors="replace") as f:
        for ln in f:
            p = ln.split()
            if len(p) < 3 or sub not in p[1] or not p[1].startswith("?") or p[1] in seen:
                continue
            if p[1].startswith("??_C@") or p[1].startswith("??_7"):  # string literals, vtables
                continue
            seen.add(p[1])
            out.append((p[1], p[2]))
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    syms = symbols(sys.argv[1])
    adds = [a.split("=") for a in sys.argv[2:]]
    if not adds:
        for i, (m, addr) in enumerate(syms):
            print("%3d  %-28s %s  ...%s" % (i, short(m), addr, m[-TAIL:]))
        return
    with open(os.path.join(ROOT, "functions.csv"), newline="") as f:
        rows = {int(r[0], 16) for r in list(csv.reader(f))[1:]}
    lines = []
    for n, addr in adds:
        if int(addr, 16) not in rows:
            print("skip %s: %s has no functions.csv row" % (n, addr.upper()))
            continue
        m = syms[int(n)][0]
        lines.append("%s %s" % (m, addr.upper()))
        print("add  %s -> %s" % (short(m), addr.upper()))
    if lines:
        with open(os.path.join(ROOT, "tools", "objdiff_map.txt"), "a") as f:
            f.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
