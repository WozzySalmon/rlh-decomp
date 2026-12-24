"""opt.descend(name, slots, build, secs, seed): coordinate descent over the options of each slot.
slots = [(label, [option texts])]; build(list of chosen texts) gives the file. Score: diff with registers hidden * 3 + aligned diff."""
from smb import *
import random,time,json,difflib
from op import seqs,norm
def score2(k,t):
    v,a,b=seqs(k,t)
    if v.startswith('MATCH'): return 0,0,0,v
    if v.startswith('WRONG'): return 1,0,0,v
    if not a or 'BROKEN' in v or v.startswith('ERR'): return 99999,0,0,v
    A=[norm(x) for x in a]; B=[norm(x) for x in b]
    def nk(x): return re.sub(r'K\(R\)','G',re.sub(r'(b\w*|j)\b(.*)',r'\1',x))
    A=[re.sub(r'^(b\w+ .*?),?T$',r'\1',x) for x in A]; B=[re.sub(r'^(b\w+ .*?),?T$',r'\1',x) for x in B]
    h=max(len(A),len(B))-sum(x.size for x in difflib.SequenceMatcher(None,A,B,False).get_matching_blocks())
    strip=lambda x:re.sub(r',(-?\d+|0x\w+)(\((?!sp))',r',#\2',re.sub(r'(0x[0-9a-f]+|-?\d+)$','#',x)) if re.search(r'\((at|v0|v1|a0|a1|a2|a3|t\d|gp)\)|^lui|^(b|j)|^addiu \w+,\w+,-?\d{3,}$',x) else x
    A2=[strip(x) for x in a]; B2=[strip(x) for x in b]
    r=max(len(A2),len(B2))-sum(x.size for x in difflib.SequenceMatcher(None,A2,B2,False).get_matching_blocks())
    return h*3+r,h,r,v
def descend(n,slots,build,secs=100,seed=0,start=None,only=None,quiet=False,pairs=False):
    rnd=random.Random(seed); memo={}; text={}
    cur=list(start) if start else [0]*len(slots)
    def ev(cs):
        todo=[c for c in dict.fromkeys(map(tuple,cs)) if c not in memo]
        with ThreadPoolExecutor(22) as ex:
            hs=list(ex.map(lambda c:cc((n,'d%d'%(abs(hash((seed,c)))%10**9)),build([s[1][i] for s,i in zip(slots,c)]))[1],todo)); need={}
            for c,x in zip(todo,hs):
                if x.startswith('ERR'): memo[c]=(99999,0,0,x[-160:]); 
                elif x in memo: memo[c]=memo[x]
                else: need.setdefault(x,[]).append(c)
            for (x,cl),r in zip(need.items(),ex.map(lambda q:score2((n,'D'+q[0][:12]),build([s[1][i] for s,i in zip(slots,q[1][0])])),need.items())):
                memo[x]=r+('D'+x[:12],)
                for c in cl: memo[c]=memo[x]
    ev([cur]); best=memo[tuple(cur)]; t0=time.time()
    if not quiet: print('start',best[:5],flush=True)
    order=list(range(len(slots))) if only is None else [i for i,s in enumerate(slots) if s[0] in only]
    imp=True
    while imp and time.time()-t0<secs:
        imp=False; o=order[:]; rnd.shuffle(o)
        for i in o:
            if time.time()-t0>secs: break
            cs=[cur[:i]+[k]+cur[i+1:] for k in range(len(slots[i][1]))]
            if pairs and i+1<len(slots): 
                cs+=[cur[:i]+[k,m]+cur[i+2:] for k in rnd.sample(range(len(slots[i][1])),min(8,len(slots[i][1]))) for m in rnd.sample(range(len(slots[i+1][1])),min(8,len(slots[i+1][1])))]
            ev(cs); b=min(cs,key=lambda c:memo[tuple(c)][0])
            if memo[tuple(b)][0]<best[0]:
                cur=b; best=memo[tuple(b)]; imp=True
                if not quiet: print(slots[i][0],cur[i],best[1:3],best[3][:44],best[4] if len(best)>4 else '',round(time.time()-t0),flush=True)
            if best[0]<=0: break
        if best[0]<=0: break
    print('BEST',best,cur); return cur,best
def pushes(l,h,names=('word','lo','hi')):
    """ways to write one packet push of the pair (low, high): shared or own variables, order, macro boundaries"""
    o=[]
    for wg in (0,1):
        for lg in (0,1):
            for hg in (0,1):
                for od in (0,1):
                    for w in range(5):
                        W_=names[0] if wg else 'w_'; L_=names[1] if lg else 'l_'; H_=names[2] if hg else 'h_'
                        d=('' if wg else 'u128 w_; ')+('' if lg else 'u64 l_; ')+('' if hg else 'u64 h_; ')
                        a=[f'{L_} = {l};',f'{H_} = {h};']; a=a[::-1] if od else a
                        st=f'*((u128 *)dma_cursor)++ = {W_};'
                        if w in (3,4): st='do { '+st+' } while (0);'
                        s='{ '+d+' '.join(a)+f' MAKE128({W_}, {H_}, {L_}); {st} }}'
                        o.append({0:'    '+s+'\n',1:'    '+s+'\n    DEBUG_STUB();\n',2:'    do '+s+' while (0);\n',3:'    '+s+'\n',4:'    do '+s+' while (0);\n'}[w])
    return o
