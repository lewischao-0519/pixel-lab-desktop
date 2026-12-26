# Finds the newest MSVC build tools and Windows SDK, for use from Git Bash.
V=$(ls -d "/c/Program Files"*/"Microsoft Visual Studio"/*/*/VC/Tools/MSVC/* 2>/dev/null | sort -V | tail -1)
KU="/c/Program Files (x86)/Windows Kits/10"; KV=$(ls "$KU/Include" 2>/dev/null | grep '^10\.' | sort -V | tail -1)
[ -n "$V" ] && [ -n "$KV" ] || { echo "MSVC build tools or Windows SDK not found" >&2; exit 1; }
VW=$(cygpath -w "$V"); K=$(cygpath -w "$KU")
export INCLUDE="$VW\\include;$K\\Include\\$KV\\ucrt;$K\\Include\\$KV\\um;$K\\Include\\$KV\\shared"
export LIB="$VW\\lib\\x64;$K\\Lib\\$KV\\ucrt\\x64;$K\\Lib\\$KV\\um\\x64"
export PATH="$V/bin/Hostx64/x64:$KU/bin/$KV/x64:$PATH"
export MSYS2_ARG_CONV_EXCL='*'
