"""dw.py NAME [FILE] [budget seconds] [width]: try one `do { } while (0)` round every run of statements of the function (a macro of the
original's leaves no code, but its loop depth weighs the registers' ranking and its ends are walls for the scheduler)"""
import sys,time
from tryv import *
def body_range(t,n):
    m=re.search(r'^[\w][^;{}#]*\b'+n+r'\([^;{}]*\)\n\{\n',t,re.M); assert m,n
    e=t.index('\n}\n',m.end()); return m.end(),e+1
def stmts(L,lo,hi,ind):
    """the statements at indent `ind` in lines lo..hi: [(first,last)]; a statement runs to the next line at the same indent that starts one"""
    r=[]; k=lo
    while k<hi:
        l=L[k]
        if not l.strip() or l.strip().startswith(('/*','*','#')): k+=1; continue
        if len(l)-len(l.lstrip())!=ind: k+=1; continue
        j=k
        # to the end: braces and parens balanced, and the line ends the statement
        while True:
            s=re.sub(r"'(\\.|[^'])'|\"(\\.|[^\"])*\"|/\*.*?\*/",'x','\n'.join(L[k:j+1]))
            if s.count('{')==s.count('}') and s.count('(')==s.count(')') and re.search(r'[;}:]\s*$',s):
                # an else, or a while of a do, goes on
                nx=j+1
                while nx<hi and not L[nx].strip(): nx+=1
                if nx<hi and re.match(r'\s*(else\b|\} else)',L[nx]) and len(L[nx])-len(L[nx].lstrip())==ind: j=nx; continue
                break
            j+=1
            if j>=hi: break
        r.append((k,min(j,hi-1))); k=j+1
    return r
DECL=re.compile(r'^\s*(const |static |struct |union |unsigned |signed |volatile |register )*[A-Za-z_]\w*[\s\*]+\**[A-Za-z_]\w*(\[[^\]]*\])*( = .*|, .*)?;?\s*$')
def isdecl(l): return bool(DECL.match(l.split('/*')[0].rstrip())) and not re.match(r'\s*(return|goto|else|case|break|continue)\b',l)
def wraps(t,n,maxrun=99):
    a,b=body_range(t,n); L=t[a:b].split('\n')[:-1] if t[a:b].endswith('\n') else t[a:b].split('\n'); out={}
    for ind in sorted({len(l)-len(l.lstrip()) for l in L if l.strip()}):
        # blocks: maximal line ranges whose lines are at least this indented
        k=0
        while k<len(L):
            if L[k].strip() and len(L[k])-len(L[k].lstrip())<ind: k+=1; continue
            j=k
            while j<len(L) and (not L[j].strip() or len(L[j])-len(L[j].lstrip())>=ind): j+=1
            S=stmts(L,k,j,ind)
            while S and isdecl(L[S[0][0]]): S.pop(0)
            for x in range(len(S)):
                for y in range(x,min(len(S),x+maxrun)):
                    p,q=S[x][0],S[y][1]
                    if any(re.match(r'\s*(case\b|default:|\w+:\s*$)',L[S[z][0]]) for z in range(x,y+1)): continue
                    i=' '*ind; M=L[:p]+[i+'do {']+L[p:q+1]+[i+'} while (0);']+L[q+1:]
                    out[f'{p}_{q}_{ind}']=t[:a]+'\n'.join(M)+'\n'+t[b:]
            k=max(j,k+1)
    return out
def go(n,t,budget=50,width=22,show=3,score=None):
    from mv import score as sc
    W=wraps(t,n); t0=time.time(); H={}; K=list(W)
    with ThreadPoolExecutor(width) as ex:
        base=cc((n,'dwb'),t)[1]; res=[]
        def f(k):
            if time.time()-t0>budget: return k,None
            return k,cc((n,'dw'+k),W[k])[1]
        for k,h in ex.map(f,K):
            if h and not h.startswith('ERR') and h!=base: H.setdefault(h,k)
        ks=list(H.values()); done=time.time()-t0<budget
        def g(k):
            if time.time()-t0>budget*1.6: return (999,999),k
            return sc((n,'dw'+k),W[k]),k
        res=sorted(ex.map(g,ks),key=lambda r:(r[0][0]+r[0][1]/2 if r[0]!=(0,0) else -1))
    b0=sc((n,'dwb'),t); print(n,'base',b0,'| wraps',len(W),'distinct',len(H),'' if done else 'NOT ALL','|',res[:show],flush=True)
    if res and res[0][0]<=b0 and __name__=='__main__': open(f'dwbest_{n}.c','w').write(W[res[0][1]])
    return res,W
if __name__=='__main__':
    n=sys.argv[1]; t=open(sys.argv[2]).read() if len(sys.argv)>2 and sys.argv[2]!='-' else src(n)
    go(n,t,float(sys.argv[3]) if len(sys.argv)>3 else 50,int(sys.argv[4]) if len(sys.argv)>4 else 22)
