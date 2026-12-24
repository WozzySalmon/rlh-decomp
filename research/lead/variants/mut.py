"""mut.py LO HI [names...]: small plain-C edits of every near-miss function (rank.txt lines with LO <= words off <= HI), greedy.
Edits: a local assigned once written out at its uses; a repeated expression kept in a local; neighbouring statements or
declarations swapped; a local's type changed; if/else turned round; for <-> while; int constant forms."""
import sys,re
from tryv import *
from al import aone
from concurrent.futures import ThreadPoolExecutor
DECL=re.compile(r'^( +)((?:const |unsigned |signed |struct |static |register )*[A-Za-z_]\w*(?: long| int| char| short)*(?: \*+| ))(\w+)( = ([^;]+))?;[^\n]*$',re.M)
KW={'return','goto','else','break','continue','case','if','for','while','do','typedef','extern'}
def fnbody(t,n):
    m=re.search(r'^[\w \*]+\b%s\([^;{]*\)\n\{'%re.escape(n),t,re.M)
    return (m.end(),t.index('\n}\n',m.end())+1) if m else None
def close(s,i):
    """index after the brace matching s[i]=='{'"""
    d=0
    while i<len(s):
        d+={'{':1,'}':-1}.get(s[i],0); i+=1
        if d==0: return i
    return None
def muts(b):
    """(tag, new body)"""
    L=b.split('\n'); decls=[m for m in DECL.finditer(b) if m[2].split()[0] not in KW]
    # locals written out
    for m in decls:
        v=m[3]; uses=len(re.findall(r'(?<![\w>.])%s\b'%v,b)); w=re.compile(r'(?<![\w>.&])%s\b'%v)
        if re.search(r'&%s\b|(?<![\w>.])%s\s*(?:[-+*/|&^%%]|<<|>>)?=(?!=)|(?<![\w>.])%s(?:\+\+|--)|(?:\+\+|--)%s\b'%(v,v,v,v),b[:m.start()]+b[m.end():]):
            a=[x for x in re.finditer(r'^( +)%s = ([^;=]+);\n'%v,b,re.M)]
            others=len(re.findall(r'&%s\b|(?<![\w>.])%s\s*(?:[-+*/|&^%%]|<<|>>)?=(?!=)|(?<![\w>.])%s(?:\+\+|--)|(?:\+\+|--)%s\b'%(v,v,v,v),b))
            if m[4] or len(a)!=1 or others!=1: pass
            else:
                x=a[0]; r=b[:x.start()]+w.sub('('+x[2].replace('\\','\\\\')+')',b[x.end():])
                yield f'out_{v}',r[:m.start()]+r[m.end()+1:]
                yield f'decl_{v}',(b[:x.start()]+b[x.end():])[:m.start()]+f'{m[1]}{m[2]}{v} = {x[2]};'+(b[:x.start()]+b[x.end():])[m.end():] if x.start()>m.end() else b
        elif m[4]:
            yield f'out_{v}',b[:m.start()]+w.sub('('+m[5].replace('\\','\\\\')+')',b[m.end()+1:])
        ty=m[2].strip()
        for k in {'int':['unsigned int','short','char','long'],'unsigned int':['int','unsigned short','unsigned long'],'short':['int'],'unsigned short':['int','unsigned int'],'char':['int','unsigned char'],'unsigned char':['int','unsigned int'],'float':['double']}.get(ty,[]):
            yield f'ty_{v}_{k.replace(" ","")}',b[:m.start()]+m[0].replace(ty,k,1)+b[m.end():]
    # neighbours swapped
    simple=re.compile(r'^( +)(?!return|break|goto|continue|case|default|else|if|for|while|do\b|\}|/\*|\*)[^\n{}]*;\s*(/\*.*\*/)?$')
    for i in range(len(L)-1):
        a,c=simple.match(L[i]),simple.match(L[i+1])
        if a and c and a[1]==c[1]:
            yield f'sw{i}','\n'.join(L[:i]+[L[i+1],L[i]]+L[i+2:])
            if i+2<len(L) and (e:=simple.match(L[i+2])) and e[1]==a[1]: yield f'mv{i}','\n'.join(L[:i]+[L[i+1],L[i+2],L[i]]+L[i+3:]); yield f'mu{i}','\n'.join(L[:i]+[L[i+2],L[i],L[i+1]]+L[i+3:])
    # repeated expressions kept
    ex={}
    for m in re.finditer(r'(?<![\w>.&])(?:\w+(?:->|\.))+\w+(?:\[\w+\])?(?!\w|\(|->|\.|\s*(?:[-+*/|&^]|<<|>>)?=(?!=)|\+\+|--)',b): ex.setdefault(m[0],[]).append(m.start())
    for e,ps in ex.items():
        if len(ps)<2: continue
        for st in (0,1):
            if st>=len(ps)-0: break
            p=b.rfind('\n',0,ps[st])+1
            while p>0 and not re.search(r'[;{}:]\s*(/\*.*\*/)?\s*$',b[:p-1].rstrip('\n')) : p=b.rfind('\n',0,p-1)+1
            sp=re.match(r' *',b[p:])[0]; tail=b[p:]; tail=re.sub(r'(?<![\w>.&])%s(?!\w|\(|\s*(?:[-+*/|&^]|<<|>>)?=(?!=)|\+\+|--)'%re.escape(e),'kept_',tail)
            yield f'keep{st}_{re.sub(chr(92)+"W","_",e)}',b[:p]+f'{sp}__typeof__({e}) kept_ = {e};\n'+tail
    # if/else turned round
    for m in re.finditer(r'^( *)if \((.+)\) \{\n',b,re.M):
        i=close(b,m.end()-2)
        if i and b[i:i+7]==' else {' :
            j=close(b,i+6)
            if j: yield f'inv{m.start()}',b[:m.start()]+f'{m[1]}if (!({m[2]})) '+b[i+6:j]+' else '+b[m.end()-2:i]+b[j:]
        elif i and b[i]=='\n':
            # guard: if (c) {..} last in block <-> 
            pass
    for m in re.finditer(r'^( *)if \((.+)\)\n( *)([^\n;]*;)\n\1else\n( *)([^\n;]*;)\n',b,re.M):
        yield f'ie{m.start()}',b[:m.start()]+f'{m[1]}if (!({m[2]}))\n{m[3]}{m[6]}\n{m[1]}else\n{m[5]}{m[4]}\n'+b[m.end():]
        x,y=re.match(r'([^=]+) = (.*);$',m[4]),re.match(r'([^=]+) = (.*);$',m[6])
        if x and y and x[1]==y[1]:
            yield f'tern{m.start()}',b[:m.start()]+f'{m[1]}{x[1]} = ({m[2]}) ? {x[2]} : {y[2]};\n'+b[m.end():]
            yield f'pre{m.start()}',b[:m.start()]+f'{m[1]}{y[0]}\n{m[1]}if ({m[2]})\n{m[3]}{x[0]}\n'+b[m.end():]
    for m in re.finditer(r'^( *)([^\n;=]+) = ([^\n;?=]+) \? ([^\n;:?]+) : ([^\n;:?]+);\n',b,re.M):
        yield f'if{m.start()}',b[:m.start()]+f'{m[1]}if ({m[3]})\n{m[1]}    {m[2]} = {m[4]};\n{m[1]}else\n{m[1]}    {m[2]} = {m[5]};\n'+b[m.end():]
    # loops
    for m in re.finditer(r'^( *)for \(([^;\n]*); ([^;\n]*); ([^\n{]*)\) \{\n',b,re.M):
        i=close(b,m.end()-2)
        if i:
            inner=b[m.end():i-1].rstrip(' ')
            if 'continue' not in inner:
                a=f'{m[1]}{m[2]};\n' if m[2] else ''; c=f'{m[1]}    {m[4]};\n' if m[4] else ''
                yield f'wh{m.start()}',b[:m.start()]+a+f'{m[1]}while ({m[3] or 1}) {{\n'+inner+c+m[1]+'}'+b[i:]
                yield f'dw{m.start()}',b[:m.start()]+a+f'{m[1]}do {{\n'+inner+c+m[1]+f'}} while ({m[3] or 1});'+b[i:]
                yield f'ig{m.start()}',b[:m.start()]+a+f'{m[1]}if ({m[3] or 1}) {{\n{m[1]}do {{\n'+inner+c+m[1]+f'}} while ({m[3] or 1});\n{m[1]}}}'+b[i:]
def climb(n,rounds=4,cap=400):
    t=src(n); base=aone((n,'mutb'),t); best=(base[1]+base[2],base[2]); cur=t; hist=[]
    if not fnbody(t,n): return n,base,None,['no body']
    for r in range(rounds):
        i,j=fnbody(cur,n); seen={}; V={}
        for tag,nb in muts(cur[i:j]):
            x=cur[:i]+nb+cur[j:]
            if x not in V.values() and len(V)<cap: V[n,f'm{r}_{tag}'[:80]]=x
        hs=[cc(k,x) for k,x in V.items()]; first={}
        for k,h in hs:
            if not h.startswith('ERR'): first.setdefault(h,k)
        rs=[aone(k,V[k]) for k in first.values()]
        rs=[x for x in rs if x[1]<9999]
        if not rs: break
        m=min(rs,key=lambda x:(x[1]+x[2],x[2]))
        if (m[1]+m[2],m[2])>=best: break
        best=(m[1]+m[2],m[2]); cur=V[m[0]]; hist.append(m[0][1]+f'={best}')
        if m[3].startswith('MATCH'): return n,base,'MATCH',hist
    return n,base,best,hist
if __name__=='__main__':
    lo,hi=int(sys.argv[1]),int(sys.argv[2]); names=sys.argv[3:] or [l.split()[3] for l in open('rank.txt') if lo<=int(l.split()[1])<=hi and l.split()[5]==l.split()[3]+'.c' and l.split()[3] not in open('mut.log').read()]
    with ThreadPoolExecutor(12) as ex:
        for n,b,r,h in ex.map(climb,names): print(('*** ' if r=='MATCH' else '')+n,(b[1],b[2]),'->',r,h,flush=True)
