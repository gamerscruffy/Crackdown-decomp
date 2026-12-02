from sym import *
import json, sys

def ex(v, decl, frame):
    if v[0] == 'p':
        return 'p%d' % v[1]
    if v[0] == 'padd':
        return '(p%d + %d)' % (v[1], v[2]) if v[2] >= 0 else '(p%d - %d)' % (v[1], -v[2])
    if v[0] == 'c':
        if v[1] >= 0x82000000:
            decl.add('extern char Const_%08X[]; // retail %08X' % (v[1], v[1]))
            return '(int)Const_%08X' % v[1]
        return str(sx(v[1], 32))
    if v[0] == 's':
        if v[1] >= frame:
            return '&p%d' % ((v[1] - frame - 0x18) // 4)
        return '&s'
    if v[0] == 'f':
        return repr(v[1]) + 'f'
    raise Exception(v)

FT = {36: 'int', 38: 'char', 44: 'short', 52: 'float'}

def gen(addrs, fname, header, prefix, hprefix, jn, sprefix):
    decl = set(); body = []; nm = []; structs = {}
    for a in addrs:
        n = [int(r['size']) for r in todo() if int(r['address'], 16) == a][0] // 4
        r = simulate(a, n)
        if not r:
            continue
        frame = r['frame']
        args = r['args']
        last = -1
        for k, v in enumerate(args):
            if v is not None and v[0] == 's':
                last = k
        for k, v in enumerate(args[:6]):
            if last >= 0 and v is not None and (v[0] == 'padd' or (v[0] == 'p' and v[1] != k)):
                last = max(last, k)
        if last < 0:
            for k, v in enumerate(args[:4]):
                if v is not None and v != ('p', k):
                    last = k
        if last < 0:
            continue
        args = args[:last + 1]
        if any(v is None for v in args):
            continue
        slocal = [v for v in args if v[0] == 's' and v[1] < frame]
        if any(v[1] != 0x50 for v in slocal):
            continue
        st_ = r['stores']
        if st_ and not slocal:
            continue
        mx = -1
        for v in args + [s[2] for s in st_]:
            if v[0] in ('p', 'padd'):
                mx = max(mx, v[1])
            if v[0] == 's' and v[1] >= frame:
                mx = max(mx, (v[1] - frame - 0x18) // 4)
        for hm in r['homes']:
            mx = max(mx, hm)
        lines = []
        decls = []
        if slocal:
            if st_:
                lay = tuple(sorted(((s[0], s[1], s[1] == 0x50 and s[2][0] == 'c' and s[2][1] >= 0x82000000) for s in st_), key=lambda z: z[1]))
                if lay not in structs:
                    structs[lay] = '%s%d' % (sprefix, len(structs) + 1)
                sn = structs[lay]
                decls.append('    %s s;' % sn)
                for op, im, v in st_:
                    off = im - 0x50
                    isvt = off == 0 and v[0] == 'c' and v[1] >= 0x82000000
                    f = 'm_pVTable' if isvt else 'm_%02X' % off
                    if isvt:
                        decl.add('extern char VTable_%08X[]; // retail %08X' % (v[1], v[1]))
                        e = '(void*)VTable_%08X' % v[1]
                    else:
                        e = ex(v, decl, frame)
                    lines.append('    s.%s = %s;' % (f, e))
            else:
                decls.append('    char s[%d];' % max(4, frame - 0x60))
        h = r['call']
        rv = r['rv']
        if rv is None or rv[0] not in ('ret', 'c'):
            continue
        ptypes = ['void*' if v[0] == 's' else 'int' for v in args]
        decl.add('extern int %s_%08X(%s); // retail %08X' % (hprefix, h, ', '.join(ptypes), h))
        ps = ', '.join('int p%d' % k for k in range(mx + 1))
        ca = ', '.join(('s' if (v[0] == 's' and v[1] < frame and not st_) else ex(v, decl, frame)) for v in args)
        body += ['int %s_%08X(%s) // retail %08X' % (prefix, a, ps, a), '{'] + decls + lines + (['    return %s_%08X(%s);' % (hprefix, h, ca)] if rv[0] == 'ret' else ['    %s_%08X(%s);' % (hprefix, h, ca), '    return %d;' % sx(rv[1], 32)]) + ['}', '']
        nm.append('%08X' % a)
    L = header[:]
    for lay, sn in structs.items():
        fl = []
        for op, im, isvt in lay:
            off = im - 0x50
            fl.append(('void*' if isvt else FT[op]) + ' ' + ('m_pVTable' if isvt else 'm_%02X' % off) + ';')
        L.append('struct %s { %s };' % (sn, ' '.join(fl)))
    L.append('')
    open('src/shared/core/' + fname, 'w', newline='\n').write('\n'.join(L + sorted(decl) + [''] + body) + '\n')
    json.dump(nm, open('work/' + jn, 'w'))
    print(len(nm))

if __name__ == '__main__':
    addrs = []
    for r in todo():
        n = int(r['size']) // 4
        if n > 40:
            continue
        a = int(r['address'], 16)
        if simulate(a, n):
            addrs.append(a)
    gen(addrs, 'GenericWrappers.cpp', ['// Straight-line wrappers recovered by symbolic execution of their (single-call) bodies (PROVISIONAL names): arguments',
        '// are forwarded, reordered or offset; stack temporaries / address-taken parameters are passed by address.'],
        'Wrapper', 'WrapperHelper', 'mkI.json', 'cWrapperBlock_')
