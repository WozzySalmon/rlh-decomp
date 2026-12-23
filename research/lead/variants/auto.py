"""auto.py: over every unmatched function in build/status.tsv, turn hand-written x/y/z triples into inline helpers, in
combinations, and print the ones that get closer (the best of each: build/variants/NAME/best/NAME.c). About a minute."""
import sys,itertools,csv,glob
from vh import *
CT='''static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

'''
def ren(h,o,n): return h.replace(o+'(',n+'(')
H={('copy',0):ren(COPY,'copy_vec3','h_copy'),('copy',1):ren(CT,'copy_vec3','h_copy'),('add',0):ren(ADD,'add_vec3','h_add'),('add',1):ren(ADDT,'add_vec3','h_add'),
('sub',0):ren(SUB,'sub_vec3','h_sub'),('sub',1):ren(SUBT,'sub_vec3','h_sub'),('scale',0):ren(SCALE,'scale_vec3','h_scale'),('scale',1):ren(SCALET,'scale_vec3','h_scale'),('neg',0):ren(NEG,'neg_vec3','h_neg'),('neg',1):ren(NEGT,'neg_vec3','h_neg')}
ST=re.compile(r'([A-Za-z_][\w\.\->\[\]\(\) \*&\+]*?(?:->|\.))([xyz]) = ([^;{}=]+);')
OP=r'(?:[A-Za-z_\(][\w\.\->\[\]\(\)\*& ]*?)(?:->|\.)'
def triples(t):
    ms=[m for m in ST.finditer(t)]; out=[]; i=0
    while i+2<len(ms):
        g=ms[i:i+3]
        if len({m[1] for m in g})==1 and sorted(m[2] for m in g)==['x','y','z'] and all(re.fullmatch(r'\s*',t[a.end():b.start()]) for a,b in zip(g,g[1:])):
            e={m[2]:m[3].strip() for m in g}; D=g[0][1]
            def norm(s,c): return re.sub(r'(->|\.)%s\b'%c,r'\1@',s)
            n={norm(e[c],c) for c in 'xyz'}
            if len(n)==1:
                s=n.pop(); ad=lambda q:f'(RwV3d *)&{q}x'
                r=None
                if (m:=re.fullmatch(rf'({OP})@',s)): r=('copy',f'h_copy({ad(D)}, {ad(m[1])});')
                elif (m:=re.fullmatch(rf'-\(?({OP})@\)?',s)): r=('neg',f'h_neg({ad(D)}, {ad(m[1])});')
                elif (m:=re.fullmatch(rf'({OP})@ ([+-]) ({OP})@',s)): k='add' if m[2]=='+' else 'sub'; r=(k,f'h_{k}({ad(D)}, {ad(m[1])}, {ad(m[3])});')
                elif (m:=re.fullmatch(rf'({OP})@ \* ([^@]+)',s)): r=('scale',f'h_scale({ad(D)}, {ad(m[1])}, {m[2]});')
                elif (m:=re.fullmatch(rf'([^@]+?) \* ({OP})@',s)): r=('scale',f'h_scale({ad(D)}, {ad(m[2])}, {m[1]});')
                if r: out.append((g[0].start(),g[2].end(),*r)); i+=3; continue
        i+=1
    return out
def apply(t,tr,sel,temp,sig):
    for k in sorted(sel,reverse=True):
        a,b,_,r=tr[k]; t=t[:a]+r+t[b:]
    kinds={tr[k][2] for k in sel}
    return t[:sig]+''.join(H[k,temp.get(k,0)] for k in sorted(kinds))+t[sig:]
def words(v):
    m=re.search(r'\((\d+) word\(s\) differ, ours (\d+) words, original (\d+)',v); return 0 if v.startswith('MATCH') else int(m[1])+1000*abs(int(m[2])-int(m[3])) if m else 10**6
def work(n):
    t=src(n); m=re.search(r'^[A-Za-z][\w \*]*\b%s\('%n,t,re.M)
    if not m: return
    sig=m.start(); tr=triples(t)
    tr=[x for x in tr if x[0]>sig]
    if not tr: return
    seen={}
    def score(sel,temp):
        v=apply(t,tr,sel,temp,sig); k,h=cc((n,'z'+str(abs(hash((tuple(sel),tuple(sorted(temp.items()))))))),v)
        if h.startswith('ERR'): return 10**6,v
        if h not in seen: seen[h]=words(one((n,'auto'),v)[1])
        return seen[h],v
    base=words(one((n,'base'),t)[1]); kinds=sorted({x[2] for x in tr}); best=(base,None,None,None)
    allk=list(range(len(tr)))
    for bits in itertools.product((0,1),repeat=len(kinds)):
        tm=dict(zip(kinds,bits)); s,v=score(allk,tm)
        if s<best[0]: best=(s,v,allk,tm)
    if best[0]:
        for bits in itertools.product((0,1),repeat=len(kinds)):
            tm=dict(zip(kinds,bits)); cur=[]; cs=base
            for k in allk[:24]:
                s,v=score(cur+[k],tm)
                if s<cs: cs=s; cur=cur+[k]
                if s<best[0]: best=(s,v,list(cur),tm)
            if len(kinds)>3 or best[0]==0: break
    if best[1]:
        os.makedirs(f'{S}/{n}/best',exist_ok=True); open(f'{S}/{n}/best/{n}.c','w').write(best[1])
        return n,base,best[0],len(tr),best[2],best[3]
if __name__=='__main__':
    names=[r['name'] for r in csv.DictReader(open(ROOT+'/build/status.tsv'),delimiter='\t') if r['match_check']=='NO MATCH']; names=[n for n in names if os.path.exists(f'{ROOT}/src/{n}.c') and 'byte for byte' not in open(f'{ROOT}/src/{n}.c').read()[:200]]
    import time; t0=time.time()
    ts=[(len(triples(src(n))),n) for n in names]; names=[n for c,n in sorted(ts) if c]
    print(len(names),'functions with triples')
    with ThreadPoolExecutor(18) as ex:
        fs={n:ex.submit(work,n) for n in names}
        for n,f in fs.items():
            left=95-(time.time()-t0)
            try: r=f.result(timeout=max(left,0.1))
            except Exception as e:
                if left<=0: print('unfinished from',n); 
                else: print(n,'fail',repr(e)[:80]); continue
                break
            if r: print(*r)
        for f in fs.values(): f.cancel()
    os._exit(0)
