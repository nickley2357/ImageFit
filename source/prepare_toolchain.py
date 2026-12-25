"""Extract verified official upstream archives into the build-only folders.
Download the three pinned archives using the URLs in README; do not run or
install them. Requires Python 3, tar, and zstd on Linux.
Usage: python3 prepare_toolchain.py WEBP_PACKAGE CRT_PACKAGE GCC_PACKAGE
"""
import hashlib,subprocess,sys
from pathlib import Path
base=Path(__file__).resolve().parent
if len(sys.argv)!=4:raise SystemExit(__doc__)
webp,crt,gcc=[Path(p).resolve() for p in sys.argv[1:]]
expected={
    webp:'34ff8396c403d484c8777ad49ad0fc06dfb94fadf6f14bcf84d50c45bc6fd17e',
    crt:'70e07cad0db01e5f2d8a84a8c30df1704a7e9e470af3eb887d08cdb6648ef8a5',
    gcc:'b2c6512797a4c1f359c9aef077225b9584f2db0bc481e0c86e8df830bbf3e77f'
}
for path,digest in expected.items():
    with path.open('rb') as f:actual=hashlib.file_digest(f,'sha256').hexdigest()
    if actual!=digest:raise SystemExit(f'SHA-256 mismatch: {path}')
def extract(package,dest,strip,members):
    out=base/dest;out.mkdir(exist_ok=True)
    subprocess.run(['tar','--zstd','-xf',str(package),'-C',str(out),f'--strip-components={strip}',*members],check=True)
extract(webp,'codec',2,['ucrt64/lib/libwebp.a','ucrt64/lib/libsharpyuv.a'])
extract(crt,'toolchain',2,['ucrt64/lib/'+x for x in ('crt2.o','libmingw32.a','libmingwex.a','libucrt.a','libkernel32.a','libuser32.a','libgdi32.a','libgdiplus.a','libcomdlg32.a','libole32.a','libshell32.a','libadvapi32.a')])
extract(gcc,'toolchain',5,['ucrt64/lib/gcc/x86_64-w64-mingw32/16.2.0/'+x for x in ('crtbegin.o','crtend.o','libgcc.a','libgcc_eh.a')])
extract(crt,'licenses',4,['ucrt64/share/licenses/crt/'+x for x in ('COPYING','COPYING.MinGW-w64-runtime.txt','COPYING.MinGW-w64.txt')])
extract(gcc,'licenses',4,['ucrt64/share/licenses/gcc/'+x for x in ('COPYING.RUNTIME','COPYING3')])
text=subprocess.check_output(['tar','--zstd','-xOf',str(webp),'ucrt64/share/licenses/libwebp/COPYING'])
(base/'licenses'/'WebP-COPYING.txt').write_bytes(text)
print('Verified and extracted build-only dependencies.')
