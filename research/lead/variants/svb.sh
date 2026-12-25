#!/bin/bash
# svb.sh FILE.c [1|2] [block]: the scheduler's own reasoning (priorities, weights by order, ready lists) for one basic block. Pass 1 before reload, 2 after
D=w/svb_$$; ./dmp.sh $1 $D -fsched-verbose-9; f=$(ls $D/a.*sched | head -1); [ "${2:-1}" = 2 ] && f=${f}2
sed -n "/basic block ${3:-0} from/,/total time/p" $f | grep -v '^$' | grep -v 'resolved\|after queue\|exit' ; rm -r $D
