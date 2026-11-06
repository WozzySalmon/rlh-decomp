#!/bin/bash
# build.sh SRC OBJ : the configuration that matches SLUS-20037 game code (EE GCC 2.9-991111, cc1 -O2 -G8, as -G0)
D=$(cd "$(dirname "$0")/.." && pwd)
"$D/scripts/cc.sh" ee-gcc2.9-991111 "-O2 -G8 ${CFLAGS_EXTRA}" "$1" "$2" 2>/dev/null || exit 1
"$D/compilers/ee-gcc2.9-991111/ee/bin/as" -G0 -EL -mabi=eabi -o "$2" "${2%.o}.s" 2>/dev/null
