"""Try XDK cl option combinations on one source file and rank them by objdiff score.

Usage: python -I tools/flagsearch.py src/.../X.cpp [extra cl flags...]
Prints: matched-function count, total differing words, flags (best first).
"""
import concurrent.futures as cf
import itertools
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import xdkenv  # noqa: E402

OPTS = [["-O1", "-O2", "-Ox"], ["", "-Ob1", "-Ob2"], ["", "-Os", "-Ot"], ["", "-Ou"], ["", "-Oy-"]]


def run(src, extra, combo):
    flags = " ".join(x for x in combo if x).split()
    tag = re.sub(r"\W", "_", "".join(combo)) or "none"
    obj = os.path.join(ROOT, "build", "fs", tag + ".obj")
    xdkenv.compile(src, obj, xdkenv.BASE_FLAGS + flags + extra)
    out = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "objdiff.py"), obj],
                         capture_output=True, text=True).stdout
    m = sc = 0
    for line in out.splitlines():
        if line.startswith("MATCH"):
            m += 1
        mm = re.search(r"\((\d+) words", line)
        if mm:
            sc += int(mm.group(1))
    return " ".join(flags), m, sc


def main():
    src, extra = sys.argv[1], sys.argv[2:]
    os.makedirs(os.path.join(ROOT, "build", "fs"), exist_ok=True)
    with cf.ThreadPoolExecutor(8) as ex:
        res = list(ex.map(lambda c: run(src, extra, c), itertools.product(*OPTS)))
    for f, m, sc in sorted(res, key=lambda r: (-r[1], r[2]))[:15]:
        print(m, sc, f)


if __name__ == "__main__":
    main()
