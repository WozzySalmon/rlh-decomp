#!/bin/bash
# build.sh SRC OBJ : the configuration that matches SLUS-20037 game code (EE GCC 2.9-991111, cc1 -O2 -G8, as -G0).
# The source is preprocessed first by the same release's cpp, with include/ on the path.
D=$(cd "$(dirname "$0")/.." && pwd)
CPP=$(ls "$D"/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/*/cpp)
tmp=$(mktemp -d --suffix=.build)
trap 'rm -rf "$tmp"' EXIT
base=$(basename "${1%.*}")
# MATCH_BUILD=1 (environment): the match build, the game's own form of globals (include/rlh.h)
match=; [ -n "$MATCH_BUILD" ] && match=-DMATCH_BUILD
"$CPP" -lang-c -I"$D/include" -D__GNUC__=2 -D__GNUC_MINOR__=9 -D__mips__ -D__R5900__ $match "$1" -o "$tmp/$base.i" || exit 1
"$D/scripts/cc.sh" ee-gcc2.9-991111 "-O2 -G8 -Werror-implicit-function-declaration ${CFLAGS_EXTRA}" "$tmp/$base.i" "$2" 2>"$tmp/cc.err" || { cat "$tmp/cc.err" >&2; exit 1; }
"$D/compilers/ee-gcc2.9-991111/ee/bin/as" -G0 -EL -mabi=eabi -o "$2" "${2%.o}.s" 2>"$tmp/as.err" || { cat "$tmp/as.err" >&2; exit 1; }
# A warning is an error: "macro used after .set nomacro" is a load the
# compiler put in a delay slot as one instruction and the assembler made two.
if [ -s "$tmp/as.err" ]; then cat "$tmp/as.err" >&2; rm -f "$2"; exit 1; fi
