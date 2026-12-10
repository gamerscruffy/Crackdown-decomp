"""Write names found by libmatch.py / libprop.py into todo rows that have none. Status is never changed. --write to save."""
import csv, ctypes, sys, collections, re
und = ctypes.windll.dbghelp.UnDecorateSymbolName
def dem(s):
    if not s.startswith('?'): return s
    b = ctypes.create_string_buffer(2048)
    return b.value.decode() if und(s.encode(), b, 2048, 0x1000) else s
def load(p): return [l.split('\t') for l in open(p).read().split('\n') if l]
rows = list(csv.reader(open('functions.csv', newline='')))
lib = {int(a, 16): (s, l, int(f), int(g)) for a, s, l, f, g in load('work/libmatch.tsv')}
prop = {int(a, 16): s for a, s in load('work/libprop.tsv')}
strong = collections.Counter(v[1] for v in lib.values() if v[2] >= 24)
SHAKY = {'vcomp.lib', 'libcpMT.lib', 'xuihtml.lib', 'xcam.lib', 'xcampv.lib', 'xime.lib'}
out = {}; held = collections.Counter()
for a, (s, l, fixed, agree) in lib.items():
    if '?$' in s and (l == 'libcpMT.lib' or (fixed < 30 and not agree)): held['template'] += 1; continue
    if (l in SHAKY or strong[l] < 3) and fixed < 24: held[l] += 1; continue
    out[a] = dem(s).replace(',', ';')
for a, s in prop.items():
    if a not in out and not s.startswith(('$', '__imp', '.')): out[a] = dem(s).replace(',', ';')
claims = collections.Counter([v[0] for v in lib.values()] + list(prop.values()))
for a, s in prop.items():  # one decorated symbol on two addresses means propagation went wrong (Xui header inlines excepted)
    if claims[s] > 1 and not s.startswith('Xui'): out.pop(a, None)
n = 0
for r in rows[1:]:
    a = int(r[0], 16)
    if a in out and r[4] == 'todo' and (not r[5] or r[5].startswith('sub_')):
        r[5] = out[a]; n += 1
print('held', dict(held), 'rows named', n)
ph = re.compile(r'^(sub_|Linear|ErrorSetter|Wrap|SL_|PassThrough)')
if '--check' in sys.argv:
    old = {int(r[0], 16): r[5] for r in csv.reader(open('functions.csv', newline='')) if r[0] != 'address'}
    for a, s in list(prop.items()):
        if old.get(a) and not ph.match(old[a]): print('%X ours=%s lib=%s' % (a, old[a][:40], dem(s)[:60]))
if '--write' in sys.argv:
    csv.writer(open('functions.csv', 'w', newline=''), lineterminator='\n').writerows(rows)
