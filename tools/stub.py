"""Stub generator: for each ADDR[=Name], prints a `// retail ADDR` block with the condensed Ghidra C as a comment,
ready to paste into the module .cpp and rewrite. Saves the fn.py-then-retype round trip for small functions.
Usage: python -I tools/stub.py 0xADDR[=Name] ... > work/stub.txt   (then read only the part you need)"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fn import condense, ROOT
for q in sys.argv[1:]:
    a, _, name = q.partition("=")
    s = int(a, 16)
    p = os.path.join(ROOT, "ghidra", "decomp", "%04X" % (s >> 16), "%08X.c" % s)
    print("// retail %08X%s" % (s, " " + name if name else ""))
    if os.path.exists(p):
        for ln in condense(open(p, encoding="utf-8").read(), False).splitlines():
            print("// " + ln)
    else:
        print("// (no Ghidra export: use fn.py --asm)")
    print()
