sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
import conv; from conv import *
HEADRE=re.compile(r'(/\*(?:(?!\*/).)*\*/[ \t]*\n)?static __inline__ ([\w \*]+?)(\w+)\(([^)]*)\)\s*\{',re.S)
def funcs(t):
    out=[]; p=0
    while True:
        m=HEADRE.search(t,p)
        if not m: return out
        d=0;k=m.end()-1
        while True:
            if t.startswith('/*',k): k=t.index('*/',k)+2; continue
            if t[k]=='"':
                k+=1
                while t[k]!='"': k+=2 if t[k]=='\\' else 1
            elif t[k]=='{': d+=1
            elif t[k]=='}':
                d-=1
                if d==0: break
            k+=1
        e=k+1
        while e<len(t) and t[e] in ' \t': e+=1
        if e<len(t) and t[e]=='\n': e+=1
        if e<len(t) and t[e]=='\n': e+=1
        out.append(dict(s=m.start(),e=e,pre=m[1] or '',ret=m[2],name=m[3],par=m[4],body=t[m.end():k],key=norm(m[2],m[4],t[m.end():k]))); p=k
def convert2(t,KEY,skip=()):
    M={};cut=[]; NM=set(KEY.values())
    for f in funcs(t):
        n=KEY.get(f['key'])
        if n and f['name'] not in skip: M[f['name']]=n; cut.append(f)
        elif f['name'] in NM: M[f['name']]=f['name']+'_here'
    if not cut: 
        if M: t=re.sub(r'\b('+'|'.join(map(re.escape,M))+r')\b(?=\()',lambda q:M[q[1]],t)
        return t,M,0
    for f in reversed(cut): t=t[:f['s']]+t[f['e']:]
    t=re.sub(r'\b('+'|'.join(sorted(map(re.escape,M),key=len,reverse=True))+r')\b(?=\()',lambda q:M[q[1]],t)
    return re.sub(r'\n{3,}','\n\n',t),M,len(cut)
def run2(CAN,extra_struct=None,apply=False):
    """CAN: (new name, header, exemplar file, its function, comment)"""
    shutil.rmtree(INC,True); shutil.copytree(ROOT+'/include',INC); KEY={}; H=collections.defaultdict(str); HD={}; inner={}
    for nn,h,f,fn,c in CAN:
        t=open(f'{ROOT}/src/{f}.c').read(); g=next(x for x in funcs(t) if x['name']==fn); KEY[g['key']]=nn; HD[nn]=h; inner[fn]=nn
        b=g['body']
        for a,z in inner.items(): b=re.sub(r'\b'+a+r'\b(?=\()',z,b)
        H[h]+=(c+'\n' if c else (g['pre'] if c is None else ''))+f"static __inline__ {g['ret']}{nn}({g['par']})\n{{{b}}}\n\n"
        # the same body with the inner names already changed
        KEY[norm(g['ret'],g['par'],b)]=nn
    for h,x in H.items():
        s=open(f'{INC}/{h}').read(); i=s.rindex('#endif'); s=s[:i].rstrip('\n')+'\n\n'+x+s[i:]; open(f'{INC}/{h}','w').write(s)
    def jb(f):
        t=open(f).read(); base=os.path.basename(f)[:-2]; w,x=asmi(t,ROOT+'/include')
        q=t; tot=0; allM={}
        for _ in range(4):
            q,M,c=convert2(q,KEY); tot+=c; allM.update(M)
            if not c: break
        def comp(q):
            a,x=asmi(q,INC)
            if a is None:
                for h in dict.fromkeys(HD[v] for v in allM.values() if v in HD):
                    if f'#include "{h}"' not in q:
                        z=list(re.finditer(r'^#include "[^"]+"\n',q,re.M))[-1].end(); q=q[:z]+f'#include "{h}"\n'+q[z:]
                a,x=asmi(q,INC)
            return a,x,q
        a,x,q=comp(q)
        if a==w: return base,'ok' if tot else ('ren' if q!=t else 'same'),q if q!=t else None,tot
        # keep this file's own under names of their own
        q=t; NM=set(KEY.values()); mine=[g['name'] for g in funcs(t) if g['name'] in NM]
        if mine: q=re.sub(r'\b('+'|'.join(mine)+r')\b(?=\()',lambda m:m[1]+'_here',q)
        a2,x2,q=comp(q)
        return base,('kept' if a2==w else 'FAIL ')+' '+(str(x)[-160:] if a is None else 'code differs')+(' // '+str(x2)[-160:] if a2!=w else ''),q if a2==w and q!=t else None,0
    fs=sorted(glob.glob(ROOT+'/src/*.c'))
    with ThreadPoolExecutor(22) as ex: R=list(ex.map(jb,fs))
    print(collections.Counter(r[1].split()[0] for r in R),'gone',sum(r[3] for r in R))
    for r in R:
        if r[1].split()[0] in('kept','FAIL'): print(r[0],r[1].replace('\n',' ')[:260])
    if apply and not any(r[1].startswith('FAIL') for r in R):
        for r in R:
            if r[2]: open(f'{ROOT}/src/{r[0]}.c','w').write(r[2])
        for h in H: shutil.copy(f'{INC}/{h}',f'{ROOT}/include/{h}')
        print('applied')
    return R
