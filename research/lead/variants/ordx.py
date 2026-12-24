import re,sys
def order(p):
    t=open(p).read(); L=[]
    for m in re.finditer(r'\n\((insn|jump_insn|code_label|call_insn|note)[/a-z]* (\d+) (.*?)(?=\n\n\(|\Z)',t,re.S):
        s=re.sub(r'\s+',' ',m[3]); s=re.sub(r' \(nil\).*$| \(expr_list.*$| \(insn_list.*$','',s); s=re.sub(r'^\d+ \d+ ','',s)
        if m[1]=='note' and 'LOOP' not in s: continue
        L.append((m[1][:4],m[2],s))
    return L
if __name__=='__main__':
    L=order(sys.argv[1]); k=[i for i,x in enumerate(L) if re.search(sys.argv[2],x[2])][0]
    for x in L[k+int(sys.argv[3]):k+int(sys.argv[4])]: print(x[0],x[1],x[2][:190])
