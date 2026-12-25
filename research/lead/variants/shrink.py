"""shrink.py: greedy removal of tokens (statements, and block openers with their closers) while cost stays"""
import re
def toks(t):
    """statement list as nested structure"""
    pos=0
    def parse(i,end):
        out=[]
        while i<len(t):
            while i<len(t) and t[i]==' ': i+=1
            if i>=len(t) or t[i]=='}': return out,i
            j=i;d=0
            while True:
                c=t[j]
                if c=='(' : d+=1
                elif c==')': d-=1
                elif c==';' and d==0: j+=1; out.append(('s',t[i:j])); break
                elif c=='{' and d==0:
                    b,k=parse(j+1,'}'); h=t[i:j+1]; k+=1; tail='}'
                    m=re.match(r'\s*while \([^;]*;',t[k:]) if h.startswith('do') else re.match(r'\s*else (?=\{)',t[k:])
                    if h.startswith('do'): tail+=m[0]; k+=m.end(); out.append(('w',h,b,tail)); j=k; break
                    out.append(('w',h,b,tail)); j=k; break
                elif c==':' and d==0 and re.match(r'\w+:$',t[i:j+1]): j+=1; out.append(('s',t[i:j])); break
                j+=1
            i=j
        return out,i
    return parse(0,'')[0]
def show(L): return ' '.join(x[1] if x[0]=='s' else x[1]+' '+show(x[2])+' '+x[3] for x in L)
def cands(L):
    for i,x in enumerate(L):
        yield L[:i]+L[i+1:]
        if x[0]=='w':
            yield L[:i]+x[2]+L[i+1:]
            for y in cands(x[2]): yield L[:i]+[(x[0],x[1],y,x[3])]+L[i+1:]
def shrink(t,cost,target=0):
    L=toks(t); assert cost(show(L))<=target,cost(show(L))
    go=True
    while go:
        go=False
        for c in cands(L):
            try: v=cost(show(c))
            except Exception: v=999
            if v<=target: L=c; go=True; break
    return show(L)
