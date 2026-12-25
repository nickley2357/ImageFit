"""Verify application relocations, static codec, and official CRT startup."""
import struct as s,re
from pathlib import Path
from fixreloc import elf_read,strz
base=Path(__file__).resolve().parent
exe=(base/'build/ImageFit-unstripped.exe').read_bytes()
release=(base/'ImageFit.exe').read_bytes()
assert exe[:2]==b'MZ'
pe=s.unpack_from('<I',exe,0x3c)[0]
assert exe[pe:pe+4]==b'PE\0\0'
machine,ns,t,symbase,nsyms,opts,flags=s.unpack_from('<HHIIIHH',exe,pe+4)
assert machine==0x8664 and flags&2
# The stripped release must preserve every loaded byte and all PE headers
# except for removal of the two COFF symbol bookkeeping fields.
assert len(release)==symbase
assert release[:pe+12]==exe[:pe+12] and release[pe+12:pe+20]==b'\0'*8
assert release[pe+20:]==exe[pe+20:symbase]
opt=pe+24
assert s.unpack_from('<H',exe,opt)[0]==0x20b
entry=s.unpack_from('<I',exe,opt+16)[0]
imagebase=s.unpack_from('<Q',exe,opt+24)[0]
assert s.unpack_from('<H',exe,opt+68)[0]==2
assert s.unpack_from('<H',exe,opt+70)[0]&0x160==0x160 # NX, ASLR, high entropy
sections={};byindex={}
for i in range(ns):
 pos=opt+opts+i*40
 name=exe[pos:pos+8].split(b'\0')[0].decode()
 size,rva,rawsize,rawptr=s.unpack_from('<IIII',exe,pos+8)
 sections[name]=(size,rva,rawsize,rawptr);byindex[i+1]=(name,rva)
def addr_to_offset(addr,n=1):
 rva=addr-imagebase
 for size,v,rawsize,ptr in sections.values():
  if v<=rva and rva+n<=v+rawsize:return ptr+rva-v
 raise ValueError(hex(addr))
strbase=symbase+nsyms*18
symbols={};i=0
while i<nsyms:
 pos=symbase+i*18
 nm=exe[pos:pos+8]
 name=strz(exe,strbase+s.unpack_from('<I',nm,4)[0]) if nm[:4]==b'\0'*4 else nm.split(b'\0')[0].decode()
 val,sec,typ,st,aux=s.unpack_from('<IhHBB',exe,pos+8)
 if sec>0 and st==2:symbols[name]=imagebase+byindex[sec][1]+val
 i+=1+aux
assert symbols['WinMainCRTStartup']==imagebase+entry
linkmap=(base/'build/ImageFit.map').read_text()
app={n:(int(v,16),int(sz,16)) for n,v,sz in re.findall(r'^ (\.[\w.]+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+) squeezer\.o$',linkmap,re.M)}
elfsections,relocs=elf_read(base/'build/squeezer.elf.o')
for name,offset,(sym,ty,idx,val),add in relocs:
 va,size=app[name];assert offset+8<=size
 got=s.unpack_from('<Q',exe,addr_to_offset(va+offset,8))[0]
 expected=app[elfsections[idx]][0]+val+add if idx in range(1,len(elfsections)) else symbols[sym]+add
 assert got==expected,(name,hex(offset),sym,hex(got),hex(expected))
# Walk imports directly; no external WebP, MSYS2, or GCC DLLs.
rva,length=s.unpack_from('<II',exe,opt+112+8)
off=addr_to_offset(imagebase+rva,20);dlls=[]
while True:
 desc=s.unpack_from('<IIIII',exe,off)
 if not any(desc):break
 dlls.append(strz(exe,addr_to_offset(imagebase+desc[3])).lower());off+=20
allowed={'comdlg32.dll','gdi32.dll','gdiplus.dll','kernel32.dll','ole32.dll','shell32.dll','user32.dll','advapi32.dll','ucrtbase.dll'}
assert all(d in allowed or d.startswith('api-ms-win-crt-') and d.endswith('.dll') for d in dlls),dlls
for func in ['WebPEncodeBGRA','WebPDecodeBGRAInto','WebPGetFeaturesInternal','WebPFree','SharpYuvConvert','___chkstk_ms','__stack_chk_fail','__memcpy_chk','__memset_chk','__main']:
 assert func in symbols and sections['.text'][1]<=symbols[func]-imagebase<sections['.text'][1]+sections['.text'][0],func
assert '__stack_chk_guard' in symbols
# Prove the real guard initialization function is in the CRT constructor list.
guard=re.search(r'^ \.text\.startup\s+(0x[0-9a-f]+)\s+0x[0-9a-f]+ .*libmingwex\.a\(.*stack_chk_guard\.o\)$',linkmap,re.M)
assert guard
ctor_addr=symbols['__CTOR_LIST__']
ctor=s.unpack_from('<QQ',exe,addr_to_offset(ctor_addr,16))
assert ctor[0]==0xffffffffffffffff and ctor[1]==int(guard.group(1),16),ctor
print('Verified all',len(relocs),'application addresses and native CRT entry, ASLR/high entropy and DEP.')
print('Verified statically linked WebP/SharpYUV, genuine bounds checks and stack guard constructor.')
print('Verified only Windows system DLL imports:',', '.join(dlls))
