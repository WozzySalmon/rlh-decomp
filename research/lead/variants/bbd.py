"""bbd.py DIR/BASE PASS REGEX [n]: the insns of the basic block whose text matches REGEX, one line each, in the pass's dump"""
import re,sys
def insns(t):
    out=[];d=0;cur='';
    for l in t.split('\n'):
        if d==0 and not l.startswith('('): 
            if l.startswith(';;'): out.append(l)
            continue
        cur+=' '+l.strip(); d+=l.count('(')-l.count(')')
        if d<=0: out.append(re.sub(r'\s+',' ',cur).strip()); cur=''; d=0
    return out
def short(x):
    m=re.match(r'\((\w+)(?:/\w+)* (\d+) (\d+) (\d+)',x); 
    if not m: return x[:110]
    if m[1]=='note': return 'note '+m[2]+' '+x.split('"" ')[-1][:40] if 'LOOP' in x or 'BASIC' in x else None
    y=x[m.end():]; y=re.split(r'\) \d+ \{|\) -1 \(',y)[0]; dep=re.search(r'\} (\(insn_list.*?\)\)*|\(nil\))',x)
    y=re.sub(r'\(reg(/\w)*:\w+ (\d+)( \w+)?\)',lambda q:(q[3] or ' r'+q[2]).strip(),y); y=re.sub(r'\(const_int (-?\d+)( \[.*?\])?\)',r'\1',y); y=re.sub(r'\(symbol_ref(?:/\w)*:SI \("(.*?)"\)\)',r'\1',y)
    return f'{m[1]} {m[2]} {y[:150]}'
if __name__=='__main__':
    f,p,rx=sys.argv[1:4]; I=insns(open(f'{f}.{p}').read()); hits=[i for i,x in enumerate(I) if re.search(rx,x)]
    for h in hits[:int(sys.argv[4]) if len(sys.argv)>4 else 1]:
        a=h
        while a and not re.match(r'\((code_label|jump_insn)',I[a-1]) and 'BASIC_BLOCK' not in I[a]: a-=1
        b=h
        while b<len(I)-1 and not re.match(r'\((code_label|jump_insn)',I[b]): b+=1
        for x in I[a:b+1]:
            s=short(x)
            if s: print(s)
        print('---')
