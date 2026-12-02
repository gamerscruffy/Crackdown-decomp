"""Linear (branch-free) function decompiler: symbolic execution of straight-line PPC into C."""
from lib import *

SAVE_LO, SAVE_HI = 0x82ABDE00, 0x82ABE400  # __savegprlr / __restgprlr helpers

class V:
    __slots__ = ('s', 'p', 'c', 'st', 'ret')
    def __init__(self, s, p=None, c=None, st=None, ret=None):
        self.s = s; self.p = p; self.c = c; self.st = st; self.ret = ret

def cexpr_const(c):
    c &= 0xffffffff
    if c >= 0x82000000 and c < 0x83000000:
        return None
    c = sx(c, 32)
    return str(c)

class Fail(Exception):
    pass

def decompile(a, n, name, hname):
    w = W(a, n)
    R = {i: None for i in range(32)}
    for i in range(8):
        R[3 + i] = V('p%d' % i, p=i)
    dirty = {i: False for i in range(32)}
    cons = {i: False for i in range(32)}
    stmts = []
    externs = {}  # name -> (arity)
    tcount = [0]
    used_names = set()
    calls = []
    frame = [None]
    maxstack = [0]
    homes = set()
    maxp = [-1]
    ctr = [None]
    lines_flag = {'stack': False}
    ncall = [0]

    def cs(c):
        c &= 0xffffffff
        if 0x82000000 <= c < 0x84000000:
            externs.setdefault('const', set()).add(c)
            return '(int)Const_%08X' % c
        return str(sx(c, 32))

    def use(r):
        cons[r] = True
        v = R[r]
        if v is None:
            raise Fail('undefined r%d' % r)
        if v.p is not None:
            maxp[0] = max(maxp[0], v.p)
        return v

    def setr(r, v):
        R[r] = v; dirty[r] = True; cons[r] = False

    def newtemp():
        tcount[0] += 1
        return 't%d' % tcount[0]

    def addr_of(v, off):
        # expression for base+off
        if v.st is not None:
            return V('s+%d' % (v.st + off - 0x50), st=v.st + off)
        if v.c is not None:
            raise Fail('const base')
        return V('(%s + %d)' % (v.s, off) if off >= 0 else '(%s - %d)' % (v.s, -off))

    def stackref(v):
        return v.st is not None

    TYPES = {32: ('int', 'int'), 34: ('unsigned char', 'int'), 40: ('unsigned short', 'int'), 42: ('short', 'int')}
    STY = {36: 'int', 38: 'char', 44: 'short'}

    i = 0
    n_ = n
    # prolog
    while i < n_:
        x = w[i]
        op = x >> 26
        if x == 0x7d8802a6 or op == 36 and ((x >> 16) & 31) == 1 and sx(x) < 0 or (op == 62 and ((x >> 16) & 31) == 1 and sx(x & 0xfffc) < 0) or op == 54 and ((x >> 16) & 31) == 1 and sx(x) < 0:
            i += 1; continue
        if op == 18 and (x & 3) == 1 and SAVE_LO <= tgt(a, i, w) < SAVE_HI:
            i += 1; continue
        if op == 14 and False:
            pass
        if op == 37 and ((x >> 16) & 31) == 1:
            frame[0] = -sx(x); i += 1; break
        if x == 0x7d8802a6:
            i += 1; continue
        raise Fail('prolog %08x' % x)
    if frame[0] is None:
        raise Fail('no frame')
    tail = None
    done = False
    while i < n_ and not done:
        x = w[i]
        op = x >> 26
        rd = (x >> 21) & 31; ra = (x >> 16) & 31; rb = (x >> 11) & 31
        im = sx(x)
        xo = (x >> 1) & 0x3ff
        if x == 0x4e800020:
            done = True; break
        if x == 0x7d8803a6:  # mtlr
            i += 1; continue
        if op == 32 and ra == 1 and im < 0 and rd == 12:
            i += 1; continue
        if op == 14 and rd == 1 and ra == 1 and im > 0:
            i += 1; continue  # frame pop
        if op == 58 and ra == 1 and sx(x & 0xfffc) < 0:
            i += 1; continue  # ld restore
        if op == 18 and (x & 3) == 1 and SAVE_LO <= tgt(a, i, w) < SAVE_HI:
            i += 1; continue
        if op == 18 and (x & 3) == 0:
            t = tgt(a, i, w)
            if SAVE_LO <= t < SAVE_HI:
                done = True; break
            tail = t; done = True
            # treat as call + return
            x_call = True
        # instructions
        if op == 31 and xo == 444:  # or / mr
            if rd == rb:
                v = use(rd)
                if ra == rd:
                    cons[ra] = True
                setr(ra, v)
                i += 1; continue
            raise Fail('or')
        if op == 14:
            if ra == 0:
                setr(rd, V(cs(im), c=im & 0xffffffff)); i += 1; continue
            if ra == 1:
                setr(rd, V('s+%d' % (im - 0x50), st=im));
                if im - 0x50 + 4 > maxstack[0]: maxstack[0] = im - 0x50 + 4
                lines_flag['stack'] = True
                i += 1; continue
            v = use(ra)
            if v.c is not None:
                setr(rd, V(cs(v.c + im), c=(v.c + im) & 0xffffffff))
            else:
                setr(rd, addr_of(v, im))
            i += 1; continue
        if op == 15:
            if ra != 0:
                raise Fail('addis')
            setr(rd, V(None, c=(x & 0xffff) << 16)); R[rd].s = '0x%X' % R[rd].c; i += 1; continue
        if op == 24:  # ori
            v = use(rd)
            if v.c is None:
                raise Fail('ori')
            c = v.c | (x & 0xffff)
            setr(ra, V(cs(c), c=c)); i += 1; continue
        if op == 31 and xo == 266:  # add
            v1 = use(ra); v2 = use(rb)
            setr(rd, V('(%s + %s)' % (v1.s, v2.s))); i += 1; continue
        if op == 31 and xo == 40:  # subf rd = rb - ra
            v1 = use(ra); v2 = use(rb)
            setr(rd, V('(%s - %s)' % (v2.s, v1.s))); i += 1; continue
        if op in TYPES:
            ty = TYPES[op][0]
            if ra == 0:
                raise Fail('load abs')
            v = use(ra)
            if v.c is not None:
                ad = (v.c + im) & 0xffffffff
                if not (0x82000000 <= ad < 0x84000000):
                    raise Fail('load abs')
                gn = 'g_%s_%08X' % ({32: 'i', 34: 'b', 40: 'h', 42: 'sh'}[op], ad)
                externs.setdefault('glob', {})[gn] = ({32: 'int', 34: 'unsigned char', 40: 'unsigned short', 42: 'short'}[op], ad)
                t = newtemp()
                stmts.append('    int %s = %s;' % (t, gn))
                setr(rd, V(t))
                i += 1; continue
            if v.st is not None and False:
                pass
            ad = addr_of(v, im)
            t = newtemp()
            stmts.append('    int %s = *(%s*)(%s);' % (t, ty, ad.s if ad.st is not None else ad.s) if False else '    int %s = *(%s*)%s;' % (t, ty, ('(' + ad.s + ')') if ad.st is not None else ad.s))
            setr(rd, V(t))
            if ad.st is not None:
                maxstack[0] = max(maxstack[0], ad.st - 0x50 + 4)
            i += 1; continue
        if op in STY:
            if ra == 0:
                raise Fail('store abs')
            vb = use(ra)
            vv = use(rd)
            if vb.c is not None:
                ad = (vb.c + im) & 0xffffffff
                if not (0x82000000 <= ad < 0x84000000):
                    raise Fail('store abs')
                gn = 'g_%s_%08X' % ({36: 'i', 38: 'b', 44: 'h'}[op], ad)
                externs.setdefault('glob', {})[gn] = ({36: 'int', 38: 'unsigned char', 44: 'unsigned short'}[op], ad)
                stmts.append('    %s = %s;' % (gn, vv.s))
                i += 1; continue
            ad = addr_of(vb, im)
            if vb.st is not None and vb.st + im >= frame[0]:
                raise Fail('home store')
            stmts.append('    *(%s*)%s = %s;' % (STY[op], ('(' + ad.s + ')') if ad.st is not None else ad.s, vv.s))
            if ad.st is not None:
                maxstack[0] = max(maxstack[0], ad.st - 0x50 + 4)
            i += 1; continue
        if op == 31 and xo == 467:  # mtctr
            v = use(rd)
            if (x >> 11) & 31 != 9:
                raise Fail('mtspr')
            ctr[0] = v; i += 1; continue
        is_call = (op == 18 and (x & 3) == 1) or (op == 19 and xo == 528 and (x & 1)) or tail is not None
        if is_call:
            if op == 19:
                target = ('ind', ctr[0])
                if ctr[0] is None:
                    raise Fail('ctr')
            else:
                target = ('dir', tgt(a, i, w)) if tail is None else ('dir', tail)
            # args
            hi = -1
            for k in range(8):
                r = 3 + k
                if dirty[r] and not cons[r] and R[r] is not None:
                    hi = k
            args = []
            for k in range(hi + 1):
                r = 3 + k
                v = R[r]
                if v is None:
                    raise Fail('gap arg r%d' % r)
                cons[r] = True
                if v.p is not None:
                    maxp[0] = max(maxp[0], v.p)
                args.append(v)
            if tail is None and False:
                pass
            ncall[0] += 1
            rv = 'v%d' % ncall[0]
            def argstr(v):
                if v.st is not None:
                    return '(int)(s+%d)' % (v.st - 0x50) if v.st - 0x50 else '(int)s'
                return v.s
            for v in args:
                if v.st is not None:
                    maxstack[0] = max(maxstack[0], v.st - 0x50 + 4); lines_flag['stack'] = True
            astr = ', '.join(argstr(v) for v in args)
            if target[0] == 'dir':
                h = target[1]
                nm = hname % h
                externs.setdefault('fn', {}).setdefault(h, []).append(len(args))
                cexp = '%s_a%d(%s)' % (nm, len(args), astr) if False else '%s(%s)' % (nm, astr)
                calls.append((h, len(args)))
                stmts.append('    int %s = %s;' % (rv, cexp) + ('' if True else ''))
                stmts[-1] = ('CALL', h, len(args), astr, rv)
            else:
                v = target[1]
                stmts.append('    int %s = ((int (*)(%s))%s)(%s);' % (rv, ', '.join(['int'] * len(args)), v.s, astr))
                calls.append((None, len(args)))
            for q in range(3, 13):
                R[q] = None; dirty[q] = False; cons[q] = False
            R[3] = V(rv, ret=ncall[0]); dirty[3] = True; cons[3] = False
            ctr[0] = None
            if tail is not None:
                done = True; break
            i += 1; continue
        raise Fail('op %08x' % x)
    # return
    rv = R[3]
    if rv is None:
        raise Fail('no retval')
    ret = rv.s
    if rv.p is not None:
        maxp[0] = max(maxp[0], rv.p)
    if rv.st is not None:
        raise Fail('ret stack')
    if rv.c is not None and 0x82000000 <= rv.c < 0x83000000:
        raise Fail('ret const addr')
    return dict(stmts=stmts, ret=ret, frame=frame[0], maxstack=maxstack[0], maxp=maxp[0], stack=lines_flag['stack'], externs=externs, rvret=rv.ret)
