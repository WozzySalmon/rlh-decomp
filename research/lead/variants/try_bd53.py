import random,sys,time,hashlib
from bd51 import *
import rel
random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 1)
T=float(sys.argv[2]) if len(sys.argv)>2 else 80
S=[l.strip() for l in L]+['i = 0;']
S=[s for s in S if 'far_z' not in s]+['DEBUG_STUB();','far_z = corner[1].z;']
defs={s:s.split(' =')[0] for s in S}
FIX=('DEBUG_STUB();','far_z = corner[1].z;')
def ok(o):
    if tuple(o[-2:])!=FIX: return False
    seen=set()
    for s in o:
        if '=' in s:
            for v in ('first_y','first_x','first_v0','first_u0','first_v1','first_u1'):
                if re.search(r'\b'+v+r'\b',s.split('=')[1]) and v not in seen: return False
            seen.add(defs[s])
    return True
def text(o): return t2[:a]+'\n'.join('    '+s for s in o)+'\n'+t2[b:]
seen={}
def ev(os_):
    os_=list(dict.fromkeys(tuple(o) for o in os_))
    with ThreadPoolExecutor(22) as ex:
        hs=list(ex.map(lambda o:cc((n,'x'+hashlib.md5('|'.join(o).encode()).hexdigest()[:12]),text(o)),os_))
        new={}
        for o,(k,h) in zip(os_,hs):
            if not h.startswith('ERR') and h not in seen: new.setdefault(h,o)
        for (h,o),r in zip(new.items(),ex.map(lambda kv:ds((n,'y'+kv[0][:12]),text(kv[1])),new.items())): seen[h]=(r[1],o)
    return [(seen[h][0],o) for o,(k,h) in zip(os_,hs) if h in seen]
def mut(o):
    for _ in range(50):
        q=list(o); 
        for _ in range(random.choice((1,1,1,2,2,3))):
            s=q.pop(random.randrange(len(q))); q.insert(random.randrange(len(q)+1),s)
        if ok(q): return tuple(q)
    return tuple(o)
beam=ev([tuple(['i = 0;']+[s for s in S if s!='i = 0;'])]+[mut(S) for _ in range(40)]); st=time.time(); tried=set()
while time.time()-st<T:
    beam.sort(key=lambda r:r[0]); 
    B=[];hs=set()
    for r in beam:
        if r[1] not in hs: hs.add(r[1]); B.append(r)
    beam=B[:25]
    c=set()
    while len(c)<500:
        q=mut(random.choice(beam)[1])
        if q not in tried: tried.add(q); c.add(q)
    beam+=ev(list(c))
    if min(r[0] for r in beam)==0: break
beam.sort(key=lambda r:r[0])
print(len(tried),'orders',len(seen),'distinct'); 
for r in beam[:3]: print(r[0]); print('   ','\n    '.join(r[1]))
open(f'w/bd52_{sys.argv[1] if len(sys.argv)>1 else 1}.c','w').write(text(beam[0][1]))
