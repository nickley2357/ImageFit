/* ImageFit - native Win32 x64, GDI+ and statically linked libwebp 1.6.0. */
typedef unsigned short WCHAR;
typedef unsigned int UINT;
typedef unsigned int DWORD;
typedef signed int BOOL;
typedef unsigned long long U64;
typedef long long S64;
typedef void * HANDLE;
typedef HANDLE HWND;
typedef HANDLE HINSTANCE;
typedef HANDLE HDC;
typedef HANDLE HBRUSH;
typedef HANDLE HFONT;
typedef HANDLE HMENU;
typedef HANDLE GPIMAGE;
typedef HANDLE GPGRAPHICS;
typedef U64 WPARAM;
typedef S64 LPARAM;
typedef S64 LRESULT;
typedef const WCHAR * PCWSTR;
typedef WCHAR * PWSTR;
typedef struct {int x,y;} POINT;
typedef struct {int left,top,right,bottom;} RECT;
typedef struct {UINT x,y,w,h;} CROPBOX;
typedef struct {HDC dc;HANDLE bitmap,oldBitmap;int w,h;} PREVIEWBUFFER;
typedef struct {DWORD lo,hi;} FILETIME;
typedef struct {DWORD attrs;FILETIME created,accessed,written;DWORD high,low;} ATTRDATA;
typedef struct {DWORD attrs;FILETIME created,accessed,written;DWORD serial,high,low,links,indexHigh,indexLow;} FILEINFO;
typedef struct {DWORD d1;unsigned short d2,d3;unsigned char d4[8];} GUID;
typedef LRESULT (*WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct {UINT cbSize,style;WNDPROC wndproc;int clsExtra,wndExtra;HINSTANCE instance;HANDLE icon,cursor;HBRUSH background;PCWSTR menuName,className;HANDLE smallIcon;} WNDCLASS;
typedef struct {HWND hwnd;UINT message;WPARAM wparam;LPARAM lparam;DWORD time;POINT pt;DWORD private_;} MSG;
typedef struct {HDC dc;BOOL erase;RECT rect;BOOL restore,update;unsigned char reserved[32];} PAINT;
typedef struct {
 DWORD size;HWND owner;HINSTANCE instance;PCWSTR filter;PWSTR customFilter;DWORD maxCustom,filterIndex;
 PWSTR file;DWORD maxFile;PWSTR fileTitle;DWORD maxFileTitle;PCWSTR initialDir,title;DWORD flags;
 unsigned short fileOffset,fileExtension;PCWSTR defExt;LPARAM custom;void *hook;PCWSTR templateName;
 void *reserved;DWORD reserved2,flagsEx;
} OFN;
typedef struct {UINT version;void *debug;BOOL noThread,noExternal;} GDIINPUT;
typedef struct {GUID guid;DWORD count,type;void*value;} ENCPARAM;
typedef struct {UINT count;ENCPARAM parameter;} ENCPARAMS;
typedef struct {DWORD id,length;unsigned short type;void *value;} PROPITEM;
typedef struct {UINT width,height;int stride,pixelFormat;void *scan0;U64 reserved;} BITMAPDATA;
typedef struct {int width,height,has_alpha,has_animation,format;DWORD pad[5];} WEBPFEATURES;
typedef struct {DWORD cb,faults;U64 peakWorking,working,peakPaged,paged,peakNonPaged,nonPaged,pagefile,peakPagefile,privateUsage;} MEMCOUNTERS;
#define N ((void*)0)
#define W(x) ((PCWSTR)L##x)
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_TABSTOP 0x00010000u
#define WS_BORDER 0x00800000u
#define WS_VSCROLL 0x00200000u
#define WS_CLIPCHILDREN 0x02000000u
#define SRCCOPY 0x00cc0020u
#define WM_CREATE 1
#define WM_DESTROY 2
#define WM_CLOSE 0x10
#define WM_PAINT 0x0f
#define WM_COMMAND 0x111
#define WM_CTLCOLORSTATIC 0x138
#define WM_DROPFILES 0x233
#define WM_MOUSEMOVE 0x200
#define WM_LBUTTONDOWN 0x201
#define WM_LBUTTONUP 0x202
#define WM_CAPTURECHANGED 0x215
#define WM_CANCELMODE 0x1f
#define WM_TIMER 0x113
#define WM_SETFONT 0x30
#define WM_SETICON 0x80
#define WM_APP 0x8000
#define CB_ADDSTRING 0x143
#define CB_SETCURSEL 0x14e
#define CB_GETCURSEL 0x147
#define ID_OPEN 101
#define ID_COMPRESS 102
#define ID_SAVE 103
#define ID_SIZE 104
#define ID_UNIT 105
#define ID_FORMAT 106
#define ID_USE_CROP_SIZE 108
#define ID_WIDTH 109
#define ID_HEIGHT 110
#define ID_ASPECT 111
#define ID_LIMIT 112
#define ID_SHRINK 113
#define ID_RESET_CROP 114
#define RATIO_ORIGINAL 0
#define RATIO_4_3 1
#define RATIO_16_9 2
#define RATIO_SQUARE 3
#define RATIO_FREE 4
#define BM_GETCHECK 0xf0
#define BM_SETCHECK 0xf1
#define EN_CHANGE 0x300
#define MAX_DIM 8192u
#define MAX_PIXELS 24000000ull
#define MAX_INPUT 536870912ull
#define MAX_WEBP_SOURCE_PIXELS 64000000ull
#define ARGB32 0x26200a
#define PREVIEW_W 420u
#define PREVIEW_H 264u
#define CLR(r,g,b) ((DWORD)((r)|((g)<<8)|((b)<<16)))
#define ARGB(a,r,g,b) ((DWORD)(((DWORD)(a)<<24)|((r)<<16)|((g)<<8)|(b)))
#define LENGTH(x) (sizeof(x)/sizeof((x)[0]))
#define IMPORT(ret,name,args) extern ret (*__imp_##name) args
#define API(name) (*__imp_##name)
IMPORT(void,ExitProcess,(UINT));
IMPORT(HINSTANCE,GetModuleHandleW,(PCWSTR));
IMPORT(BOOL,GetFileAttributesExW,(PCWSTR,int,ATTRDATA*));
IMPORT(HANDLE,CreateFileW,(PCWSTR,DWORD,DWORD,void*,DWORD,DWORD,HANDLE));
IMPORT(BOOL,GetFileSizeEx,(HANDLE,S64*));
IMPORT(BOOL,GetFileInformationByHandle,(HANDLE,FILEINFO*));
IMPORT(BOOL,ReadFile,(HANDLE,void*,DWORD,DWORD*,void*));
IMPORT(BOOL,WriteFile,(HANDLE,const void*,DWORD,DWORD*,void*));
IMPORT(HANDLE,GlobalAlloc,(UINT,U64));
IMPORT(void*,GlobalLock,(HANDLE));
IMPORT(BOOL,GlobalUnlock,(HANDLE));
IMPORT(HANDLE,GlobalFree,(HANDLE));
IMPORT(int,CoInitializeEx,(void*,DWORD));
IMPORT(void,CoUninitialize,(void));
IMPORT(int,CreateStreamOnHGlobal,(HANDLE,BOOL,void**));
IMPORT(int,GetHGlobalFromStream,(void*,HANDLE*));
IMPORT(HANDLE,GetCurrentProcess,(void));
IMPORT(BOOL,K32GetProcessMemoryInfo,(HANDLE,MEMCOUNTERS*,DWORD));
IMPORT(U64,SetTimer,(HWND,U64,UINT,void*));
IMPORT(U64,GetTickCount64,(void));
IMPORT(BOOL,KillTimer,(HWND,U64));
IMPORT(int,lstrcmpiW,(PCWSTR,PCWSTR));

IMPORT(HANDLE,CreateThread,(void*,U64,DWORD(*)(void*),void*,DWORD,DWORD*));
IMPORT(BOOL,CloseHandle,(HANDLE));
IMPORT(BOOL,GetOpenFileNameW,(OFN*));
IMPORT(BOOL,GetSaveFileNameW,(OFN*));
IMPORT(unsigned short,RegisterClassExW,(const WNDCLASS*));
IMPORT(HWND,CreateWindowExW,(DWORD,PCWSTR,PCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*));
IMPORT(BOOL,ShowWindow,(HWND,int));
IMPORT(BOOL,UpdateWindow,(HWND));
IMPORT(BOOL,GetMessageW,(MSG*,HWND,UINT,UINT));
IMPORT(BOOL,TranslateMessage,(const MSG*));
IMPORT(BOOL,IsDialogMessageW,(HWND,MSG*));
IMPORT(LRESULT,DispatchMessageW,(const MSG*));
IMPORT(LRESULT,DefWindowProcW,(HWND,UINT,WPARAM,LPARAM));
IMPORT(void,PostQuitMessage,(int));
IMPORT(BOOL,PostMessageW,(HWND,UINT,WPARAM,LPARAM));
IMPORT(HDC,BeginPaint,(HWND,PAINT*));
IMPORT(BOOL,EndPaint,(HWND,const PAINT*));
IMPORT(BOOL,FillRect,(HDC,const RECT*,HBRUSH));
IMPORT(int,FrameRect,(HDC,const RECT*,HBRUSH));
IMPORT(HWND,SetCapture,(HWND));
IMPORT(BOOL,ReleaseCapture,(void));
IMPORT(HWND,GetCapture,(void));
IMPORT(BOOL,InvalidateRect,(HWND,const RECT*,BOOL));
IMPORT(BOOL,SetWindowTextW,(HWND,PCWSTR));
IMPORT(int,GetWindowTextW,(HWND,PWSTR,int));
IMPORT(BOOL,EnableWindow,(HWND,BOOL));
IMPORT(LRESULT,SendMessageW,(HWND,UINT,WPARAM,LPARAM));
IMPORT(int,MessageBoxW,(HWND,PCWSTR,PCWSTR,UINT));
IMPORT(HANDLE,LoadCursorW,(HINSTANCE,PCWSTR));
IMPORT(HANDLE,LoadIconW,(HINSTANCE,PCWSTR));
IMPORT(HANDLE,LoadImageW,(HINSTANCE,PCWSTR,UINT,int,int,UINT));
IMPORT(int,GetSystemMetrics,(int));
IMPORT(BOOL,DestroyIcon,(HANDLE));
IMPORT(BOOL,UnregisterClassW,(PCWSTR,HINSTANCE));
IMPORT(BOOL,AdjustWindowRectEx,(RECT*,DWORD,BOOL,DWORD));
IMPORT(BOOL,DestroyWindow,(HWND));
IMPORT(int,DrawTextW,(HDC,PCWSTR,int,RECT*,UINT));
IMPORT(HBRUSH,CreateSolidBrush,(DWORD));
IMPORT(HFONT,CreateFontW,(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,PCWSTR));
IMPORT(HANDLE,SelectObject,(HDC,HANDLE));
IMPORT(HDC,CreateCompatibleDC,(HDC));
IMPORT(HANDLE,CreateCompatibleBitmap,(HDC,int,int));
IMPORT(BOOL,DeleteDC,(HDC));
IMPORT(BOOL,BitBlt,(HDC,int,int,int,int,HDC,int,int,DWORD));
IMPORT(BOOL,DeleteObject,(HANDLE));
IMPORT(int,SetBkMode,(HDC,int));
IMPORT(DWORD,SetTextColor,(HDC,DWORD));
IMPORT(void,DragAcceptFiles,(HWND,BOOL));
IMPORT(UINT,DragQueryFileW,(HANDLE,UINT,PWSTR,UINT));
IMPORT(void,DragFinish,(HANDLE));
IMPORT(int,GdiplusStartup,(U64*,const GDIINPUT*,void*));
IMPORT(void,GdiplusShutdown,(U64));
IMPORT(int,GdipLoadImageFromFile,(PCWSTR,GPIMAGE*));
IMPORT(int,GdipDisposeImage,(GPIMAGE));
IMPORT(int,GdipGetImageWidth,(GPIMAGE,UINT*));
IMPORT(int,GdipGetImageHeight,(GPIMAGE,UINT*));
IMPORT(int,GdipGetImageRawFormat,(GPIMAGE,GUID*));
IMPORT(int,GdipGetPropertyItemSize,(GPIMAGE,DWORD,UINT*));
IMPORT(int,GdipGetPropertyItem,(GPIMAGE,DWORD,UINT,PROPITEM*));
IMPORT(int,GdipImageRotateFlip,(GPIMAGE,int));
IMPORT(int,GdipCreateBitmapFromScan0,(int,int,int,int,unsigned char*,GPIMAGE*));
IMPORT(int,GdipGetImageGraphicsContext,(GPIMAGE,GPGRAPHICS*));
IMPORT(int,GdipGraphicsClear,(GPGRAPHICS,DWORD));
IMPORT(int,GdipSetInterpolationMode,(GPGRAPHICS,int));
IMPORT(int,GdipSetPixelOffsetMode,(GPGRAPHICS,int));
IMPORT(int,GdipDrawImageRectI,(GPGRAPHICS,GPIMAGE,int,int,int,int));
IMPORT(int,GdipDrawImageRectRectI,(GPGRAPHICS,GPIMAGE,int,int,int,int,int,int,int,int,int,void*,void*,void*));
IMPORT(int,GdipCreateSolidFill,(DWORD,void**));
IMPORT(int,GdipFillRectangleI,(GPGRAPHICS,void*,int,int,int,int));
IMPORT(int,GdipDeleteBrush,(void*));
IMPORT(int,GdipDeleteGraphics,(GPGRAPHICS));
IMPORT(int,GdipCreateFromHDC,(HDC,GPGRAPHICS*));
IMPORT(int,GdipSaveImageToStream,(GPIMAGE,void*,const GUID*,const ENCPARAMS*));
IMPORT(int,GdipLoadImageFromStream,(void*,GPIMAGE*));
IMPORT(int,GdipBitmapLockBits,(GPIMAGE,const RECT*,UINT,int,BITMAPDATA*));
IMPORT(int,GdipBitmapUnlockBits,(GPIMAGE,BITMAPDATA*));
#ifdef IMAGEFIT_STATIC_WEBP
extern int WebPGetFeaturesInternal(const unsigned char*,U64,WEBPFEATURES*,int);
extern unsigned char *WebPDecodeBGRAInto(const unsigned char*,U64,unsigned char*,U64,int);
extern U64 WebPEncodeBGRA(const unsigned char*,int,int,int,float,unsigned char**);
extern void WebPFree(void*);
extern U64 _beginthreadex(void*,UINT,DWORD(*)(void*),void*,UINT,UINT*);
#define WEBP_API(name) name
#else
IMPORT(int,WebPGetFeaturesInternal,(const unsigned char*,U64,WEBPFEATURES*,int));
IMPORT(unsigned char*,WebPDecodeBGRAInto,(const unsigned char*,U64,unsigned char*,U64,int));
IMPORT(U64,WebPEncodeBGRA,(const unsigned char*,int,int,int,float,unsigned char**));
IMPORT(void,WebPFree,(void*));
#define WEBP_API(name) API(name)
#endif

static HWND mainWindow,openBtn,compressBtn,saveBtn,sizeEdit,unitCombo,formatCombo,fileNameLabel,sourceLabel,cropLabel,outLabel,sourceSizeLabel,outSizeLabel,statusLabel,memoryLabel;
static HWND useCropSizeBtn,sizeModeLabel,widthEdit,heightEdit,ratioCombo,resetCropBtn,limitCheck,shrinkCheck;
static HINSTANCE instance;
static HFONT font,boldFont,smallFont;
static HBRUSH bgBrush,panelBrush,cropDarkBrush,cropLightBrush;
static U64 gdiToken;
static GPIMAGE originalPreview,outputPreview;
static PREVIEWBUFFER sourceBase,paintFrame;
static int sourceCacheValid;
static WCHAR sourcePath[1024],savePath[1024],dropPath[1024];
static WCHAR sourceDisplay[1200],outputDisplay[1200],statusText[400],targetText[64];
static HANDLE outputMemory;
static GPIMAGE workerPreview;
static UINT requestWidth,requestHeight;
static int resizeEnabled,limitEnabled,allowShrink,adjusting,workerError;
static int jobCropEnabled,ratioMode=RATIO_ORIGINAL,customSize;
static CROPBOX crop,jobCrop,dragCrop;
static int dragMode,dragChanged,dragMouseX,dragMouseY,dragInfoDirty;
static UINT dragX,dragY,dragCornerX,dragCornerY;
static U64 dragInfoTick;
static U64 sourceBytes,limitBytes,outputBytes;
static FILETIME sourceWritten;
static UINT sourceWidth,sourceHeight,outWidth,outHeight;
static int selectedFormat,outputFormat,originalFormat,unchanged,busy,worked,selected;
static PCWSTR appTitle=W("ImageFit");
static RECT sourceRect={20,82,410,326},outputRect={430,82,820,326};
static const GUID jpegEncoder={0x557cf401,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
static const GUID pngEncoder={0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
static const GUID qualityGuid={0x1d5be4b5,0xfa4a,0x452d,{0x9c,0xdd,0x5d,0xb3,0x51,0x05,0xe7,0xeb}};
static const GUID bmpEncoder={0x557cf400,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
static const GUID gifEncoder={0x557cf402,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
static const GUID tiffEncoder={0x557cf405,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
static const DWORD jpegRaw=0xb96b3cae,pngRaw=0xb96b3caf;
static int rawformat(DWORD d){return d==jpegRaw?1:d==pngRaw?2:d==0xb96b3cab?3:d==0xb96b3cb0?4:d==0xb96b3cb1?5:0;}
static const GUID* codec(int fmt){switch(fmt){case 1:return &jpegEncoder;case 2:return &pngEncoder;case 3:return &bmpEncoder;case 4:return &gifEncoder;case 5:return &tiffEncoder;default:return N;}}
static PCWSTR formatname(int fmt){switch(fmt){case 1:return W("JPEG");case 2:return W("PNG");case 3:return W("BMP");case 4:return W("GIF");case 5:return W("TIFF");case 6:return W("WebP");default:return W("Original format");}}
static PCWSTR extension(int fmt){switch(fmt){case 1:return W(".jpg");case 2:return W(".png");case 3:return W(".bmp");case 4:return W(".gif");case 5:return W(".tiff");case 6:return W(".webp");default:return W("");}}
#ifdef IMAGEFIT_STATIC_WEBP
/* Use Windows UCRT's optimized implementations for the app and codec. */
extern void *memset(void*,int,U64);
extern void *memcpy(void*,const void*,U64);
#else
void *memset(void *p,int c,U64 n){unsigned char *b=p;while(n--)*b++=(unsigned char)c;return p;}
void *memcpy(void *p,const void *s,U64 n){unsigned char *d=p;const unsigned char *a=s;while(n--)*d++=*a++;return p;}
#endif
static int slen(PCWSTR s){int n=0;while(s[n])n++;return n;}
static void copy(PWSTR dst,PCWSTR src,int cap){int i=0;while(i<cap-1&&src[i]){dst[i]=src[i];i++;}dst[i]=0;}
static void cat(PWSTR dst,PCWSTR src,int cap){int n=slen(dst);if(n<cap)copy(dst+n,src,cap-n);}
static void addnum(PWSTR dst,U64 x,int cap){WCHAR b[32];int i=0,n=slen(dst);do{b[i++]=(WCHAR)('0'+x%10);x/=10;}while(x);while(i&&n<cap-1)dst[n++]=b[--i];dst[n]=0;}
static PCWSTR basename(PCWSTR s){PCWSTR b=s;while(*s){if(*s=='\\'||*s=='/')b=s+1;s++;}return b;}
static void addbytes(PWSTR dst,U64 n,int cap){
 WCHAR digits[32];int i=0;do{digits[i++]=(WCHAR)('0'+n%10);n/=10;}while(n);
 int pos=slen(dst);while(i&&pos<cap-1){dst[pos++]=digits[--i];if(i&&i%3==0&&pos<cap-1)dst[pos++]=',';}dst[pos]=0;cat(dst,W(" B"),cap);
}
/* Use binary units for display only. Preserve the exact byte count.
   Truncate to hundredths so a value just below 1 MiB is never shown as
   1024.00 KiB (and the target remains evaluated against exact bytes). */
static void addfilesize(PWSTR dst,U64 n,int cap){
 if(n<1024){addbytes(dst,n,cap);return;}
 U64 unit=n>=1048576ull?1048576ull:1024ull;
 U64 fraction=((n%unit)*100)/unit;
 addnum(dst,n/unit,cap);cat(dst,W("."),cap);if(fraction<10)cat(dst,W("0"),cap);addnum(dst,fraction,cap);
 cat(dst,unit==1048576ull?W(" MiB ("):W(" KiB ("),cap);
 addbytes(dst,n,cap);cat(dst,W(")"),cap);
}
static void adddims(PWSTR dst,UINT w,UINT h,int cap){addnum(dst,w,cap);cat(dst,W(" x "),cap);addnum(dst,h,cap);cat(dst,W(" px"),cap);}
static void dialog(PCWSTR message){API(MessageBoxW)(mainWindow,message,appTitle,0x30);}
/* Win32 controls repaint on WM_SETTEXT even for unchanged labels. Avoid
   that work and do not force synchronous paint while mouse messages arrive. */
static void settext_changed(HWND hwnd,PCWSTR text){
 if(!hwnd)return;
 WCHAR old[400];int n=API(GetWindowTextW)(hwnd,old,LENGTH(old)),len=slen(text);
 if(n==len&&len<(int)LENGTH(old)-1){
  int i=0;while(i<len&&old[i]==text[i])i++;if(i==len)return;
 }
 API(SetWindowTextW)(hwnd,text);
}
static void setstatus(PCWSTR text){settext_changed(statusLabel,text);}
static int fileinfo(PCWSTR name,U64*size,FILETIME*written){ATTRDATA a;if(!API(GetFileAttributesExW)(name,0,&a)||(a.attrs&16))return 0;*size=((U64)a.high<<32)|a.low;if(written)*written=a.written;return 1;}
/* An HGLOBAL-backed IStream writes encoded bytes to memory, not files.
   Ownership stays with the caller; accepted buffers are transferred, never copied. */
typedef struct {
 void *query,*addref;unsigned int (*release)(void*);
 int (*read)(void*,void*,DWORD,DWORD*);
 int (*write)(void*,const void*,DWORD,DWORD*);
 int (*seek)(void*,S64,DWORD,U64*);
 int (*setsize)(void*,U64);
} STREAMVTBL;
static STREAMVTBL *vt(void* st){return *(STREAMVTBL**)st;}
static void streamrelease(void** st){if(*st){vt(*st)->release(*st);*st=N;}}
static int streamsize(void *st,U64 *n){return vt(st)->seek(st,0,2,n)>=0&&vt(st)->seek(st,0,0,N)>=0&&*n>0;}
static void freeblock(HANDLE *h){if(*h){API(GlobalFree)(*h);*h=N;}}
static void freebytes(void){freeblock(&outputMemory);}
static int readblock(PCWSTR path,U64 *size,HANDLE *result,U64 exclusiveLimit){
 HANDLE h=API(CreateFileW)(path,0x80000000u,1,N,3,0x08000000u,N);
 if(h==(HANDLE)-1)return 0;
 S64 n=0;int ok=0;HANDLE block=N;unsigned char *mem=N;
 if(!API(GetFileSizeEx)(h,&n)||n<=0||(U64)n>MAX_INPUT||(exclusiveLimit&&(U64)n>=exclusiveLimit))goto done;
 block=API(GlobalAlloc)(2,(U64)n);if(!block)goto done;
 mem=API(GlobalLock)(block);if(!mem)goto done;
 U64 pos=0;
 while(pos<(U64)n){DWORD got=0,chunk=(DWORD)(((U64)n-pos)>1048576?1048576:((U64)n-pos));if(!API(ReadFile)(h,mem+pos,chunk,&got,N)||!got)goto done;pos+=got;}
 API(GlobalUnlock)(block);mem=N;*result=block;block=N;*size=(U64)n;ok=1;
done:
 if(mem)API(GlobalUnlock)(block);freeblock(&block);
 API(CloseHandle)(h);return ok;
}
static int readoriginal(U64 *size){return readblock(sourcePath,size,&outputMemory,limitEnabled?limitBytes:0);}
static int samefile(PCWSTR a,PCWSTR b){
 if(API(lstrcmpiW)(a,b)==0)return 1;
 HANDLE ha=API(CreateFileW)(a,0,7,N,3,0x80,N);
 HANDLE hb=API(CreateFileW)(b,0,7,N,3,0x80,N);
 FILEINFO fa,fb;int same=0;
 if(ha!=(HANDLE)-1&&hb!=(HANDLE)-1&&API(GetFileInformationByHandle)(ha,&fa)&&API(GetFileInformationByHandle)(hb,&fb))
  same=fa.serial==fb.serial&&fa.indexHigh==fb.indexHigh&&fa.indexLow==fb.indexLow;
 if(ha!=(HANDLE)-1)API(CloseHandle)(ha);if(hb!=(HANDLE)-1)API(CloseHandle)(hb);return same;
}
static int writechosen(PCWSTR path){
 unsigned char *mem=API(GlobalLock)(outputMemory);if(!mem)return 0;
 HANDLE h=API(CreateFileW)(path,0x40000000u,0,N,2,0x80,N); /* CREATE_ALWAYS, only after user's save dialog */
 if(h==(HANDLE)-1){API(GlobalUnlock)(outputMemory);return 0;}
 U64 pos=0;int ok=0;
 while(pos<outputBytes){DWORD wrote=0,chunk=(DWORD)(outputBytes-pos>1048576?1048576:outputBytes-pos);if(!API(WriteFile)(h,mem+pos,chunk,&wrote,N)||!wrote)goto done;pos+=wrote;}
 ok=1;
done:
 if(!API(CloseHandle)(h))ok=0;API(GlobalUnlock)(outputMemory);return ok;
}
static void orient(GPIMAGE img){
 UINT n=0;
 union{U64 align;unsigned char bytes[1024];} buf;
 if(API(GdipGetPropertyItemSize)(img,0x112,&n)||n<sizeof(PROPITEM)||n>sizeof(buf))return;
 PROPITEM *pi=(PROPITEM*)buf.bytes;
 if(API(GdipGetPropertyItem)(img,0x112,n,pi)||pi->type!=3||pi->length<2||!pi->value)return;
 unsigned short val=*(unsigned short*)pi->value;
 static const int transforms[9]={0,0,4,2,6,5,1,7,3};
 if(val>=2&&val<=8)API(GdipImageRotateFlip)(img,transforms[val]);
}
/* libwebp reads/writes straight BGRA; this matches GDI+ 32bpp ARGB
   byte order on x64. Lock a fresh bitmap directly, avoiding a second
   full-sized pixel buffer except for uncommon negative-stride locks. */
static int webp_decode(const unsigned char *data,U64 size,GPIMAGE *img,UINT *w,UINT *h){
 WEBPFEATURES f={0};GPIMAGE b=N;BITMAPDATA bits={0};HANDLE scratch=N;unsigned char *mem=N;int ok=0;
 if(size<12||data[0]!='R'||data[1]!='I'||data[2]!='F'||data[3]!='F'||data[8]!='W'||data[9]!='E'||data[10]!='B'||data[11]!='P')return 0;
 if(WEBP_API(WebPGetFeaturesInternal)(data,size,&f,0x0210)||f.has_animation||f.width<=0||f.height<=0||(U64)f.width*f.height>MAX_WEBP_SOURCE_PIXELS)return 0;
 if(API(GdipCreateBitmapFromScan0)(f.width,f.height,0,ARGB32,N,&b))return 0;
 RECT region={0,0,f.width,f.height};
 if(API(GdipBitmapLockBits)(b,&region,2,ARGB32,&bits))goto done;
 if(!bits.scan0||bits.width!=(UINT)f.width||bits.height!=(UINT)f.height)goto unlock;
 if(bits.stride>=f.width*4){
  ok=WEBP_API(WebPDecodeBGRAInto)(data,size,bits.scan0,(U64)bits.stride*f.height,bits.stride)!=N;
 }else if(bits.stride<=-f.width*4){
  U64 n=(U64)f.width*f.height*4;scratch=API(GlobalAlloc)(2,n);if(!scratch)goto unlock;
  mem=API(GlobalLock)(scratch);if(!mem)goto unlock;
  if(WEBP_API(WebPDecodeBGRAInto)(data,size,mem,n,f.width*4)){
   for(int y=0;y<f.height;y++)memcpy((unsigned char*)bits.scan0+(S64)y*bits.stride,mem+(U64)y*f.width*4,(U64)f.width*4);
   ok=1;
  }
 }
unlock:
 if(mem)API(GlobalUnlock)(scratch);freeblock(&scratch);
 if(API(GdipBitmapUnlockBits)(b,&bits))ok=0;
done:
 if(!ok){API(GdipDisposeImage)(b);return 0;}
 *img=b;*w=(UINT)f.width;*h=(UINT)f.height;return 1;
}
static int is_webp_path(PCWSTR path){
 PCWSTR name=basename(path);int n=slen(name);if(n<5)return 0;
 const char ext[]=".webp";for(int i=0;i<5;i++){WCHAR c=name[n-5+i];if(c>='A'&&c<='Z')c+=32;if(c!=(WCHAR)ext[i])return 0;}return 1;
}
static int webp_load(PCWSTR path,GPIMAGE *img,UINT*w,UINT*h,int*fmt){
 HANDLE block=N;U64 n=0;if(!readblock(path,&n,&block,0))return 0;
 unsigned char *data=API(GlobalLock)(block);int ok=data&&webp_decode(data,n,img,w,h);
 if(data)API(GlobalUnlock)(block);freeblock(&block);if(ok&&fmt)*fmt=6;return ok;
}
static int loadpreview(PCWSTR p,GPIMAGE *img,UINT*w,UINT*h,int*fmt){
 if(is_webp_path(p))return webp_load(p,img,w,h,fmt);
 if(API(GdipLoadImageFromFile)(p,img))return webp_load(p,img,w,h,fmt);
 GUID f={0};API(GdipGetImageRawFormat)(*img,&f);
 if(fmt)*fmt=rawformat(f.d1);
 orient(*img);
 if(API(GdipGetImageWidth)(*img,w)||API(GdipGetImageHeight)(*img,h)||!*w||!*h){
 API(GdipDisposeImage)(*img);*img=N;return 0;
 }return 1;
}
static void resetoutput(void){
 if(outputPreview){API(GdipDisposeImage)(outputPreview);outputPreview=N;}
 freebytes();outputBytes=0;worked=0;unchanged=0;API(SetWindowTextW)(outLabel,W(""));API(SetWindowTextW)(outSizeLabel,W(""));API(EnableWindow)(saveBtn,0);API(InvalidateRect)(mainWindow,&outputRect,0);
}
static void settings_status(void);
static void settings_changed(void){
 if(busy||adjusting||!selected)return;
 if(worked)resetoutput();
 settings_status();
}
static void clearoriginal(void){
 sourceCacheValid=0;if(originalPreview){API(GdipDisposeImage)(originalPreview);originalPreview=N;}selected=0;*sourcePath=0;
 resetoutput();
}
static int checked(HWND hwnd){return API(SendMessageW)(hwnd,BM_GETCHECK,0,0)==1;}
static void check(HWND hwnd,int yes){API(SendMessageW)(hwnd,BM_SETCHECK,yes?1:0,0);}
static void writenum(HWND hwnd,U64 n){WCHAR t[32]={0};addnum(t,n,LENGTH(t));settext_changed(hwnd,t);}
static int readdim(HWND hwnd,UINT*out){
 WCHAR t[32];API(GetWindowTextW)(hwnd,t,LENGTH(t));U64 n=0;int i=0;
 while(t[i]>='0'&&t[i]<='9'){n=n*10+(t[i++]-'0');if(n>MAX_DIM)return 0;}
 if(!i||t[i]||!n)return 0;*out=(UINT)n;return 1;
}
/* All crop geometry uses source-pixel boundaries; the display rectangle is
   only a mapping for mouse input and painting. No cropped pixel buffer. */
static UINT min_u(UINT a,UINT b){return a<b?a:b;}
static UINT max_u(UINT a,UINT b){return a>b?a:b;}
static UINT clamp_u64(S64 x,UINT lo,UINT hi){return x<(S64)lo?lo:x>(S64)hi?hi:(UINT)x;}
static UINT udiff(UINT a,UINT b){return a>b?a-b:b-a;}
static int cropvalid(CROPBOX c,UINT w,UINT h){return c.w&&c.h&&c.x<=w&&c.y<=h&&c.w<=w-c.x&&c.h<=h-c.y;}
static int cropfull(CROPBOX c,UINT w,UINT h){return !c.x&&!c.y&&c.w==w&&c.h==h;}
static int cropsame(CROPBOX a,CROPBOX b){return a.x==b.x&&a.y==b.y&&a.w==b.w&&a.h==b.h;}
static void ratio_values(int mode,UINT sw,UINT sh,UINT *rw,UINT *rh){
 *rw=sw;*rh=sh;
 if(mode==RATIO_4_3){*rw=4;*rh=3;}
 else if(mode==RATIO_16_9){*rw=16;*rh=9;}
 else if(mode==RATIO_SQUARE){*rw=1;*rh=1;}
}
static CROPBOX centered_crop(UINT sw,UINT sh,int mode){
 CROPBOX c={0,0,sw,sh};
 if(mode==RATIO_ORIGINAL||mode==RATIO_FREE||!sw||!sh)return c;
 UINT rw,rh;ratio_values(mode,sw,sh,&rw,&rh);
 UINT k=min_u(sw/rw,sh/rh);
 if(k){c.w=k*rw;c.h=k*rh;}
 else if((U64)sw*rh>(U64)sh*rw)c.w=max_u(1,(UINT)((U64)sh*rw/rh));
 else c.h=max_u(1,(UINT)((U64)sw*rh/rw));
 c.x=(sw-c.w)/2;c.y=(sh-c.h)/2;return c;
}
static CROPBOX move_crop(CROPBOX c,S64 dx,S64 dy,UINT sw,UINT sh){
 c.x=clamp_u64((S64)c.x+dx,0,sw-c.w);c.y=clamp_u64((S64)c.y+dy,0,sh-c.h);return c;
}
/* Anchor at the opposite corner. Constrain fixed presets to integer
   multiples whenever possible; use nearest pixel dimensions for tiny
   selections or Original (whose ratio can be highly non-integral). */
static CROPBOX drag_region(UINT ax,UINT ay,UINT bx,UINT by,int mode,UINT sw,UINT sh){
 int sx=bx<ax?-1:1,sy=by<ay?-1:1;
 if(ax==sw)sx=-1;if(ay==sh)sy=-1;
 UINT limw=sx<0?ax:sw-ax,limh=sy<0?ay:sh-ay;
 UINT w=max_u(1,udiff(ax,bx)),h=max_u(1,udiff(ay,by));
 if(mode==RATIO_FREE){w=min_u(w,limw);h=min_u(h,limh);}
 else{
  UINT rw,rh;ratio_values(mode,sw,sh,&rw,&rh);
  if(!rw||!rh)return centered_crop(sw,sh,mode);
  double want=((double)w*rw+(double)h*rh)/((double)rw*rw+(double)rh*rh);
  double capx=(double)limw/rw,capy=(double)limh/rh;
  double cap=capx<capy?capx:capy;if(want>cap)want=cap;
  if(mode!=RATIO_ORIGINAL&&cap>=1){
   UINT maxk=min_u(limw/rw,limh/rh),k=min_u(maxk,max_u(1,(UINT)(want+.5)));
   w=k*rw;h=k*rh;
  }else{
   w=min_u(limw,max_u(1,(UINT)(want*rw+.5)));
   h=min_u(limh,max_u(1,(UINT)(want*rh+.5)));
  }
 }
 return (CROPBOX){sx<0?ax-w:ax,sy<0?ay-h:ay,w,h};
}
static RECT image_rect(const RECT*box,UINT iw,UINT ih){
 RECT r=*box;if(!iw||!ih)return r;
 int aw=box->right-box->left-12,ah=box->bottom-box->top-12;
 int w,h;
 if((U64)iw*ah>(U64)ih*aw){w=aw;h=(int)((U64)ih*aw/iw);}
 else{h=ah;w=(int)((U64)iw*ah/ih);}
 if(w<1)w=1;if(h<1)h=1;
 r.left=box->left+6+(aw-w)/2;r.top=box->top+6+(ah-h)/2;r.right=r.left+w;r.bottom=r.top+h;return r;
}
static UINT to_source(int v,int lo,int hi,UINT n){
 if(v<=lo)return 0;if(v>=hi)return n;
 return (UINT)(((U64)(v-lo)*n+(UINT)(hi-lo)/2)/(UINT)(hi-lo));
}
static int to_display(UINT v,int lo,int hi,UINT n){return lo+(int)(((U64)v*(hi-lo)+n/2)/n);}
static RECT display_crop(CROPBOX c,RECT r,UINT sw,UINT sh){
 return (RECT){to_display(c.x,r.left,r.right,sw),to_display(c.y,r.top,r.bottom,sh),
  to_display(c.x+c.w,r.left,r.right,sw),to_display(c.y+c.h,r.top,r.bottom,sh)};
}
static int inrect(RECT r,int x,int y){return x>=r.left&&x<=r.right&&y>=r.top&&y<=r.bottom;}
static int same_rect(RECT a,RECT b){return a.left==b.left&&a.top==b.top&&a.right==b.right&&a.bottom==b.bottom;}
static int intersects(RECT a,RECT b){return a.left<b.right&&a.right>b.left&&a.top<b.bottom&&a.bottom>b.top;}
static S64 mouse_delta(int now,int start,int span,UINT sourceSpan){
 if(!span)return 0;
 S64 d=((S64)now-start)*sourceSpan;
 return d>=0?(d+span/2)/span:-((-d+span/2)/span);
}
/* Three separate states: ratio determines selection shape; crop determines
   source pixels; customSize determines whether dimensions follow the crop.
   The file-size controls are independent and never written by these handlers. */
static UINT native_width(void){return crop.w;}
static UINT native_height(void){return crop.h;}
static void crop_info(void){
 copy(sourceDisplay,W("Crop region (source): "),LENGTH(sourceDisplay));adddims(sourceDisplay,crop.w,crop.h,LENGTH(sourceDisplay));
 settext_changed(cropLabel,sourceDisplay);
}
static void source_info(void){
 copy(sourceDisplay,W("Original: "),LENGTH(sourceDisplay));adddims(sourceDisplay,sourceWidth,sourceHeight,LENGTH(sourceDisplay));
 settext_changed(sourceLabel,sourceDisplay);crop_info();
}
static void sync_size_mode(void){
 settext_changed(sizeModeLabel,!selected?W("Requested resolution"):customSize?W("Requested resolution: custom"):W("Requested resolution: crop"));
 API(EnableWindow)(useCropSizeBtn,!busy&&selected&&customSize);
}
static void resetdims(void){
 adjusting=1;writenum(widthEdit,native_width());writenum(heightEdit,native_height());adjusting=0;
}
static void use_crop_size(void){
 if(busy||!selected)return;
 customSize=0;resetdims();sync_size_mode();settings_changed();
}
/* Round to the nearest whole pixel; retain the dimension the user edited. */
static U64 adapted_dimension(UINT n,int width_changed,int mode,UINT sw,UINT sh){
 UINT rw,rh;ratio_values(mode,sw,sh,&rw,&rh);
 if(!rw||!rh||!n||mode==RATIO_FREE)return 0;
 UINT numerator=width_changed?rh:rw,denominator=width_changed?rw:rh;
 U64 result=((U64)n*numerator+denominator/2)/denominator;
 return result?result:1;
}
static void dimensions_changed(int width_changed){
 if(adjusting||busy||!selected||ratioMode==RATIO_FREE)return;
 UINT n=0;HWND target=width_changed?heightEdit:widthEdit;
 adjusting=1;
 if(readdim(width_changed?widthEdit:heightEdit,&n)){
  U64 other=adapted_dimension(n,width_changed,ratioMode,sourceWidth,sourceHeight);
  if(other)writenum(target,other);else settext_changed(target,W(""));
 }else settext_changed(target,W(""));
 adjusting=0;
}
static int output_dimensions(UINT *w,UINT *h){
 if(!customSize){*w=native_width();*h=native_height();return *w&&*h;}
 return readdim(widthEdit,w)&&readdim(heightEdit,h)&&(U64)(*w)*(*h)<=MAX_PIXELS;
}
static int free_size_stretches(UINT w,UINT h){
 if(ratioMode!=RATIO_FREE||!customSize||!crop.w||!crop.h)return 0;
 /* Differences below pixel-rounding precision are not meaningful. */
 U64 lhs=(U64)w*crop.h,rhs=(U64)h*crop.w;
 U64 diff=lhs>rhs?lhs-rhs:rhs-lhs;
 return diff>max_u(crop.w,crop.h);
}
static int readlimit(U64*result);
static void settings_status(void){
 if(!selected)return;
 UINT w=0,h=0;U64 cap=0;
 if(!output_dimensions(&w,&h)){setstatus(W("Enter dimensions of 1-8192 px, up to 24 MP."));return;}
 if(checked(limitCheck)&&!readlimit(&cap)){setstatus(W("Enter a valid file limit (at least 1 KB)."));return;}
 if(free_size_stretches(w,h)){setstatus(W("Free size: output proportions differ; the crop will stretch."));return;}
 if(!originalPreview){setstatus(W("Preview unavailable. You can still resize or convert."));return;}
 setstatus(customSize?W("Drag crop to reframe; requested resolution stays fixed."):W("Drag selection or corners; output follows crop size."));
}
static void dimension_user_changed(int width_changed){
 if(adjusting||busy||!selected)return;
 customSize=1;dimensions_changed(width_changed);sync_size_mode();settings_changed();
}
static void update_controls(void){
 int limit=checked(limitCheck);
 API(EnableWindow)(ratioCombo,!busy&&selected);
 API(EnableWindow)(resetCropBtn,!busy&&selected);
 API(EnableWindow)(widthEdit,!busy&&selected);API(EnableWindow)(heightEdit,!busy&&selected);
 API(EnableWindow)(limitCheck,!busy);API(EnableWindow)(sizeEdit,!busy&&limit);API(EnableWindow)(unitCombo,!busy&&limit);API(EnableWindow)(shrinkCheck,!busy&&limit);
 sync_size_mode();
}
/* Crop changes never alter a custom output size. In crop-pixel mode the
   two size fields follow the selection. No checkboxes are implicitly changed. */
static void update_crop_fields(void){
 crop_info();
 if(!customSize)resetdims();
}
static void crop_changed(CROPBOX next){
 if(!cropvalid(next,sourceWidth,sourceHeight))return;
 int changedSize=crop.w!=next.w||crop.h!=next.h;
 crop=next;
 if(changedSize)update_crop_fields();
 settings_changed();API(InvalidateRect)(mainWindow,&sourceRect,0);
}
static void reset_crop(void){
 if(busy||!selected)return;
 CROPBOX c=centered_crop(sourceWidth,sourceHeight,ratioMode);
 if(!cropsame(crop,c))crop_changed(c);
}
static void select_ratio(int mode){
 if(busy||!selected||mode<RATIO_ORIGINAL||mode>RATIO_FREE||mode==ratioMode)return;
 ratioMode=mode;
 /* Every ratio switch has the same behavior: largest centered crop.
    Custom width remains unchanged and the new locked ratio derives height.
    Free size leaves both custom fields alone. */
 if(customSize&&mode!=RATIO_FREE)dimensions_changed(1);
 crop_changed(centered_crop(sourceWidth,sourceHeight,ratioMode));
}
static void init_selection(void){
 sourceCacheValid=0;crop=centered_crop(sourceWidth,sourceHeight,ratioMode);
 customSize=0;resetdims();source_info();sync_size_mode();
}
/* A selected corner has priority over moving the box; clicking the image
   outside the selection starts a fresh rectangle. Handles use screen px. */
static void start_crop_drag(HWND hwnd,int x,int y){
 if(busy||!selected||!originalPreview||dragMode)return;
 RECT r=image_rect(&sourceRect,sourceWidth,sourceHeight);
 RECT c=display_crop(crop,r,sourceWidth,sourceHeight);
 RECT hit={r.left-5,r.top-5,r.right+5,r.bottom+5};
 if(!inrect(hit,x,y))return;
 dragCrop=crop;dragMouseX=x;dragMouseY=y;dragChanged=0;dragInfoDirty=0;dragInfoTick=API(GetTickCount64)();
 int cx[4]={c.left,c.right,c.left,c.right},cy[4]={c.top,c.top,c.bottom,c.bottom};
 int nearest=-1,dist=99;
 for(int i=0;i<4;i++){int dx=x-cx[i],dy=y-cy[i];if(dx>=-6&&dx<=6&&dy>=-6&&dy<=6&&dx*dx+dy*dy<dist){nearest=i;dist=dx*dx+dy*dy;}}
 if(nearest>=0){
  dragMode=2;dragX=(nearest&1)?crop.x:crop.x+crop.w;dragY=(nearest&2)?crop.y:crop.y+crop.h;
  dragCornerX=(nearest&1)?crop.x+crop.w:crop.x;dragCornerY=(nearest&2)?crop.y+crop.h:crop.y;
 }else if(inrect(c,x,y)){dragMode=1;}
 else{
  dragMode=3;dragX=to_source(x,r.left,r.right,sourceWidth);dragY=to_source(y,r.top,r.bottom,sourceHeight);
 }
 API(SetCapture)(hwnd);
}
/* Move/corner drag uses the mouse delta from the original grab, rather
   than snapping the corner to the pointer. Update numeric fields at
   most every 33 ms and always commit the final values on release. */
static void flush_drag_fields(void){
 if(dragInfoDirty){update_crop_fields();dragInfoDirty=0;}
}
static void update_crop_drag(int x,int y){
 if(!dragMode||busy)return;
 if(!dragChanged&&x==dragMouseX&&y==dragMouseY)return;
 if(dragMode==3&&!dragChanged&&x>=dragMouseX-2&&x<=dragMouseX+2&&y>=dragMouseY-2&&y<=dragMouseY+2)return;
 RECT r=image_rect(&sourceRect,sourceWidth,sourceHeight);
 S64 dx=mouse_delta(x,dragMouseX,r.right-r.left,sourceWidth);
 S64 dy=mouse_delta(y,dragMouseY,r.bottom-r.top,sourceHeight);
 CROPBOX next;
 if(dragMode==1)next=move_crop(dragCrop,dx,dy,sourceWidth,sourceHeight);
 else{
  UINT bx=dragMode==2?clamp_u64((S64)dragCornerX+dx,0,sourceWidth):to_source(x,r.left,r.right,sourceWidth);
  UINT by=dragMode==2?clamp_u64((S64)dragCornerY+dy,0,sourceHeight):to_source(y,r.top,r.bottom,sourceHeight);
  next=drag_region(dragX,dragY,bx,by,ratioMode,sourceWidth,sourceHeight);
 }
 if(cropvalid(next,sourceWidth,sourceHeight)&&!cropsame(next,crop)){
  RECT before=display_crop(crop,r,sourceWidth,sourceHeight),after=display_crop(next,r,sourceWidth,sourceHeight);
  if(crop.w!=next.w||crop.h!=next.h)dragInfoDirty=1;
  dragChanged=1;crop=next;
  if(worked)resetoutput();
  if(!same_rect(before,after))API(InvalidateRect)(mainWindow,&sourceRect,0);
 }
 if(dragInfoDirty){
  U64 now=API(GetTickCount64)();
  if(now-dragInfoTick>=33){flush_drag_fields();dragInfoTick=now;}
 }
}
static void end_crop_drag(HWND hwnd){
 if(!dragMode)return;dragMode=0;
 if(API(GetCapture)()==hwnd)API(ReleaseCapture)();
 flush_drag_fields();
 if(dragChanged)settings_status();
}
static GPIMAGE resized(GPIMAGE input,UINT w,UINT h,int fmt);
static GPIMAGE thumbnail(GPIMAGE img,UINT w,UINT h){
 if(!img||!w||!h)return N;
 double factor=1.0;if(w>PREVIEW_W)factor=(double)PREVIEW_W/w;
 if(h*factor>PREVIEW_H)factor=(double)PREVIEW_H/h;
 UINT tw=(UINT)(w*factor),th=(UINT)(h*factor);if(!tw)tw=1;if(!th)th=1;
 return resized(img,tw,th,2);
}
static void choose(PCWSTR path){
 if(busy)return;
 end_crop_drag(mainWindow);
 GPIMAGE img=N;UINT w=0,h=0;U64 length=0;int fmt=0;FILETIME written={0};
 if(!fileinfo(path,&length,&written)||!length||length>MAX_INPUT||!loadpreview(path,&img,&w,&h,&fmt)){
 dialog(is_webp_path(path)?W("Cannot open WebP. Use a valid still WebP under 512 MB and at most 64 megapixels."):W("This image cannot be opened. Choose a supported image file smaller than 512 MB."));return;}
 GPIMAGE thumb=thumbnail(img,w,h);API(GdipDisposeImage)(img);
 clearoriginal();copy(sourcePath,path,LENGTH(sourcePath));originalPreview=thumb;sourceBytes=length;sourceWritten=written;sourceWidth=w;sourceHeight=h;originalFormat=fmt;selected=1;
 init_selection();
 API(SetWindowTextW)(fileNameLabel,basename(sourcePath));sourceDisplay[0]=0;addfilesize(sourceDisplay,length,LENGTH(sourceDisplay));
 API(SetWindowTextW)(sourceSizeLabel,sourceDisplay);API(EnableWindow)(compressBtn,1);update_controls();API(InvalidateRect)(mainWindow,&sourceRect,0);settings_status();
}
static void openfile(void){
 static const WCHAR filter[]=L"Image files\0*.jpg;*.jpeg;*.png;*.bmp;*.gif;*.tif;*.tiff;*.ico;*.webp\0All files\0*.*\0\0";
 OFN f={0};dropPath[0]=0;f.size=sizeof(f);f.owner=mainWindow;f.filter=filter;f.filterIndex=1;f.file=dropPath;f.maxFile=LENGTH(dropPath);f.title=W("Choose an image");f.flags=0x02000000|0x80000|0x1000|0x800|0x8;
 if(API(GetOpenFileNameW)(&f))choose(dropPath);
}
/* Decimal MB/KB limits are converted to exact integer bytes. Fractions
   smaller than one byte round down, so the strict cap is conservative. */
static int parse_limit(PCWSTR p,U64 unit,U64*result){
 U64 whole=0,part=0,step=unit/10;int digits=0;
 while(*p==' '||*p=='\t')p++;
 while(*p>='0'&&*p<='9'){
  if(whole>1000000000ull)return 0;
  whole=whole*10+(*p++-'0');digits++;
 }
 if(*p=='.'){
  p++;while(*p>='0'&&*p<='9'){part+=(*p++-'0')*step;step/=10;digits++;}
 }
 while(*p==' '||*p=='\t')p++;
 if(*p||!digits||whole>1000000000000ull/unit)return 0;
 U64 v=whole*unit+part;
 if(v<1000||v>1000000000000ull)return 0;
 *result=v;return 1;
}
static int readlimit(U64*result){
 int count=API(GetWindowTextW)(sizeEdit,targetText,LENGTH(targetText));
 if(count>=(int)LENGTH(targetText)-1)return 0;
 int u=(int)API(SendMessageW)(unitCombo,CB_GETCURSEL,0,0);
 return parse_limit(targetText,u==1?1000:1000000,result);
}
static int webp_encode(GPIMAGE bitmap,DWORD quality,U64*size,HANDLE*result){
 BITMAPDATA bits={0};unsigned char *encoded=N,*mem=N;HANDLE scratch=N,block=N;U64 n=0;
 UINT w=0,h=0;if(API(GdipGetImageWidth)(bitmap,&w)||API(GdipGetImageHeight)(bitmap,&h)||!w||!h||w>MAX_DIM||h>MAX_DIM)return 0;
 RECT region={0,0,(int)w,(int)h};
 if(API(GdipBitmapLockBits)(bitmap,&region,1,ARGB32,&bits))return 0;
 if(bits.scan0&&bits.width&&bits.height&&bits.width<=MAX_DIM&&bits.height<=MAX_DIM){
  if(bits.stride>=(int)bits.width*4)
   n=WEBP_API(WebPEncodeBGRA)(bits.scan0,(int)bits.width,(int)bits.height,bits.stride,(float)quality,&encoded);
  else if(bits.stride<=-(int)bits.width*4){
   U64 row=(U64)bits.width*4;scratch=API(GlobalAlloc)(2,row*bits.height);
   if(scratch&&(mem=API(GlobalLock)(scratch))){
    for(UINT y=0;y<bits.height;y++)memcpy(mem+row*y,(unsigned char*)bits.scan0+(S64)y*bits.stride,row);
    n=WEBP_API(WebPEncodeBGRA)(mem,(int)bits.width,(int)bits.height,(int)row,(float)quality,&encoded);
    API(GlobalUnlock)(scratch);
   }
  }
 }
 freeblock(&scratch);
 if(API(GdipBitmapUnlockBits)(bitmap,&bits))n=0;
 if(n&&n<=MAX_INPUT&&encoded&&(block=API(GlobalAlloc)(2,n))){
  mem=API(GlobalLock)(block);if(mem){memcpy(mem,encoded,n);API(GlobalUnlock)(block);*size=n;*result=block;block=N;}
 }
 if(encoded)WEBP_API(WebPFree)(encoded);freeblock(&block);return *result!=N;
}
static int encode(GPIMAGE bitmap,int fmt,DWORD quality,U64*size,HANDLE*result){
 freeblock(result);if(fmt==6)return webp_encode(bitmap,quality,size,result);
 void *st=N;HANDLE memory=N;
 if(API(CreateStreamOnHGlobal)(N,0,&st)<0||!st)return 0;
 ENCPARAMS params={0};params.count=1;params.parameter.guid=qualityGuid;params.parameter.count=1;params.parameter.type=4;params.parameter.value=&quality;
 int e=API(GdipSaveImageToStream)(bitmap,st,codec(fmt),fmt==1?&params:N);
 int ok=!e&&streamsize(st,size);
 if(API(GetHGlobalFromStream)(st,&memory)<0||!memory)ok=0;
 streamrelease(&st);
 if(!ok){freeblock(&memory);return 0;}
 *result=memory;return 1;
}
static int fits(U64 size){return !limitEnabled||size<limitBytes;}
static int acceptbest(UINT w,UINT h,U64 size,HANDLE*candidate,HANDLE*best){
 if(!fits(size)||size>MAX_INPUT)return 0;
 freeblock(best);*best=*candidate;*candidate=N;
 outputBytes=size;outWidth=w;outHeight=h;return 1;
}
static GPIMAGE render_region(GPIMAGE input,UINT w,UINT h,int fmt,const CROPBOX *region){
 GPIMAGE b=N;GPGRAPHICS g=N;
 int pixfmt=(fmt==1||fmt==3)?0x21808:0x26200a; /* 24bpp RGB for opaque formats */
 if(API(GdipCreateBitmapFromScan0)((int)w,(int)h,0,pixfmt,N,&b))return N;
 if(API(GdipGetImageGraphicsContext)(b,&g)){API(GdipDisposeImage)(b);return N;}
 API(GdipGraphicsClear)(g,(fmt==1||fmt==3)?ARGB(255,255,255,255):0);
 API(GdipSetInterpolationMode)(g,7);API(GdipSetPixelOffsetMode)(g,4);
 int e=region?API(GdipDrawImageRectRectI)(g,input,0,0,(int)w,(int)h,
  (int)region->x,(int)region->y,(int)region->w,(int)region->h,2,N,N,N):
  API(GdipDrawImageRectI)(g,input,0,0,(int)w,(int)h);
 API(GdipDeleteGraphics)(g);if(e){API(GdipDisposeImage)(b);return N;}return b;
}
static GPIMAGE resized(GPIMAGE input,UINT w,UINT h,int fmt){return render_region(input,w,h,fmt,N);}
static double root(double v){if(v<=0)return 0;double s=v<1?1:v;for(int i=0;i<32;i++)s=(s+v/s)*.5;return s;}
/* Decode only a thumbnail of the accepted output, using the same memory block.
   The full-resolution source and render canvas have been released before this step. */
static GPIMAGE resultthumb(void){
 void *st=N;GPIMAGE full=N,small=N;HANDLE actual=N;
 if(!outputMemory)return N;
 if(outputFormat==6){
  unsigned char *data=API(GlobalLock)(outputMemory);UINT w=0,h=0;
  if(data){if(webp_decode(data,outputBytes,&full,&w,&h)){small=thumbnail(full,w,h);API(GdipDisposeImage)(full);}API(GlobalUnlock)(outputMemory);}
  return small;
 }
 if(API(CreateStreamOnHGlobal)(outputMemory,0,&st)<0||!st)return N;
 /* GlobalSize can include allocator rounding. Set IStream's exact logical length. */
 if(vt(st)->setsize(st,outputBytes)>=0&&vt(st)->seek(st,0,0,N)>=0){
  if(!API(GdipLoadImageFromStream)(st,&full)&&full)small=thumbnail(full,outWidth,outHeight);
  if(full)API(GdipDisposeImage)(full);
 }
 /* SetSize can reallocate; always retrieve the actual final HGLOBAL handle. */
 if(API(GetHGlobalFromStream)(st,&actual)>=0&&actual)outputMemory=actual;
 streamrelease(&st);return small;
}
static int qualitysearch(GPIMAGE b,UINT w,UINT h,DWORD qmin,HANDLE*candidate,HANDLE*best,U64*lo){
 if(!encode(b,outputFormat,qmin,lo,candidate))return -1;
 if(!fits(*lo))return 0;
 if(!acceptbest(w,h,*lo,candidate,best))return -1;
 /* The upper endpoint is a sentinel. Search toward 98 without allocating a
    maximum-quality candidate when the limit is tight. */
 int l=(int)qmin,r=99;
 while(r-l>1){
  int m=(l+r)/2;U64 sz=0;
  if(!encode(b,outputFormat,(DWORD)m,&sz,candidate))return -1;
  if(fits(sz)){if(!acceptbest(w,h,sz,candidate,best))return -1;l=m;}
  else{freeblock(candidate);r=m;}
 }
 return 1;
}
static DWORD worker(void*unused){
 (void)unused;GPIMAGE input=N,b=N;HANDLE candidate=N,best=N;UINT sw=0,sh=0;int fmt=0,ok=0;U64 size=0;unchanged=0;outputBytes=0;workerError=0;workerPreview=N;
 int com=API(CoInitializeEx)(N,0);if(com<0)goto done;
 U64 nowBytes=0;FILETIME nowWritten={0};
 if(!fileinfo(sourcePath,&nowBytes,&nowWritten)||nowBytes!=sourceBytes||nowWritten.lo!=sourceWritten.lo||nowWritten.hi!=sourceWritten.hi){workerError=3;goto done;}
 /* Unchanged originals need no second full-resolution image decode. */
 if(jobCropEnabled&&!cropvalid(jobCrop,sourceWidth,sourceHeight)){workerError=3;goto done;}
 int cropped=jobCropEnabled&&!cropfull(jobCrop,sourceWidth,sourceHeight);
 UINT baseW=resizeEnabled?requestWidth:cropped?jobCrop.w:sourceWidth,baseH=resizeEnabled?requestHeight:cropped?jobCrop.h:sourceHeight;
 if(!cropped&&baseW==sourceWidth&&baseH==sourceHeight&&fits(sourceBytes)&&(selectedFormat==0||selectedFormat==originalFormat)){
  if(readoriginal(&size)&&fits(size)){unchanged=1;outputBytes=size;outWidth=sourceWidth;outHeight=sourceHeight;outputFormat=originalFormat;ok=1;goto done;}
 }
 if(!loadpreview(sourcePath,&input,&sw,&sh,&fmt))goto done;
 if(sw!=sourceWidth||sh!=sourceHeight){workerError=3;goto done;}
 baseW=resizeEnabled?requestWidth:cropped?jobCrop.w:sw;baseH=resizeEnabled?requestHeight:cropped?jobCrop.h:sh;
 outputFormat=selectedFormat?selectedFormat:(fmt==1?1:fmt==6?6:2);
 double scale=1.0;UINT longest=baseW>baseH?baseW:baseH;
 if(longest>MAX_DIM||(U64)baseW*baseH>MAX_PIXELS){
  if(!allowShrink){workerError=2;goto done;}
  if(longest>MAX_DIM)scale=(double)MAX_DIM/longest;
  if((double)baseW*baseH*scale*scale>MAX_PIXELS)scale=root((double)MAX_PIXELS/((double)baseW*baseH));
 }
 /* A 24-bit BMP cannot plausibly fit with more than limit/3 pixels.
    Start at a reasonable scale rather than allocate a certain oversized bitmap. */
 if(outputFormat==3&&allowShrink&&limitEnabled&&(double)baseW*baseH*scale*scale*3.0+54>limitBytes){
  double bmpScale=root((double)(limitBytes>54?limitBytes-54:1)/(3.0*(double)baseW*baseH))*.99;
  if(bmpScale<scale)scale=bmpScale;
 }
 for(int pass=0;pass<30;pass++){
  UINT w=(UINT)(baseW*scale),h=(UINT)(baseH*scale);if(!w)w=1;if(!h)h=1;
  b=render_region(input,w,h,outputFormat,cropped?&jobCrop:N);if(!b)goto done;
  U64 hi=0,lo=0;
  if((outputFormat==1||outputFormat==6)&&limitEnabled&&(double)limitBytes<.5*(double)w*h){
   int q=qualitysearch(b,w,h,allowShrink?40:0,&candidate,&best,&lo);
   if(q<0)goto done;if(q>0){ok=1;goto done;}
  }else{
   if(!encode(b,outputFormat,98,&hi,&candidate))goto done;
   if(fits(hi)){ok=acceptbest(w,h,hi,&candidate,&best);goto done;}
   lo=hi;freeblock(&candidate);
   if(outputFormat==1||outputFormat==6){
    int q=qualitysearch(b,w,h,allowShrink?40:0,&candidate,&best,&lo);
    if(q<0)goto done;if(q>0){ok=1;goto done;}
   }
  }
  if(!allowShrink){workerError=1;goto done;}
  if(w==1&&h==1){
   if((outputFormat==1||outputFormat==6)&&encode(b,outputFormat,0,&lo,&candidate)&&fits(lo))ok=acceptbest(w,h,lo,&candidate,&best);
   if(!ok)workerError=1;goto done;
  }
  freeblock(&candidate);API(GdipDisposeImage)(b);b=N;
  double factor=root((double)(limitBytes-1)/(double)lo)*.92;
  if(factor>.85)factor=.85;if(factor<.10)factor=.10;scale*=factor;
  if(pass==28)scale=1.0/longest;
 }
done:
 /* Dispose full-size pixel buffers before making the result preview. */
 if(b)API(GdipDisposeImage)(b);if(input)API(GdipDisposeImage)(input);
 freeblock(&candidate);
 if(ok&&!unchanged){outputMemory=best;best=N;workerPreview=resultthumb();}
 freeblock(&best);
 if(!ok){freebytes();outputBytes=0;}
 if(com>=0)API(CoUninitialize)();
 API(PostMessageW)(mainWindow,WM_APP+1,(WPARAM)ok,0);return 0;
}
static void setbusy(int state){
 busy=state;API(EnableWindow)(openBtn,!state);API(EnableWindow)(formatCombo,!state);
 API(EnableWindow)(compressBtn,!state&&selected);API(EnableWindow)(saveBtn,!state&&worked);update_controls();
 API(SetWindowTextW)(compressBtn,state?W("Processing..."):W("Process"));
}
static void compress(void){
 if(!selected||busy)return;
 resizeEnabled=customSize;limitEnabled=checked(limitCheck);allowShrink=limitEnabled&&checked(shrinkCheck);
 end_crop_drag(mainWindow);jobCrop=crop;jobCropEnabled=1;
 if(!output_dimensions(&requestWidth,&requestHeight)){
  dialog(W("Enter pixel dimensions from 1 to 8192, totalling no more than 24 million pixels."));return;
 }
 if(limitEnabled&&!readlimit(&limitBytes)){dialog(W("Enter a valid file size of at least 1 KB."));return;}
 selectedFormat=(int)API(SendMessageW)(formatCombo,CB_GETCURSEL,0,0);if(selectedFormat<0||selectedFormat>6)selectedFormat=0;
 resetoutput();setbusy(1);setstatus(W(""));
 #ifdef IMAGEFIT_STATIC_WEBP
 /* The worker now executes real CRT code, so use the CRT-aware thread entry. */
 HANDLE thread=(HANDLE)_beginthreadex(N,0,worker,N,0,N);
#else
 HANDLE thread=API(CreateThread)(N,0,worker,N,0,N);
#endif
 if(thread)API(CloseHandle)(thread);else{setbusy(0);setstatus(W("Unable to start processing."));}
}
static void complete(int ok){
 worked=0;
 if(ok&&fits(outputBytes)&&outputMemory&&outputBytes){
  outputPreview=workerPreview;workerPreview=N;
  copy(outputDisplay,W("Actual output: "),LENGTH(outputDisplay));adddims(outputDisplay,outWidth,outHeight,LENGTH(outputDisplay));cat(outputDisplay,W("  |  "),LENGTH(outputDisplay));cat(outputDisplay,formatname(outputFormat),LENGTH(outputDisplay));
  API(SetWindowTextW)(outLabel,outputDisplay);outputDisplay[0]=0;addfilesize(outputDisplay,outputBytes,LENGTH(outputDisplay));
  API(SetWindowTextW)(outSizeLabel,outputDisplay);API(InvalidateRect)(mainWindow,&outputRect,0);worked=1;
  copy(statusText,unchanged?W("Original preserved. "):(outWidth<requestWidth||outHeight<requestHeight)?W("Dimensions reduced to meet limit. "):W("Ready to save. "),LENGTH(statusText));if(sourceBytes>=outputBytes){addnum(statusText,(U64)(100.0*(1.0-(double)outputBytes/sourceBytes)),LENGTH(statusText));cat(statusText,W("% smaller."),LENGTH(statusText));}else cat(statusText,W("Output is larger than the original."),LENGTH(statusText));setstatus(statusText);
 }else{int error=workerError;if(workerPreview){API(GdipDisposeImage)(workerPreview);workerPreview=N;}resetoutput();if(error==3)setstatus(W("The source file changed. Choose it again."));else if(error==1)setstatus(W("Cannot fit this size. Allow smaller dimensions or change format/limit."));else if(error==2)setstatus(W("Image too large for conversion. Choose smaller pixel dimensions."));else setstatus(W("Processing failed. Try a smaller image or different format."));}
 setbusy(0);
}
static void savefile(void){
 if(!worked||busy)return;
 if(!outputMemory||!outputBytes||!fits(outputBytes)){dialog(W("The result is no longer available. Process again."));return;}
 static const WCHAR jpegFilter[]=L"JPEG image (*.jpg)\0*.jpg;*.jpeg\0\0";
 static const WCHAR pngFilter[]=L"PNG image (*.png)\0*.png\0\0";
 static const WCHAR bmpFilter[]=L"Bitmap image (*.bmp)\0*.bmp\0\0";
 static const WCHAR gifFilter[]=L"GIF image (*.gif)\0*.gif\0\0";
 static const WCHAR tiffFilter[]=L"TIFF image (*.tiff)\0*.tif;*.tiff\0\0";
 static const WCHAR webpFilter[]=L"WebP image (*.webp)\0*.webp\0\0";
 static const WCHAR allFilter[]=L"All files\0*.*\0\0";
 PCWSTR filter=outputFormat==1?jpegFilter:outputFormat==2?pngFilter:outputFormat==3?bmpFilter:outputFormat==4?gifFilter:outputFormat==5?tiffFilter:outputFormat==6?webpFilter:allFilter;
 copy(savePath,sourcePath,LENGTH(savePath));
 int dot=-1;for(int i=0;savePath[i];i++){if(savePath[i]=='\\'||savePath[i]=='/')dot=-1;else if(savePath[i]=='.')dot=i;}
 if(dot>=0)savePath[dot]=0;
 cat(savePath,unchanged?W("-copy"):W("-processed"),LENGTH(savePath));
 PCWSTR ext=extension(outputFormat);
 if(unchanged){
  ext=W("");PCWSTR name=basename(sourcePath);for(int i=0;name[i];i++)if(name[i]=='.')ext=name+i;
 }cat(savePath,ext,LENGTH(savePath));
 OFN f={0};f.size=sizeof(f);f.owner=mainWindow;f.filter=filter;f.filterIndex=1;f.file=savePath;f.maxFile=LENGTH(savePath);f.title=W("Save processed image");f.flags=0x02000000|0x80000|0x2|0x800|0x8;f.defExt=(*ext=='.')?ext+1:N;
 if(API(GetSaveFileNameW)(&f)){
  if(samefile(sourcePath,savePath)){dialog(W("Choose a different filename to preserve your original image."));return;}
  if(!unchanged){
   PCWSTR chosen=W("");PCWSTR name=basename(savePath);for(int i=0;name[i];i++)if(name[i]=='.')chosen=name+i;
   if(API(lstrcmpiW)(chosen,extension(outputFormat))!=0&&!(outputFormat==1&&API(lstrcmpiW)(chosen,W(".jpeg"))==0)&&!(outputFormat==5&&API(lstrcmpiW)(chosen,W(".tif"))==0)){
    dialog(W("The filename extension must match the selected output format."));return;
   }
  }
  if(writechosen(savePath))setstatus(W("Saved."));else dialog(W("Could not finish saving. A partial output may remain at the selected location."));
 }
}
static HWND control(PCWSTR cls,PCWSTR text,DWORD style,int x,int y,int w,int h,int id,HFONT usefont){
 HWND a=API(CreateWindowExW)(0,cls,text,WS_CHILD|WS_VISIBLE|style,x,y,w,h,mainWindow,(HMENU)(U64)id,instance,N);
 if(a)API(SendMessageW)(a,WM_SETFONT,(WPARAM)usefont,1);return a;
}
static void label(PCWSTR text,int x,int y,int w,int h,HFONT usefont){control(W("STATIC"),text,0,x,y,w,h,0,usefont);}
static void comboadd(HWND control_,PCWSTR value){API(SendMessageW)(control_,CB_ADDSTRING,0,(LPARAM)value);}
static void combochoose(HWND control_,int i){API(SendMessageW)(control_,CB_SETCURSEL,(WPARAM)i,0);}
static void memory_status(void){
 MEMCOUNTERS m={0};m.cb=sizeof(m);
 if(!memoryLabel||!API(K32GetProcessMemoryInfo)(API(GetCurrentProcess)(),&m,sizeof(m)))return;
 WCHAR text[100]={0};cat(text,W("RAM: "),LENGTH(text));addnum(text,(m.working+524288)/1048576,LENGTH(text));
 cat(text,W(" MiB  |  Peak: "),LENGTH(text));addnum(text,(m.peakWorking+524288)/1048576,LENGTH(text));cat(text,W(" MiB"),LENGTH(text));
 settext_changed(memoryLabel,text);
}
static void layout(void){
 /* One compact workspace, with no duplicated application title or instructions. */
 openBtn=control(W("BUTTON"),W("Open image..."),WS_TABSTOP,20,14,144,34,ID_OPEN,boldFont);
 fileNameLabel=control(W("STATIC"),W(""),0x4000,178,21,642,26,0,font);
 label(W("Original / crop"),20,56,390,25,boldFont);
 label(W("Processed output"),430,56,390,25,boldFont);
 sourceLabel=control(W("STATIC"),W(""),0x4000,20,329,390,19,0,smallFont);
 sourceSizeLabel=control(W("STATIC"),W(""),0x4000,20,348,390,19,0,smallFont);
 cropLabel=control(W("STATIC"),W(""),0x4000,20,367,390,20,0,smallFont);
 outLabel=control(W("STATIC"),W(""),0x4000,430,329,390,19,0,smallFont);
 outSizeLabel=control(W("STATIC"),W(""),0x4000,430,348,390,19,0,smallFont);

 label(W("Crop ratio"),20,395,88,24,boldFont);
 ratioCombo=control(W("COMBOBOX"),W(""),WS_TABSTOP|WS_VSCROLL|3,112,389,170,165,ID_ASPECT,font);
 comboadd(ratioCombo,W("Original"));comboadd(ratioCombo,W("4:3"));comboadd(ratioCombo,W("16:9"));comboadd(ratioCombo,W("Square (1:1)"));comboadd(ratioCombo,W("Free size"));combochoose(ratioCombo,RATIO_ORIGINAL);
 resetCropBtn=control(W("BUTTON"),W("Reset crop"),WS_TABSTOP,292,389,118,32,ID_RESET_CROP,font);

 sizeModeLabel=control(W("STATIC"),W("Requested resolution"),0,430,395,244,25,0,boldFont);
 useCropSizeBtn=control(W("BUTTON"),W("Match crop"),WS_TABSTOP,680,389,140,32,ID_USE_CROP_SIZE,font);
 label(W("Width (px)"),430,435,86,22,smallFont);
 widthEdit=control(W("EDIT"),W(""),WS_BORDER|WS_TABSTOP|0x80|0x2000,518,429,94,32,ID_WIDTH,font);
 label(W("Height (px)"),626,435,94,22,smallFont);
 heightEdit=control(W("EDIT"),W(""),WS_BORDER|WS_TABSTOP|0x80|0x2000,722,429,98,32,ID_HEIGHT,font);

 label(W("Format"),20,435,106,25,boldFont);
 formatCombo=control(W("COMBOBOX"),W(""),WS_TABSTOP|WS_VSCROLL|3,130,429,280,215,ID_FORMAT,font);
 comboadd(formatCombo,W("Automatic"));comboadd(formatCombo,W("JPEG"));comboadd(formatCombo,W("PNG"));comboadd(formatCombo,W("BMP"));comboadd(formatCombo,W("GIF"));comboadd(formatCombo,W("TIFF"));comboadd(formatCombo,W("WebP"));combochoose(formatCombo,0);

 limitCheck=control(W("BUTTON"),W("Max file size"),WS_TABSTOP|3,20,469,147,32,ID_LIMIT,boldFont);
 check(limitCheck,1);
 sizeEdit=control(W("EDIT"),W("1"),WS_BORDER|WS_TABSTOP|0x80,175,469,122,32,ID_SIZE,font);
 unitCombo=control(W("COMBOBOX"),W(""),WS_TABSTOP|WS_VSCROLL|3,306,469,104,100,ID_UNIT,font);
 comboadd(unitCombo,W("MB"));comboadd(unitCombo,W("KB"));combochoose(unitCombo,0);
 shrinkCheck=control(W("BUTTON"),W("Allow smaller dimensions to meet limit"),WS_TABSTOP|3,430,469,390,32,ID_SHRINK,font);
 check(shrinkCheck,1);

 statusLabel=control(W("STATIC"),W(""),0,20,517,466,42,0,font);
 compressBtn=control(W("BUTTON"),W("Process"),WS_TABSTOP|1,512,513,148,34,ID_COMPRESS,boldFont);
 saveBtn=control(W("BUTTON"),W("Save..."),WS_TABSTOP,672,513,148,34,ID_SAVE,boldFont);
 memoryLabel=control(W("STATIC"),W(""),2,512,560,308,22,0,smallFont);
 memory_status();API(SetTimer)(mainWindow,1,1000,N);
 API(EnableWindow)(compressBtn,0);API(EnableWindow)(saveBtn,0);update_controls();
 API(DragAcceptFiles)(mainWindow,1);
}
/* Two small, reusable screen-compatible bitmaps. The first contains only
   the source thumbnail and background; the second composes each frame.
   No image resampling during ordinary crop motion and no intermediate
   cleared/partially-painted frame reaches the window. */
static void free_preview_buffer(PREVIEWBUFFER *b){
 if(b->dc&&b->oldBitmap)API(SelectObject)(b->dc,b->oldBitmap);
 if(b->bitmap)API(DeleteObject)(b->bitmap);
 if(b->dc)API(DeleteDC)(b->dc);
 *b=(PREVIEWBUFFER){0};
}
static int ensure_preview_buffer(HDC reference,PREVIEWBUFFER *b,int w,int h){
 if(b->dc&&b->w==w&&b->h==h)return 1;
 free_preview_buffer(b);
 if(w<=0||h<=0)return 0;
 b->dc=API(CreateCompatibleDC)(reference);
 if(!b->dc)return 0;
 b->bitmap=API(CreateCompatibleBitmap)(reference,w,h);
 if(!b->bitmap){free_preview_buffer(b);return 0;}
 b->oldBitmap=API(SelectObject)(b->dc,b->bitmap);
 if(!b->oldBitmap||b->oldBitmap==(HANDLE)-1){b->oldBitmap=N;free_preview_buffer(b);return 0;}
 b->w=w;b->h=h;return 1;
}
static int draw_preview_base(HDC dc,const RECT*box,GPIMAGE img,UINT iw,UINT ih,PCWSTR placeholder){
 API(FillRect)(dc,box,panelBrush);
 if(!img||!iw||!ih){
  RECT p=*box;HANDLE old=API(SelectObject)(dc,font);
  API(SetBkMode)(dc,1);API(SetTextColor)(dc,CLR(96,107,119));
  API(DrawTextW)(dc,placeholder,-1,&p,0x01|0x04|0x20);
  if(old&&old!=(HANDLE)-1)API(SelectObject)(dc,old);return 1;
 }
 RECT r=image_rect(box,iw,ih);
 GPGRAPHICS g=N;
 if(API(GdipCreateFromHDC)(dc,&g))return 0;
 API(GdipSetInterpolationMode)(g,7);
 int e=API(GdipDrawImageRectI)(g,img,r.left,r.top,r.right-r.left,r.bottom-r.top);
 API(GdipDeleteGraphics)(g);return !e;
}
static void draw_crop_overlay(HDC dc,const RECT *box,UINT iw,UINT ih){
 RECT r=image_rect(box,iw,ih);
 RECT c=display_crop(crop,r,iw,ih);
 GPGRAPHICS g=N;
 if(!API(GdipCreateFromHDC)(dc,&g)){
  void *shade=N;
  if(!API(GdipCreateSolidFill)(ARGB(110,0,0,0),&shade)){
   RECT outside[4]={{r.left,r.top,r.right,c.top},{r.left,c.bottom,r.right,r.bottom},
    {r.left,c.top,c.left,c.bottom},{c.right,c.top,r.right,c.bottom}};
   for(int i=0;i<4;i++){RECT t=outside[i];if(t.right>t.left&&t.bottom>t.top)API(GdipFillRectangleI)(g,shade,t.left,t.top,t.right-t.left,t.bottom-t.top);}
   API(GdipDeleteBrush)(shade);
  }
  API(GdipDeleteGraphics)(g);
 }
 RECT edge={c.left-1,c.top-1,c.right+2,c.bottom+2};API(FrameRect)(dc,&edge,cropDarkBrush);
 RECT inner={c.left,c.top,c.right+1,c.bottom+1};API(FrameRect)(dc,&inner,cropLightBrush);
 int x[4]={c.left,c.right,c.left,c.right},y[4]={c.top,c.top,c.bottom,c.bottom};
 for(int i=0;i<4;i++){RECT h={x[i]-4,y[i]-4,x[i]+5,y[i]+5};API(FillRect)(dc,&h,cropLightBrush);API(FrameRect)(dc,&h,cropDarkBrush);}
}
static void paintpreview(HDC dc,const RECT*box,GPIMAGE img,UINT iw,UINT ih,PCWSTR placeholder,int showcrop){
 int w=box->right-box->left,h=box->bottom-box->top;
 RECT local={0,0,w,h};
 int cropOverlay=showcrop&&img&&iw&&ih;
 if(ensure_preview_buffer(dc,&paintFrame,w,h)){
  HDC frame=paintFrame.dc;int baseReady=0;
  if(cropOverlay){
   if(!sourceBase.dc||sourceBase.w!=w||sourceBase.h!=h)sourceCacheValid=0;
   if(ensure_preview_buffer(dc,&sourceBase,w,h)){
    if(!sourceCacheValid)sourceCacheValid=draw_preview_base(sourceBase.dc,&local,img,iw,ih,placeholder);
    if(sourceCacheValid)baseReady=API(BitBlt)(frame,0,0,w,h,sourceBase.dc,0,0,SRCCOPY);
   }
  }
  if(!baseReady)draw_preview_base(frame,&local,img,iw,ih,placeholder);
  if(cropOverlay)draw_crop_overlay(frame,&local,iw,ih);
  if(API(BitBlt)(dc,box->left,box->top,w,h,frame,0,0,SRCCOPY))return;
 }
 /* Allocation or device failure: preserve function without caching. */
 draw_preview_base(dc,box,img,iw,ih,placeholder);
 if(cropOverlay)draw_crop_overlay(dc,box,iw,ih);
}
static void paint_panels(HDC dc,RECT dirty){
 if(intersects(dirty,sourceRect))paintpreview(dc,&sourceRect,originalPreview,sourceWidth,sourceHeight,selected?W("Preview unavailable"):W("Drop an image here"),selected);
 if(intersects(dirty,outputRect))paintpreview(dc,&outputRect,(worked&&unchanged)?originalPreview:outputPreview,outWidth,outHeight,worked?W("Preview unavailable"):W("Click Process to see output"),0);
}
static LRESULT wndproc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
  case WM_CREATE:mainWindow=hwnd;layout();return 0;
  case WM_CTLCOLORSTATIC:API(SetBkMode)((HDC)wp,1);API(SetTextColor)((HDC)wp,CLR(34,43,53));return (LRESULT)bgBrush;
  case WM_PAINT:{PAINT p;HDC dc=API(BeginPaint)(hwnd,&p);paint_panels(dc,p.rect);API(EndPaint)(hwnd,&p);return 0;}
  case WM_COMMAND:{switch((int)(wp&65535)){
    case ID_OPEN:openfile();break;
    case ID_COMPRESS:compress();break;
    case ID_SAVE:savefile();break;
    case ID_USE_CROP_SIZE:use_crop_size();break;
    case ID_ASPECT:if((wp>>16)==1)select_ratio((int)API(SendMessageW)(ratioCombo,CB_GETCURSEL,0,0));break;
    case ID_RESET_CROP:reset_crop();break;
    case ID_WIDTH:if((wp>>16)==EN_CHANGE)dimension_user_changed(1);break;
    case ID_HEIGHT:if((wp>>16)==EN_CHANGE)dimension_user_changed(0);break;
    case ID_LIMIT:update_controls();settings_changed();break;
    case ID_SHRINK:settings_changed();break;
    case ID_SIZE:if((wp>>16)==EN_CHANGE)settings_changed();break;
    case ID_UNIT:case ID_FORMAT:if((wp>>16)==1)settings_changed();break;
  }return 0;}
  case WM_LBUTTONDOWN:start_crop_drag(hwnd,(short)(lp&65535),(short)((lp>>16)&65535));return 0;
  case WM_MOUSEMOVE:if(dragMode)update_crop_drag((short)(lp&65535),(short)((lp>>16)&65535));return 0;
  case WM_LBUTTONUP:if(dragMode){update_crop_drag((short)(lp&65535),(short)((lp>>16)&65535));end_crop_drag(hwnd);}return 0;
  case WM_CANCELMODE:case WM_CAPTURECHANGED:end_crop_drag(hwnd);return 0;
  case WM_DROPFILES:{HANDLE d=(HANDLE)wp;if(!busy&&API(DragQueryFileW)(d,0,dropPath,LENGTH(dropPath)))choose(dropPath);API(DragFinish)(d);return 0;}
  case WM_APP+1:complete((int)wp);memory_status();return 0;
  case WM_TIMER:if(wp==1)memory_status();return 0;
  case WM_CLOSE:if(busy){dialog(W("Please wait until compression finishes."));return 0;}API(DestroyWindow)(hwnd);return 0;
  case WM_DESTROY:API(KillTimer)(hwnd,1);free_preview_buffer(&paintFrame);free_preview_buffer(&sourceBase);if(originalPreview)API(GdipDisposeImage)(originalPreview);if(outputPreview)API(GdipDisposeImage)(outputPreview);freebytes();API(PostQuitMessage)(0);return 0;
 }
 return API(DefWindowProcW)(hwnd,msg,wp,lp);
}
int startup(void){
 instance=API(GetModuleHandleW)(N);
 int com=API(CoInitializeEx)(N,2);
 GDIINPUT gd={1,N,0,0};
 if(API(GdiplusStartup)(&gdiToken,&gd,N)){API(MessageBoxW)(N,W("Windows image processing could not start."),appTitle,0x10);return 1;}
 bgBrush=API(CreateSolidBrush)(CLR(246,247,249));panelBrush=API(CreateSolidBrush)(CLR(232,236,240));
 cropDarkBrush=API(CreateSolidBrush)(CLR(20,30,35));cropLightBrush=API(CreateSolidBrush)(CLR(255,255,255));
 font=API(CreateFontW)(-17,0,0,0,400,0,0,0,1,0,0,5,0,W("Segoe UI"));
 boldFont=API(CreateFontW)(-17,0,0,0,600,0,0,0,1,0,0,5,0,W("Segoe UI"));
 smallFont=API(CreateFontW)(-15,0,0,0,400,0,0,0,1,0,0,5,0,W("Segoe UI"));
 HANDLE bigIcon=API(LoadImageW)(instance,(PCWSTR)101,1,API(GetSystemMetrics)(11),API(GetSystemMetrics)(12),0);
 HANDLE smallIcon=API(LoadImageW)(instance,(PCWSTR)101,1,API(GetSystemMetrics)(49),API(GetSystemMetrics)(50),0);
 HANDLE ownBigIcon=bigIcon,ownSmallIcon=smallIcon;
 if(!bigIcon)bigIcon=API(LoadIconW)(N,(PCWSTR)32512);if(!smallIcon)smallIcon=bigIcon;
 WNDCLASS wc={0};wc.cbSize=sizeof(wc);wc.style=3;wc.wndproc=wndproc;wc.instance=instance;wc.cursor=API(LoadCursorW)(N,(PCWSTR)32512);wc.icon=bigIcon;wc.smallIcon=smallIcon;wc.background=bgBrush;wc.className=W("ImageFitNative");
 if(!API(RegisterClassExW)(&wc))return 2;
 RECT r={0,0,840,590};DWORD style=0x00ca0000u|WS_CLIPCHILDREN;API(AdjustWindowRectEx)(&r,style,0,0);
 mainWindow=API(CreateWindowExW)(0,wc.className,appTitle,style,0x80000000,0x80000000,r.right-r.left,r.bottom-r.top,N,N,instance,N);
 if(!mainWindow)return 3;
 API(SendMessageW)(mainWindow,WM_SETICON,1,(LPARAM)bigIcon);API(SendMessageW)(mainWindow,WM_SETICON,0,(LPARAM)smallIcon);
 API(ShowWindow)(mainWindow,1);API(UpdateWindow)(mainWindow);
 MSG message;while(API(GetMessageW)(&message,N,0,0)>0){if(!API(IsDialogMessageW)(mainWindow,&message)){API(TranslateMessage)(&message);API(DispatchMessageW)(&message);}}
 API(DeleteObject)(font);API(DeleteObject)(boldFont);API(DeleteObject)(smallFont);API(DeleteObject)(bgBrush);API(DeleteObject)(panelBrush);API(DeleteObject)(cropDarkBrush);API(DeleteObject)(cropLightBrush);
 API(UnregisterClassW)(wc.className,instance);if(ownBigIcon)API(DestroyIcon)(ownBigIcon);if(ownSmallIcon)API(DestroyIcon)(ownSmallIcon);
 API(GdiplusShutdown)(gdiToken);if(com>=0)API(CoUninitialize)();return 0;
}

/* The official MinGW CRT starts this entry after initializing its stack
   protector, C runtime constructors, and other runtime state. */
#if defined(IMAGEFIT_STATIC_WEBP) && !defined(IMAGEFIT_MOCK_TEST)
int main(void){return startup();}
#endif
