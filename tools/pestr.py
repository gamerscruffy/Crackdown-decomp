import struct,sys
d=open('orig/default.pe','rb').read()
e=struct.unpack_from('<I',d,0x3c)[0]
n=struct.unpack_from('<H',d,e+6)[0]
opt=struct.unpack_from('<H',d,e+20)[0]
base=struct.unpack_from('<I',d,e+24+28)[0]
secs=[]
o=e+24+opt
for i in range(n):
    vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8+i*40)
    secs.append((base+va,vs,rp,rs))
def rd(a):
    for va,vs,rp,rs in secs:
        if va<=a<va+vs:
            p=rp+a-va;q=d.index(b'\0',p);return d[p:q].decode('latin1')
for a in sys.argv[1:]: print(a,repr(rd(int(a,16))))
