"""Wrapper for Jeff (github.com/rjkiv/jeff), used alongside Ghidra for function boundaries, symbols and COFF splits.
Jeff has no C output; use fn.py for that. Setup is in docs/REFERENCE.md.

  python -I tools/jeff.py split            analyse work/jeff/Default.xex -> work/jeff/cfg/symbols.txt, work/jeff/out (~20 s)
  python -I tools/jeff.py compare          symbols.txt against functions.csv (full lists: work/jeff/cmp_*.txt)
  python -I tools/jeff.py missing LO HI    functions Jeff found that functions.csv lacks (bare hex)
"""
import bisect, csv, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, 'work', 'jeff')
EXE = os.path.join(ROOT, 'tools', 'jeff', 'target', 'release', 'jeff.exe')
SYMS = os.path.join(WORK, 'cfg', 'symbols.txt')
CONFIG = 'object: Default.xex\nsplits: cfg/splits.txt\nsymbols: cfg/symbols.txt\nwrite_asm: false\n'
# D3DCommandBuffer_SetSurfaces switches on 6 bits with no bounds check, so Jeff guesses 64 entries and
# aborts ("Failed to finalize block @ 3:0x826C3F44"). The real table has 9.
HINTS = 'lbl_82073180 = .rdata:0x82073180; // type:object size:0x9 scope:local\n'


def split():
    for p in (EXE, os.path.join(WORK, 'Default.xex')):
        if not os.path.exists(p):
            sys.exit('missing %s (see docs/REFERENCE.md, Jeff)' % p)
    os.makedirs(os.path.join(WORK, 'cfg'), exist_ok=True)
    open(os.path.join(WORK, 'config.yml'), 'w').write(CONFIG)
    open(SYMS, 'w').write(HINTS)
    log = os.path.join(WORK, 'split.txt')
    with open(log, 'w') as f:
        rc = subprocess.call([EXE, 'xex', 'split', 'config.yml', 'out'], cwd=WORK, stdout=f, stderr=f)
    print(''.join(open(log, encoding='utf-8', errors='replace').readlines()[-4:]).strip())
    sys.exit(rc)


def load():
    jeff = {}
    for line in open(SYMS, encoding='utf-8'):
        m = re.match(r'(.*?) = \S+?:(0x[0-9A-F]+); // type:function(?: size:(0x[0-9A-F]+))?', line)
        if m:
            jeff[int(m[2], 16)] = (int(m[3] or '0', 16), m[1])
    rows = {}
    for r in csv.reader(open(os.path.join(ROOT, 'functions.csv'), encoding='utf-8')):
        if r and r[0].startswith('0x'):
            rows[int(r[0], 16)] = (int(r[1]), r[4], r[5])
    return jeff, rows


def missing(jeff, rows):
    """Jeff functions with no csv row, leaving out those inside an existing csv function."""
    keys, out, inside = sorted(rows), [], []
    for a in sorted(jeff.keys() - rows.keys()):
        i = bisect.bisect(keys, a) - 1
        (inside if i >= 0 and a < keys[i] + rows[keys[i]][0] else out).append(a)
    return out, inside


def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else ''
    if cmd == 'split':
        split()
    if cmd == 'missing' and len(sys.argv) == 4:
        jeff, rows = load()
        lo, hi = (int(x, 16) for x in sys.argv[2:])
        for a in missing(jeff, rows)[0]:
            if lo <= a < hi:
                print('0x%08X %5d %s' % (a, *jeff[a]))
        return
    if cmd != 'compare':
        sys.exit(__doc__)
    jeff, rows = load()
    miss, inside = missing(jeff, rows)
    lists = {'missing': miss, 'inside': inside, 'csvonly': sorted(rows.keys() - jeff.keys()),
             'size': sorted(a for a in jeff.keys() & rows.keys() if jeff[a][0] != rows[a][0])}
    print('jeff %d, functions.csv %d, shared %d' % (len(jeff), len(rows), len(jeff.keys() & rows.keys())))
    for name, addrs in lists.items():
        with open(os.path.join(WORK, 'cmp_%s.txt' % name), 'w', encoding='utf-8') as f:
            for a in addrs:
                f.write('0x%08X jeff=%s csv=%s\n' % (a, jeff.get(a), rows.get(a)))
        print('%-8s %6d  %8d bytes' % (name, len(addrs), sum((jeff.get(a) or rows[a])[0] for a in addrs)))


main()
