"""Remove the trailing COFF symbol/string table only (not PE unwind,
imports, relocations, icons or license resources). No executable packing."""
import struct as S
from pathlib import Path
import sys

def strip(src,dst):
    b=bytearray(src.read_bytes());pe=S.unpack_from("<I",b,60)[0];opt=pe+24
    nsec=S.unpack_from("<H",b,pe+6)[0]
    sh=opt+S.unpack_from("<H",b,pe+20)[0]
    ptr,num=S.unpack_from("<II",b,pe+12)
    assert ptr and num and not S.unpack_from("<II",b,opt+112+6*8)[0] # no debug
    end=max(S.unpack_from("<I",b,sh+40*i+16)[0]+S.unpack_from("<I",b,sh+40*i+20)[0] for i in range(nsec))
    assert end==ptr
    slen=S.unpack_from("<I",b,ptr+num*18)[0];assert ptr+num*18+slen==len(b)
    S.pack_into("<II",b,pe+12,0,0)
    dst.write_bytes(b[:ptr])
    print("Removed COFF symbols:",len(b)-ptr,"bytes; final EXE:",ptr,"bytes")
if __name__=="__main__":strip(Path(sys.argv[1]),Path(sys.argv[2]))
