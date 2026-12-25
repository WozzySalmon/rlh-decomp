#!/bin/bash
# build.sh SRC OBJ : the configuration that matches SLUS-20037 game code (SN Systems' build of EE GCC 2.9-991111,
# cc1 -O2 -G8, as -G0; the match build, MATCH_BUILD=1: SN Systems' ps2eeas -G8, the game's own assembler).
# RLH_CC=NAME (environment): another compiler of compilers/ (Sony's own build, used until 2026-12-24: ee-gcc2.9-991111).
# The source is preprocessed first by the same release's cpp, with include/ on the path.
# RLH_INCLUDE=DIR (environment): DIR is searched before include/, so a header copied there and changed can be
# tried without touching the shared one (the matching run's helpers work in one checkout at once).
D=$(cd "$(dirname "$0")/.." && pwd)
# The toolchain (compilers/, wineprefix32/) isn't committed: in a git worktree that has no copy of its own, the
# main checkout's serves (as scripts/port.py finds it).
T=$D
if [ ! -d "$T/compilers" ]; then
    c=$(git -C "$D" rev-parse --path-format=absolute --git-common-dir 2>/dev/null) && [ "$(basename "$c")" = .git ] && T=$(dirname "$c")
fi
CPP=$(ls "$T"/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/*/cpp)
tmp=$(mktemp -d --suffix=.build)
trap 'rm -rf "$tmp"' EXIT
base=$(basename "${1%.*}")
# MATCH_BUILD=1 (environment): the match build, the game's own form of globals (include/rlh.h)
match=; [ -n "$MATCH_BUILD" ] && match=-DMATCH_BUILD
inc=; [ -n "$RLH_INCLUDE" ] && inc="-I$RLH_INCLUDE"
"$CPP" -lang-c $inc -I"$D/include" -D__GNUC__=2 -D__GNUC_MINOR__=9 -D__mips__ -D__R5900__ $match "$1" -o "$tmp/$base.i" || exit 1
# A file with the line `#define BUILT_AS_CXX` goes through the release's C++ compiler, cc1plus, as the original's did
# (inferred), for the functions whose words C can't give: sibling blocks share stack slots only there (the owner's
# decision, 2026-12-23; include/rlh.h). It stays C, compiled as extern "C". RLH_AS_C=1 (environment): as C all the same.
unit="$tmp/$base.i"; flags="-O2 -G8 -Werror-implicit-function-declaration"
if grep -q '^#define BUILT_AS_CXX\b' "$1" && [ -z "$RLH_AS_C" ]; then
    unit="$tmp/$base.cc"; flags="-O2 -G8 -fno-exceptions -fno-rtti"
    { echo 'extern "C" {'; cat "$tmp/$base.i"; echo '}'; } > "$unit"
fi
CC_S_ONLY=1 "$D/scripts/cc.sh" "${RLH_CC:-ee-gcc2.9-991111b}" "$flags ${CFLAGS_EXTRA}" "$unit" "$2" 2>"$tmp/cc.err" || { cat "$tmp/cc.err" >&2; exit 1; }
# `#define STATIC_INIT name` (include/rlh.h): the file is globals with starting values, and its only function is the
# start-up function the C++ compiler writes for them: name it as the export does. The normal build leaves out the
# globals' own definitions (all before the first .text), so it fills the game's.
init=$(sed -n -E 's/^#define STATIC_INIT ([A-Za-z_][A-Za-z_0-9]*)[[:space:]]*$/\1/p' "$1")
if [ -n "$init" ]; then
    sed -i -E "s/_GLOBAL_\\\$I\\\$[A-Za-z_0-9]+/$init/g" "${2%.o}.s"
    [ -z "$MATCH_BUILD" ] && sed -i -E '1,/^\t\.text/{/^\t\.(file|text)|^[a-z_0-9]+\.?:$/!d; /^[a-z_0-9]+:$/{/^__gnu/!d}}' "${2%.o}.s"
fi
if [ -n "$MATCH_BUILD" ]; then
    # The match build assembles as the game was: SN Systems' ps2eeas 1.8.19.316 at -G8 (Windows; under Wine).
    # Verified 2026-11-08 (research/matching-run/README.md, "The assembler"): it writes another file's small
    # global gp-relative in a delay slot and absolute elsewhere, and its nops and 64-bit constants are the game's.
    SN="$T/compilers/ee-gcc2.95.2-273a/lib/gcc-lib/ee/2.95.2/ps2eeas.exe"
    rm -f "$2"
    if [ -x "$T/compilers/wibo" ]; then run="$T/compilers/wibo"; else run=wine; fi   # as cc.sh
    WINEPREFIX="$T/wineprefix32" WINEDEBUG=-all WINEARCH=win32 $run "$SN" -G8 -o "$2" "${2%.o}.s" >"$tmp/as.err" 2>&1
    if [ ! -s "$2" ] || grep -q 'Error' "$tmp/as.err"; then cat "$tmp/as.err" >&2; rm -f "$2"; exit 1; fi
    exit 0
fi
"$T/compilers/ee-gcc2.9-991111/ee/bin/as" -G0 -EL -mabi=eabi -o "$2" "${2%.o}.s" 2>"$tmp/as.err" || { cat "$tmp/as.err" >&2; exit 1; }
# A warning is an error: "macro used after .set nomacro" is a load the
# compiler put in a delay slot as one instruction and the assembler made two.
if [ -s "$tmp/as.err" ]; then cat "$tmp/as.err" >&2; rm -f "$2"; exit 1; fi
