"""Map a key-switch parser's keys to its cases by simulating the compare tree.

Usage: python -I tools/keysim.py <ppcdis dump of the function> 0 <key hex> ...
Prints each key, the case address its compares reach, and the r3-relative offsets that case stores to.
"""
import re,sys
L=[l for l in open(sys.argv[1]).read().splitlines() if re.match(r'^[0-9A-F]{8}:',l)]
ins={int(l[:8],16):l[20:] for l in L}
addrs=sorted(ins)
def u32(x): return x & 0xffffffff
def s32(x): x=u32(x); return x-(1<<32) if x>>31 else x
def run(key):
    pc=addrs[0]; r={4:key}; cr={}
    for _ in range(400):
        t=ins[pc]; nxt=pc+4
        m=re.match(r'lis r(\d+), (-?0x[0-9a-f]+)',t)
        if m: r[int(m[1])]=u32(int(m[2],16)<<16)
        m=re.match(r'ori r(\d+), r(\d+), (0x[0-9a-f]+)',t)
        if m: r[int(m[1])]=r[int(m[2])]|int(m[3],16)
        m=re.match(r'subis r(\d+), r(\d+), (0x[0-9a-f]+)',t)
        if m: r[int(m[1])]=u32(r[int(m[2])]-(int(m[3],16)<<16))
        m=re.match(r'addis r(\d+), r(\d+), (-?0x[0-9a-f]+)',t)
        if m: r[int(m[1])]=u32(r[int(m[2])]+(int(m[3],16)<<16))
        m=re.match(r'(subic\.|subi|addic\.|addi) r(\d+), r(\d+), (-?0x[0-9a-f]+)',t)
        if m:
            v=int(m[4],16); v=-v if m[1].startswith('sub') else v
            r[int(m[2])]=u32(r[int(m[3])]+v)
            if m[1].endswith('.'): cr[0]=(s32(r[int(m[2])]),0)
        m=re.match(r'cmpw cr(\d), r(\d+), r(\d+)',t)
        if m: cr[int(m[1])]=(s32(r[int(m[2])]),s32(r[int(m[3])]))
        m=re.match(r'cmpwi cr(\d), r(\d+), (-?0x[0-9a-f]+)',t)
        if m: cr[int(m[1])]=(s32(r[int(m[2])]),int(m[3],16))
        m=re.match(r'cmplwi cr(\d), r(\d+), (0x[0-9a-f]+)',t)
        if m: cr[int(m[1])]=(u32(r[int(m[2])]),int(m[3],16))
        m=re.match(r'(b|beq|bne|bgt|blt|bge|ble)(?: cr(\d))?,? ?(-?0x[0-9a-f]+)',t)
        if m and not t.startswith('bl '):
            c=int(m[2]) if m[2] else 0
            op=m[1]; tgt=pc+int(m[3],16)
            if op=='b': take=True
            else:
                a,b=cr[c]; take={'beq':a==b,'bne':a!=b,'bgt':a>b,'blt':a<b,'bge':a>=b,'ble':a<=b}[op]
            if take: nxt=tgt
        if t.startswith('blr') or 'lwz r11, 0x0(r5)' in t or 'lwz r10, 0x0(r5)' in t: return pc
        pc=nxt
    return None
for k in sys.argv[3:]:
    kv=int(k,16); pc=run(kv)
    # collect stores until blr/b
    st=[];p=pc;cnt=0
    while p in ins and cnt<80:
        t=ins[p]
        m=re.search(r'st(?:fs|w|fd) \w+, (-?0x[0-9a-f]+)\(r3\)',t)
        if m: st.append(m[1])
        if t.startswith('blr') or re.match(r'b -?0x',t): break
        p+=4;cnt+=1
    calls=[x for x in [ins[q] for q in range(pc,p+4,4) if q in ins] if x.startswith('bl ')]
    print(k, bytes.fromhex(k[2:]).decode(), hex(pc) if pc else None, st, len(calls))
