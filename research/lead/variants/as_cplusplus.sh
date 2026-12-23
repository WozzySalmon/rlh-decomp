#!/bin/bash
# as_cplusplus.sh DIR: a copy of scripts/ in DIR whose build.sh compiles with cc1plus instead of cc1 (2026-12-23), to see
# what a file gives as C++. Then: cd DIR && RLH_PORT=.../run_like_hell_bevy python3 scripts/match_check.py /path/to/NAME.c
set -e
R=$(cd "$(dirname "$0")/../../.." && pwd); mkdir -p "$1"; cd "$1"
rm -rf scripts; cp -r "$R/scripts" scripts
for x in include compilers wineprefix32 research src pilot; do ln -sfn "$R/$x" "$x"; done
python3 - <<'P'
p = 'scripts/build.sh'
s = open(p).read()
a = 'ee-gcc2.9-991111 "-O2 -G8 -Werror-implicit-function-declaration ${CFLAGS_EXTRA}" "$tmp/$base.i" "$2"'
assert a in s, "build.sh's compile line has changed"
s = s.replace('CC_S_ONLY=1 "$D/scripts/cc.sh" ' + a, '''{ echo 'extern "C" {'; cat "$tmp/$base.i"; echo '}'; } > "$tmp/$base.cc"
CC_S_ONLY=1 "$D/scripts/cc.sh" ee-gcc2.9-991111 "-O2 -G8 -fno-exceptions -fno-rtti -fpermissive -w ${CFLAGS_EXTRA}" "$tmp/$base.cc" "$2"''')
open(p, 'w').write(s)
P
echo "ready: $1"
