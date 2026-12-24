# sh.sh NAME FILE [lo hi]: only the real differences
timeout 50 python3 side.py $1 $2 ${3:-0} ${4:-3000} | grep '^ *[0-9a-f]* !\|MATCH' | grep -vE 'jal 0x0|0x0  |,0  |0\(at|-16384|lh?u? \w+,0\(\w+\) +lh?u? \w+,1[0-9]{3}'
