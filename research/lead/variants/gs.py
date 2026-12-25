"""gs.py: random search over a statement list with the mechanisms seen in the original: checks whose body dies, a stretch written in both arms of an if (GCC merges the tails), statements in another order, temporaries.
run(ST, CND, build, want, secs, cxx, xs): ST statements, CND conditions, build(list of texts)->source, want: target lines"""
import re,random,time,sys
from multiprocessing import Pool
import fs
keep=lambda s:[re.sub(r'\$L\w+','L',l) for l in [re.sub(r'\s+',' ',x.split('#')[0].strip()) for x in s.split('\n')] if l and (not l.startswith('.') or l.startswith('.p2align'))]
G={}
def render(ST,ops):
    L=[[s] for s in ST]   # each slot: list of strings before+itself
    order=list(range(len(ST))); pre={}; wr=[]
    for o in ops:
        if o[0]=='mv':
            x=order.pop(o[1]%len(order)); order.insert(o[2]%(len(order)+1),x)
        elif o[0]=='ck': pre.setdefault(o[1],[]).append('if (%s) %s'%(o[2],o[3]))
        elif o[0] in('dup','wr'): wr.append(o)
    def seg(i,j,W):
        out=[]; k=i
        while k<j:
            w=next((w for w in W if w[1]==k and w[2]<=j and w[2]>k),None)
            if w:
                rest=[z for z in W if z is not w and z[1]>=w[1] and z[2]<=w[2]]
                b=' '.join(seg(w[1],w[2],rest))
                out.append('if (%s) { %s } else { %s }'%(w[3],b,b) if w[0]=='dup' else '%s { %s }'%(w[3],b)); W=[z for z in W if z is not w and z not in rest]; k=w[2]; continue
            out+=pre.get(k,[]); out.append(ST[order[k]]); k+=1
        return out
    # wraps must nest: drop crossing ones
    ok=[]
    for w in sorted(wr,key=lambda w:w[1]-w[2]):
        if all(w[2]<=z[1] or w[1]>=z[2] or (w[1]>=z[1] and w[2]<=z[2] and (w[1],w[2])!=(z[1],z[2])) for z in ok): ok.append(w)
    return seg(0,len(ST),ok)
def cost(ops):
    t=G['build'](render(G['ST'],ops)); s=fs.cc1(t,G['cxx'])
    return 9999 if s is None else fs.dist(keep(s),G['want'])+(0.001*len(ops))
def rnd(r):
    n=len(G['ST']); lo,hi=G['range']; k=r.random()
    if k<.45: return ('ck',r.randrange(lo,hi),r.choice(G['CND']),r.choice(G['xs']))
    if k<.7:
        i=r.randrange(lo,hi); j=min(hi,i+r.choice((1,1,2,3,4,6))); return ('dup',i,j,r.choice(G['CND']))
    if k<.8:
        i=r.randrange(lo,hi); j=min(hi,i+r.choice((1,1,2,3,4,6))); return ('wr',i,j,r.choice(G['wraps']))
    return ('mv',r.randrange(lo,hi),r.randrange(lo,hi))
def climb(a):
    seed,secs=a; r=random.Random(seed); end=time.time()+secs; cur=[]; cs=cost(cur); best=(cs,cur); st=n=0; seen=set()
    while time.time()<end and best[0]>=1:
        o=cur[:]
        for _ in range(r.choice((1,1,2,3))):
            if o and r.random()<.45: o.pop(r.randrange(len(o)))
            else: o.append(rnd(r))
        if len(o)>7: continue
        k=repr(o)
        if k in seen: continue
        seen.add(k); s=cost(o); n+=1
        if s<=cs or r.random()<.03: 
            if s<cs: st=0
            cur,cs=o,s
        st+=1
        if s<best[0]: best=(s,o)
        if st>200: cur=[] if r.random()<.6 else best[1][:]; cs=cost(cur); st=0
    return n,best
def run(ST,CND,build,want,secs,cxx=False,xs=('x = 4;',),wraps=('do',),rng=None,top=6,seed=1):
    G.update(ST=ST,CND=CND,build=build,want=want,cxx=cxx,xs=xs,wraps=wraps,range=rng or (0,len(ST)))
    print('start',cost([]))
    with Pool(24) as p: R=p.map(climb,[(seed*100+i,secs) for i in range(24)],1)
    print('evaluations',sum(n for n,_ in R)); seen=set()
    open('gs_last.txt','w').write('\n'.join(f'{b[0]} {b[1]}\n   '+'\n   '.join(render(ST,b[1])) for _,b in sorted(R,key=lambda z:z[1][0])))
    for _,(c,o) in sorted(R,key=lambda z:z[1][0]):
        k=repr(o)
        if k in seen: continue
        seen.add(k); print(round(c,3),o)
        if len(seen)>=top: break
    return R
