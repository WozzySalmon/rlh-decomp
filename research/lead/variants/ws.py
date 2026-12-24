"""ws.py: one slot's options, best first, everything else from the json"""
import sys
MOD,js,slot=sys.argv[1:4]; sys.argv=[MOD,'0','0']
src_=open(MOD+'.py').read(); exec(src_[:src_.index("if __name__=='__main__':")])
L=[x[0] for x in S]; cur=json.load(open(js))[1]
def sweep(slots,cur,top=5,show=True):
    ix=[L.index(k) for k in slots]; R=[]; fs={}
    for c in itertools.product(*[range(len(S[i][1])) for i in ix]):
        q=cur[:]
        for i,x in zip(ix,c): q[i]=x
        fs[c]=q
    f=lambda q:build([s[1][i] for s,i in zip(S,q)])
    with ThreadPoolExecutor(22) as ex:
        hs=dict(zip(fs,ex.map(lambda c:cc((n,'_ws'+'_'.join(map(str,c))),f(fs[c]))[1],fs))); u={}
        for c,h in hs.items(): u.setdefault(h,c)
        bad=[h for h in u if h.startswith('ERR')]
        if bad: print(bad[0][-300:])
        R=sorted(ex.map(lambda c:(score2((n,'D'+hs[c][:12]),f(fs[c]))[:4],c,'D'+hs[c][:12]),[c for h,c in u.items() if not h.startswith('ERR')]))
    print(slots,len(fs),len(u)); [print(r) for r in R[:top]]
    return fs[R[0][1]],R
def regsweep(slots,cur,lo,hi,top=4):
    """like sweep, but ranks by the words that differ in lo..hi, then overall"""
    ix=[L.index(k) for k in slots]; f=lambda q:build([s[1][i] for s,i in zip(S,q)]); fs={}
    for c in itertools.product(*[range(len(S[i][1])) for i in ix]):
        q=cur[:]
        for i,x in zip(ix,c): q[i]=x
        fs[c]=q
    R_=lambda x:re.sub(r'-?\d+\(|0x\w+$|-?\d{4,}','#(',x)
    def go(c):
        v,a,b=seqs((n,'D'+hs[c][:12]),f(fs[c]))
        if v.startswith('MATCH'): return (0,0),c,v[:40]
        m=re.search(r'\((\d+) word',v); w=int(m[1]) if m else 0
        return (sum(R_(x)!=R_(y) for x,y in zip(a[lo//4:hi//4],b[lo//4:hi//4])),w),c,v[:40]
    with ThreadPoolExecutor(22) as ex:
        hs=dict(zip(fs,ex.map(lambda c:cc((n,'_rs'+'_'.join(map(str,c))),f(fs[c]))[1],fs))); u={}
        for c,h in hs.items(): u.setdefault(h,c)
        R=sorted(ex.map(go,[c for h,c in u.items() if not h.startswith('ERR')]))
    print(slots,len(fs),len(u),'best in region:',R[:top],flush=True)
    return fs[R[0][1]],R
