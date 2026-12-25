#!/bin/bash
# dmp.sh FILE.c DIR [flags]: dumps of every pass with the SN compiler (as C, or C++ when marked)
R=/root/projects/rlh/rlh-decomp; D=$R/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111; N=$R/compilers/ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111

mkdir -p $2; $D/cpp -lang-c -I$R/include -D__GNUC__=2 -D__GNUC_MINOR__=9 -D__mips__ -D__R5900__ -DMATCH_BUILD $1 -o $2/a.i
if grep -q '^#define BUILT_AS_CXX' $1; then (cd $2; { echo 'extern "C" {'; cat a.i; echo '}'; } > a.cc; $R/compilers/wibo $N/cc1plus.exe a.cc -O2 -G8 -quiet -fno-exceptions -fno-rtti -da -o a.s "${@:3}" </dev/null)
else (cd $2 && $R/compilers/wibo $N/cc1.exe a.i -O2 -G8 -quiet -da -o a.s "${@:3}" </dev/null); fi
