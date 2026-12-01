"""Disassemble our linked build of a function (build/cd.pe), to compare with retail's ppcdis listing.

Usage: python -I tools/ourasm.py <mangled-name substring> [first-line last-line]
Picks the first function symbol (map flag 'f') from one of our objects whose name contains the substring.
"""
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pediff import Image  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
PPCDIS = os.path.join(ROOT, "tools", "ppcdis", "target", "release", "ppcdis.exe")


def flatten():
    """ppcdis reads file offset = VA - 0x82000000; the linker's .pe is not laid out that way."""
    img = Image(os.path.join(ROOT, "build", "cd.pe"))
    end = max(s + sz for s, sz, _ in img.secs)
    buf = bytearray(end - img.base)
    hdr = open(os.path.join(ROOT, "build", "cd.pe"), "rb").read(0x1000)
    buf[:len(hdr)] = hdr
    for s, sz, data in img.secs:
        buf[s - img.base:s - img.base + len(data)] = data
    path = os.path.join(ROOT, "build", "cd.flat")
    open(path, "wb").write(bytes(buf))
    return path


def size_of(va):
    """Distance to the next function symbol in the map, minus trailing zero padding."""
    nxt = None
    for line in open(os.path.join(ROOT, "build", "cd.map"), errors="replace"):
        m = re.match(r"\s*0003:[0-9a-f]{8}\s+\S+\s+([0-9a-f]{8})\s+f\s", line)
        if m:
            a = int(m.group(1), 16)
            if a > va and (nxt is None or a < nxt):
                nxt = a
    img = Image(os.path.join(ROOT, "build", "cd.pe"))
    b = img.read(va, (nxt or va + 0x400) - va)
    while b.endswith(bytes(4)):
        b = b[:-4]
    return len(b)


def main():
    pat = sys.argv[1]
    for line in open(os.path.join(ROOT, "build", "cd.map"), errors="replace"):
        m = re.match(r"\s*0003:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s+(?:i\s+)?(\S+\.obj)\s*$", line)
        if m and pat in m.group(1) and ":" not in m.group(3):
            print("# %s @ %s (%s)" % (m.group(1), m.group(2), m.group(3)))
            flat = flatten()
            va = int(m.group(2), 16)
            n = size_of(va)
            out = subprocess.run([PPCDIS, flat, "0x" + m.group(2), str(n // 4)],
                                 capture_output=True, text=True).stdout.splitlines()
            out = [l for l in out if not l.startswith("#")]
            if len(sys.argv) > 3:
                out = out[int(sys.argv[2]) - 1:int(sys.argv[3])]
            print("\n".join(out))
            return
    print("no function symbol matches", pat)


if __name__ == "__main__":
    main()
