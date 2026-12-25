"""flowv.py DUMP FROM TO: compact listing of insns, one a line, between two texts"""
import re,sys
t=open(sys.argv[1]).read()
if ';; Function' in t: t=t[t.index(';; Function'):]
out=[]
for m in re.finditer(r'\n\((insn|jump_insn|call_insn|code_label|note)((?:/\w)*(?::TI)?) (\d+) (.*?)(?=\n\n)',t,re.S):
    b=' '.join(m.group(4).split())
    if m.group(1)=='note' and not re.search('LOOP|BASIC',b): continue
    b=re.sub(r'^-?\d+ -?\d+ ','',b)
    out.append((m.group(3),m.group(1)[0]+' '+m.group(3)+' '+b[:int(sys.argv[4]) if len(sys.argv)>4 else 190]))
i=next(k for k,x in enumerate(out) if sys.argv[2] in x[1]); j=next(k for k,x in enumerate(out) if k>i and sys.argv[3] in x[1])
print('\n'.join(x[1] for x in out[i:j+1]))
