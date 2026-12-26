#!/bin/sh
cd "$(dirname "$0")" && mkdir -p build && . tools/env.sh && rm -f PlasmaLab.exe && rc /nologo /fo build/app.res src/app.rc && cl /nologo /MP /O1 /GL /GS- /fp:fast /MT /utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS /DUNICODE /D_UNICODE /Fobuild/ /Fe:PlasmaLab.exe src/*.c build/app.res $EXTRA /link /LTCG /OPT:REF /OPT:ICF /SUBSYSTEM:WINDOWS /STACK:262144 /DELAYLOAD:ole32.dll /DELAYLOAD:shlwapi.dll /MANIFEST:EMBED /MANIFESTINPUT:src/app.manifest user32.lib gdi32.lib shell32.lib ole32.lib shlwapi.lib advapi32.lib uuid.lib delayimp.lib 2>&1 | grep -E "error|warning"
ls -la PlasmaLab.exe
