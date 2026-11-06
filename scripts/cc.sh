#!/bin/bash
# cc.sh COMPILER "CC1 FLAGS" SRC OUT.o   (C or C++ by extension; G value taken from flags)
set -e
D=$(cd "$(dirname "$0")/.." && pwd)
comp=$1; flags=$2; src=$3; out=$4
C="$D/compilers/$comp"
L=$(ls -d "$C"/lib/gcc-lib/ee/*/)
export WINEPREFIX="$D/wineprefix32" WINEDEBUG=-all WINEARCH=win32
run(){ if [[ $1 == *.exe ]]; then wine "$@"; else "$@"; fi; }
case $src in *.cpp|*.cc) cc1=cc1plus;; *) cc1=cc1;; esac
if [ -e "$L/$cc1" ]; then cc1="$L/$cc1"; else cc1="$L/$cc1.exe"; fi
G=$(echo "$flags" | grep -oE -- '-G[0-9]+' || echo -G8)
tmp=$(mktemp -d)
# shellcheck disable=SC2086 # flags is a word list
run "$cc1" -quiet $flags "$src" -o "$tmp/out.s" </dev/null
AS="$D/compilers/ee-gcc2.96/ee/bin/as"
"$AS" "$G" -EL -mabi=eabi -o "$out" "$tmp/out.s"
cp "$tmp/out.s" "${out%.o}.s"
rm -rf "$tmp"
