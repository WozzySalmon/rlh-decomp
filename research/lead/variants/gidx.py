"""gidx.py DUMP REGEX: the gcse expression table's rows whose text fits REGEX: index, bucket, expression; and the table's size"""
import re,sys
t=open(sys.argv[1]).read(); i=t.index('Expression hash table'); print(t[i:t.index('\n',i)])
for m in re.finditer(r'Index (\d+) \(hash value (\d+)\)\n\s*(.*?)(?=\nIndex|\n\n)',t[i:],re.S):
    s=re.sub(r'\s+',' ',m[3])
    if re.search(sys.argv[2],s): print(m[1],m[2],s[:150])
