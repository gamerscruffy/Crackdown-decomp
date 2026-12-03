"""Compact module planner: todo functions in an address range, one line each (addr size name/hints).
Usage: python -I tools/todo.py 0xLO 0xHI [--all]   (default: status todo only; --all adds functional)"""
import csv, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
want = ("todo", "functional") if "--all" in sys.argv else ("todo",)
hints = {}
try:
    with open(os.path.join(ROOT, "work", "protomap.csv"), newline="") as f:
        r = list(csv.reader(f))
    for x in r[1:]:
        hints[int(x[0], 16)] = x[-1][:60]
except OSError:
    pass
n = 0
with open(os.path.join(ROOT, "functions.csv"), newline="") as f:
    for x in list(csv.reader(f))[1:]:
        a = int(x[0], 16)
        if lo <= a <= hi and x[4] in want:
            n += 1
            print("%08X %5s %s %s" % (a, x[1], x[4][0], hints.get(a, "") if x[5].startswith("sub_") else x[5]))
print("%d functions" % n)
