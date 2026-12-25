"""Check the visible geometry of the compact Win32 layout.
Combo-box list rectangles are popup heights; their closed visible height is
modeled as 32 px. Actual Windows font scaling and rendering remain untested.
"""
from pathlib import Path
import re
s=Path(__file__).with_name('squeezer.c').read_text()
block=s.split('static void layout(void){',1)[1].split('static void paintpreview',1)[0]
rects=[]
for m in re.finditer(r'label\(W\("([^"]*)"\),\s*(\d+),(\d+),(\d+),(\d+),\w+\)',block):
    text,*coords=m.groups()
    rects.append(('label '+text,*map(int,coords)))
for m in re.finditer(r'(\w+)\s*=control\(W\("([^"]+)"\),W\("([^"]*)"\),[^,]+,\s*(\d+),(\d+),(\d+),(\d+),[^,]+,\w+\)', block):
    name,cls,text,x,y,w,h=m.groups()
    rects.append((name,int(x),int(y),int(w),32 if cls=='COMBOBOX' else int(h)))
for name,a,b,c,d in re.findall(r'(sourceRect|outputRect)=\{(\d+),(\d+),(\d+),(\d+)\}',s):
    x,y,r,b=map(int,(a,b,c,d))
    rects.append((name,x,y,r-x,b-y))
expected={'openBtn','fileNameLabel','sourceLabel','cropLabel','outLabel','sourceSizeLabel','outSizeLabel','useCropSizeBtn','resetCropBtn','sizeModeLabel','ratioCombo','widthEdit','heightEdit','limitCheck','sizeEdit','unitCombo','formatCombo','shrinkCheck','statusLabel','compressBtn','saveBtn','memoryLabel','sourceRect','outputRect'}
assert expected <= {r[0] for r in rects}, expected-{r[0] for r in rects}
for name,x,y,w,h in rects:
    assert x>=0 and y>=0 and x+w<=840 and y+h<=590,(name,x,y,w,h)
for i,(name,x,y,w,h) in enumerate(rects):
    for n,a,b,c,d in rects[i+1:]:
        assert not (x<a+c and a<x+w and y<b+d and b<y+h),(name,n)
assert 'presetBtn' not in s and 'titleFont' not in s
print(f'Layout check passed: {len(rects)} visible rectangles, inside 840 x 590, no overlap.')
