"""Propagate names from libmatch.py hits through their relocations: callees, data tables and vtables."""
import collections, csv, struct, sys, runpy
g = runpy.run_path('tools/libmatch.py')
d, BASE, rows = g['d'], g['BASE'], list(csv.reader(open('functions.csv', newline='')))
funcs = {int(r[0], 16) for r in rows[1:]}
libmap, found = g['lib'], g['found']
def u32(a): return struct.unpack_from('>I', d, a - BASE)[0]
def sx(v): return v - 0x10000 if v & 0x8000 else v

# data symbols with pointer relocations (vtables, message maps, property tables)
data = {}
for p in g['libs']:
    for mn, obj in g['members'](p):
        if len(obj) < 20 or struct.unpack_from('<H', obj, 0)[0] != 0x1F2: continue
        _, nsec, _, symptr, nsym, opt, _ = struct.unpack_from('<HHIIIHH', obj, 0)
        strtab = symptr + 18 * nsym
        syms, names, i = [], {}, 0
        while i < nsym:
            nm, val, sec, typ, cls, aux = struct.unpack_from('<8sIhHBB', obj, symptr + 18 * i)
            if nm[:4] == b'\0\0\0\0':
                off = struct.unpack_from('<I', nm, 4)[0]
                nm = obj[strtab + off:obj.index(b'\0', strtab + off)]
            nm = nm.rstrip(b'\0').decode('latin1'); names[i] = nm
            if sec > 0 and typ != 0x20 and cls in (2, 3) and not nm.startswith(('.', '$')): syms.append((sec - 1, val, nm))
            i += 1 + aux
        bysec = collections.defaultdict(list)
        for s, v, n in syms: bysec[s].append((v, n))
        for s, lst in bysec.items():
            h = struct.unpack_from('<8sIIIIIIHHI', obj, 20 + opt + 40 * s)
            if h[9] & 0x20 or not h[7]: continue
            rel = []
            for k in range(h[7]):
                va, si, ty = struct.unpack_from('<IIH', obj, h[5] + 10 * k)
                if ty & 0xFF == 2: rel.append((va, names.get(si, '')))
            lst.sort()
            for j, (v, n) in enumerate(lst):
                end = lst[j + 1][0] if j + 1 < len(lst) else h[3]
                rr = [(va - v, t) for va, t in rel if v <= va < end]
                if rr: data.setdefault(n, rr)

byname = collections.defaultdict(list)
for size, keys in libmap.items():
    for key, names in keys.items():
        for n, v in names.items(): byname[n].append((key, v))

votes = collections.defaultdict(collections.Counter)
named = {a: v[0] for a, v in found.items()}
done_data, queue = set(), list(named.items())
def vote(a, n):
    if a not in funcs: return
    votes[a][n] += 1
    if a not in named and len(votes[a]) == 1:
        named[a] = n; queue.append((a, n))
cands = g['cands']
def disambiguate():
    add = 0
    for a, (hits, w) in cands.items():
        if a in named or a in votes: continue
        good = []
        for nm, (rel, ln, nw, fixed) in hits.items():
            agree = bad = 0
            for off, (m, ty, t) in rel.items():
                if ty != 6 or off // 4 >= len(w): continue
                tg = g['target'](a, off, w[off // 4])
                if tg in named:
                    if named[tg] == t: agree += 1
                    else: bad += 1
            if agree and not bad: good.append((agree, nm))
        if good:
            best = max(x[0] for x in good)
            top = [x[1] for x in good if x[0] == best]
            if len(top) == 1: named[a] = top[0]; queue.append((a, top[0])); add += 1
    return add

total_dis = 0
while True:
  while queue:
      a, n = queue.pop()
      for (kw, mask), (rel, ln) in byname.get(n, []):
          if a - BASE + 4 * len(kw) > len(d): continue
          w = [u32(a + 4 * i) for i in range(len(kw))]
          if not all(x & m == k for x, m, k in zip(w, mask, kw)): continue
          hi = {}
          for off in sorted(rel):
              m, ty, t = rel[off]
              x = w[off // 4]
              if ty == 6:
                  li = x & 0x3FFFFFC
                  if li & 0x2000000: li -= 0x4000000
                  if not t.startswith(('__savegpr', '__restgpr', '__savefpr', '__restfpr', '__savevmx', '__restvmx', '$')): vote(a + off + li, t)
              elif ty == 0x10: hi[t] = x & 0xFFFF
              elif ty == 0x11 and t in hi:
                  v = ((hi[t] << 16) + sx(x & 0xFFFF)) & 0xFFFFFFFF
                  if t in data and (t, v) not in done_data and BASE <= v < BASE + len(d) - 4096:
                      done_data.add((t, v))
                      for do, ft in data[t]:
                          if v + do + 4 <= BASE + len(d) and not ft.startswith(('.', '$')): vote(u32(v + do), ft)
                  elif t.startswith('?') and v in funcs and '@@Y' in t or v in funcs and t in byname:
                      vote(v, t)
          break
  k = disambiguate(); total_dis += k
  if not k: break
print('disambiguated', total_dis)
res = {a: n for a, n in named.items() if len(votes.get(a, {})) <= 1 and a not in found}
print('data symbols', len(data), 'tables located', len(done_data), 'new via relocs', len(res), 'conflicts', sum(1 for v in votes.values() if len(v) > 1))
with open('work/libprop.tsv', 'w', newline='\n') as f:
    for a, n in sorted(res.items()): f.write('%08X\t%s\n' % (a, n))
