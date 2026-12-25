"""Read resources independently from saved PE; verify icon group against ICO."""
import struct as S
from pathlib import Path
base=Path(__file__).resolve().parent
exe=(base/'ImageFit.exe').read_bytes()
ico=(base/'ImageFit.ico').read_bytes()
pe=S.unpack_from('<I',exe,0x3c)[0]
opt=pe+24
count=S.unpack_from('<H',exe,pe+6)[0]
sh=opt+S.unpack_from('<H',exe,pe+20)[0]
rva,length=S.unpack_from('<II',exe,opt+112+16)
section=None
for i in range(count):
    p=sh+40*i
    if exe[p:p+8]==b'.rsrc\0\0\0':
        section=S.unpack_from('<IIII',exe,p+8)
assert section and section[0]==length and section[1]==rva
vs,va,rawsize,raw=section
assert (S.unpack_from('<I',exe,opt+56)[0] >= va+vs)
blob=exe[raw:raw+vs]
assert len(blob)==length
def lookup(ids):
    off=0
    for i,key in enumerate(ids):
        num_names,num_ids=S.unpack_from('<HH',blob,off+12)
        assert num_names==0
        entries=dict(S.unpack_from('<II',blob,off+16+j*8) for j in range(num_ids))
        e=entries[key]
        if i<len(ids)-1:
            assert e&0x80000000
            off=e&0x7fffffff
        else:
            assert not e&0x80000000
            data,size,code,reserved=S.unpack_from('<IIII',blob,e)
            assert data>=rva and data+size<=rva+length
            return blob[data-rva:data-rva+size]
group=lookup([14,101,1033])
header=S.unpack_from('<HHH',group,0)
assert header==S.unpack_from('<HHH',ico,0)
sizes=[]
for i in range(header[2]):
    w,h,c,r,planes,bpp,n,icon_id=S.unpack_from('<BBBBHHIH',group,6+i*14)
    iw,ih,ic,ir,ip,ib,ins,offset=S.unpack_from('<BBBBHHII',ico,6+i*16)
    assert (w,h,c,r,planes,bpp,n)==(iw,ih,ic,ir,ip,ib,ins)
    data=lookup([3,icon_id,1033])
    assert data==ico[offset:offset+n]
    if data.startswith(b'\x89PNG'):
        width,height=S.unpack_from('>II',data,16)
        assert width==(w or 256) and height==(h or 256)
    else:
        assert S.unpack_from('<IiiHH',data,0)==(40,w,h*2,1,32)
    sizes.append(w or 256)
assert sizes==[16,20,24,32,40,48,64,128,256]
version=lookup([16,1,1033])
assert S.unpack_from('<H',version,0)[0]==len(version)
assert 'VS_VERSION_INFO'.encode('utf-16le') in version
for value in ('ProductName','FileDescription','ImageFit.exe','ImageFit','14.0.0.0'):
    assert value.encode('utf-16le') in version
for i,name in enumerate(['WebP-COPYING.txt','COPYING','COPYING.MinGW-w64-runtime.txt','COPYING.MinGW-w64.txt','COPYING.RUNTIME','COPYING3']):
    assert lookup([10,200+i,1033])==(base/'licenses'/name).read_bytes()
source=(base/'squeezer.c').read_text()
assert 'W("ImageFit")' in source and '(PCWSTR)101' in source and 'WM_SETICON,1' in source and 'WM_SETICON,0' in source
print('Verified icon resource group at all nine sizes, version metadata, and explicit large/small window icon assignment.')
