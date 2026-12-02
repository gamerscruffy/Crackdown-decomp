import csv,struct
d=open('orig/default.pe','rb').read()
def W(a,n):
    o=a-0x82000000; return [struct.unpack('>I',d[o+4*i:o+4*i+4])[0] for i in range(n)]
def sx(v,b=16): v&=(1<<b)-1; return v-(1<<b) if v&(1<<(b-1)) else v
def tgt(a,i,w):
    off=w[i]&0x3fffffc
    if off&0x2000000: off-=0x4000000
    return a+4*i+off
def todo(size=None):
    return [r for r in csv.DictReader(open('functions.csv')) if r['status']=='todo' and (size is None or int(r['size'])==size)]
def members(ref_addr,n,allowed):
    ref=W(ref_addr,n);out=[]
    for r in todo(n*4):
        a=int(r['address'],16);w=W(a,n)
        if not set(i for i in range(n) if w[i]!=ref[i])-set(allowed): out.append((a,w))
    return out
def imm(w,hi,lo):  # lis hi + addi/subi lo
    return ((w[hi]&0xffff)<<16)+sx(w[lo]) if (w[lo]>>26)==14 else None
def cstr(va):
    o=va-0x82000000;e=d.index(b'\0',o);return d[o:e]
def lit(b):
    s=''
    for c in b:
        if c==34: s+=chr(92)+'"'
        elif c==92: s+=chr(92)*2
        elif c==10: s+=chr(92)+'n'
        elif c==13: s+=chr(92)+'r'
        elif c==9: s+=chr(92)+'t'
        elif 32<=c<127: s+=chr(c)
        else: s+=chr(92)+'x%02x'%c
    return '"'+s+'"'
