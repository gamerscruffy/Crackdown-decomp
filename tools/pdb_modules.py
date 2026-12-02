"""List every module (object file) in an MSF 7.0 PDB with the procedures it defines (DBI stream + module symbol streams).

Used on Burn's burn_release.pdb to learn the ORIGINAL file layout: which source/obj file owned which function names.
Burn is a different game: treat names as hints for Crackdown, verify against retail.

Usage (from Decomp/):
  python -I tools/pdb_modules.py <pdb> [regex-on-module-or-proc]     # lines: module<TAB>procedure
  python -I tools/pdb_modules.py <pdb> --modules                     # module names + proc counts
"""
import re
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pdb_types import Msf  # noqa: E402

PROCS = (0x1110, 0x110F, 0x1147, 0x1146)


def cs(d, p):
    e = d.index(b"\0", p)
    return d[p:e].decode("latin1"), e + 1


def modules(msf):
    d = msf.stream(3)
    modsize = struct.unpack_from("<i", d, 24)[0]
    p, end = 64, 64 + modsize
    while p < end:
        symsize = struct.unpack_from("<I", d, p + 36)[0]
        stream = struct.unpack_from("<h", d, p + 34)[0]
        name, q = cs(d, p + 64)
        obj, q = cs(d, q)
        p = (q + 3) & ~3
        yield name, obj, stream, symsize


def procs(msf, stream, symsize):
    if stream < 0 or symsize <= 4:
        return
    d = msf.stream(stream)
    p, end = 4, symsize
    while p + 4 <= end:
        ln, ty = struct.unpack_from("<HH", d, p)
        if ty in PROCS:
            name, _ = cs(d, p + 4 + 35)
            yield name
        p += 2 + ln


def main():
    msf = Msf(sys.argv[1])
    arg = sys.argv[2] if len(sys.argv) > 2 else None
    for name, obj, stream, symsize in modules(msf):
        pr = list(procs(msf, stream, symsize))
        if arg == "--modules":
            print("%s\t%d" % (name, len(pr)))
            continue
        for pn in pr:
            line = "%s\t%s" % (name, pn)
            if not arg or re.search(arg, line, re.I):
                print(line)


if __name__ == "__main__":
    main()
