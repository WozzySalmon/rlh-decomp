#!/bin/bash
# rtlx.sh FILE.c OUTDIR FLAGS: cc1plus dumps, for a file built as C++
R=/root/projects/rlh/rlh-decomp; D=$R/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111
b=$(basename $1 .c); mkdir -p $2
$D/cpp -lang-c -I$R/include -D__GNUC__=2 -D__GNUC_MINOR__=9 -D__mips__ -D__R5900__ -DMATCH_BUILD $1 -o $2/$b.i
{ echo 'extern "C" {'; cat $2/$b.i; echo '}'; } > $2/$b.cc
(cd $2 && $D/cc1plus $b.cc -O2 -G8 -quiet -fno-exceptions -fno-rtti ${@:3} -dumpbase $b -o $b.s)
