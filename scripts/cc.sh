#!/bin/bash
# cc.sh COMPILER "CC1 FLAGS" SRC OUT.o   (C or C++ by extension; G value taken from flags)
set -e
D=$(cd "$(dirname "$0")/.." && pwd)
# The toolchain (compilers/, wineprefix32/) isn't committed: in a git worktree that has no copy of its own, the
# main checkout's serves (as scripts/port.py finds it).
T=$D
if [ ! -d "$T/compilers" ]; then
    c=$(git -C "$D" rev-parse --path-format=absolute --git-common-dir 2>/dev/null) && [ "$(basename "$c")" = .git ] && T=$(dirname "$c") || true
fi
comp=$1; flags=$2; src=$3; out=$4
C="$T/compilers/$comp"
L=$(ls -d "$C"/lib/gcc-lib/ee/*/)
export WINEPREFIX="$T/wineprefix32" WINEDEBUG=-all WINEARCH=win32
# A Windows program runs under wibo when compilers/wibo is there (github.com/decompals/wibo: the same output, about 8
# times faster), else under Wine.
run(){ if [[ $1 != *.exe ]]; then "$@"; elif [ -x "$T/compilers/wibo" ]; then "$T/compilers/wibo" "$@"; else wine "$@"; fi; }
case $src in *.cpp|*.cc) cc1=cc1plus;; *) cc1=cc1;; esac
if [ -e "$L/$cc1" ]; then cc1="$L/$cc1"; else cc1="$L/$cc1.exe"; fi
G=$(echo "$flags" | grep -oE -- '-G[0-9]+' || echo -G8)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT   # also when the compiler or assembler fails (set -e leaves at once)
# shellcheck disable=SC2086 # flags is a word list
run "$cc1" -quiet $flags "$src" -o "$tmp/out.s" </dev/null
# CC_S_ONLY=1 (environment): the .s beside OUT only, no object (scripts/build.sh assembles it itself)
if [ -z "$CC_S_ONLY" ]; then
    AS="$T/compilers/ee-gcc2.96/ee/bin/as"
    "$AS" "$G" -EL -mabi=eabi -o "$out" "$tmp/out.s"
fi
cp "$tmp/out.s" "${out%.o}.s"
