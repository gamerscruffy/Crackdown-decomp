"""Look up a class in the PDB reference dumps under orig/pdb_refs (burn, ruffking, skate, skate2, spore, ...).

  python -I tools/pdbref.py cNonGameBase               # list matches per game, print the first header (compact)
  python -I tools/pdbref.py cNonGameBase --game burn   # only these games (comma separated, prefix match)
  python -I tools/pdbref.py cNonGameBase --all         # print every matching header, not just the first
  python -I tools/pdbref.py cNonGameBase --cpp         # also match Name.cpp (method address list)
  python -I tools/pdbref.py cNonGameBase --full        # no line cap, keep #include lines

Matches files whose base name equals the class name (case-insensitive). Output is compact by default:
#include/#pragma lines, typedef noise and blank lines are dropped and each file is capped at 120 lines.
Names and layouts only (the dumps contain no code). For text inside files use `grep -r` on orig/pdb_refs.
"""
import os
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "orig", "pdb_refs")
CAP = 120


def find(name, games, exts):
    want = {name.lower() + e for e in exts}
    hits = []
    for game in sorted(os.listdir(ROOT)):
        gdir = os.path.join(ROOT, game)
        if not os.path.isdir(gdir) or (games and not any(game.startswith(g) for g in games)):
            continue
        for dp, dn, fn in os.walk(gdir):
            if "__pdb_modules" in dp:
                continue
            for f in fn:
                if f.lower() in want:
                    hits.append((game, os.path.join(dp, f)))
    return hits


def show(path, full):
    with open(path, encoding="utf-8", errors="replace") as fh:
        lines = fh.read().splitlines()
    if not full:
        lines = [l for l in lines
                 if l.strip() and not l.lstrip().startswith(("#include", "#pragma", "typedef "))]
    cut = len(lines) - CAP if not full and len(lines) > CAP else 0
    for l in lines[:CAP] if cut else lines:
        print(l)
    if cut:
        print("... (%d more lines, use --full)" % cut)


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith("-"):
        print(__doc__)
        return
    name, games, show_all, full, cpp = args[0], [], False, False, False
    i = 1
    while i < len(args):
        a = args[i]
        if a == "--game" and i + 1 < len(args):
            games = args[i + 1].split(",")
            i += 1
        elif a == "--all":
            show_all = True
        elif a == "--full":
            full = True
        elif a == "--cpp":
            cpp = True
        i += 1
    hits = find(name, games, [".h"] + ([".cpp"] if cpp else []))
    if not hits:
        print("no file named %s.h under orig/pdb_refs; try: grep -rl \"class %s\" orig/pdb_refs" % (name, name))
        return
    for game, p in hits:
        print("%-14s %s" % (game, os.path.relpath(p, ROOT)))
    for game, p in (hits if show_all else hits[:1]):
        print("\n=== %s: %s" % (game, os.path.relpath(p, ROOT)))
        show(p, full)


main()
