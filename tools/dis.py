"""Compact retail disassembly for decompiling: ppcdis output with the noise taken out.

    python -I tools/dis.py 0xADDR [N]   [--calls] [--raw]

Prints one function (N instructions, default: its size from functions.csv, else 64). Per line: the low 16 address
bits, the instruction and ppcdis's comment, with callees named from functions.csv (template arguments shortened).
Dropped: raw instruction bytes, zero padding, and the standard prologue/epilogue (mflr/stw r12/std/stfd/stwu,
calls to the __savegprlr/__restgprlr helpers, and the matching restore before blr), folded to one line each.
--calls prints only calls, strings and data references. --raw prints ppcdis output unchanged.
"""
import csv
import os
import re
import subprocess
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
EXE = os.path.join(ROOT, "tools", "ppcdis", "target", "release", "ppcdis.exe")
PE = os.path.join(ROOT, "orig", "default.pe")
SAVEREST = (0x82ABDEE0, 0x82ABDF84)  # __savegprlr_14.. (82ABDEE0) and __restgprlr_14.. (82ABDF30), retail

LINE = re.compile(r"^([0-9A-F]{8}): ([0-9a-f]{8})  (.*)$")
TARGET = re.compile(r"(?:-> sub_|;\s*loc_|^)([0-9A-F]{8})")
PROLOGUE = re.compile(r"^(mflr r12|stw r12, -0x8\(r1\)|std r(1[4-9]|2\d|3[01]), -0x[0-9a-f]+\(r1\)"
                      r"|stfd f(1[4-9]|2\d|3[01]), -0x[0-9a-f]+\(r1\))$")
EPILOGUE = re.compile(r"^(lwz r12, -0x8\(r1\)|mtlr r12|ld r(1[4-9]|2\d|3[01]), -0x[0-9a-f]+\(r1\)"
                      r"|lfd f(1[4-9]|2\d|3[01]), -0x[0-9a-f]+\(r1\)|addi r1, r1, 0x[0-9a-f]+)$")


def short_name(name):
    out, depth = [], 0
    for ch in name:
        if ch == "<":
            if depth == 0:
                out.append("<...>")
            depth += 1
        elif ch == ">" and depth:
            depth -= 1
        elif depth == 0:
            out.append(ch)
    return "".join(out)


def load_names():
    with open(os.path.join(ROOT, "functions.csv"), newline="") as f:
        r = list(csv.reader(f))[1:]
    return {int(x[0], 16): (short_name(x[5]), int(x[1])) for x in r}


def is_helper(text):
    m = TARGET.search(text)
    return bool(m) and SAVEREST[0] <= int(m.group(1), 16) < SAVEREST[1] and text.split()[0] in ("bl", "b")


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    flags = set(a for a in sys.argv[1:] if a.startswith("--"))
    if not args:
        sys.exit(__doc__)
    addr = int(args[0], 16)
    names = load_names()
    count = int(args[1]) if len(args) > 1 else (names[addr][1] // 4 if addr in names else 64)
    out = subprocess.run([EXE, PE, "0x%08X" % addr, str(count)], capture_output=True, text=True).stdout
    if "--raw" in flags:
        print(out.rstrip())
        return

    insns = []
    for ln in out.splitlines():
        m = LINE.match(ln)
        if m and m.group(2) != "00000000":
            insns.append((int(m.group(1), 16), m.group(3)))

    lo, hi = addr, addr + count * 4

    def rename(text):
        """Branch: put the target in place of the relative offset (local ones as low 16 bits, calls by name).
        Other comments: squeeze the padding before ';'."""
        if ";" not in text:
            return text
        ins, comment = [t.strip() for t in text.split(";", 1)]
        m = TARGET.search(";" + comment if comment.startswith("loc_") else comment)
        if m and re.search(r"0x[0-9a-f]+$|-0x[0-9a-f]+$", ins) and ins.split()[0][0] == "b":
            a = int(m.group(1), 16)
            n = names.get(a)
            if lo <= a < hi:
                label = "%04X" % (a & 0xFFFF)
            else:
                label = n[0] if n and not n[0].startswith("sub_") else "%08X" % a
            return re.sub(r"-?0x[0-9a-f]+$", label, ins)
        return ins + " ; " + comment

    name = names.get(addr, ("sub_%08X" % addr, 0))[0]
    print("# %08X %s (%d insns)" % (addr, name, len(insns)))

    if "--calls" in flags:
        for a, text in insns:
            op = text.split()[0]
            if (op in ("bl", "b") and not is_helper(text) and "->" in text) or '"' in text or "; 8" in text:
                print("%04X %s" % (a & 0xFFFF, rename(text)))
        return

    # Fold the prologue: leading register saves, helper call and the frame setup.
    i, frame, saved = 0, None, False
    while i < len(insns):
        text = insns[i][1]
        if PROLOGUE.match(text) or is_helper(text):
            saved = True
        elif text.startswith("stwu r1, -0x"):
            frame = text.split("-")[1].split("(")[0]
        else:
            break
        i += 1
    if saved or frame:
        print("     prologue%s" % (" frame " + frame if frame else ""))

    body = insns[i:]
    j = 0
    while j < len(body):
        a, text = body[j]
        # Fold an epilogue: restores up to blr, or a tail branch to __restgprlr.
        k = j
        while k < len(body) and EPILOGUE.match(body[k][1]):
            k += 1
        if k > j and k < len(body) and (body[k][1] == "blr" or is_helper(body[k][1])):
            print("%04X epilogue; return" % (a & 0xFFFF))
            j = k + 1
            continue
        if is_helper(text) and text.startswith("b "):
            print("%04X epilogue; return" % (a & 0xFFFF))
        else:
            print("%04X %s" % (a & 0xFFFF, rename(text)))
        j += 1


if __name__ == "__main__":
    main()
