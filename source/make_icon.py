"""Draw an original multi-resolution ImageFit icon (requires Pillow).
Run only to regenerate the provided ICO; normal cross-build needs no Pillow.
"""
import io, struct
from pathlib import Path
from PIL import Image, ImageDraw
base=Path(__file__).resolve().parent
sizes=[16,20,24,32,40,48,64,128,256]

def draw_icon(size):
    S=size*8
    im=Image.new("RGBA",(S,S))
    d=ImageDraw.Draw(im)
    def box(x,y,x2,y2):return tuple(round(v*S/64) for v in (x,y,x2,y2))
    def poly(points,fill):
        d.polygon([(round(x*S/64),round(y*S/64)) for x,y in points],fill)
    # Two flat colors, no photo frame, trim marks, outlines or shadows.
    # Leave a transparent margin and use one large white landscape glyph.
    d.rounded_rectangle(box(3,3,61,61),radius=round(12*S/64),fill="#087D85")
    d.ellipse(box(38,14,48,24),fill="#FFFFFF")
    poly([(12,47),(26,27),(35,38),(42,30),(52,47)],"#FFFFFF")
    return im.resize((size,size),Image.Resampling.LANCZOS)

def dib(im):
    w,h=im.size
    # ICO DIB height counts XOR color pixels plus the 1-bit AND mask.
    rgba=im.tobytes("raw","BGRA")
    xors=b"".join(rgba[y*w*4:(y+1)*w*4] for y in reversed(range(h)))
    maskstride=((w+31)//32)*4
    alpha=im.getchannel("A").tobytes()
    masks=[]
    for y in reversed(range(h)):
        row=bytearray(maskstride)
        for x in range(w):
            if alpha[y*w+x]==0:row[x//8]|=0x80>>(x%8)
        masks.append(row)
    header=struct.pack("<IiiHHIIiiII",40,w,h*2,1,32,0,len(xors),0,0,0,0)
    return header+xors+b"".join(masks)

items=[]
for size in sizes:
    im=draw_icon(size)
    if size<=64:raw=dib(im)
    else:
        f=io.BytesIO();im.save(f,format="PNG",optimize=True);raw=f.getvalue()
    items.append((size,raw))
ico=bytearray(struct.pack("<HHH",0,1,len(items)))
offset=6+16*len(items)
for size,raw in items:
    ico+=struct.pack("<BBBBHHII",size%256,size%256,0,0,1,32,len(raw),offset)
    offset+=len(raw)
for _,raw in items:ico+=raw
(base/"ImageFit.ico").write_bytes(ico)
# Art check for the developer, not an extra deliverable.
draw_icon(256).save(base/"build-icon-preview.png")
print("Wrote ImageFit.ico:",len(ico),"bytes;",sizes)
