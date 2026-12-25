"""Embed the original ICO and a VS_VERSION_INFO resource in a PE32+ EXE.

This project uses GNU ld for PE cross-linking without Windows SDK/windres.
Resources are appended as a read-only .rsrc section with standard numeric
type/name/language directories; code and relocations are left untouched.
"""
from pathlib import Path
import struct as S
import sys
def align(x,n=4):return (x+n-1)//n*n
def pad(b,n=4):return b+b"\0"*(align(len(b),n)-len(b))
def u16(x):return x.encode("utf-16le")+b"\0\0"
def version_node(key,value=b"",kind=0,children=(),value_length=None):
    if value_length is None:value_length=len(value)//2 if kind==1 else len(value)
    b=pad(S.pack("<HHH",0,value_length,kind)+u16(key))
    b+=value
    for child in children:b=pad(b)+child
    return S.pack("<H",len(b))+b[2:]
def version_info():
    def string(k,v):return version_node(k,u16(v),1)
    values={
        "FileDescription":"ImageFit - Image Resizer and Compressor",
        "FileVersion":"14.0.0.0","InternalName":"ImageFit",
        "OriginalFilename":"ImageFit.exe","ProductName":"ImageFit",
        "ProductVersion":"14.0.0.0",
    }
    table=version_node("040904B0",kind=1,children=[string(k,v) for k,v in values.items()])
    strings=version_node("StringFileInfo",kind=1,children=[table])
    translation=version_node("Translation",S.pack("<HH",1033,1200))
    var=version_node("VarFileInfo",kind=1,children=[translation])
    fixed=S.pack("<13I",0xFEEF04BD,0x10000,14<<16,0,14<<16,0,0x3f,0,0x40004,1,0,0,0)
    return version_node("VS_VERSION_INFO",fixed,children=[strings,var])
def icon_resources(ico):
    reserved,typ,n=S.unpack_from("<HHH",ico)
    assert reserved==0 and typ==1 and n>0 and len(ico)>=6+n*16
    group=bytearray(S.pack("<HHH",0,1,n))
    icons={}
    for i in range(n):
        w,h,c,r,planes,bpp,size,off=S.unpack_from("<BBBBHHII",ico,6+16*i)
        assert 0<size<=len(ico)-off
        icons[i+1]={1033:ico[off:off+size]}
        group+=S.pack("<BBBBHHIH",w,h,c,r,planes,bpp,size,i+1)
    return {3:icons,14:{101:{1033:bytes(group)}},16:{1:{1033:version_info()}}}
def resource_section(tree,rva):
    out=bytearray()
    def reserve(n):
        off=len(out);out.extend(b"\0"*n);return off
    def directory(node):
        pos=reserve(16+8*len(node))
        S.pack_into("<IIHHHH",out,pos,0,0,0,0,0,len(node))
        for index,(key,entry) in enumerate(sorted(node.items())):
            if isinstance(entry,dict): where=directory(entry)|0x80000000
            else:
                where=reserve(16)
                out.extend(b"\0"*(align(len(out))-len(out)))
                data_offset=len(out);out.extend(entry)
                out.extend(b"\0"*(align(len(out))-len(out)))
                S.pack_into("<IIII",out,where,rva+data_offset,len(entry),0,0)
            S.pack_into("<II",out,pos+16+8*index,key,where)
        return pos
    assert directory(tree)==0
    return bytes(out)
def embed(exe_path,ico_path,licenses_path):
    exe=bytearray(exe_path.read_bytes())
    pe=S.unpack_from("<I",exe,60)[0];assert exe[pe:pe+4]==b"PE\0\0"
    count=S.unpack_from("<H",exe,pe+6)[0]
    opt=pe+24;assert S.unpack_from("<H",exe,opt)[0]==0x20b
    sizeopt=S.unpack_from("<H",exe,pe+20)[0];sections=opt+sizeopt
    secalign,filealign=S.unpack_from("<II",exe,opt+32)
    header_size=S.unpack_from("<I",exe,opt+60)[0]
    assert sections+40*(count+1)<=header_size
    assert S.unpack_from("<II",exe,opt+112+2*8)==(0,0)
    rawend=header_size;vaend=0
    for i in range(count):
        p=sections+40*i
        vsize,va,rsize,rptr=S.unpack_from("<IIII",exe,p+8)
        rawend=max(rawend,rptr+rsize);vaend=max(vaend,va+max(vsize,rsize))
    start=align(rawend,filealign);rva=align(vaend,secalign)
    assert start==rawend
    tree=icon_resources(ico_path.read_bytes())
    # Include the third-party license notices inside the single EXE as RCDATA.
    notices=[licenses_path/'WebP-COPYING.txt',licenses_path/'COPYING',licenses_path/'COPYING.MinGW-w64-runtime.txt',licenses_path/'COPYING.MinGW-w64.txt',licenses_path/'COPYING.RUNTIME',licenses_path/'COPYING3']
    tree[10]={200+i:{1033:p.read_bytes()} for i,p in enumerate(notices)}
    blob=resource_section(tree,rva)
    raw=pad(blob,filealign)
    # The original GNU linker puts COFF symbols immediately after sections.
    # Insert the new section before them and adjust the single symbol pointer.
    symptr=S.unpack_from("<I",exe,pe+12)[0]
    assert symptr==rawend
    assert not S.unpack_from("<II",exe,opt+112+4*8)[0] # no Authenticode
    exe[start:start]=raw
    S.pack_into("<I",exe,pe+12,symptr+len(raw))
    S.pack_into("<H",exe,pe+6,count+1)
    init=S.unpack_from("<I",exe,opt+8)[0]
    S.pack_into("<I",exe,opt+8,init+len(raw))
    S.pack_into("<I",exe,opt+56,align(rva+len(blob),secalign))
    S.pack_into("<I",exe,opt+64,0) # optional PE checksum unused for GUI EXE
    S.pack_into("<II",exe,opt+112+2*8,rva,len(blob))
    S.pack_into("<8sIIIIIIHHI",exe,sections+count*40,b".rsrc\0\0\0",len(blob),rva,len(raw),start,0,0,0,0,0x40000040)
    exe_path.write_bytes(exe)
    print("Embedded icons and version metadata:",len(blob),"resource bytes")
if __name__=="__main__":embed(Path(sys.argv[1]),Path(sys.argv[2]),Path(sys.argv[3]))
