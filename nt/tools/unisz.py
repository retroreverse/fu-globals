#!/usr/bin/env python3
"""Extract InstallShield 3 .Z archives (PKWARE DCL implode)."""
import struct, sys, os

LITLEN=[11,124,8,7,28,7,188,13,76,4,10,8,12,10,12,10,8,23,8,9,7,6,7,8,7,6,55,8,23,24,12,11,7,9,11,12,6,7,22,5,7,24,6,11,9,6,7,22,7,11,38,7,9,8,25,11,8,11,9,12,8,12,5,38,5,38,5,11,7,5,6,21,6,10,53,8,7,24,10,27,44,253,253,253,252,252,252,13,12,45,12,45,12,61,12,45,44,173]
LENLEN=[2,35,36,53,38,23]
DISTLEN=[2,20,53,230,247,151,248]
BASE=[3,2,4,5,6,7,8,9,10,12,16,24,40,72,136,264]
EXTRA=[0,0,0,0,0,0,0,0,1,2,3,4,5,6,7,8]

def table(rep):
    ln=[]
    for v in rep: ln += [v&15]*((v>>4)+1)
    cnt=[0]*16
    for l in ln: cnt[l]+=1
    offs=[0]*16
    for i in range(1,15): offs[i+1]=offs[i]+cnt[i]
    sym=[0]*len(ln)
    for s,l in enumerate(ln):
        if l: sym[offs[l]]=s; offs[l]+=1
    return cnt,sym

LIT,LEN,DIST=table(LITLEN),table(LENLEN),table(DISTLEN)

def explode(d):
    pos=2; buf=0; n=0; out=bytearray()
    lit,dbits=d[0],d[1]
    def bits(k):
        nonlocal pos,buf,n
        while n<k: buf|=d[pos]<<n; pos+=1; n+=8
        v=buf&((1<<k)-1); buf>>=k; n-=k
        return v
    def decode(h):
        cnt,sym=h; code=first=index=0
        for l in range(1,14):
            code|=bits(1)^1
            c=cnt[l]
            if code<first+c: return sym[index+code-first]
            index+=c; first=(first+c)<<1; code<<=1
        raise ValueError('bad code')
    while True:
        if bits(1):
            s=decode(LEN); l=BASE[s]+bits(EXTRA[s])
            if l==519: return bytes(out)
            s=2 if l==2 else dbits
            dist=(decode(DIST)<<s)+bits(s)+1
            for _ in range(l): out.append(out[-dist])
        else: out.append(decode(LIT) if lit else bits(8))

def main(path,dest):
    d=open(path,'rb').read()
    assert d[:4]==b'\x13\x5d\x65\x8c'
    ndirs,=struct.unpack_from('<H',d,49); p,=struct.unpack_from('<I',d,41)
    dirs=[]
    for _ in range(ndirs):
        nf,cs,nl=struct.unpack_from('<HHH',d,p)
        dirs.append((nf,d[p+6:p+6+nl].decode('latin1'))); p+=cs
    for nf,dn in dirs:
        for _ in range(nf):
            us,cs,off,date,time,=struct.unpack_from('<IIIHH',d,p+3)
            size,=struct.unpack_from('<H',d,p+23); nl=d[p+29]
            nm=d[p+30:p+30+nl].decode('latin1')
            data=explode(d[off:off+cs]); assert len(data)==us,(nm,len(data),us)
            dd=os.path.join(dest,dn.replace('\\','/')); os.makedirs(dd,exist_ok=True)
            open(os.path.join(dd,nm),'wb').write(data)
            print(f"{dn}\\{nm} {us} {1980+(date>>9)}-{date>>5&15:02}-{date&31:02} {time>>11:02}:{time>>5&63:02}:{(time&31)*2:02}")
            p+=size
main(*sys.argv[1:])
