#!/bin/bash
# t.sh "name scene frames action dark mx my" ... : render previews to build/*.png
cd "$(dirname "$0")/.."; . tools/env.sh; mkdir -p build; rm -f build/s.exe
cl /nologo /MP /O2 /utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS /Fobuild/ /Fe:build/s.exe tools/shot.c $(ls src/*.c | grep -v main.c) $EXTRA 2>&1 | grep -E "error|warning" | cut -c1-220; [ -f build/s.exe ] || exit 1
for a in "$@"; do ( set -- $a; n=$1; shift; build/s.exe build/$n.bmp "$@" && powershell -NoProfile -ExecutionPolicy Bypass -File tools/png.ps1 build/$n.bmp build/$n.png && rm build/$n.bmp ) & done; wait
