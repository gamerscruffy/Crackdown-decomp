"""Summarize a long tool log (Ghidra headless, sleigh, builds) into a few lines.

Script output (`... (GhidraScript)` lines, our STATS/ExportDecomp lines) is kept verbatim. ERROR/WARN/Exception
lines are grouped after normalizing addresses and numbers, with a count and one example. Java stack frames and
everything else are dropped. Always read logs through this, never whole.

Usage: python -I tools/logsum.py <log> [max groups=20]
"""
import re
import sys
from collections import OrderedDict

NUM = re.compile(r"\b(0x)?[0-9a-fA-F]{6,}\b|\b\d+\b")


def main():
    path = sys.argv[1]
    limit = int(sys.argv[2]) if len(sys.argv) > 2 else 20
    keep, groups, total = [], OrderedDict(), 0
    for line in open(path, encoding="utf-8", errors="replace"):
        total += 1
        line = line.rstrip()
        if line.startswith("\tat ") or not line.strip():
            continue
        if "(GhidraScript)" in line or line.startswith(("STATS", "ExportDecomp", "REPORT")) or "REPORT:" in line:
            keep.append(re.sub(r"\s+\(GhidraScript\)\s*$", "", line))
            continue
        if re.search(r"\b(ERROR|WARN|SEVERE|Exception|Error)\b", line):
            key = NUM.sub("#", line)[:160]
            g = groups.setdefault(key, [0, line[:200]])
            g[0] += 1
    print("# %s: %d lines" % (path, total))
    for k in keep:
        print(k)
    for n, (key, (cnt, ex)) in enumerate(sorted(groups.items(), key=lambda x: -x[1][0])):
        if n == limit:
            print("... %d more groups" % (len(groups) - limit))
            break
        print("%6dx %s" % (cnt, ex))


if __name__ == "__main__":
    main()
