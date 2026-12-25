"""Preserve ELF RELA addends and section symbol targets in converted PE COFF.
GNU objcopy's ELF->COFF conversion doesn't retain these correctly on this host.
All application relocations are 64-bit absolute under -mcmodel=large.
"""
from pathlib import Path
import struct as s
import sys

def strz(data,offset):
 return data[offset:data.index(b'\0',offset)].decode('ascii')

def elf_read(path):
 data=Path(path).read_bytes()
 assert data[:6]==b'\x7fELF\x02\x01'
 shoff=s.unpack_from('<Q',data,40)[0]
 ents,n,shstr=s.unpack_from('<HHH',data,58)
 sh=[s.unpack_from('<IIQQQQIIQQ',data,shoff+i*ents) for i in range(n)]
 st=sh[shstr]; strings=data[st[4]:st[4]+st[5]]
 sections=[strz(strings,h[0]) for h in sh]
 sym=next(h for h in sh if h[1]==2)
 st=sh[sym[6]]; strings=data[st[4]:st[4]+st[5]]
 symbols=[]
 for off in range(sym[4],sym[4]+sym[5],sym[9]):
  name,info,other,idx,val,size=s.unpack_from('<IBBHQQ',data,off)
  symbols.append((strz(strings,name),info&15,idx,val))
 relocs=[]
 for h in sh:
  if h[1]!=4:continue
  name=sections[h[7]]
  for off in range(h[4],h[4]+h[5],h[9]):
   addr,info,addend=s.unpack_from('<QQq',data,off)
   assert info&0xffffffff==1, 'Non-ADDR64 relocation'
   relocs.append((name,addr,symbols[info>>32],addend))
 return sections,relocs

def patch(elf,coff):
 sections,relocs=elf_read(elf)
 b=bytearray(Path(coff).read_bytes())
 mach,ns,ts,symbase,nsyms,opts,flags=s.unpack_from('<HHIIIHH',b)
 assert mach==0x8664 and opts==0
 strbase=symbase+18*nsyms
 csections={}
 for i in range(ns):
  pos=20+i*40
  name=bytes(b[pos:pos+8]).split(b'\0')[0].decode()
  vs,va,rawsize,rawptr,relptr,lineptr,nrel,nline,flags=s.unpack_from('<IIIIIIHHI',b,pos+8)
  csections[name]=(i+1,rawptr,relptr,nrel)
 csymbols={}; anchors={}
 i=0
 while i<nsyms:
  pos=symbase+i*18
  nm=bytes(b[pos:pos+8])
  name=strz(b,strbase+s.unpack_from('<I',nm,4)[0]) if nm[:4]==b'\0'*4 else nm.split(b'\0')[0].decode()
  value,sec,typ,storage,numaux=s.unpack_from('<IhHBB',b,pos+8)
  csymbols[name]=(i,value,sec)
  if sec>0 and (sec not in anchors or value<anchors[sec][1]):anchors[sec]=(i,value,sec)
  i+=1+numaux
 patched=0
 for section,addr,(name,typ,idx,val),add in relocs:
  secnum,raw,rel,nrel=csections[section]
  match=[rel+j*10 for j in range(nrel) if s.unpack_from('<I',b,rel+j*10)[0]==addr]
  assert len(match)==1
  if typ==3: # STT_SECTION
   target=csections[sections[idx]][0]
   symbol,anchor,_=anchors[target]
   add=add+val-anchor
  else:
   symbol,anchor,_=csymbols[name]
   # Defined named symbols already have their symbol offset in COFF.
  s.pack_into('<IIH',b,match[0],addr,symbol,1)
  s.pack_into('<Q',b,raw+addr,add&0xffffffffffffffff)
  patched+=1
 Path(coff).write_bytes(b)
 print('Corrected',patched,'PE relocations')
if __name__=='__main__':patch(sys.argv[1],sys.argv[2])
