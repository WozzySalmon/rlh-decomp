"""mut2.py LO HI [names]: one-step edits around macros and calls, for every near-miss function (build/status.tsv, LO <= words off <= HI):
a statement or a run of statements wrapped in do { } while (0), a DEBUG_STUB() put between two statements, an assignment moved over the call after it."""
import sys,re
from mut import *
def stmts(b):
    """[(start,end)] of whole statements that start a line (single ones, and if/for/while/{ } blocks with their else), any depth"""
    out=[]; 
    for m in re.finditer(r'^( +)(?=\S)',b,re.M):
        s=m.end(); l=b[s:b.index('\n',s)]
        if re.match(r'(/\*|\*|\}|else|case|default|return|break|continue|goto|#|\w+:)',l) or DECL.match(b[m.start():b.index('\n',s)]) and DECL.match(b[m.start():b.index('\n',s)])[2].split()[0] not in KW: continue
        i=s; d=0
        while i<len(b):
            c=b[i]
            if c in '([{': d+=1
            elif c in ')]}':
                d-=1
                if d<0: break
                if c=='}' and d==0:
                    r=re.match(r'\s*else\b',b[i+1:]) or re.match(r'\s*while \(',b[i+1:]) if l.startswith('do') else re.match(r'\s*else\b',b[i+1:])
                    if not r: i+=1; break
                    i+=r.end(); 
            elif c==';' and d==0:
                r=re.match(r'\s*else\b',b[i+1:]) if l.startswith('if') else None
                if not r: i+=1; break
                i+=r.end()
            i+=1
        if d==0 and b[i:i+1] in ('\n',' ',''): out.append((m.start(),i,m[1]))
    return out
def bad(x): 
    y=re.sub(r'\b(for|while|switch)\b.*','',x,flags=re.S); return re.search(r'\b(break|continue)\b',y) or re.search(r'^\s*(\w+ )+\**\w+( = [^;]+)?;',x) and DECL.match(x+'\n') and 0
def body_only(b,s):
    """a statement that is the unbraced body of an if/for/else"""
    p=b[:s].rstrip().split('\n')[-1].strip(); return not re.search(r'[;{}:]$|\*/$',p)
def muts2(b):
    S=stmts(b)
    for k,(s,e,ind) in enumerate(S):
        if bad(b[s:e]): continue
        yield f'dw{s}',b[:s]+f'{ind}do {{ {b[s:e].lstrip()} }} while (0);'+b[e:]
        if body_only(b,s): continue
        yield f'st{s}',b[:s]+f'{ind}DEBUG_STUB();\n'+b[s:]
        yield f'se{s}',b[:e]+f'\n{ind}DEBUG_STUB();'+b[e:]
        # runs of statements at the same depth
        cur=e; n=1
        for (s2,e2,i2) in S[k+1:]:
            if s2<cur: continue
            if i2!=ind or b[cur:s2].strip() or n>=6: break
            if bad(b[s2:e2]): break
            cur=e2; n+=1
            yield f'dr{s}_{n}',b[:s]+f'{ind}do {{\n{b[s:cur]}\n{ind}}} while (0);'+b[cur:]
            # first assignment moved after
            if n==2 and '(' in b[s2:e2]: yield f'mvc{s}',b[:s]+b[s2:e2]+'\n'+b[s:e]+b[e2:]
def go(n,cxx=False,t=None):
    t=t or src(n); t=as_cxx(t) if cxx else t; base=aone((n,'m2b'),t); f=fnbody(t,n)
    if not f: return n,base,[]
    i,j=f; V={}
    for tag,nb in muts2(t[i:j]): V.setdefault(t[:i]+nb+t[j:],(n,('x' if cxx else 'c')+tag))
    first={}
    for x,k in V.items():
        h=cc(k,x)[1]
        if not h.startswith('ERR'): first.setdefault(h,(k,x))
    rs=sorted((aone(k,x) for k,x in first.values()),key=lambda x:(x[1]+x[2],x[2]))
    return n,base,rs[:2]
if __name__=='__main__':
    lo,hi=int(sys.argv[1]),int(sys.argv[2]); names=sys.argv[3:]
    if not names:
        for l in open(ROOT+'/build/status.tsv').read().split('\n')[1:]:
            c=l.split('\t')
            if len(c)>6 and c[3] in('unchecked','replays-part','replays-all') and c[6].isdigit() and lo<=int(c[6])<=hi and c[4].endswith('/'+c[1]+'.c'): names.append(c[1])
    print(len(names),'functions',flush=True)
    with ThreadPoolExecutor(20) as ex:
        for n,b,r in ex.map(go,names):
            if r and (r[0][3].startswith('MATCH') or r[0][1]+r[0][2]<b[1]+b[2]): print(('*** ' if r[0][3].startswith('MATCH') else ''),n,(b[1],b[2]),'->',[(x[0][1],x[1],x[2]) for x in r],flush=True)
