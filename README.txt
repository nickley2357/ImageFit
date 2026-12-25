IMAGEFIT — portable Windows edition (version 14)
==========================================

Requirements: Windows 10 or Windows 11, 64-bit (x64).
Run ImageFit.exe from any drive or folder. It is the only required file.
WebP and SharpYUV are statically linked into the executable; there are no
sidecar DLLs, unpacking step, or installed codec requirements. The app
uses built-in Windows Win32/GDI+, COM and Universal C Runtime system DLLs.
No installation, Python, .NET, browser, downloaded codec or internet required.

HOW TO USE
1. Open or drag in an image. The original image and an adjustable crop
   selection appear on the left. Original dimensions and the selected
   crop region are shown separately in source pixels.
2. Select Crop ratio: Original, 4:3, 16:9, Square (1:1), or Free size.
   Every ratio change starts with the largest centered crop of that shape.
   Original retains the source aspect and initially selects the whole
   image. Free size permits an unrestricted crop shape.
   Drag inside the bright selection to move it, drag a corner to resize
   it, or drag from outside the selection to draw a new rectangle. The
   shaded area is discarded. Reset crop restores the largest centered
   selection of the current ratio; it never changes the selected ratio.
3. Width and Height are always editable. Initially they follow the crop
   (Requested resolution: crop). Editing either selects custom output size:
   in a locked ratio the other dimension updates automatically. In Free
   size both values are independent; a different output aspect from the
   crop stretches the image, and a warning is displayed.
   Moving or resizing a crop does not change custom dimensions. On a
   ratio change, custom width is kept and height is recalculated for a
   locked ratio. Free size retains both. Match crop returns to native
   crop pixels without changing the crop or ratio.
4. Select the output format: Automatic, JPEG, PNG, BMP, GIF, TIFF or WebP.
   Enable Max file size for a strict byte limit. The default is 1 MB.
   Leave Allow smaller dimensions to meet limit enabled if the byte
   limit is the priority, or uncheck it to preserve the specified pixel
   dimensions exactly. Neither setting is automatically changed by
   cropping, ratio changes, or dimension edits.
5. Click Process, inspect the actual output dimensions and file size,
   and click Save... to choose a destination and filename.
   Opening another image keeps the ratio, format and compression choices
   but resets per-image crop and output dimensions to native crop pixels.

EXACT DIMENSIONS AND FILE LIMIT
The file-size settings are independent of cropping and resizing. If
Allow smaller dimensions to meet limit is off, the program won't shrink
your specified dimensions to fit the limit. If a result does not fit,
increase the limit, change the format, reduce the requested dimensions,
or explicitly permit smaller dimensions. When enabled, the program
preserves the selected output aspect while reducing dimensions, subject
to integer pixel rounding. The result is labeled if dimensions were
reduced. Size fields describe requested dimensions; the Processed output preview
reports actual dimensions and file size. Custom dimensions are limited to
8192 pixels per side and 24 megapixels.

The target is strict: output must be smaller than the designated limit.
1 MB = 1,000,000 bytes; 1 KB = 1,000 bytes. JPEG and WebP adjust quality before reducing dimensions.
PNG, BMP, GIF and TIFF may require smaller dimensions to fit a low limit.
Automatic mode keeps an already-small, unchanged-format original intact;
otherwise JPEG sources become JPEG, WebP sources become WebP, and other
sources become PNG.

SUPPORTED FORMATS
Inputs: JPEG, PNG, BMP, GIF, TIFF, ICO, still WebP and other formats
supported by Windows GDI+. Explicit outputs: JPEG, PNG, BMP, GIF, TIFF
and still WebP. Animated WebP and HEIC are not supported. WebP input may
be lossy or lossless; re-encoded WebP output is lossy with alpha.
WebP re-encoding does not preserve EXIF orientation or other metadata.
JPEG/BMP flatten transparency onto white. GIF uses a limited color
palette. Re-encoding may remove metadata, animated frames and extra pages.
The processing dimensions are limited to 8192 per side and 24 megapixels;
input files are limited to 512 MB. WebP inputs are also limited to
64 megapixels to bound decoded-pixel memory. Original files that already fit may
be preserved without re-encoding.

PORTABILITY AND DISK WRITES
The app creates no temporary files, settings files or intentional
registry entries. Compression is performed using memory-backed streams.
It opens the input read-only and only opens a disk file for writing after
you confirm the Save image dialog. Choose the destination on any drive.
The original path and detected file aliases are protected against overwrite.

This does not guarantee that Windows itself makes zero writes to C:.
Windows can create pagefile, security scan, cache or file-dialog records.
The app requests that its dialogs not add selected files to Recent Items.

VERIFICATION
ImageFit.exe is an unsigned AMD64 PE32+ Windows GUI executable.
All linked application addresses and the PE structure passed static checks.
The worker passed tests using mock Windows encoders and memory streams,
covering crop geometry, region selection, crop + resize, exact resizing,
the size cap, six formats, in-memory processing,
24-bit encoding canvases, bounded preview allocations, buffer cleanup,
and writing only on explicit save. The WebP tests use the real Linux
libwebp library with mocked Win32/GDI+ bindings: genuine WebP encode and
decode, alpha round trip, input conversion, resize, automatic WebP
selection, strict byte cap and malformed input rejection passed. The
actual Windows UI and statically linked Windows codec execution remain untested
because the build environment is Linux.
Windows may display a security warning for an unsigned executable.
Do not disable your security software.

The source folder includes the C code, cross-build scripts, PE checks,
layout geometry check, and mock compression test for inspection and
reproducibility.

VERSION 14: SMOOTHER CROP DRAGGING
Preview panels are double-buffered: the source thumbnail/background is
drawn once into a reusable GDI bitmap, the crop overlay is composited
into a second reusable bitmap, and the completed frame is copied to the
window once. The original/source image is not resampled on each drag
event. Only dirty preview panels repaint; the parent excludes child
controls from its drawing, and preview invalidation does not request
background erasure. Moving a crop of unchanged dimensions does not
rewrite the controls. During corner resizing, numeric labels and
native output fields update at most once every 33 ms; the final values
are always synchronized on mouse release or cancellation. Unchanged
text is skipped, and direct synchronous status paints have been removed.
Mouse movement is calculated from the original grab point to avoid
snapping the corner to the pointer if a handle is grabbed off-center.
The two 390 x 244 preview buffers require approximately 0.73 MiB of
additional pixel storage at a 32-bit display depth, plus small GDI
overhead. They are reused and explicitly released. Allocation failure
falls back to ordinary drawing. Mock tests check one screen blit for
each dirty panel, cache reuse across 20 drag frames, no repeated
source-size text changes on move, throttled and final corner updates,
no unrelated result repaint and GDI resource cleanup. Actual Windows
visual smoothness remains unverified because the build runs on Linux.

VERSION 13: DISTINCT CROP AND OUTPUT RESOLUTIONS
The original/crop panel now reports original image dimensions, file size,
and the "Crop region (source)" on separate lines. The right-hand panel
is explicitly "Processed output" and reports "Actual output" dimensions
after processing. The requested output width and height and their mode
are on the output side of the interface, rather than beside the crop
ratio. Match crop restores the crop's native pixel size; a custom
requested resolution is independent of the crop region. The result-area
placeholder tells the user to process the image. The window remains
840 x 590, with a slightly shorter preview to accommodate the extra
source metadata row. No compression, crop or resize algorithm changed.
Layout bounds and the existing mock control/processing tests passed,
including verification that the crop label does not change on entering
custom output dimensions. Real Windows UI rendering remains untested.

VERSION 12: CONSISTENT CROP AND RESIZE WORKFLOW
This version replaces the previous interdependent Resize and Crop
checkboxes with an always-visible selection, Reset crop, always-editable
dimensions and an explicit Output size: crop pixels/custom mode.
Use crop size switches back to following crop pixels, independently of
the crop itself. All ratio changes consistently center the largest fit,
with custom width retained and height recalculated for locked ratios.
File-size settings never change silently; the default remains to allow
smaller dimensions for automatic size-limited compression. A Free size
stretch warning, improved corner drag geometry, explicit result status,
and exact decimal-to-byte limit parsing are included. The processing
engine still renders crop and resize together without an extra bitmap.
Mock control tests exercise actual mouse drag handlers, two-way dimension
edits, reset controls, ratio changes, native-follow versus custom mode,
independent file settings, invalid input, stale result invalidation and
new-image reset. Processing regression tests and PE layout/import checks
passed; the actual Windows UI and display scaling remain untested.

VERSION 11: ALWAYS-EDITABLE DIMENSIONS (SUPERSEDED WORKFLOW)
Width and height are enabled for every ratio after loading an image.
Typing either dimension activates Resize automatically. The counterpart
updates immediately according to the selected ratio (except Free size).
The edited value stays unchanged; the other uses 64-bit integer math
with nearest-pixel rounding. When changing locked ratios, the last
manually edited dimension is retained. Invalid input cannot produce
a stale dependent dimension; the existing 8192 px and 24 MP processing
limits still apply. Unchecking Resize restores native crop dimensions.
Mock Win32 control tests exercised both edit directions, synchronously
generated change notifications, automatic Resize, ratio switching,
Free size, reset, rounding and invalid inputs. Actual Windows UI
interaction remains untested in this Linux build environment.

VERSION 10: ASPECT RATIOS AND INTERACTIVE CROP
The larger preview area (840 x 590 client area, formerly 840 x 510)
shows a movable, adjustable crop rectangle with four handles and shaded
discarded regions. Presets 4:3, 16:9 and Square keep the shape locked.
Original keeps the source aspect; Free size makes crop shape and resize
dimensions independent. Fixed presets default to a centered crop and do
not stretch the original. Selecting a new image resets the crop rectangle
to the largest centered selection of the selected ratio. Pixel rounding
can slightly alter ratios, especially at very small sizes; additional
downsizing to meet a file limit can reduce the selected dimensions.
Native crop geometry is mapped from the preview to source pixel
coordinates, after EXIF orientation. The renderer uses GDI+'s source
rectangle draw operation to crop and resize in one pass: no additional
full-resolution cropped canvas is created. Cropped results cannot use
the unchanged-file shortcut unless the selection covers the full source.
The preview allocation cap increases from 420 x 184 to 420 x 264 px
(approximately 0.42 MiB per 32-bit preview, up by 0.13 MiB each).
The actual Windows mouse interaction and rendered pixels have not been
tested on Windows; source-coordinate mapping, simulated region render
arguments, crop/resize, file size cap, edge cases and regression tests passed.

VERSION 9: SIMPLIFIED ICON
The original icon has been replaced by a flat teal tile with one white
landscape symbol and no frame, crop marks, shadows or decorative lines.
The nine sizes from 16 to 256 pixels are embedded in the executable.
The selected art was checked at 16 pixels and at full size. The Windows
taskbar itself has not been tested in this Linux environment. No image
processing or layout behavior changed from version 8.

VERSION 8: AUTOMATIC FILE SIZE UNITS
The original and result fields now display file size automatically:
  below 1 KiB: bytes (B)
  1 KiB to below 1 MiB: KiB, followed by the exact bytes
  1 MiB and above: MiB, followed by the exact bytes
There are two decimal places for KiB/MiB, truncated downward to avoid
displaying a value above its unit boundary. The byte count in parentheses
remains exact. Pixel dimensions and file size use separate lines beneath
the two previews; the window size and settings are unchanged. This change
does not alter the file-size limit: MB and KB in the limit selector remain
decimal (1,000,000 and 1,000 bytes), and the strict limit is evaluated in
bytes, not by rounding the display value. Boundary and formatting tests
passed, including 1023, 1024, 1,048,575 and 1,048,576 bytes.

VERSION 7: SINGLE EXECUTABLE
The official WebP and SharpYUV static libraries are linked into ImageFit.
The official MinGW CRT initializes its stack guard via the normal CRT
entry point (WinMainCRTStartup). Compiler stack probes and fortification
checks remain active in the codec. The worker uses _beginthreadex for
correct CRT-aware thread lifetime. No EXE packing or runtime extraction
is used. The v7 EXE was 908,288 bytes and unsigned. The PE import table was
checked and contains only Windows system modules (no codec/runtime sidecar
DLLs). The final file has no COFF debug symbol table, and checks verify
that all loaded sections are bit-for-bit equal to the pre-strip build.
All third-party notices are embedded as numeric RCDATA resources and
copied in plain text in the source/licenses directory.

VERSION 6: IMAGEFIT IDENTITY
The program is now named ImageFit. The original photo-and-fit icon is
embedded in the EXE in nine sizes (16 through 256 pixels), with separate
large and small window icon assignment for Windows taskbar and title bar.
Explorer uses the embedded icon and ImageFit file/product metadata. The
source folder contains the icon and its drawing and PE embedding scripts.
Static checks verified all resource entries and binary image data. Actual
Windows taskbar appearance has not been tested in this Linux environment.

VERSION 5: WEBP SUPPORT
WebP is implemented by the official libwebp codec (1.6.0), using an
unmodified Windows x64 UCRT64 static archive from MSYS2 under the BSD
license (see source/licenses/WebP-COPYING.txt). The package checksum is
recorded below. No additional system codecs are needed
on Windows 10/11 x64. The codec decodes directly into a locked GDI+
bitmap when possible, encodes to RAM, and promptly frees rejected
encoded data. WebP compression may use more CPU/RAM than JPEG; its
codec overhead is not included in the earlier simulated RAM estimates.

VERSION 4: COMPACT INTERFACE
The client area is now 840 x 510 instead of 924 x 638. The redundant
in-window title, descriptive banners, duplicate empty-state labels and
1 MB preset button have been removed. Image details occupy one line
under each preview; current and session-peak RAM remain in the lower
right. The resize, aspect ratio, format, file limit, optional downsizing,
process and save controls are unchanged in function. The compact
geometry passed a static no-overlap/bounds check; real Windows rendering
and font/DPI behavior remain untested.

MEMORY OPTIMIZATIONS (RETAINED FROM VERSION 3)
- Uses small previews of at most 420 x 264 pixels, about 0.42 MiB each,
  instead of keeping full-resolution source and output previews in RAM.
- Encodes into memory-backed HGLOBAL IStreams and transfers the winning
  encoded buffer without copying it. The result preview uses that buffer
  and decodes only after the source and render canvas have been released.
- Uses 24-bit RGB render canvases for JPEG/BMP, rather than 32-bit ARGB.
- Skips image decoding for already-small originals when no changes are
  requested. Discards rejected encodings promptly.
- Reports current RAM working set and peak working set since launch in
  the lower-right corner. These are actual Windows process counters and
  include runtime/codec overhead and shared resident pages.

Illustrative image-buffer estimates for JPEG output at unchanged pixel
dimensions, excluding Windows/GDI+ codec costs and encoded streams:
  2MP (1920 x 1080): old ~25 MB, new ~15 MB
  12MP (4000 x 3000): old ~144 MB, new ~84 MB
  24MP (6000 x 4000): old ~288 MB, new ~168 MB
Actual memory varies with source format, dimensions, quality and the
Windows codec. The mock 12MP -> 1MB case reached 85.6 MiB for modeled
pixel and encoded buffers; this is not a measurement of Windows RSS.
PNG/GIF/TIFF use 32-bit render buffers. Very large source images may
still require the native decoder to allocate full-resolution pixels.
After processing, the program retains just the two small thumbnails and
the final encoded bytes (or one shared thumbnail for unchanged output).
Windows may retain memory pages in the process working set temporarily.

CODEC PROVENANCE
MSYS2 package: mingw-w64-ucrt-x86_64-libwebp 1.6.0-1
https://packages.msys2.org/package/mingw-w64-ucrt-x86_64-libwebp
Official upstream: https://developers.google.com/speed/webp
Package SHA-256: 34ff8396c403d484c8777ad49ad0fc06dfb94fadf6f14bcf84d50c45bc6fd17e

PINNED BUILD ARCHIVES
WebP: https://mirror.msys2.org/mingw/ucrt64/mingw-w64-ucrt-x86_64-libwebp-1.6.0-1-any.pkg.tar.zst
MinGW CRT: https://mirror.msys2.org/mingw/ucrt64/mingw-w64-ucrt-x86_64-crt-14.0.0.r777.g38da246f8-2-any.pkg.tar.zst
SHA-256: 70e07cad0db01e5f2d8a84a8c30df1704a7e9e470af3eb887d08cdb6648ef8a5
GCC runtime: https://mirror.msys2.org/mingw/ucrt64/mingw-w64-ucrt-x86_64-gcc-16.2.0-8-any.pkg.tar.zst
SHA-256: b2c6512797a4c1f359c9aef077225b9584f2db0bc481e0c86e8df830bbf3e77f
The third-party libraries are unmodified and the notices are included.
The build uses the GCC Runtime Library Exception and MinGW-w64 runtime
licenses. The toolchain archives are build-time only, not required to run.

SHA-256 (ImageFit.exe):
941505b07ee416cc9c2e0520b50fc02661292462b3b76b8d7a8b3e2e00d77cb6
 
BUILD AND TEST (Linux, GCC/binutils + Python 3, tar, zstd)
From the source directory, after downloading the pinned official archives:
  python3 prepare_toolchain.py WEBP_PACKAGE CRT_PACKAGE GCC_PACKAGE
  python3 build.py
  python3 verify.py
  python3 verify_layout.py
  python3 verify_resources.py
  gcc -DIMAGEFIT_STATIC_WEBP -DIMAGEFIT_MOCK_TEST -O2 -fshort-wchar -fno-builtin -ffunction-sections -fdata-sections mock_test.c -Wl,--gc-sections -l:libwebp.so.7 -o build/mock_test
  build/mock_test
To regenerate the icon only, install Pillow and run python3 make_icon.py.
The pinned libraries are extracted for compilation only; no DLLs are
distributed or extracted by ImageFit.exe at runtime.
