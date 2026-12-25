"""Build the single-EXE release using native GCC (MS x64 ABI), GNU PE ld,
official MSYS2 MinGW CRT and statically linked WebP archives."""
import subprocess,os
from pathlib import Path
base=Path(__file__).resolve().parent
build=base/'build';build.mkdir(exist_ok=True)
tc=base/'toolchain';codec=base/'codec'
os.chdir(build)
def run(*args):subprocess.run(args,check=True)
run('gcc','-DIMAGEFIT_STATIC_WEBP','-mabi=ms','-mno-red-zone','-mcmodel=large','-ffreestanding','-fshort-wchar','-fno-stack-protector','-fno-pie','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fno-builtin','-fno-tree-loop-distribute-patterns','-fno-jump-tables','-fno-reorder-functions','-fno-merge-constants','-fno-ident','-Os','-Wall','-Wextra','-Wno-misleading-indentation','-c',str(base/'squeezer.c'),'-o','squeezer.elf.o')
run('objcopy','-R','.comment','-R','.note.GNU-stack','-O','pe-x86-64','squeezer.elf.o','squeezer.o')
run('python3',str(base/'fixreloc.py'),'squeezer.elf.o','squeezer.o')
run('ld','-mi386pep','--subsystem','windows','--entry','WinMainCRTStartup','--dynamicbase','--high-entropy-va','--nxcompat','--major-os-version','10','--minor-os-version','0','--major-subsystem-version','6','--minor-subsystem-version','0','-Map','ImageFit.map','-o',str(build/'ImageFit-unstripped.exe'),str(tc/'crt2.o'),str(tc/'crtbegin.o'),'squeezer.o','--start-group',str(codec/'libwebp.a'),str(codec/'libsharpyuv.a'),'-L'+str(tc),'-lmingw32','-lgcc','-lgcc_eh','-lmingwex','-lucrt','-luser32','-lgdi32','-lgdiplus','-lcomdlg32','-lole32','-lshell32','-ladvapi32','-lkernel32','--end-group',str(tc/'crtend.o'))
run('python3',str(base/'add_resources.py'),str(build/'ImageFit-unstripped.exe'),str(base/'ImageFit.ico'),str(base/'licenses'))
run('python3',str(base/'strip_symbols.py'),str(build/'ImageFit-unstripped.exe'),str(base/'ImageFit.exe'))
