"""Collect every source-file path string from the dumped builds and the prototype spew logs.

Usage (from Decomp/): python -I tools/collect_source_paths.py > source_paths.txt
Output: one line per unique lower-cased path, tab, the files it was seen in.
"""
import collections
import glob
import re

BS = b"\x5c"  # backslash
PAT = re.compile(
    rb"(?i)[a-z]:" + BS + BS + rb"(?:rtw|burn)" + BS + BS + rb"[\x21-\x7e ]{3,200}?\.(?:cpp|h|inl|c)\b"
    rb"|(?:[A-Za-z0-9_.]+[" + BS + BS + rb"/])+[A-Za-z0-9_]+\.(?:cpp|h|inl|c)\b")

paths = collections.defaultdict(set)
files = glob.glob("orig/**/*.pe", recursive=True) + glob.glob("orig/proto_2007-04-30/meta/logfiles/*.txt")
for fn in files:
    d = open(fn, "rb").read()
    if fn.endswith(".txt") and d[1:2] == b"\0":
        d = d.decode("utf-16-le", "ignore").encode("latin1", "ignore")
    src = fn.replace("\\", "/").split("orig/", 1)[-1]
    for m in PAT.findall(d):
        paths[m.decode("latin1").replace("/", "\\").lower()].add(src)

for p in sorted(paths):
    print(p + "\t" + ",".join(sorted(paths[p])))
