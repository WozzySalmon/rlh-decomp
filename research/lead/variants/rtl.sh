#!/bin/bash
# rtl.sh FILE.c OUTDIR FLAGS(e.g. -dS): cc1 dumps
R=/root/projects/rlh/rlh-decomp; D=$R/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111
b=$(basename $1 .c)
$D/cpp -lang-c -I$R/include -D__GNUC__=2 -D__GNUC_MINOR__=9 -D__mips__ -D__R5900__ -DMATCH_BUILD $1 -o $2/$b.i

(cd $2 && $D/cc1 $b.i -O2 -G8 -quiet ${@:3} -dumpbase $b -o $b.s)
ls $2
