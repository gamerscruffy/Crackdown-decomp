from lib import *
import struct as st

def rf(va):
    o = va - 0x82000000
    return st.unpack('>f', d[o:o + 4])[0]

import traceback
def dbg():
    import sys
    if DBG: print('fail line',sys._getframe(1).f_lineno)
    return None
DBG=False
def simulate(a, n):
    """Straight-line wrapper with one bl: params r3..r10 = p0..p7.
    Returns dict(call, args(list of exprs r3..r10 at call), stores[(op,off,val)], tail) or None."""
    w = W(a, n)
    R = {3 + i: ('p', i) for i in range(8)}
    F = {}
    stores = []
    call = None
    snap = None
    i = 0
    while i < n and (w[i] >> 26) != 37:
        i += 1
    if i >= n:
        return dbg()
    frame = -sx(w[i])
    homes = set()
    i += 1
    for i in range(i, n):
        x = w[i]
        op = x >> 26
        rd = (x >> 21) & 31
        ra = (x >> 16) & 31
        rb = (x >> 11) & 31
        im = sx(x)
        if x == 0x4e800020:
            break
        if x == 0x7d8803a6 or x == 0x7d8802a6:
            continue
        if op == 31 and ((x >> 1) & 0x3ff) == 444 and rd == rb:
            R[ra] = R.get(rd)
        elif op == 15:
            R[rd] = ('c', (x & 0xffff) << 16) if ra == 0 else None
        elif op == 14:
            if ra == 1:
                R[rd] = ('s', im)
            elif ra == 0:
                R[rd] = ('c', im & 0xffffffff)
            else:
                b = R.get(ra)
                if b and b[0] == 'c':
                    R[rd] = ('c', (b[1] + im) & 0xffffffff)
                elif b and b[0] == 'p':
                    R[rd] = ('padd', b[1], im)
                else:
                    R[rd] = None
        elif op == 48 and ra != 1:
            b = R.get(ra)
            if not (b and b[0] == 'c'):
                return dbg()
            F[rd] = ('f', rf((b[1] + im) & 0xffffffff))
        elif op in (36, 38, 44, 52):
            if ra != 1:
                return dbg()
            if im < 0:
                continue
            if im >= frame:
                v = R.get(rd)
                if v is None or v[0] != 'p' or v[1] != (im - frame - 0x18) // 4 or op != 36:
                    return dbg()
                homes.add(v[1])
                continue
            v = F.get(rd) if op == 52 else R.get(rd)
            if v is None:
                return dbg()
            stores.append((op, im, v))
        elif op == 18 and (x & 3) == 1:
            if call is not None:
                return dbg()
            call = tgt(a, i, w)
            snap = dict(R)
            for q in range(3, 13):
                R[q] = None
            R[3] = ('ret',)
        elif op == 18 and (x & 3) == 0:
            return dbg()
        elif op in (37,) or (op == 32 and ra == 1 and im < 0 and rd == 12):
            continue
        else:
            return dbg()
    if call is None:
        return dbg()
    return dict(call=call, args=[snap.get(r) for r in range(3, 11)], stores=stores, homes=homes, frame=frame, rv=R.get(3))
