"""amut.py [-p] NAME|FILE...: every local of the function (a) given a first value of 0 when it is declared without one, (b) set
through an inline setter that takes its address, at each of its assignments; singles, and with -p pairs; as C and as C++"""
import sys,re,itertools,time,os
from tryv import *
from dsw import ds
pairs='-p' in sys.argv; NS=[a for a in sys.argv[1:] if a!='-p']
def body_range(t,n):
    m=re.search(r'^[\w \*]+?\b'+re.escape(n)+r'\([^;{]*\)\s*\n\{',t,re.M); a=m.end(); return m.start(),a,t.index('\n}',a)
def muts(t,n):
    h,a,b=body_range(t,n); B=t[a:b]; M=[]; loc={}
    for m in re.finditer(r'^( +)((?:const |unsigned |signed |struct )*\w+(?: (?:int|short|char|long))?) +(\**\w+(?:, *\**\w+)*);',B,re.M):
        if m[2] in('return','goto','else','extern','typedef'): continue
        for d in re.split(r', *',m[3]):
            st=d.count('*'); v=d.strip('*'); loc[v]=(m[2]+' '+'*'*st).strip()
            base=m[2].replace('unsigned ','').replace('const ','').replace('signed ','')
            if st or base in('int','short','char','long','float','unsigned'):
                p=a+m.start(3)+m[3].index(d) if m[3].count(d)==1 else None
                if p is not None: M.append((f'0:{v}',[(p,p+len(d),d+' = 0')]))
    for m in re.finditer(r'^( +)((?:const |unsigned |signed )*\w+(?: (?:int|short|char|long))?) +(\**)(\w+) = ([^;\n]+);',B,re.M):
        loc[m[4]]=(m[2]+' '+m[3]).strip()
        if m[2] in('return','goto','else'): continue
        base=m[2].replace('unsigned ','').replace('const ','')
        if m[3] or base in('int','short','char','long','float','unsigned'):
            M.append((f's:{m[4]}',[(a+m.start(),a+m.end(),f'{m[1]}{m[2]} {m[3]}{m[4]} = 0;\n{m[1]}{m[4]} = {m[5]};')]))   # C89: only where nothing is declared after it
    for v,ty in loc.items():
        k=0
        for m in re.finditer(r'(?<![\w.>])'+re.escape(v)+r' = ([^;=\n][^;\n]*);',B):
            pre=B[:m.start()].rsplit('\n',1)[-1]
            if pre.strip() and not re.search(r'(\)|else|:|\{|;)\s*$',pre): continue
            M.append((f'&{v}{k}',[(a+m.start(),a+m.end(),f'set_{re.sub(chr(92)+"W+","_",ty)}(&{v}, {m[1]});')],ty)); k+=1
    return h,M
def app(t,h,ms):
    E=sorted((e for m in ms for e in m[1]),key=lambda e:-e[0])
    if any(E[i][0]<E[i+1][1] for i in range(len(E)-1)): return None
    for s,e,x in E: t=t[:s]+x+t[e:]
    f=''.join(sorted({f'static __inline__ void set_{re.sub(chr(92)+"W+","_",m[2])}({m[2]}{"" if m[2].endswith("*") else " "}*p, {m[2]}{"" if m[2].endswith("*") else " "}v)\n{{\n    *p = v;\n}}\n\n' for m in ms if len(m)>2}))
    return t[:h]+f+t[h:]
if __name__=='__main__':
    for n in NS:
        s=time.time(); t=open(n).read() if '/' in n else src(n); n=os.path.basename(n)[:-2] if '/' in n else n
        V={(n,'base0'):t}
        if not CXX.search(t): V[(n,'base1')]=as_cxx(t)
        for cx in (0,1):
            T=as_cxx(t) if cx else t
            if cx and T==t: continue
            try: h,M=muts(T,n)
            except Exception as e: print(n,'?',e); break
            for i,m in enumerate(M):
                x=app(T,h,[m]); 
                if x: V[(n,f'{cx}|{m[0]}')]=x
            if pairs and len(M)<70:
                for p,q in itertools.combinations(M,2):
                    x=app(T,h,[p,q])
                    if x: V[(n,f'{cx}|{p[0]}+{q[0]}')]=x
        with ThreadPoolExecutor(24) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
        f={}
        for k,hh in hs:
            if not hh.startswith('ERR'): f.setdefault(hh,k)
        with ThreadPoolExecutor(24) as ex: R=sorted(ex.map(lambda k:ds(k,V[k]),f.values()),key=lambda r:r[1])
        b=[r[1] for r in R if r[0][1]=='base0']
        print(n,'variants',len(V),'distinct',len(f),'base',b,'best',[(r[0][1],r[1]) for r in R[:4]],'%.0fs'%(time.time()-s),flush=True)
