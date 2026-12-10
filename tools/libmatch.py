"""Name retail functions by comparing them with the XDK static libraries (relocated fields masked). Writes work/libmatch.tsv; then run libprop.py, then libapply.py --write."""
import csv, glob, os, struct, sys, collections

BASE = 0x82000000
d = open('orig/default.pe', 'rb').read()
rows = list(csv.reader(open('functions.csv', newline='')))

def members(path):
    b = open(path, 'rb').read()
    if b[:8] != b'!<arch>\n':
        yield os.path.basename(path), b
        return
    o = 8
    while o + 60 <= len(b):
        name = b[o:o + 16].decode('latin1').strip()
        size = int(b[o + 48:o + 58])
        if name not in ('/', '//'):
            yield name, b[o + 60:o + 60 + size]
        o += 60 + size + (size & 1)

def functions(obj):
    if len(obj) < 20:
        return
    machine, nsec, _, symptr, nsym, opt, _ = struct.unpack_from('<HHIIIHH', obj, 0)
    if machine != 0x1F2:
        return
    secs = []
    for i in range(nsec):
        h = struct.unpack_from('<8sIIIIIIHHI', obj, 20 + opt + 40 * i)
        secs.append(h)
    strtab = symptr + 18 * nsym
    syms = []
    names = {}
    i = 0
    while i < nsym:
        nm, val, sec, typ, cls, aux = struct.unpack_from('<8sIhHBB', obj, symptr + 18 * i)
        if nm[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', nm, 4)[0]
            end = obj.index(b'\0', strtab + off)
            nm = obj[strtab + off:end]
        nm = nm.rstrip(b'\0').decode('latin1')
        names[i] = nm
        if sec > 0 and typ == 0x20 and cls in (2, 3):
            syms.append((sec - 1, val, nm))
        i += 1 + aux
    bysec = collections.defaultdict(list)
    for s, v, n in syms:
        bysec[s].append((v, n))
    for s, lst in bysec.items():
        h = secs[s]
        rawsize, rawptr, relptr, nrel, chars = h[3], h[4], h[5], h[7], h[9]
        if not chars & 0x20 or not rawptr:
            continue
        rel = {}
        for k in range(nrel):
            va, si, ty = struct.unpack_from('<IIH', obj, relptr + 10 * k)
            ty &= 0xFF
            if ty == 0x12:
                continue
            m = {6: 0x03FFFFFC, 7: 0xFFFC, 2: 0xFFFFFFFF, 0xA: 0xFFFFFFFF}.get(ty, 0xFFFF)
            rel[va & ~3] = (m, ty, names.get(si, ''))
        lst.sort()
        for j, (v, n) in enumerate(lst):
            end = lst[j + 1][0] if j + 1 < len(lst) else rawsize
            words = list(struct.unpack_from('>%dI' % ((end - v) // 4), obj, rawptr + v))
            while words and words[-1] == 0:
                words.pop()
            if words:
                yield n, words, {a - v: r for a, r in rel.items() if v <= a < v + 4 * len(words)}

lib = collections.defaultdict(dict)  # size -> {(masked words, mask): {name: (rel, libname)}}
libs = []
for p in sorted(glob.glob('xdk/lib/xbox/*.lib')):
    stem = os.path.basename(p)[:-4]
    debug = stem.endswith('d') and os.path.exists('xdk/lib/xbox/%s.lib' % stem[:-1])
    instr = stem.endswith('i') and os.path.exists('xdk/lib/xbox/%s.lib' % stem[:-1])
    if not debug and not instr:
        libs.append(p)
count = collections.Counter()
for p in libs:
    ln = os.path.basename(p)
    for mn, obj in members(p):
        for n, words, rel in functions(obj):
            size = 4 * len(words)
            mask = [0xFFFFFFFF ^ rel[4 * i][0] if 4 * i in rel else 0xFFFFFFFF for i in range(len(words))]
            key = (tuple(w & m for w, m in zip(words, mask)), tuple(mask))
            lib[size].setdefault(key, {}).setdefault(n, (rel, ln))
            count[ln] += 1
print('library functions:', sum(count.values()), dict(count.most_common(40)))

by_addr = {int(r[0], 16): r for r in rows[1:]}
cands = {}
for a, r in by_addr.items():
    size = int(r[1])
    off = a - BASE
    w = list(struct.unpack_from('>%dI' % (size // 4), d, off))
    while w and w[-1] == 0:
        w.pop()
    n = len(w) * 4
    hits = {}
    for (kw, mask), names in lib.get(n, {}).items():
        if all(x & m == k for x, m, k in zip(w, mask, kw)):
            fixed = sum(1 for m in mask if m == 0xFFFFFFFF)
            for nm, v in names.items():
                hits[nm] = (v[0], v[1], len(w), fixed)
    if hits:
        cands[a] = (hits, w)

known = {a: r[5] for a, r in by_addr.items() if r[5] and not r[5].startswith('sub_')}

def target(a, off, w):
    li = w & 0x3FFFFFC
    if li & 0x2000000:
        li -= 0x4000000
    return a + off + li

def plain(sym):
    """Compare a decorated library symbol with a tracker name loosely."""
    s = sym.lstrip('_')
    if s.startswith('?'):
        parts = s[1:].split('@@')[0].split('@')
        s = parts[0]
    return s

found = {}
for it in range(6):
    added = 0
    for a, (hits, w) in cands.items():
        if a in found:
            continue
        good = []
        for nm, (rel, ln, nw, fixed) in hits.items():
            agree = bad = 0
            for off, (m, ty, tsym) in rel.items():
                if ty != 6 or off // 4 >= len(w):
                    continue
                t = target(a, off, w[off // 4])
                if t in found:
                    if found[t][0] == tsym:
                        agree += 1
                    else:
                        bad += 1
            if not bad:
                good.append((agree, fixed, nm, ln))
        if not good:
            continue
        best = max(g[0] for g in good)
        top = [g for g in good if g[0] == best]
        if len(top) != 1:
            continue
        agree, fixed, nm, ln = top[0]
        # short bodies are only unambiguous when a callee confirms them
        if fixed >= 10 or (agree and fixed >= 4):
            found[a] = (nm, ln, fixed, agree)
            added += 1
    print('pass', it, 'added', added)
    if not added:
        break

# a name claimed by several addresses is kept only if every body is long enough to be distinctive
dup = collections.Counter(v[0] for v in found.values())
res = {a: v for a, v in found.items() if dup[v[0]] == 1}
new = {a: v for a, v in res.items() if a not in known}
agree_known = [(a, v[0], known[a]) for a, v in res.items() if a in known]
ok = sum(1 for a, s, k in agree_known if plain(s) in k)
print('found', len(found), 'unique', len(res), 'new', len(new), 'already named', len(agree_known), 'of which agree', ok)
for a, s, k in agree_known:
    if plain(s) not in k:
        print('  DIFF %X lib=%s ours=%s' % (a, s[:70], k[:60]))
print(collections.Counter(v[1] for v in new.values()))
with open('work/libmatch.tsv', 'w', newline='\n') as f:
    for a, v in sorted(new.items()):
        f.write('%08X\t%s\t%s\t%d\t%d\n' % (a, v[0], v[1], v[2], v[3]))
