"""Everything needed to decompile one retail function, in one compact block.

Prints: tracker row (size/status/name), prototype matches + name hints (work/protomap.csv), strings it uses,
callees and callers (named from functions.csv, with hints), then Ghidra's decompiled C (ghidra/decomp/) or,
when that's missing or --asm is given, the ppcdis disassembly.

Usage: python -I tools/fn.py 0xADDR [--asm] [--no-code] [--full]
--asm prints tools/dis.py's compact disassembly. --full also prints callee/caller names with their full template
arguments, one per line, the save/restore helper calls and empty prototype lines.
Needs: python -I tools/protomap.py (once), sh tools/ghidra_scripts/export_decomp.sh (once) for decompiled C.
"""
import bisect
import csv
import os
import re
import subprocess
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
MAX_CALLERS = 5
SAVEREST = (0x82ABDEE0, 0x82ABDF84)  # __savegprlr_*/__restgprlr_* helpers: noise in every call list


def rows(path):
    with open(os.path.join(ROOT, path), newline="") as f:
        r = list(csv.reader(f))
    return {int(x[0], 16): x for x in r[1:]}, r[0]


_DECL = re.compile(r"^\s*(const\s+)?(undefined\d*|u?int|u?short|u?long|u?longlong|ulonglong|float|double|char|byte|bool|code|void)\s*\**\s*[\w]+(\s*\[\d+\])?;$")


def condense(text, full):
    """Token saver: drop Ghidra's local declarations, blank lines, save/restore helper calls and warnings.
    --full prints the file as exported."""
    text = text.strip()
    if full:
        return text
    out = []
    for ln in text.splitlines():
        t = ln.strip()
        if not t or _DECL.match(ln) or t.startswith("/* WARNING") or t.startswith("__savegprlr") or t.startswith("__restgprlr"):
            continue
        out.append(ln)
    return chr(10).join(out)


def short_name(name):
    """Token saver: collapse template arguments to <...> (std::_Tree<...>::insert)."""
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


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    flags = set(a for a in sys.argv[1:] if a.startswith("--"))
    tracker, _ = rows("functions.csv")
    pmap, phead = rows("work/protomap.csv")
    info, _ = rows("work/retail_info.csv")
    starts = sorted(tracker)
    callers = {}
    for s, r in info.items():
        for c in r[1].split():
            callers.setdefault(int(c, 16), set()).add(s)

    def label(a):
        t = tracker.get(a)
        name = t[5] if t else "loc_%08X" % a
        if "--full" not in flags:
            name = short_name(name)
            if name.startswith(("sub_", "loc_")):
                name = "%08X" % a
        h = pmap.get(a, [""])[-1] if a in pmap else ""
        return name + (" [" + h + "]" if h and not name.count("::") else "")

    full = "--full" in flags
    done = set()
    for q in args:
        a = int(q, 16)
        s = starts[max(0, bisect.bisect_right(starts, a) - 1)]
        t = tracker[s]
        if a >= s + int(t[1]):
            print("## %08X  no row (past %08X %s); use ppcdis" % (a, s, t[5]))
            continue
        if s in done:
            continue
        done.add(s)
        print("## %08X  %s  size=%s status=%s" % (s, t[5], t[1], t[4]))
        if s in pmap:
            p = pmap[s]
            m = ", ".join("%s=%s" % (h, v) for h, v in zip(phead[1:-2], p[1:-2]) if v)
            if m or p[-2] or full:
                print("proto: %s  (%s)" % (m or "none", p[-2] or "-"))
            if p[-1]:
                print("hints: " + p[-1])
        if s in info and info[s][2]:
            print("strings: " + info[s][2])
        if s in info and info[s][1]:
            seen = []
            for c in info[s][1].split():
                if c not in seen:
                    seen.append(c)
            if full:
                print("calls:")
                for c in seen:
                    print("  %s  %s" % (c, label(int(c, 16))))
            else:
                names = [label(int(c, 16)) for c in seen if not SAVEREST[0] <= int(c, 16) < SAVEREST[1]]
                if names:
                    print("calls: " + ", ".join(names))
        cs = sorted(callers.get(s, ()))
        if cs:
            more = " (first %d)" % MAX_CALLERS if len(cs) > MAX_CALLERS else ""
            if full:
                print("called by (%d):%s" % (len(cs), more))
                for c in cs[:MAX_CALLERS]:
                    print("  %08X  %s" % (c, label(c)))
            else:
                print("called by (%d)%s: %s" % (len(cs), more, ", ".join(
                    label(c) if label(c)[:8] == "%08X" % c else "%08X %s" % (c, label(c)) for c in cs[:MAX_CALLERS])))
        if "--no-code" in flags:
            continue
        c_path = os.path.join(ROOT, "ghidra", "decomp", "%04X" % (s >> 16), "%08X.c" % s)
        if "--asm" not in flags and os.path.exists(c_path):
            print("```c")
            print(condense(open(c_path, encoding="utf-8").read(), "--full" in flags))
            print("```")
        else:
            out = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "dis.py"), "0x%08X" % s]
                                 + (["--raw"] if full else []), capture_output=True, text=True).stdout.rstrip()
            print(out.split(chr(10), 1)[1] if out.startswith("#") else out)


if __name__ == "__main__":
    main()
