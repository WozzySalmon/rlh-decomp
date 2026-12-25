"""mergev.py [-C|-X] NAME[=FILE]...: every two local variables of one type made one variable (a picked value that later counts a loop: broken_door_dent)"""
import sys; MA=sys.argv[1:]; sys.argv=['x']
from argo import *
TY=r'(?:unsigned int|signed int|int|unsigned long long|unsigned long|long|unsigned short|short|unsigned char|signed char|char|u64|u128|float|[A-Z]\w+ \*|void \*|char \*|int \*|float \*)'
def split(n,t):
    k=[m.start() for m in re.finditer(r'^\w[\w \*]*\b'+n+r'\([^;]*?\)\s*\{',t,re.M|re.S)][-1]; b=t.index('{',k)+1
    return t[:b],t[b:]
def locs(b):
    out=[]
    for m in re.finditer(r'^([ \t]+)((?:register )?'+TY+r') ?(\w+)( = [^;]*)?;[^\n]*\n',b,re.M):
        if '=' in (m[4] or '') and '{' in m[4]: continue
        out.append((m[2].strip(),m[3],bool(m[4])))
    return out
def params(h):
    p=h[h.rindex('('):h.rindex(')')]; return [(m[1].strip(),m[2]) for m in re.finditer(r'('+TY+r') ?(\w+)\s*(?=[,)]|$)',p+')')]
def merge(h,b,ty,a,c,isparam):
    # c becomes a; a declared at the top
    x=b
    def fix(x,v):
        k=[0]
        def f(m):
            k[0]+=1
            return m[1]+'int zz_%s%d = ((%s%s), 0);\n'%(v,k[0],a,m[3]) if m[3] else ''
        return re.sub(r'^([ \t]+)((?:register )?'+re.escape(ty)+r') ?%s( = [^;]*)?;[^\n]*\n'%v,f,x,flags=re.M)
    if not isparam: x=fix(x,a)
    x=fix(x,c); x=re.sub(r'(?<![\w.>])%s\b(?!\s*\()'%c,a,x)
    return h+('' if isparam else '\n    %s%s%s;'%(ty,'' if ty.endswith('*') else ' ',a))+x
def go(n,f,cxx):
    t=open(f).read(); t=as_cxx(t) if cxx else t
    a_,F=ours(t,n); B=[N(z) for z in orig(n,mc.instruction_counts().get(F),(-99999,-99999))]; base=dist([N(z) for z in a_],B)
    h,b=split(n,t); L=locs(b); names={}
    for ty,v,i in L: names.setdefault(ty,[]); names[ty].append(v) if v not in names[ty] else None
    P=params(h); V={}
    for ty,vs in names.items():
        for x,y in itertools.permutations(vs,2): V[(x,y)]=merge(h,b,ty,x,y,False)
        for pt,p in P:
            if pt==ty:
                for y in vs: V[(p,y,'param')]=merge(h,b,ty,p,y,True)
    def one(kv):
        try: return dist([N(z) for z in ours(kv[1],n)[0]],B),kv[0]
        except BaseException as e: return 9999,kv[0],str(e)[-80:]
    with ThreadPoolExecutor(22) as ex: R=sorted(ex.map(one,V.items()),key=lambda r:r[0])
    print(n,'C++' if cxx else 'C','now',base,'|',len(V),'|',[r[:2] for r in R[:5]],'| fails',sum(r[0]==9999 for r in R),flush=True)
if __name__=='__main__':
    cx=0
    for x in MA:
        if x in ('-C','-X'): cx=x=='-X'; continue
        n,_,f=x.partition('=')
        try: go(n,f or f'{ROOT}/src/{n}.c',cx)
        except BaseException as e: print(n,'ERR',str(e)[-200:])
