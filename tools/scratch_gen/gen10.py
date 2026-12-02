from lin import *
import json, sys, re, collections

def render(a, r, harity):
    body = []
    text = '\n'.join(s if isinstance(s, str) else '' for s in r['stmts']) + r['ret']
    for s in r['stmts']:
        if isinstance(s, tuple):
            _, h, na, astr, rv = s
            ar = harity.setdefault(h, {})
            ar.setdefault(na, len(ar))
            nm = 'LinearHelper_%08X' % h + ('' if ar[na] == 0 else '_a%d' % na)
            used = re.search(r'\b%s\b' % rv, text + ' @ '.join(x if isinstance(x, str) else x[3] for x in r['stmts'])) is not None
            if rv == r['ret'] or used:
                body.append('    int %s = %s(%s);' % (rv, nm, astr))
            else:
                body.append('    %s(%s);' % (nm, astr))
        else:
            # drop unused temp loads? keep
            body.append(s)
    return body

def run(max_n, fname, jn, limit=None):
    harity = {}
    funcs = []
    consts = set()
    nm = []
    for row in todo():
        n = int(row['size']) // 4
        if n > max_n:
            continue
        a = int(row['address'], 16)
        try:
            r = decompile(a, n, 'x', 'LinearHelper_%08X')
        except Fail as e:
            continue
        except Exception as e:
            continue
        funcs.append((a, r))
        if limit and len(funcs) >= limit:
            break
    out = []
    decl = set()
    for a, r in funcs:
        body = render(a, r, harity)
        ps = ', '.join('int p%d' % k for k in range(r['maxp'] + 1))
        # frame check
        pre = []
        if r['stack']:
            need = max(r['maxstack'], 4)
            A = r['frame'] - 0x50
            sz = max(4, need) if A <= 0x10 else max(A - 16, need)
            pre = ['    char s[%d];' % sz]
        for gn, (gt, ga) in r['externs'].get('glob', {}).items():
            decl.add('extern %s %s; // retail %08X' % (gt, gn, ga))
        for c in r['externs'].get('const', []):
            decl.add('extern char Const_%08X[]; // retail %08X' % (c, c))
        out += ['int Linear_%08X(%s) // retail %08X' % (a, ps, a), '{'] + pre + body + ['    return %s;' % r['ret'], '}', '']
        nm.append('%08X' % a)
    for h, ar in harity.items():
        for na, idx in ar.items():
            nmx = 'LinearHelper_%08X' % h + ('' if idx == 0 else '_a%d' % na)
            decl.add('extern int %s(%s); // retail %08X' % (nmx, ', '.join(['int'] * na), h))
    hdr = ['// Branch-free functions recovered by symbolic execution of their bodies (PROVISIONAL names; argument counts of',
           '// the helpers are inferred from the registers set up for each call; parameters are untyped ints).']
    open('src/shared/core/' + fname, 'w', newline='\n').write('\n'.join(hdr + sorted(decl) + [''] + out) + '\n')
    json.dump(nm, open('work/' + jn, 'w'))
    print(len(nm))

if __name__ == '__main__':
    run(int(sys.argv[1]), sys.argv[2], sys.argv[3], int(sys.argv[4]) if len(sys.argv) > 4 else None)
