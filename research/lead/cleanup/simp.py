"""simp.py: try to simplify odd constructs one at a time; keep each only when the compiler's text stays the same"""
sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from tv import *
import glob,json,collections
def spans(t):
    """comment and string ranges"""
    return [(m.start(),m.end()) for m in re.finditer(r'/\*.*?\*/|"(?:\\.|[^"\\])*"',t,re.S)]
def close(t,i,o='{',c='}'):
    d=0; k=i
    while k<len(t):
        if t.startswith('/*',k): k=t.index('*/',k)+2; continue
        if t[k]=='"':
            k+=1
            while t[k]!='"': k+=2 if t[k]=='\\' else 1
        elif t[k]==o: d+=1
        elif t[k]==c:
            d-=1
            if d==0: return k
        k+=1
    return -1
def dedent(b,n=4): return '\n'.join(l[n:] if l.startswith(' '*n) else l for l in b.split('\n'))
def cands(t):
    """(kind, start, end, new text)"""
    out=[]; cm=spans(t); inc=lambda p:any(a<=p<b for a,b in cm); mac=lambda p:t[t.rfind('\n',0,p)+1:p].lstrip().startswith('#') or t[:t.rfind('\n',0,p)].endswith('\\')
    st=t.index('*/')
    # do { ... } while (0);
    for m in re.finditer(r'^([ \t]*)do\s*\{',t,re.M):
        if inc(m.start()) or m.start()<st or mac(m.end()): continue
        e=close(t,m.end()-1); w=re.match(r'\}\s*while\s*\(0\)\s*;',t[e:]) if e>0 else None
        if not w: continue
        body=t[m.end():e]
        if re.search(r'\b(break|continue)\b',body): continue
        decl=re.search(r'^\s*(?:const |unsigned |struct |static )*[A-Za-z_]\w*[ \*]+[A-Za-z_]\w*(?:\[[^\]]*\])*\s*(?:=[^;]*)?;',re.sub(r'/\*.*?\*/','',body,flags=re.S)) and not re.match(r'\s*(return|goto)\b',body)
        b=body.strip('\n').rstrip()
        if '\n' not in b and not body.startswith('\n'): new=m.group(1)+b.strip()
        else: new=(m.group(1)+'{\n'+b+'\n'+m.group(1)+'}') if decl else dedent(b)
        out.append(('do0',m.start(),e+w.end(),new))
    # *(void **)&x = (void *)y;   and other pointer views of an lvalue
    for m in re.finditer(r'\*\((?:void|char|int|Actor|unsigned int|float) \*\*?\)&([\w\->\.\[\]\(\) ]+?) = (\(void \*\)|\(int\)|\(char \*\))?([^;\n]+);',t):
        if inc(m.start()) or mac(m.start()): continue
        rhs=m.group(3); 
        for r in dict.fromkeys((rhs,(m.group(2) or '')+rhs,re.sub(r'^\(long\)','',rhs))): out.append(('view=',m.start(),m.end(),f'{m.group(1)} = {r};'))
    # offsets of a field by hand
    for m in re.finditer(r'\*\((?:[\w ]+?)\s?\*+\)\(\(char \*\)([\w\->\.\[\]&]+) \+ \(int\)&\(\((?:struct )?\w+ \*\)0\)->(\w+)\)',t):
        if inc(m.start()) or mac(m.start()): continue
        out.append(('offs',m.start(),m.end(),f'{m.group(1)}->{m.group(2)}'))
    # a view of a field in an expression with no '=': *(T *)&x->f
    for m in re.finditer(r'\*\((?:int|unsigned int|float|void \*|short|unsigned short) \*\)&(\w+(?:->|\.)[\w\.\->\[\]]+)(?=[;\),\s])',t):
        if inc(m.start()) or mac(m.start()): continue
        out.append(('view',m.start(),m.end(),m.group(1)))
    # empty statement helpers: a block with one statement
    return out
def work(f):
    t0=t=open(f).read(); 
    if not cands(t): return f,[],[],t
    want=asm(t); K=[];L=[]
    if want is None: return f,['noasm'],[],t
    want=[l for l in want.split('\n') if not l.lstrip().startswith(('.file','#'))]
    i=0; seen=set()
    while True:
        C=[c for c in cands(t) if (c[0],t[c[1]:c[2]],c[3],t[max(0,c[1]-60):c[1]]) not in seen]
        if not C: break
        c=C[0]; seen.add((c[0],t[c[1]:c[2]],c[3],t[max(0,c[1]-60):c[1]])); n=t[:c[1]]+c[3]+t[c[2]:]; a=asm(n)
        if a is not None and [l for l in a.split('\n') if not l.lstrip().startswith(('.file','#'))]==want: K.append((c[0],t[c[1]:c[2]],c[3])); t=n
        else: L.append((c[0],t[c[1]:c[2]]))
    return f,K,L,t
if __name__=='__main__':
    fs=sorted(glob.glob(ROOT+'/src/*.c')); 
    with ThreadPoolExecutor(22) as ex: R=list(ex.map(work,fs))
    k=collections.Counter(x[0] for r in R for x in r[1] if len(x)==3); l=collections.Counter(x[0] for r in R for x in r[2])
    print('can go',k,'in',sum(1 for r in R if r[1]),'files; must stay',l)
    json.dump({os.path.basename(r[0]):[r[1],r[3]] for r in R if r[1]},open('/tmp/rlh-cleanup/simp.json','w'))
    json.dump({os.path.basename(r[0]):r[2] for r in R if r[2]},open('/tmp/rlh-cleanup/simp_left.json','w'))
