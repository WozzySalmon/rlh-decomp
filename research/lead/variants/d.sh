#!/bin/bash
# d.sh NAME: the original's instructions, compact, into d_NAME.txt
python3 dis.py $1 | awk '{$1=$1};1' | sed 's/ ; [0-9a-f]*$//' | grep -v '^[0-9a-f]* nop$' > d_$1.txt; wc -l d_$1.txt
