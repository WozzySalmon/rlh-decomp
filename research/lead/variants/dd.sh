#!/bin/bash
# dd.sh NAME: the C and the original's instructions, packed
cat /root/projects/rlh/rlh-decomp/src/$1.c; ./d.sh $1; paste -sd';' d_$1.txt | sed 's/;L/\nL/g'
