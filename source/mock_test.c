/* Tests the actual compression worker, with mock Windows memory & GDI+ APIs.
   The simulated byte/pixel counters describe our buffers, not Windows RSS. */
#include "squeezer.c"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
typedef struct {unsigned char *data;U64 size;} MOCKBLOCK;
typedef struct {STREAMVTBL *vtable;MOCKBLOCK* block;U64 pos;int owns;} MOCKSTREAM;
typedef struct {UINT w,h;int pixelFormat;U64 bytes;unsigned char *pixels;} MOCKIMAGE;
static UINT fake_w,fake_h;
static int crop_calls,preview_draws;static CROPBOX last_crop;static UINT last_crop_w,last_crop_h;
static unsigned char *fixture;static U64 fixture_size;
static int source_fmt,posted,quality_calls,live_streams,live_blocks,disk_writes,open_reads,source_decodes,last_image_format,largest_jpeg_quality;
static U64 fake_file_size,file_pos,written_bytes,allocated_bytes,pixel_bytes,peak_bytes;
static void record_peak(void){U64 n=allocated_bytes+pixel_bytes;if(n>peak_bytes)peak_bytes=n;}
static void growblock(MOCKBLOCK*b,U64 n){
 assert(n<=MAX_INPUT);
 unsigned char*p=n?realloc(b->data,(size_t)n):N;assert(!n||p);
 if(!n)free(b->data);
 if(n>b->size)memset(p+b->size,0xCD,n-b->size);
 allocated_bytes=allocated_bytes-b->size+n;b->data=p;b->size=n;record_peak();
}
static HANDLE globalalloc(UINT flags,U64 n){(void)flags;MOCKBLOCK*b=calloc(1,sizeof(*b));assert(b);live_blocks++;growblock(b,n);return b;}
static void*globallock(HANDLE h){return ((MOCKBLOCK*)h)->data;}
static BOOL globalunlock(HANDLE h){(void)h;return 0;}
static HANDLE globalfree(HANDLE h){MOCKBLOCK*b=h;allocated_bytes-=b->size;free(b->data);free(b);live_blocks--;return N;}
static UINT releasefake(void *p){MOCKSTREAM*t=p;if(t->owns)globalfree(t->block);free(t);live_streams--;return 0;}
static int seekfake(void*p,S64 offset,DWORD whence,U64*result){
 MOCKSTREAM*t=p;S64 pos=(whence==0?0:whence==1?(S64)t->pos:(S64)t->block->size)+offset;if(pos<0)return -1;t->pos=(U64)pos;if(result)*result=t->pos;return 0;
}
static int readfake(void*p,void*dst,DWORD n,DWORD*got){
 MOCKSTREAM*t=p;U64 remaining=t->pos<t->block->size?t->block->size-t->pos:0;DWORD m=remaining<n?(DWORD)remaining:n;
 memcpy(dst,t->block->data+t->pos,m);t->pos+=m;if(got)*got=m;return m==n?0:1;
}
static int writefake(void*p,const void*src,DWORD n,DWORD*got){MOCKSTREAM*t=p;U64 end=t->pos+n;if(end>t->block->size)growblock(t->block,end);memcpy(t->block->data+t->pos,src,n);t->pos=end;if(got)*got=n;return 0;}
static int setsizefake(void*p,U64 n){growblock(((MOCKSTREAM*)p)->block,n);return 0;}
static STREAMVTBL table={N,N,releasefake,readfake,writefake,seekfake,setsizefake};
static int newstream(HANDLE h,BOOL owns,void**out){MOCKSTREAM*t=malloc(sizeof(*t));assert(t);t->vtable=&table;t->block=h?h:globalalloc(2,0);t->pos=0;t->owns=owns;live_streams++;*out=t;return 0;}
static int getstreamblock(void*p,HANDLE*out){*out=((MOCKSTREAM*)p)->block;return 0;}
static int initcom(void*p,DWORD m){(void)p;(void)m;return 0;}
static void cleanupcom(void){}
static BOOL fakeattrs(PCWSTR path,int level,ATTRDATA*a){(void)path;(void)level;memset(a,0,sizeof(*a));a->low=(DWORD)fake_file_size;a->high=(DWORD)(fake_file_size>>32);return 1;}
static HANDLE fopenfake(PCWSTR p,DWORD access,DWORD share,void*sec,DWORD mode,DWORD flags,HANDLE tmpl){(void)p;(void)share;(void)sec;(void)flags;(void)tmpl;if(access==0x80000000u){assert(mode==3);open_reads++;file_pos=0;return(void*)7;}assert(access==0x40000000u&&mode==2);disk_writes++;written_bytes=0;return(void*)8;}
static BOOL filesz(HANDLE h,S64*sz){assert(h==(void*)7);*sz=(S64)fake_file_size;return 1;}
static BOOL file_read(HANDLE h,void*dst,DWORD n,DWORD*got,void*async){(void)async;assert(h==(void*)7);U64 remaining=fake_file_size-file_pos;DWORD m=remaining<n?(DWORD)remaining:n;if(source_fmt==6&&fixture){assert(file_pos+m<=fixture_size);memcpy(dst,fixture+file_pos,m);}else memset(dst,0xAB,m);file_pos+=m;*got=m;return 1;}
static BOOL file_write(HANDLE h,const void*src,DWORD n,DWORD*got,void*async){(void)src;(void)async;assert(h==(void*)8);written_bytes+=n;*got=n;return 1;}
static BOOL closefake(HANDLE h){(void)h;return 1;}
static MOCKIMAGE* image(UINT w,UINT h,int fmt){MOCKIMAGE*i=malloc(sizeof(*i));assert(i);i->w=w;i->h=h;i->pixelFormat=fmt;i->pixels=N;i->bytes=((U64)w*(fmt==0x21808?3:4)+3)/4*4*h;pixel_bytes+=i->bytes;record_peak();return i;}
static int load(PCWSTR p,GPIMAGE*out){(void)p;source_decodes++;*out=image(fake_w,fake_h,0x26200a);return 0;}
static int loadstream(void*p,GPIMAGE*out){(void)p;*out=image(outWidth,outHeight,0x26200a);return 0;}
static int dispose(GPIMAGE i){MOCKIMAGE*a=i;pixel_bytes-=a->bytes;free(a->pixels);free(a);return 0;}
static int width(GPIMAGE i,UINT*w){*w=((MOCKIMAGE*)i)->w;return 0;}
static int height(GPIMAGE i,UINT*h){*h=((MOCKIMAGE*)i)->h;return 0;}
static int raw(GPIMAGE i,GUID*g){(void)i;g->d1=source_fmt==1?jpegRaw:source_fmt==2?pngRaw:source_fmt==3?0xb96b3cab:source_fmt==4?0xb96b3cb0:0xb96b3cb1;return 0;}
static int props(GPIMAGE i,DWORD id,UINT*n){(void)i;(void)id;(void)n;return 1;}
static int prop(GPIMAGE i,DWORD id,UINT n,PROPITEM*p){(void)i;(void)id;(void)n;(void)p;return 1;}
static int rotate(GPIMAGE i,int v){(void)i;(void)v;return 0;}
static int create(int w,int h,int stride,int fmt,unsigned char*data,GPIMAGE*out){(void)stride;(void)data;last_image_format=fmt;*out=image((UINT)w,(UINT)h,fmt);return 0;}
static int lockbits(GPIMAGE img,const RECT*r,UINT mode,int fmt,BITMAPDATA *b){
 MOCKIMAGE*i=img;assert(fmt==ARGB32&&i->pixelFormat==ARGB32);
 assert(r&&r->left==0&&r->top==0&&r->right==(int)i->w&&r->bottom==(int)i->h);
 if(!i->pixels){
  i->pixels=malloc((size_t)i->w*i->h*4);assert(i->pixels);
  unsigned int rng=123456789;
  for(U64 x=0;x<(U64)i->w*i->h;x++){
   rng=rng*1664525u+1013904223u;
   i->pixels[x*4]=rng>>24;i->pixels[x*4+1]=rng>>16;i->pixels[x*4+2]=rng>>8;i->pixels[x*4+3]=(unsigned char)(x%256);
  }
  if(mode==2)memset(i->pixels,0,(U64)i->w*i->h*4);
 }
 *b=(BITMAPDATA){i->w,i->h,(int)i->w*4,fmt,i->pixels,0};return 0;
}
static int unlockbits(GPIMAGE img,BITMAPDATA*b){(void)img;(void)b;return 0;}
/* Real Linux libwebp functions exercise the same codec interface; the
   GDI+/Win32 bindings are mocked, not the WebP codec. */
extern int WebPGetFeaturesInternal(const unsigned char*,U64,WEBPFEATURES*,int);
extern unsigned char *WebPDecodeBGRAInto(const unsigned char*,U64,unsigned char*,U64,int);
extern U64 WebPEncodeBGRA(const unsigned char*,int,int,int,float,unsigned char**);
extern void WebPFree(void*);
int (*__imp_GdipBitmapLockBits)(GPIMAGE,const RECT*,UINT,int,BITMAPDATA*)=lockbits;
int (*__imp_GdipBitmapUnlockBits)(GPIMAGE,BITMAPDATA*)=unlockbits;
int (*__imp_WebPGetFeaturesInternal)(const unsigned char*,U64,WEBPFEATURES*,int)=WebPGetFeaturesInternal;
unsigned char *(*__imp_WebPDecodeBGRAInto)(const unsigned char*,U64,unsigned char*,U64,int)=WebPDecodeBGRAInto;
U64 (*__imp_WebPEncodeBGRA)(const unsigned char*,int,int,int,float,unsigned char**)=WebPEncodeBGRA;
void (*__imp_WebPFree)(void*)=WebPFree;
static int context(GPIMAGE i,GPGRAPHICS*g){(void)i;*g=(void*)3;return 0;}
static int clear(GPGRAPHICS g,DWORD c){(void)g;(void)c;return 0;}
static int setmode(GPGRAPHICS g,int a){(void)g;(void)a;return 0;}
static int draw(GPGRAPHICS g,GPIMAGE i,int x,int y,int w,int h){if(g!=(void*)3)preview_draws++;(void)i;(void)x;(void)y;(void)w;(void)h;return 0;}
static int deleteg(GPGRAPHICS g){(void)g;return 0;}
static int encodefake(GPIMAGE img,void*stream,const GUID*g,const ENCPARAMS*params){
 MOCKIMAGE*b=img;MOCKSTREAM*t=stream;double rate=1.5;
 if(g->d1==jpegEncoder.d1){DWORD q=*(DWORD*)params->parameter.value;rate=.2+q*.007;quality_calls++;if((int)q>largest_jpeg_quality)largest_jpeg_quality=(int)q;assert(b->pixelFormat==0x21808);}
 else if(g->d1==bmpEncoder.d1){rate=3;assert(b->pixelFormat==0x21808);}
 else if(g->d1==gifEncoder.d1)rate=.7;
 else if(g->d1==tiffEncoder.d1)rate=3;
 U64 size=150+(U64)(b->w*(double)b->h*rate);growblock(t->block,size);t->pos=size;return 0;
}
static BOOL post(HWND hwnd,UINT msg,WPARAM val,LPARAM lp){(void)hwnd;(void)msg;(void)lp;posted=(int)val;return 1;}
BOOL (*__imp_GetFileAttributesExW)(PCWSTR,int,ATTRDATA*)=fakeattrs;
int (*__imp_CoInitializeEx)(void*,DWORD)=initcom;
void (*__imp_CoUninitialize)(void)=cleanupcom;
HANDLE (*__imp_CreateFileW)(PCWSTR,DWORD,DWORD,void*,DWORD,DWORD,HANDLE)=fopenfake;
BOOL (*__imp_GetFileSizeEx)(HANDLE,S64*)=filesz;
BOOL (*__imp_ReadFile)(HANDLE,void*,DWORD,DWORD*,void*)=file_read;
BOOL (*__imp_WriteFile)(HANDLE,const void*,DWORD,DWORD*,void*)=file_write;
BOOL (*__imp_CloseHandle)(HANDLE)=closefake;
HANDLE (*__imp_GlobalAlloc)(UINT,U64)=globalalloc;
void *(*__imp_GlobalLock)(HANDLE)=globallock;
BOOL (*__imp_GlobalUnlock)(HANDLE)=globalunlock;
HANDLE (*__imp_GlobalFree)(HANDLE)=globalfree;
int (*__imp_CreateStreamOnHGlobal)(HANDLE,BOOL,void**)=newstream;
int (*__imp_GetHGlobalFromStream)(void*,HANDLE*)=getstreamblock;
int (*__imp_GdipLoadImageFromFile)(PCWSTR,GPIMAGE*)=load;
int (*__imp_GdipLoadImageFromStream)(void*,GPIMAGE*)=loadstream;
int (*__imp_GdipDisposeImage)(GPIMAGE)=dispose;
int (*__imp_GdipGetImageWidth)(GPIMAGE,UINT*)=width;
int (*__imp_GdipGetImageHeight)(GPIMAGE,UINT*)=height;
int (*__imp_GdipGetImageRawFormat)(GPIMAGE,GUID*)=raw;
int (*__imp_GdipGetPropertyItemSize)(GPIMAGE,DWORD,UINT*)=props;
int (*__imp_GdipGetPropertyItem)(GPIMAGE,DWORD,UINT,PROPITEM*)=prop;
int (*__imp_GdipImageRotateFlip)(GPIMAGE,int)=rotate;
int (*__imp_GdipCreateBitmapFromScan0)(int,int,int,int,unsigned char*,GPIMAGE*)=create;
int (*__imp_GdipGetImageGraphicsContext)(GPIMAGE,GPGRAPHICS*)=context;
int (*__imp_GdipGraphicsClear)(GPGRAPHICS,DWORD)=clear;
int (*__imp_GdipSetInterpolationMode)(GPGRAPHICS,int)=setmode;
int (*__imp_GdipSetPixelOffsetMode)(GPGRAPHICS,int)=setmode;
int (*__imp_GdipDrawImageRectI)(GPGRAPHICS,GPIMAGE,int,int,int,int)=draw;
static int draw_crop(GPGRAPHICS g,GPIMAGE src,int x,int y,int w,int h,int sx,int sy,int sw,int sh,int unit,void*a,void*b,void*c){
 (void)a;(void)b;(void)c;assert(unit==2&&x==0&&y==0&&w>0&&h>0&&sx>=0&&sy>=0&&sw>0&&sh>0);
 MOCKIMAGE*i=src;last_crop=(CROPBOX){(UINT)sx,(UINT)sy,(UINT)sw,(UINT)sh};assert(cropvalid(last_crop,i->w,i->h));
 crop_calls++;last_crop_w=w;last_crop_h=h;return draw(g,src,x,y,w,h);
}
int (*__imp_GdipDrawImageRectRectI)(GPGRAPHICS,GPIMAGE,int,int,int,int,int,int,int,int,int,void*,void*,void*)=draw_crop;
int (*__imp_GdipDeleteGraphics)(GPGRAPHICS)=deleteg;
int (*__imp_GdipSaveImageToStream)(GPIMAGE,void*,const GUID*,const ENCPARAMS*)=encodefake;
BOOL (*__imp_PostMessageW)(HWND,UINT,WPARAM,LPARAM)=post;
static void cleanup(void){if(workerPreview){dispose(workerPreview);workerPreview=N;}freebytes();assert(!pixel_bytes&&!allocated_bytes&&!live_blocks&&!live_streams);}
static void run_impl(U64 bytes,UINT w,UINT h,int sf,int of,U64 target,UINT rw,UINT rh,int shrink,int success,const CROPBOX*region){
 cleanup();sourceBytes=fake_file_size=bytes;sourceWidth=fake_w=w;sourceHeight=fake_h=h;source_fmt=originalFormat=sf;selectedFormat=of;limitBytes=target;
 jobCropEnabled=region!=N;if(region)jobCrop=*region;crop_calls=0;last_crop=(CROPBOX){0};last_crop_w=last_crop_h=0;
 resizeEnabled=rw>0&&rh>0;requestWidth=rw;requestHeight=rh;limitEnabled=target>0;allowShrink=shrink&&limitEnabled;
 posted=quality_calls=disk_writes=open_reads=source_decodes=largest_jpeg_quality=0;peak_bytes=0;
 copy(sourcePath,sf==6?W("source.WeBP"):W("source"),LENGTH(sourcePath));worker(N);
 assert(posted==success&&live_streams==0&&disk_writes==0);
 if(success){
  assert(outputMemory&&outputBytes&&(!target||outputBytes<target));assert(live_blocks==1&&allocated_bytes==outputBytes);
  if(!unchanged){assert(workerPreview);MOCKIMAGE*t=workerPreview;assert(t->w<=PREVIEW_W&&t->h<=PREVIEW_H);assert(pixel_bytes<=PREVIEW_W*PREVIEW_H*4);}
  else assert(!source_decodes&&!workerPreview&&!pixel_bytes);
 }else assert(!outputMemory&&!outputBytes&&!live_blocks&&!pixel_bytes);
}
static void run(U64 bytes,UINT w,UINT h,int sf,int of,U64 target,UINT rw,UINT rh,int shrink,int success){
 run_impl(bytes,w,h,sf,of,target,rw,rh,shrink,success,N);assert(!crop_calls);
}
/* Exercise the actual input and settings handlers, including synchronous
   EN_CHANGE from SetWindowTextW, as real Win32 EDIT controls generate. */
typedef struct {WCHAR text[1200];int checked,enabled,combo;} MOCKCONTROL;
static MOCKCONTROL ui_width,ui_height,ui_use_crop,ui_size_mode,ui_shrink,ui_ratio,ui_reset_crop,ui_limit,ui_size,ui_unit,ui_source,ui_crop_label,ui_status,ui_out,ui_outsize,ui_save;
static int ui_changes,ui_depth,ui_text_writes,source_invalidates,output_invalidates,erase_invalidates,forced_updates;static HWND mock_capture;static U64 mock_tick;
static BOOL mock_settext(HWND h,PCWSTR t){
 if(!h)return 1;
 ui_text_writes++;copy(((MOCKCONTROL*)h)->text,t,1200);
 if(h==widthEdit||h==heightEdit){
  ui_changes++;assert(++ui_depth<=2);
  dimension_user_changed(h==widthEdit);
  ui_depth--;
 }
 return 1;
}
static int mock_gettext(HWND h,PWSTR t,int capacity){assert(h);copy(t,((MOCKCONTROL*)h)->text,capacity);return slen(t);}
static LRESULT mock_send(HWND h,UINT msg,WPARAM w,LPARAM l){
 (void)l;if(!h)return 0;MOCKCONTROL *c=h;
 if(msg==BM_GETCHECK)return c->checked;
 if(msg==BM_SETCHECK){c->checked=w!=0;return 0;}
 if(msg==CB_SETCURSEL){c->combo=(int)w;return (LRESULT)w;}
 if(msg==CB_GETCURSEL)return c->combo;
 return 0;
}
static BOOL mock_enable(HWND h,BOOL state){if(h)((MOCKCONTROL*)h)->enabled=state;return 1;}
static BOOL mock_invalidate(HWND h,const RECT*r,BOOL erase){(void)h;if(r==&sourceRect)source_invalidates++;if(r==&outputRect)output_invalidates++;if(erase)erase_invalidates++;return 1;}
static BOOL mock_update(HWND h){(void)h;forced_updates++;return 1;}
static U64 mock_tickcount(void){return mock_tick;}
U64 (*__imp_GetTickCount64)(void)=mock_tickcount;
static HWND mock_setcapture(HWND h){HWND prev=mock_capture;mock_capture=h;return prev;}
static HWND mock_getcapture(void){return mock_capture;}
static BOOL mock_releasecapture(void){mock_capture=N;return 1;}
HWND (*__imp_SetCapture)(HWND)=mock_setcapture;
HWND (*__imp_GetCapture)(void)=mock_getcapture;
BOOL (*__imp_ReleaseCapture)(void)=mock_releasecapture;
BOOL (*__imp_SetWindowTextW)(HWND,PCWSTR)=mock_settext;
int (*__imp_GetWindowTextW)(HWND,PWSTR,int)=mock_gettext;
LRESULT (*__imp_SendMessageW)(HWND,UINT,WPARAM,LPARAM)=mock_send;
BOOL (*__imp_EnableWindow)(HWND,BOOL)=mock_enable;
BOOL (*__imp_InvalidateRect)(HWND,const RECT*,BOOL)=mock_invalidate;
BOOL (*__imp_UpdateWindow)(HWND)=mock_update;
static void expect_text(HWND h,PCWSTR expected){
 WCHAR buf[128];int n=mock_gettext(h,buf,LENGTH(buf));
 assert(n==slen(expected));for(int i=0;i<n;i++)assert(buf[i]==expected[i]);
}
static void test_dimensions(void){
 widthEdit=&ui_width;heightEdit=&ui_height;useCropSizeBtn=&ui_use_crop;sizeModeLabel=&ui_size_mode;shrinkCheck=&ui_shrink;
 ratioCombo=&ui_ratio;resetCropBtn=&ui_reset_crop;limitCheck=&ui_limit;sizeEdit=&ui_size;unitCombo=&ui_unit;
 sourceLabel=&ui_source;cropLabel=&ui_crop_label;statusLabel=&ui_status;outLabel=&ui_out;outSizeLabel=&ui_outsize;saveBtn=&ui_save;
 selected=1;busy=0;worked=0;ratioMode=RATIO_ORIGINAL;originalPreview=(GPIMAGE)1;mainWindow=(HWND)2;
 sourceWidth=4000;sourceHeight=3000;
 check(limitCheck,1);check(shrinkCheck,1);mock_settext(sizeEdit,W("1"));init_selection();update_controls();
 assert(ui_width.enabled&&ui_height.enabled&&!customSize&&checked(shrinkCheck)&&checked(limitCheck)&&!ui_use_crop.enabled);
 expect_text(widthEdit,W("4000"));expect_text(heightEdit,W("3000"));expect_text(sizeModeLabel,W("Requested resolution: crop"));
 select_ratio(RATIO_16_9);assert(cropsame(crop,(CROPBOX){0,375,4000,2250}));
 expect_text(widthEdit,W("4000"));expect_text(heightEdit,W("2250"));
 expect_text(sourceLabel,W("Original: 4000 x 3000 px"));expect_text(cropLabel,W("Crop region (source): 4000 x 2250 px"));
 /* Actual pointer handlers: move and resize the crop; native fields follow. */
 RECT r=image_rect(&sourceRect,sourceWidth,sourceHeight),d=display_crop(crop,r,sourceWidth,sourceHeight);
 int cx=(d.left+d.right)/2,cy=(d.top+d.bottom)/2;
 int text_before=ui_text_writes,source_before=source_invalidates,out_before=output_invalidates;
 start_crop_drag(mainWindow,cx,cy);assert(dragMode==1&&mock_capture==mainWindow);
 for(int i=1;i<=10;i++)update_crop_drag(cx,cy+i);
 end_crop_drag(mainWindow);
 assert(ui_text_writes==text_before&&source_invalidates>source_before&&output_invalidates==out_before&&!erase_invalidates&&!forced_updates);
 assert(crop.y>375&&crop.w==4000&&crop.h==2250&&!mock_capture&&!dragMode);
 d=display_crop(crop,r,sourceWidth,sourceHeight);
 CROPBOX predrag=crop;
 mock_tick=100;
 start_crop_drag(mainWindow,d.right-3,d.bottom-3);assert(dragMode==2);
 update_crop_drag(d.right-3,d.bottom-3);assert(cropsame(crop,predrag));
 int dim_before=ui_changes;
 for(int i=1;i<=16;i++){mock_tick=100+i;update_crop_drag(d.right-3-i,d.bottom-3-i);}
 assert(ui_changes==dim_before&&dragInfoDirty);
 mock_tick=134;update_crop_drag(d.right-45,d.bottom-27);
 assert(ui_changes==dim_before+2&&!dragInfoDirty);
 mock_tick=140;update_crop_drag(d.right-87,d.bottom-50);
 assert(ui_changes==dim_before+2&&dragInfoDirty);
 end_crop_drag(mainWindow);
 assert(ui_changes==dim_before+4&&!dragInfoDirty&&!forced_updates&&!erase_invalidates);
 WCHAR displayed_crop[128]={0};cat(displayed_crop,W("Crop region (source): "),LENGTH(displayed_crop));adddims(displayed_crop,crop.w,crop.h,LENGTH(displayed_crop));
 expect_text(cropLabel,displayed_crop);
 UINT writtenW=0,writtenH=0;assert(readdim(widthEdit,&writtenW)&&readdim(heightEdit,&writtenH)&&writtenW==crop.w&&writtenH==crop.h);
 assert(crop.w<4000&&crop.w*9==crop.h*16);
 UINT w=0,h=0;assert(output_dimensions(&w,&h)&&w==crop.w&&h==crop.h);
 /* Changing output dimensions never modifies the selection or the limit. */
 CROPBOX saved=crop;
 int changes_before=ui_changes;mock_settext(widthEdit,W("1920"));
 assert(ui_changes==changes_before+2&&customSize&&ui_use_crop.enabled&&cropsame(crop,saved));
 expect_text(sizeModeLabel,W("Requested resolution: custom"));
 expect_text(widthEdit,W("1920"));expect_text(heightEdit,W("1080"));
 WCHAR expected_crop[128]={0};cat(expected_crop,W("Crop region (source): "),LENGTH(expected_crop));adddims(expected_crop,saved.w,saved.h,LENGTH(expected_crop));
 expect_text(cropLabel,expected_crop);
 mock_settext(heightEdit,W("720"));expect_text(widthEdit,W("1280"));expect_text(heightEdit,W("720"));
 assert(checked(shrinkCheck)&&checked(limitCheck));
 /* Custom dimensions remain while the crop moves or changes size. */
 crop_changed((CROPBOX){100,200,1600,900});expect_text(widthEdit,W("1280"));expect_text(heightEdit,W("720"));
 reset_crop();assert(cropsame(crop,(CROPBOX){0,375,4000,2250}));expect_text(widthEdit,W("1280"));
 /* Switching ratio always resets centered selection; width is the stable anchor. */
 select_ratio(RATIO_4_3);expect_text(widthEdit,W("1280"));expect_text(heightEdit,W("960"));
 assert(cropfull(crop,4000,3000)&&customSize);
 select_ratio(RATIO_SQUARE);expect_text(heightEdit,W("1280"));assert(crop.w==crop.h);
 mock_settext(heightEdit,W("500"));expect_text(widthEdit,W("500"));
 select_ratio(RATIO_FREE);assert(cropfull(crop,4000,3000));
 mock_settext(widthEdit,W("640"));expect_text(heightEdit,W("500"));
 assert(free_size_stretches(640,500));expect_text(statusLabel,W("Free size: output proportions differ; the crop will stretch."));
 mock_settext(heightEdit,W("480"));expect_text(widthEdit,W("640"));assert(!free_size_stretches(640,480));
 crop_changed((CROPBOX){250,500,1200,600});assert(free_size_stretches(640,480));
 saved=crop;use_crop_size();assert(!customSize&&cropsame(crop,saved)&&ratioMode==RATIO_FREE&&!ui_use_crop.enabled);
 expect_text(widthEdit,W("1200"));expect_text(heightEdit,W("600"));
 reset_crop();assert(cropfull(crop,4000,3000));expect_text(widthEdit,W("4000"));expect_text(heightEdit,W("3000"));
 /* File-size options stay exactly where the user left them. */
 check(shrinkCheck,0);check(limitCheck,0);update_controls();assert(!ui_shrink.enabled&&!ui_size.enabled&&!checked(shrinkCheck));
 select_ratio(RATIO_ORIGINAL);mock_settext(widthEdit,W("400"));expect_text(heightEdit,W("300"));assert(!checked(shrinkCheck)&&!checked(limitCheck));
 check(limitCheck,1);update_controls();assert(ui_shrink.enabled&&!checked(shrinkCheck));expect_text(widthEdit,W("400"));
 mock_settext(widthEdit,W(""));expect_text(heightEdit,W(""));assert(!output_dimensions(&w,&h));
 mock_settext(widthEdit,W("1001"));expect_text(heightEdit,W("751"));
 mock_settext(widthEdit,W("9000"));expect_text(heightEdit,W(""));assert(!output_dimensions(&w,&h));
 mock_settext(widthEdit,W("400"));expect_text(heightEdit,W("300"));assert(output_dimensions(&w,&h)&&w==400&&h==300);
 /* A result must be invalidated when a user modifies the settings. */
 worked=1;unchanged=1;ui_save.enabled=1;mock_settext(heightEdit,W("600"));assert(!worked&&!ui_save.enabled);
 /* A new image resets per-image crop and custom size, keeps selected preset & file settings. */
 select_ratio(RATIO_16_9);sourceWidth=1920;sourceHeight=1200;init_selection();
 assert(ratioMode==RATIO_16_9&&!customSize&&checked(limitCheck)&&!checked(shrinkCheck));
 expect_text(widthEdit,W("1920"));expect_text(heightEdit,W("1080"));
 busy=1;update_controls();assert(!ui_width.enabled&&!ui_height.enabled&&!ui_reset_crop.enabled);
 busy=0;update_controls();assert(ui_width.enabled&&ui_height.enabled&&ui_reset_crop.enabled);
 assert(adapted_dimension(1000,1,RATIO_16_9,4000,3000)==563);
 assert(adapted_dimension(1,1,RATIO_16_9,4000,3000)==1);
 assert(adapted_dimension(8192,0,RATIO_16_9,4000,3000)==14564);
 assert(adapted_dimension(8192,1,RATIO_ORIGINAL,1,0xffffffffu)==8192ull*0xffffffffu);
 assert(!ui_depth&&!adjusting);
 selected=0;originalPreview=N;mainWindow=N;update_controls();assert(!ui_width.enabled&&!ui_height.enabled);
 puts("Pass: independent ratio/crop/target/file-limit workflow; pointer crop drag, native-follow and custom-size modes, two-way edits, deterministic ratio change, free-size warning, resets, invalid input, stale result and busy state.");
}
/* Mock the small GDI rendering surfaces, checking batch presentation rather
   than emulating actual Windows compositing or measuring frame timing. */
typedef struct {HANDLE object;} MOCKDC;
typedef struct {int w,h;} MOCKBITMAP;
static HDC test_screen=(HDC)42;
static int dc_live,bitmap_live,bitmap_created,screen_blits,buffer_blits,screen_draw_ops,fail_bitmap;
static HDC mock_create_dc(HDC reference){assert(reference==test_screen);MOCKDC*d=malloc(sizeof(*d));assert(d);d->object=(HANDLE)1;dc_live++;return d;}
static HANDLE mock_create_bitmap(HDC reference,int w,int h){
 assert(reference==test_screen&&w>0&&h>0);
 if(fail_bitmap)return N;
 MOCKBITMAP*b=malloc(sizeof(*b));assert(b);b->w=w;b->h=h;bitmap_live++;bitmap_created++;return b;
}
static HANDLE mock_select(HDC dc,HANDLE obj){
 if(dc==test_screen){screen_draw_ops++;return(HANDLE)1;}
 MOCKDC*d=dc;HANDLE prev=d->object;d->object=obj;return prev;
}
static BOOL mock_delete_dc(HDC dc){MOCKDC*d=dc;assert(d->object==(HANDLE)1);free(d);dc_live--;return 1;}
static BOOL mock_delete_object(HANDLE obj){assert(obj&&obj!=(HANDLE)1);free(obj);bitmap_live--;return 1;}
static BOOL mock_bitblt(HDC dst,int x,int y,int w,int h,HDC src,int sx,int sy,DWORD op){
 assert(op==SRCCOPY&&sx==0&&sy==0&&w==sourceRect.right-sourceRect.left&&h==sourceRect.bottom-sourceRect.top&&src!=test_screen);
 if(dst==test_screen){assert((x==sourceRect.left||x==outputRect.left)&&y==sourceRect.top);screen_blits++;}
 else{assert(x==0&&y==0);buffer_blits++;}
 return 1;
}
static BOOL mock_fillrect(HDC dc,const RECT*r,HBRUSH b){(void)b;assert(r->right>=r->left&&r->bottom>=r->top);if(dc==test_screen)screen_draw_ops++;return 1;}
static int mock_framerect(HDC dc,const RECT*r,HBRUSH b){return mock_fillrect(dc,r,b);}
static int mock_drawtext(HDC dc,PCWSTR text,int n,RECT*r,UINT flags){(void)text;(void)n;(void)r;(void)flags;if(dc==test_screen)screen_draw_ops++;return 1;}
static int mock_bkmode(HDC dc,int mode){(void)dc;(void)mode;return 1;}
static DWORD mock_textcolor(HDC dc,DWORD color){(void)dc;(void)color;return 0;}
static int mock_graphics_from_dc(HDC dc,GPGRAPHICS*g){*g=dc;if(dc==test_screen)screen_draw_ops++;return 0;}
static int mock_solidfill(DWORD argb,void**brush){(void)argb;*brush=(void*)17;return 0;}
static int mock_fillrecti(GPGRAPHICS g,void*b,int x,int y,int w,int h){(void)b;(void)x;(void)y;assert(w>0&&h>0);if(g==test_screen)screen_draw_ops++;return 0;}
static int mock_deletebrush(void*b){assert(b==(void*)17);return 0;}
HDC (*__imp_CreateCompatibleDC)(HDC)=mock_create_dc;
HANDLE (*__imp_CreateCompatibleBitmap)(HDC,int,int)=mock_create_bitmap;
HANDLE (*__imp_SelectObject)(HDC,HANDLE)=mock_select;
BOOL (*__imp_DeleteDC)(HDC)=mock_delete_dc;
BOOL (*__imp_DeleteObject)(HANDLE)=mock_delete_object;
BOOL (*__imp_BitBlt)(HDC,int,int,int,int,HDC,int,int,DWORD)=mock_bitblt;
BOOL (*__imp_FillRect)(HDC,const RECT*,HBRUSH)=mock_fillrect;
int (*__imp_FrameRect)(HDC,const RECT*,HBRUSH)=mock_framerect;
int (*__imp_DrawTextW)(HDC,PCWSTR,int,RECT*,UINT)=mock_drawtext;
int (*__imp_SetBkMode)(HDC,int)=mock_bkmode;
DWORD (*__imp_SetTextColor)(HDC,DWORD)=mock_textcolor;
int (*__imp_GdipCreateFromHDC)(HDC,GPGRAPHICS*)=mock_graphics_from_dc;
int (*__imp_GdipCreateSolidFill)(DWORD,void**)=mock_solidfill;
int (*__imp_GdipFillRectangleI)(GPGRAPHICS,void*,int,int,int,int)=mock_fillrecti;
int (*__imp_GdipDeleteBrush)(void*)=mock_deletebrush;
static void test_paint_buffers(void){
 selected=1;worked=0;originalPreview=(GPIMAGE)7;sourceWidth=4000;sourceHeight=3000;
 crop=(CROPBOX){100,100,1600,1200};sourceCacheValid=0;font=(HFONT)8;
 preview_draws=screen_blits=buffer_blits=screen_draw_ops=bitmap_created=0;
 for(int i=0;i<20;i++){
  crop.x+=10;paint_panels(test_screen,sourceRect);
 }
 assert(preview_draws==1&&screen_blits==20&&buffer_blits==20&&screen_draw_ops==0);
 assert(dc_live==2&&bitmap_live==2&&bitmap_created==2);
 paint_panels(test_screen,outputRect);
 assert(preview_draws==1&&screen_blits==21&&buffer_blits==20&&screen_draw_ops==0&&bitmap_created==2);
 paint_panels(test_screen,(RECT){0,0,10,10});assert(screen_blits==21);
 sourceCacheValid=0;paint_panels(test_screen,sourceRect);assert(preview_draws==2&&screen_blits==22);
 free_preview_buffer(&sourceBase);free_preview_buffer(&paintFrame);assert(!dc_live&&!bitmap_live);
 fail_bitmap=1;paint_panels(test_screen,sourceRect);assert(screen_draw_ops>0&&!dc_live&&!bitmap_live);
 fail_bitmap=0;paint_panels(test_screen,sourceRect);assert(dc_live==2&&bitmap_live==2);
 free_preview_buffer(&sourceBase);free_preview_buffer(&paintFrame);assert(!dc_live&&!bitmap_live);
 selected=0;originalPreview=N;font=N;
 puts("Pass: one screen blit per dirty panel, cached source reused across 20 crop frames, no direct screen painting during buffered drag, no result repaint for source-only invalidation, GDI cleanup and allocation-failure fallback.");
}
static void test_limit_parse(void){
 U64 n=0;
 assert(parse_limit(W("1"),1000000,&n)&&n==1000000);
 assert(parse_limit(W("1.001"),1000,&n)&&n==1001);
 assert(parse_limit(W(".001"),1000000,&n)&&n==1000);
 assert(parse_limit(W("0.9999999"),1000000,&n)&&n==999999);
 assert(parse_limit(W(" 1.23456789 "),1000000,&n)&&n==1234567);
 assert(!parse_limit(W("0.999"),1000,&n));
 assert(!parse_limit(W("abc"),1000000,&n));
 assert(!parse_limit(W("99999999999999"),1000000,&n));
 puts("Pass: exact integer parsing of decimal MB/KB, fractional byte floor, rejected invalid and overflowing targets.");
}
static void test_crop(void){
 CROPBOX full=centered_crop(4000,3000,RATIO_4_3);
 assert(cropfull(full,4000,3000));
 CROPBOX wide=centered_crop(4000,3000,RATIO_16_9);
 assert(cropsame(wide,(CROPBOX){0,375,4000,2250}));
 CROPBOX square=centered_crop(4000,3000,RATIO_SQUARE);
 assert(cropsame(square,(CROPBOX){500,0,3000,3000}));
 CROPBOX portrait=centered_crop(1000,2000,RATIO_4_3);
 assert(cropsame(portrait,(CROPBOX){0,625,1000,750}));
 CROPBOX free=drag_region(200,300,1400,900,RATIO_FREE,4000,3000);
 assert(cropsame(free,(CROPBOX){200,300,1200,600}));
 assert(cropsame(drag_region(1400,900,200,300,RATIO_FREE,4000,3000),free));
 CROPBOX moved=move_crop(free,-500,5000,4000,3000);
 assert(cropsame(moved,(CROPBOX){0,2400,1200,600}));
 CROPBOX d=drag_region(2500,1500,900,600,RATIO_16_9,4000,3000);
 assert(cropsame(d,(CROPBOX){900,600,1600,900}));
 CROPBOX locked=drag_region(100,200,700,600,RATIO_4_3,4000,3000);
 assert(locked.w*3==locked.h*4&&cropvalid(locked,4000,3000));
 RECT r=image_rect(&sourceRect,4000,3000),disp=display_crop(wide,r,4000,3000);
 assert(r.right-r.left==309&&r.bottom-r.top==232);
 assert(to_source(r.left,r.left,r.right,4000)==0&&to_source(r.right,r.left,r.right,4000)==4000);
 assert(disp.left==r.left&&disp.right==r.right&&disp.top>r.top&&disp.bottom<r.bottom);
 /* Exhaustively exercise tiny and larger image edge cases. */
 for(UINT sw=1;sw<=24;sw++)for(UINT sh=1;sh<=24;sh++)for(int mode=0;mode<=4;mode++){
  CROPBOX c=centered_crop(sw,sh,mode);assert(cropvalid(c,sw,sh));
  for(UINT ax=0;ax<=sw;ax+=sw/3+1)for(UINT ay=0;ay<=sh;ay+=sh/3+1){
   for(UINT bx=0;bx<=sw;bx+=sw/3+1)for(UINT by=0;by<=sh;by+=sh/3+1){
    CROPBOX q=drag_region(ax,ay,bx,by,mode,sw,sh);assert(cropvalid(q,sw,sh));
   }
  }
 }
 /* Crop-only, crop + resize, strict limit, original fast path and invalid region. */
 run_impl(500000,4000,3000,1,0,0,0,0,0,1,&wide);
 assert(!unchanged&&outWidth==4000&&outHeight==2250&&crop_calls==1&&cropsame(last_crop,wide));
 run_impl(500000,4000,3000,1,1,0,640,360,0,1,&wide);
 assert(!unchanged&&outWidth==640&&outHeight==360&&crop_calls==1&&last_crop_w==640&&last_crop_h==360&&cropsame(last_crop,wide));
 run_impl(500000,4000,3000,1,1,0,4000,3000,0,1,&free);
 assert(!unchanged&&crop_calls==1&&cropsame(last_crop,free));
 run_impl(500000,4000,3000,1,1,60000,0,0,1,1,&square);
 assert(crop_calls>1&&outWidth==outHeight&&cropsame(last_crop,square)&&outputBytes<60000);
 run_impl(500000,4000,3000,1,0,1000000,0,0,0,1,&full);
 assert(unchanged&&!crop_calls);
 CROPBOX invalid={3900,0,200,200};
 run_impl(500000,4000,3000,1,0,0,0,0,0,0,&invalid);assert(workerError==3&&!crop_calls);
 puts("Pass: aspect presets, free and reverse drag, clamp, preview mapping, tiny rectangles, exact source crop forwarded to render, crop/resize, strict cap, unchanged full crop and invalid crop.");
}
static void test_filesize(U64 n,PCWSTR expected){
 WCHAR actual[100]={0};addfilesize(actual,n,LENGTH(actual));
 int i=0;for(;expected[i];i++)assert(actual[i]==expected[i]);assert(actual[i]==0);
}
int main(void){
 test_dimensions();
 test_paint_buffers();
 test_limit_parse();
 test_crop();
 test_filesize(0,W("0 B"));
 test_filesize(999,W("999 B"));
 test_filesize(1023,W("1,023 B"));
 test_filesize(1024,W("1.00 KiB (1,024 B)"));
 test_filesize(1025,W("1.00 KiB (1,025 B)"));
 test_filesize(512000,W("500.00 KiB (512,000 B)"));
 test_filesize(999999,W("976.56 KiB (999,999 B)"));
 test_filesize(1000000,W("976.56 KiB (1,000,000 B)"));
 test_filesize(1048575,W("1023.99 KiB (1,048,575 B)"));
 test_filesize(1048576,W("1.00 MiB (1,048,576 B)"));
 test_filesize(1572864,W("1.50 MiB (1,572,864 B)"));
 test_filesize(MAX_INPUT,W("512.00 MiB (536,870,912 B)"));
 puts("Pass: automatic B/KiB/MiB selection, binary boundaries, exact bytes and no rounding over the threshold.");
 run(999999,1000,1000,1,0,1000000,0,0,1,1);assert(unchanged&&outputBytes==999999&&((unsigned char*)globallock(outputMemory))[0]==0xAB);
 run(1000000,1200,1000,1,0,1000000,0,0,1,1);assert(!unchanged&&quality_calls>1&&outWidth==1200&&((unsigned char*)globallock(outputMemory))[0]==0xCD);
 run(8000000,4000,3000,1,0,1000000,0,0,1,1);assert(outWidth<4000&&outHeight<3000&&quality_calls>1);printf("12MP -> 1MB simulated peak app-managed pixel/encoded buffers: %.1f MiB\n",peak_bytes/1048576.0);
 run(8000000,4000,2000,2,2,100000,0,0,1,1);assert(outWidth<4000&&outHeight<2000&&outputFormat==2);
 run(200000,500,400,2,1,1000000,0,0,1,1);assert(outputFormat==1&&!unchanged);
 run(8000000,4000,2000,1,2,0,1000,500,0,1);assert(outWidth==1000&&outHeight==500&&outputFormat==2);
 run(500000,500,500,2,1,0,1250,750,0,1);assert(outWidth==1250&&outHeight==750);
 run(8000000,4000,2000,2,2,100000,1000,500,0,0);assert(workerError==1);
 run(8000000,4000,2000,2,2,100000,1000,500,1,1);assert(outWidth<1000&&outHeight<500);
 for(int f=3;f<=5;f++){run(999999,900,600,1,f,0,150,100,0,1);assert(outputFormat==f&&outWidth==150&&outHeight==100);}
 run(5000000,4000,3000,1,3,1000000,0,0,1,1);assert(outWidth<1000&&outHeight<1000);
 assert(writechosen(W("destination"))&&written_bytes==outputBytes&&disk_writes==1);
 cleanup();
 /* Genuine still WebP with alpha: encode -> header -> decode -> pixel checks. */
 GPIMAGE src=image(128,96,ARGB32),decoded=N;HANDLE encoded=N;UINT dw=0,dh=0;U64 n=0;
 assert(encode(src,6,80,&n,&encoded)&&n>12);
 unsigned char *data=globallock(encoded);
 assert(webp_decode(data,n,&decoded,&dw,&dh)&&dw==128&&dh==96);
 for(U64 x=0;x<(U64)dw*dh;x++)assert(((MOCKIMAGE*)decoded)->pixels[x*4+3]==(unsigned char)(x%256));
 assert(!webp_decode(data,7,&decoded,&dw,&dh));
 fixture=malloc((size_t)n);assert(fixture);memcpy(fixture,data,n);fixture_size=n;
 dispose(src);dispose(decoded);freeblock(&encoded);cleanup();
 run(fixture_size,128,96,6,0,1000000,0,0,1,1);assert(unchanged&&outputFormat==6);
 run(fixture_size,128,96,6,2,0,64,48,0,1);assert(!unchanged&&outputFormat==2&&outWidth==64&&outHeight==48);
 run(fixture_size,128,96,6,0,0,64,48,0,1);assert(!unchanged&&outputFormat==6&&outWidth==64&&outHeight==48);
 run(500000,640,480,2,6,60000,0,0,1,1);assert(!unchanged&&outputFormat==6&&outputBytes<60000);
 assert(webp_decode(globallock(outputMemory),outputBytes,&decoded,&dw,&dh)&&dw==outWidth&&dh==outHeight);dispose(decoded);
 assert(writechosen(W("destination.webp"))&&written_bytes==outputBytes&&disk_writes==1);
 cleanup();free(fixture);
 puts("Pass: real libwebp encode/decode, transparency, exact dimensions, WebP input/output and automatic mode, strict byte cap, malformed data rejection, explicit save.");
 puts("Pass: strict cap, resizing, six formats, fixed dimensions, original fast path, 24-bit opaque canvas, thumbnail-only preview, single retained encoded block, no leaks or processing disk writes, explicit save.");
 return 0;
}
