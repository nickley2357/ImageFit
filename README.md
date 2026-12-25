## ImageFit
ImageFit is a lightweight, portable Windows utility for image format conversion, resizing, cropping, and compression. It allows users to customize image dimensions, aspect ratios, output formats, and file-size limits.

Distributed as a single standalone executable, ImageFit runs entirely offline and requires no installation or additional third-party DLLs. It is designed to be simple, fast, and memory-efficient.

## Download v14

- [ImageFit.exe](https://github.com/nickley2357/ImageFit/raw/refs/heads/main/ImageFit.exe) — portable Windows x64 executable (no installation required).
- [ImageFit-Windows-x64.zip](https://github.com/nickley2357/ImageFit/raw/refs/heads/main/ImageFit-Windows-x64.zip) — executable, source code, and documentation.

Requires Windows 10 or Windows 11 (x64). The executable is unsigned; Windows may display a security warning.

## Features

- Convert to JPEG, PNG, BMP, GIF, TIFF, or WebP.
- Resize with editable width and height and optional aspect-ratio locking.
- Crop interactively with Original, 4:3, 16:9, Square, or Free size ratios.
- Compress below a specified file-size limit, with optional dimension reduction.
- View original, crop, and processed output dimensions and memory usage.
- Double-buffered crop preview for smoother dragging in v14.

## Source and build

See [README.txt](README.txt) for usage, format limitations, verification details, pinned build dependencies, and Linux cross-build instructions. The C source, build scripts, tests, icon, and third-party license notices are in [`source/`](source/). The v14 build passed automated mock interaction and compression tests; visual smoothness and execution on Windows are not independently verified by those tests.

EXE SHA-256: `941505b07ee416cc9c2e0520b50fc02661292462b3b76b8d7a8b3e2e00d77cb6`
